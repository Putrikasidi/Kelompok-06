// transaksi.cpp - implementasi F3 Peminjaman, F4 Pengembalian, dan
// F8 Total Denda & Riwayat (Mahasiswa B).
// Array of struct dinamis DaftarTransaksi, struct bersarang Tanggal,
// pointer/reference untuk mengubah data buku dan anggota, dan rekursi.
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

// Memotong teks agar muat pada kolom tabel selebar w karakter.
static string potong(const string& s, size_t w) {
    if (s.size() <= w) return s;
    return s.substr(0, w - 2) + "..";
}

// ================= Memori dinamis DaftarTransaksi =================

// Mengalokasikan array kosong dengan kapasitas awal (minimal 1).
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// Melepaskan memori array dan mengosongkan pembungkus.
void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Menggandakan kapasitas: alokasi baru, salin data, hapus array lama.
void perbesar(DaftarTransaksi& d) {
    int kapasitasBaru = (d.kapasitas < 1) ? 1 : d.kapasitas * 2;
    Transaksi* baru = new Transaksi[kapasitasBaru];
    for (int i = 0; i < d.n; i++) {
        baru[i] = d.data[i];
    }
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapasitasBaru;
}

// ========================== Fungsi tanggal ==========================

// Tahun kabisat: habis dibagi 4, kecuali kelipatan 100 yang bukan
// kelipatan 400 (2024 kabisat, 2100 bukan, 2000 kabisat).
bool tahunKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

// Jumlah hari pada bulan tertentu (bulan 1..12).
int jumlahHariBulan(int bulan, int tahun) {
    const int HARI[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan < 1 || bulan > 12) return 0;
    if (bulan == 2 && tahunKabisat(tahun)) return 29;
    return HARI[bulan - 1];
}

// Tanggal sah jika tahun dalam rentang transaksi, bulan 1..12, dan hari
// sesuai jumlah hari bulan tersebut (termasuk 29 Februari kabisat).
bool tanggalValid(const Tanggal& t) {
    if (t.tahun < TAHUN_TRX_MIN || t.tahun > TAHUN_TRX_MAKS) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= jumlahHariBulan(t.bulan, t.tahun);
}

// Mengubah tanggal menjadi nomor urut hari sejak 1 Januari tahun 1.
// Dua tanggal cukup dikurangkan untuk mendapatkan selisih harinya.
long nomorHari(const Tanggal& t) {
    long y = t.tahun - 1;
    long hari = y * 365 + y / 4 - y / 100 + y / 400;  // hari tahun-tahun lalu
    for (int b = 1; b < t.bulan; b++) {
        hari += jumlahHariBulan(b, t.tahun);          // bulan-bulan lalu
    }
    return hari + t.hari;
}

// Selisih hari (akhir - awal). Negatif jika akhir sebelum awal.
int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return (int)(nomorHari(akhir) - nomorHari(awal));
}

// Menambahkan sejumlah hari ke tanggal (dipakai untuk jatuh tempo).
Tanggal tambahHari(const Tanggal& t, int jumlah) {
    Tanggal hasil = t;
    for (int i = 0; i < jumlah; i++) {
        hasil.hari++;
        if (hasil.hari > jumlahHariBulan(hasil.bulan, hasil.tahun)) {
            hasil.hari = 1;
            hasil.bulan++;
            if (hasil.bulan > 12) {
                hasil.bulan = 1;
                hasil.tahun++;
            }
        }
    }
    return hasil;
}

// Format dd/mm/yyyy; tanggal kosong (0/0/0) ditampilkan sebagai "-".
string formatTanggal(const Tanggal& t) {
    if (t.tahun == 0) return "-";
    string dd = (t.hari < 10 ? "0" : "") + to_string(t.hari);
    string mm = (t.bulan < 10 ? "0" : "") + to_string(t.bulan);
    return dd + "/" + mm + "/" + to_string(t.tahun);
}

// ========================= F3: Peminjaman =========================

// Nomor transaksi baru = nomor terbesar + 1, sehingga tetap unik
// walaupun data dimuat ulang dari berkas.
int nomorBerikutnya(const DaftarTransaksi& t) {
    int maks = 0;
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor > maks) maks = t.data[i].nomor;
    }
    return maks + 1;
}

// Jumlah transaksi aktif (belum kembali) untuk kode buku tertentu.
int jumlahPinjamAktifBuku(const DaftarTransaksi& t, const string& kode) {
    int jumlah = 0;
    for (int i = 0; i < t.n; i++) {
        if (!t.data[i].selesai && t.data[i].kodeBuku == kode) jumlah++;
    }
    return jumlah;
}

// Mengembalikan alasan penolakan peminjaman, atau "" jika boleh.
string alasanTolakPinjam(const DaftarBuku& b, const DaftarAnggota& a,
                         const string& idAg, const string& kodeBk,
                         const Tanggal& tgl) {
    int ia = indeksAnggota(a, idAg);
    if (ia == -1) return "anggota " + idAg + " tidak terdaftar";
    int ib = indeksBuku(b, kodeBk);
    if (ib == -1) return "buku " + kodeBk + " tidak terdaftar";
    if (!tanggalValid(tgl)) return "tanggal peminjaman tidak valid";
    if (b.data[ib].stok <= 0) return "stok buku " + kodeBk + " habis";
    if (a.data[ia].sedangPinjam >= MAKS_PINJAM) {
        return "anggota " + idAg + " sudah meminjam "
               + to_string(MAKS_PINJAM) + " buku (batas maksimal)";
    }
    return "";
}

// Mencatat peminjaman. Jika salah satu validasi gagal, tidak ada data
// yang diubah. Pointer dari cariKode/cariAnggota dipakai untuk mengubah
// stok buku dan jumlah pinjaman anggota langsung di dalam array.
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl) {
    if (!alasanTolakPinjam(b, a, idAg, kodeBk, tgl).empty()) return false;

    Buku*    pBuku    = cariKode(b, kodeBk);
    Anggota* pAnggota = cariAnggota(a, idAg);
    if (t.n == t.kapasitas) perbesar(t);

    Transaksi& baru = t.data[t.n];    // reference ke slot kosong berikutnya
    baru.nomor      = nomorBerikutnya(t);
    baru.idAnggota  = idAg;
    baru.kodeBuku   = kodeBk;
    baru.tglPinjam  = tgl;
    baru.tglKembali = {0, 0, 0};       // belum kembali
    baru.selesai    = false;
    baru.denda      = 0;
    baru.kategori   = pBuku->kategori; // kategori historis untuk rekap
    t.n++;

    pBuku->stok--;
    pBuku->totalDipinjam++;
    pAnggota->sedangPinjam++;
    return true;
}

// ======================== F4: Pengembalian ========================

// Indeks transaksi bernomor tertentu, atau -1 jika tidak ada.
int indeksTransaksi(const DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == nomor) return i;
    }
    return -1;
}

// Menghitung keterlambatan dan denda melalui PARAMETER KELUARAN
// (reference). Terlambat = lama pinjam dikurangi LAMA_PINJAM hari.
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTerlambat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTerlambat = (lama > LAMA_PINJAM) ? lama - LAMA_PINJAM : 0;
    denda = hariTerlambat * DENDA_HARIAN;
}

// Mengembalikan alasan penolakan pengembalian, atau "" jika boleh.
string alasanTolakKembali(const DaftarTransaksi& t, int nomor,
                          const Tanggal& tgl) {
    int i = indeksTransaksi(t, nomor);
    if (i == -1) return "transaksi nomor " + to_string(nomor)
                        + " tidak ditemukan";
    if (t.data[i].selesai) return "transaksi nomor " + to_string(nomor)
                                  + " sudah dikembalikan";
    if (!tanggalValid(tgl)) return "tanggal pengembalian tidak valid";
    if (selisihHari(t.data[i].tglPinjam, tgl) < 0) {
        return "tanggal pengembalian sebelum tanggal pinjam ("
               + formatTanggal(t.data[i].tglPinjam) + ")";
    }
    return "";
}

// Memproses pengembalian: hitung denda, kembalikan stok, kurangi
// pinjaman anggota, simpan tanggal kembali, tandai selesai.
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl) {
    if (!alasanTolakKembali(t, nomor, tgl).empty()) return false;

    Transaksi& tr = t.data[indeksTransaksi(t, nomor)];
    int hariTerlambat, denda;
    hitungDenda(tr.tglPinjam, tgl, hariTerlambat, denda);

    Buku* pBuku = cariKode(b, tr.kodeBuku);
    if (pBuku != nullptr) pBuku->stok++;
    Anggota* pAnggota = cariAnggota(a, tr.idAnggota);
    if (pAnggota != nullptr && pAnggota->sedangPinjam > 0) {
        pAnggota->sedangPinjam--;
    }
    tr.tglKembali = tgl;
    tr.denda      = denda;
    tr.selesai    = true;
    return true;
}

// =================== F8: Total denda dan riwayat ===================

// Total denda seluruh transaksi secara REKURSIF.
// Base case   : n <= 0 (array kosong) -> 0.
// Recursive   : denda elemen terakhir + total denda n-1 elemen pertama.
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

// Jumlah transaksi milik seorang anggota secara REKURSIF.
int hitungRiwayatRekursif(const Transaksi arr[], int n,
                          const string& idAg) {
    if (n <= 0) return 0;
    int cocok = (arr[n - 1].idAnggota == idAg) ? 1 : 0;
    return cocok + hitungRiwayatRekursif(arr, n - 1, idAg);
}

// Kepala tabel transaksi.
static void kepalaTabelTransaksi(const string& garis) {
    cout << left << setw(6) << "No." << setw(8) << "ID Ang"
         << setw(8) << "Kode" << setw(17) << "Judul"
         << setw(12) << "Pinjam" << setw(12) << "Jatuh Tempo"
         << setw(12) << "Kembali" << setw(8) << "Status"
         << right << setw(8) << "Denda" << '\n' << garis << '\n';
}

// Satu baris tabel transaksi. Judul dicari dari daftar buku; jika buku
// sudah dihapus, riwayat tetap tampil dengan keterangan.
static void barisTransaksi(const Transaksi& tr, const DaftarBuku& b) {
    int ib = indeksBuku(b, tr.kodeBuku);
    string judul = (ib == -1) ? "(buku dihapus)" : b.data[ib].judul;
    cout << left << setw(6) << tr.nomor << setw(8) << tr.idAnggota
         << setw(8) << tr.kodeBuku << setw(17) << potong(judul, 16)
         << setw(12) << formatTanggal(tr.tglPinjam)
         << setw(12) << formatTanggal(tambahHari(tr.tglPinjam, LAMA_PINJAM))
         << setw(12) << formatTanggal(tr.tglKembali)
         << setw(8) << (tr.selesai ? "Selesai" : "Aktif")
         << right << setw(8) << tr.denda << '\n';
}

// Menampilkan riwayat transaksi seorang anggota secara REKURSIF,
// dari indeks i sampai n-1, dan mengembalikan jumlah baris yang tampil.
// Base case   : i >= n (sudah melewati elemen terakhir) -> 0.
// Recursive   : tampilkan elemen i jika cocok, lalu proses i+1.
int tampilRiwayatRekursif(const Transaksi arr[], int i, int n,
                          const string& idAg, const DaftarBuku& b) {
    if (i >= n) return 0;
    int cocok = 0;
    if (arr[i].idAnggota == idAg) {
        barisTransaksi(arr[i], b);
        cocok = 1;
    }
    return cocok + tampilRiwayatRekursif(arr, i + 1, n, idAg, b);
}

// Menampilkan transaksi: filter 0 = semua, 1 = aktif, 2 = selesai.
void tampilkanTransaksi(const DaftarTransaksi& t, const DaftarBuku& b,
                        int filter) {
    const string garis(91, '-');
    const string judul[3] = {"SEMUA TRANSAKSI", "TRANSAKSI AKTIF",
                             "TRANSAKSI SELESAI"};
    if (filter < 0 || filter > 2) filter = 0;
    cout << '\n' << judul[filter] << " (kapasitas array " << t.kapasitas
         << ")\n" << garis << '\n';
    kepalaTabelTransaksi(garis);
    int tampil = 0;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];
        if (filter == 1 && tr.selesai) continue;
        if (filter == 2 && !tr.selesai) continue;
        barisTransaksi(tr, b);
        tampil++;
    }
    if (tampil == 0) cout << "Tidak ada transaksi.\n";
    cout << garis << '\n' << ">> " << tampil << " transaksi.\n";
}
