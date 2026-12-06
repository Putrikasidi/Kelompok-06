// uji.cpp - pengujian otomatis SiPus F1-F8, fitur penyimpanan, dan memori
// Pola cek() mengikuti contoh pada spesifikasi tugas besar.
// U01-U25 berasal dari Milestone 2 (F1 dan F2) dan dipertahankan.
// Pengujian penyimpanan memakai berkas berawalan "uji_" di folder aktif,
// sehingga data pengguna di folder data/ tidak tersentuh.
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

void ujiBuku() {
    cout << "--- F1: Kelola Buku ---\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    cek(d.data != nullptr && d.n == 0 && d.kapasitas == 2,
        "U01 inisialisasi buku: kosong, kapasitas 2");
    cek(tambahBuku(d, {"BK-002", "Struktur Data", "Wati",
                       0, 2024, 3, 0}) && d.n == 1,
        "U02 tambah buku BK-002");
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    Buku* alamatLama = d.data;
    cek(tambahBuku(d, {"BK-003", "Basis Data", "Sari",
                       1, 2022, 2, 0}),
        "U03 tambah buku ke-3 saat array penuh");
    cek(d.n == 3 && d.kapasitas == 4 && d.data != alamatLama,
        "U04 array buku membesar (kapasitas 2 -> 4)");
    cek(d.data[0].kode == "BK-002" && d.data[1].judul == "Algoritma"
        && d.data[2].penulis == "Sari",
        "U05 data lama utuh setelah pembesaran");
    Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
    cek(!tambahBuku(d, ganda) && d.n == 3,
        "U06 kode buku ganda ditolak");
    cek(!tambahBuku(d, {"BK-01", "X", "Y", 0, 2020, 1, 0})
        && !tambahBuku(d, {"bk-009", "X", "Y", 0, 2020, 1, 0})
        && !tambahBuku(d, {"BK-0A9", "X", "Y", 0, 2020, 1, 0}),
        "U07 format kode selain BK-xxx ditolak");
    cek(!tambahBuku(d, {"BK-009", "", "Y", 0, 2020, 1, 0})
        && !tambahBuku(d, {"BK-009", "X", "Y", 5, 2020, 1, 0})
        && !tambahBuku(d, {"BK-009", "X", "Y", 0, 2020, -1, 0})
        && !tambahBuku(d, {"BK-009", "X", "Y", 0, 2099, 1, 0})
        && d.n == 3,
        "U08 judul kosong/kategori/stok/tahun salah ditolak");
    Buku* p = cariKode(d, "BK-003");
    cek(p != nullptr && p->judul == "Basis Data"
        && cariKode(d, "BK-404") == nullptr,
        "U09 cariKode: ditemukan dan nullptr bila tidak ada");
    p->stok = 7;  // pointer mengubah record di dalam array
    cek(d.data[2].stok == 7, "U10 ubah stok melalui pointer cariKode");
    cek(ubahBuku(d, "BK-001", {"", "Algoritma Lanjut", "Budi S.",
                              4, 2025, 5, 0})
        && d.data[1].judul == "Algoritma Lanjut"
        && d.data[1].kategori == 4 && d.data[1].kode == "BK-001",
        "U11 ubah data buku BK-001 (kode tetap)");
    cek(!ubahBuku(d, "BK-001", {"", "", "Budi", 0, 2025, 5, 0})
        && d.data[1].judul == "Algoritma Lanjut",
        "U12 ubah dengan judul kosong ditolak, data tidak berubah");
    cek(!ubahBuku(d, "BK-404", {"", "X", "Y", 0, 2020, 1, 0}),
        "U13 ubah buku yang tidak ada ditolak");
    cek(hapusBuku(d, "BK-002") && d.n == 2
        && d.data[0].kode == "BK-001" && d.data[1].kode == "BK-003",
        "U14 hapus BK-002, elemen sesudahnya bergeser");
    cek(!hapusBuku(d, "BK-002") && d.n == 2,
        "U15 hapus buku yang tidak ada ditolak");
    for (int i = 10; i < 20; i++) {
        tambahBuku(d, {"BK-0" + to_string(i), "Judul", "Penulis",
                       0, 2020, 1, 0});
    }
    cek(d.n == 12 && d.kapasitas == 16
        && d.data[0].kode == "BK-001" && d.data[11].kode == "BK-019",
        "U16 pembesaran berulang (4 -> 8 -> 16) tanpa kehilangan data");
    bebaskan(d);
    cek(d.data == nullptr && d.n == 0 && d.kapasitas == 0,
        "U17 memori buku dibebaskan");
}

void ujiAnggota() {
    cout << "--- F2: Kelola Anggota ---\n";
    DaftarAnggota d;
    inisialisasi(d, 2);
    cek(tambahAnggota(d, {"AG-001", "Ayu", "Teknologi Informasi", 0})
        && d.n == 1,
        "U18 tambah anggota AG-001");
    tambahAnggota(d, {"AG-002", "Bagus", "Teknik Elektro", 0});
    cek(tambahAnggota(d, {"AG-003", "Citra", "Teknik Sipil", 0})
        && d.n == 3 && d.kapasitas == 4
        && d.data[0].nama == "Ayu" && d.data[2].id == "AG-003",
        "U19 array anggota membesar tanpa kehilangan data");
    cek(!tambahAnggota(d, {"AG-001", "Dewi", "Arsitektur", 0})
        && d.n == 3,
        "U20 ID anggota ganda ditolak");
    cek(!tambahAnggota(d, {"AG-1", "X", "Y", 0})
        && !tambahAnggota(d, {"BK-004", "X", "Y", 0})
        && !tambahAnggota(d, {"AG-004", "", "Y", 0})
        && !tambahAnggota(d, {"AG-004", "X", "", 0})
        && !tambahAnggota(d, {"AG-004", "X", "Y", 4}),
        "U21 format ID/nama/prodi/sedangPinjam salah ditolak");
    cek(ubahAnggota(d, "AG-002", {"", "Bagus Pratama", "Teknik Mesin",
                                  0})
        && d.data[1].nama == "Bagus Pratama"
        && d.data[1].prodi == "Teknik Mesin"
        && d.data[1].id == "AG-002",
        "U22 ubah data anggota AG-002 (ID tetap)");
    cek(!ubahAnggota(d, "AG-404", {"", "X", "Y", 0}),
        "U23 ubah anggota yang tidak ada ditolak");
    const DaftarAnggota& baca = d;  // referensi konstan: hanya membaca
    cek(indeksAnggota(baca, "AG-003") == 2
        && indeksAnggota(baca, "AG-404") == -1,
        "U24 indeksAnggota lewat referensi konstan");
    bebaskan(d);
    cek(d.data == nullptr, "U25 memori anggota dibebaskan");
}

// ---------------------------- Fungsi bantu ----------------------------

static bool tanggalSama(const Tanggal& a, const Tanggal& b) {
    return a.hari == b.hari && a.bulan == b.bulan && a.tahun == b.tahun;
}

static bool bukuSama(const Buku& a, const Buku& b) {
    return a.kode == b.kode && a.judul == b.judul && a.penulis == b.penulis
        && a.kategori == b.kategori && a.tahun == b.tahun
        && a.stok == b.stok && a.totalDipinjam == b.totalDipinjam;
}

static bool transaksiSama(const Transaksi& a, const Transaksi& b) {
    return a.nomor == b.nomor && a.idAnggota == b.idAnggota
        && a.kodeBuku == b.kodeBuku && tanggalSama(a.tglPinjam, b.tglPinjam)
        && tanggalSama(a.tglKembali, b.tglKembali) && a.selesai == b.selesai
        && a.denda == b.denda && a.kategori == b.kategori;
}

static bool berkasAda(const string& nama) {
    ifstream f(nama);
    return (bool)f;
}

static void tulisBerkas(const string& nama, const string& isi) {
    ofstream f(nama);
    f << isi;
}

// Data bersama untuk F3, F4, dan F8.
DaftarBuku      gBuku;
DaftarAnggota   gAnggota;
DaftarTransaksi gTrx;

// ------------------------- F3: Peminjaman -------------------------

void ujiPinjam() {
    cout << "--- F3: Peminjaman Buku ---\n";
    inisialisasi(gBuku, KAPASITAS_AWAL);
    inisialisasi(gAnggota, KAPASITAS_AWAL);
    inisialisasi(gTrx, 2);   // kapasitas kecil agar pembesaran teruji
    tambahBuku(gBuku, {"BK-001", "Dasar Pemrograman", "Budi", 0, 2023, 2, 0});
    tambahBuku(gBuku, {"BK-002", "Basis Data Lanjut", "Sari", 1, 2022, 1, 0});
    tambahBuku(gBuku, {"BK-003", "Jaringan Komputer", "Dewa", 2, 2021, 0, 0});
    tambahBuku(gBuku, {"BK-004", "Kalkulus", "Rina", 3, 2020, 5, 0});
    tambahBuku(gBuku, {"BK-005", "Pengantar Umum", "Tono", 4, 2019, 5, 0});
    tambahAnggota(gAnggota, {"AG-001", "Ayu", "Teknologi Informasi", 0});
    tambahAnggota(gAnggota, {"AG-002", "Bagus", "Teknik Elektro", 0});
    tambahAnggota(gAnggota, {"AG-003", "Citra", "Teknik Sipil", 0});

    cek(gTrx.data != nullptr && gTrx.n == 0 && gTrx.kapasitas == 2,
        "U26 inisialisasi daftar transaksi kosong");
    bool ok = pinjamBuku(gTrx, gBuku, gAnggota, "AG-001", "BK-001",
                         {3, 11, 2026});
    const Transaksi& t1 = gTrx.data[0];
    cek(ok && gTrx.n == 1 && t1.nomor == 1 && t1.idAnggota == "AG-001"
        && t1.kodeBuku == "BK-001" && !t1.selesai && t1.denda == 0
        && t1.kategori == 0 && tanggalSama(t1.tglPinjam, {3, 11, 2026}),
        "U27 peminjaman berhasil dan transaksi tercatat");
    cek(gBuku.data[0].stok == 1 && gBuku.data[0].totalDipinjam == 1,
        "U28 stok buku berkurang dan totalDipinjam bertambah");
    cek(gAnggota.data[0].sedangPinjam == 1,
        "U29 jumlah pinjaman anggota bertambah");
    cek(!pinjamBuku(gTrx, gBuku, gAnggota, "AG-099", "BK-002",
                    {3, 11, 2026})
        && gTrx.n == 1 && gBuku.data[1].stok == 1
        && alasanTolakPinjam(gBuku, gAnggota, "AG-099", "BK-002",
                             {3, 11, 2026}).find("tidak terdaftar")
           != string::npos,
        "U30 anggota tidak terdaftar ditolak, data tidak berubah");
    cek(!pinjamBuku(gTrx, gBuku, gAnggota, "AG-001", "BK-099",
                    {3, 11, 2026})
        && gTrx.n == 1 && gAnggota.data[0].sedangPinjam == 1,
        "U31 buku tidak terdaftar ditolak");
    cek(!pinjamBuku(gTrx, gBuku, gAnggota, "AG-002", "BK-003",
                    {3, 11, 2026})
        && gBuku.data[2].stok == 0 && gAnggota.data[1].sedangPinjam == 0
        && alasanTolakPinjam(gBuku, gAnggota, "AG-002", "BK-003",
                             {3, 11, 2026}).find("habis") != string::npos,
        "U32 stok 0 ditolak");
    cek(!pinjamBuku(gTrx, gBuku, gAnggota, "AG-002", "BK-004",
                    {31, 2, 2026})
        && !pinjamBuku(gTrx, gBuku, gAnggota, "AG-002", "BK-004",
                       {10, 13, 2026})
        && gTrx.n == 1,
        "U33 tanggal pinjam tidak valid ditolak");
    Transaksi* alamatLama = gTrx.data;
    pinjamBuku(gTrx, gBuku, gAnggota, "AG-001", "BK-002", {4, 11, 2026});
    pinjamBuku(gTrx, gBuku, gAnggota, "AG-001", "BK-004", {5, 11, 2026});
    cek(gTrx.n == 3 && gTrx.kapasitas == 4 && gTrx.data != alamatLama
        && gTrx.data[0].kodeBuku == "BK-001"
        && gAnggota.data[0].sedangPinjam == 3,
        "U34 array transaksi membesar (2 -> 4), data lama utuh");
    cek(!pinjamBuku(gTrx, gBuku, gAnggota, "AG-001", "BK-005",
                    {6, 11, 2026})
        && gTrx.n == 3 && gBuku.data[4].stok == 5
        && alasanTolakPinjam(gBuku, gAnggota, "AG-001", "BK-005",
                             {6, 11, 2026}).find("batas") != string::npos,
        "U35 peminjaman buku ke-4 ditolak (batas 3 buku)");
    cek(gTrx.data[1].nomor == 2 && gTrx.data[2].nomor == 3
        && nomorBerikutnya(gTrx) == 4,
        "U36 nomor transaksi unik dan berurutan");
    cek(!hapusBuku(gBuku, gTrx, "BK-001") && gBuku.n == 5
        && jumlahPinjamAktifBuku(gTrx, "BK-001") == 1,
        "U37 buku yang sedang dipinjam tidak boleh dihapus");
}

// ------------------------- F4: Pengembalian -------------------------

void ujiKembali() {
    cout << "--- F4: Pengembalian Buku ---\n";
    // Transaksi 1: pinjam 3/11, kembali 8/11 (5 hari, sebelum jatuh tempo)
    cek(kembalikanBuku(gTrx, gBuku, gAnggota, 1, {8, 11, 2026})
        && gTrx.data[0].selesai && gTrx.data[0].denda == 0
        && tanggalSama(gTrx.data[0].tglKembali, {8, 11, 2026}),
        "U38 kembali sebelum jatuh tempo: denda 0, status selesai");
    cek(gBuku.data[0].stok == 2 && gAnggota.data[0].sedangPinjam == 2,
        "U39 stok pulih dan pinjaman anggota berkurang");
    cek(!kembalikanBuku(gTrx, gBuku, gAnggota, 1, {9, 11, 2026})
        && gBuku.data[0].stok == 2 && gAnggota.data[0].sedangPinjam == 2
        && tanggalSama(gTrx.data[0].tglKembali, {8, 11, 2026}),
        "U40 pengembalian ganda ditolak, data tidak berubah");
    // Transaksi 2: pinjam 4/11, kembali 11/11 (tepat 7 hari)
    cek(kembalikanBuku(gTrx, gBuku, gAnggota, 2, {11, 11, 2026})
        && gTrx.data[1].denda == 0,
        "U41 kembali tepat waktu (hari ke-7): denda 0");
    // Transaksi 3: pinjam 5/11, kembali 15/11 (10 hari, terlambat 3)
    cek(kembalikanBuku(gTrx, gBuku, gAnggota, 3, {15, 11, 2026})
        && gTrx.data[2].denda == 3 * DENDA_HARIAN
        && gAnggota.data[0].sedangPinjam == 0 && gBuku.data[3].stok == 5,
        "U42 kembali terlambat 3 hari: denda Rp3000");
    int terlambat = -1, denda = -1;
    hitungDenda({1, 1, 2026}, {20, 1, 2026}, terlambat, denda);
    cek(terlambat == 12 && denda == 12000,
        "U43 hitungDenda lewat parameter keluaran (19 hari -> 12000)");
    pinjamBuku(gTrx, gBuku, gAnggota, "AG-002", "BK-004", {20, 11, 2026});
    cek(!kembalikanBuku(gTrx, gBuku, gAnggota, 4, {19, 11, 2026})
        && !kembalikanBuku(gTrx, gBuku, gAnggota, 4, {32, 11, 2026})
        && !gTrx.data[3].selesai && gAnggota.data[1].sedangPinjam == 1,
        "U44 tanggal kembali sebelum pinjam / tidak valid ditolak");
    cek(!kembalikanBuku(gTrx, gBuku, gAnggota, 99, {21, 11, 2026})
        && alasanTolakKembali(gTrx, 99, {21, 11, 2026})
           .find("tidak ditemukan") != string::npos,
        "U45 nomor transaksi tidak ada ditolak");
    Tanggal a = tambahHari({28, 1, 2026}, 7);
    cek(selisihHari({28, 1, 2026}, {4, 2, 2026}) == 7
        && tanggalSama(a, {4, 2, 2026}),
        "U46 pergantian bulan (28/01 + 7 = 04/02)");
    Tanggal b = tambahHari({28, 12, 2026}, 7);
    cek(selisihHari({28, 12, 2026}, {4, 1, 2027}) == 7
        && tanggalSama(b, {4, 1, 2027}),
        "U47 pergantian tahun (28/12/2026 + 7 = 04/01/2027)");
    cek(tanggalSama(tambahHari({25, 2, 2024}, 7), {3, 3, 2024})
        && tanggalSama(tambahHari({25, 2, 2026}, 7), {4, 3, 2026})
        && tanggalValid({29, 2, 2024}) && !tanggalValid({29, 2, 2026})
        && tahunKabisat(2000) && !tahunKabisat(2100),
        "U48 tahun kabisat (29 Februari 2024 sah, 2026 tidak)");
    hitungDenda({25, 2, 2024}, {5, 3, 2024}, terlambat, denda);
    cek(selisihHari({25, 2, 2024}, {5, 3, 2024}) == 9 && terlambat == 2
        && denda == 2000,
        "U49 denda melewati 29 Februari 2024 (9 hari -> Rp2000)");
    cek(selisihHari({10, 11, 2026}, {3, 11, 2026}) == -7
        && selisihHari({1, 1, 2026}, {1, 1, 2027}) == 365
        && selisihHari({1, 1, 2024}, {1, 1, 2025}) == 366,
        "U50 selisihHari negatif dan 365/366 hari setahun");
}

// ------------------------- F5: Pencarian -------------------------

// Daftar buku tidak terurut untuk F5 dan F6. Penulis dan stok diturunkan
// dari kode agar keutuhan record dapat diperiksa setelah pengurutan.
static void isiBukuAcak(DaftarBuku& d) {
    inisialisasi(d, KAPASITAS_AWAL);
    tambahBuku(d, {"BK-050", "zebra", "P050", 0, 2020, 5, 5});
    tambahBuku(d, {"BK-010", "Algoritma", "P010", 0, 2020, 1, 2});
    tambahBuku(d, {"BK-030", "basis data", "P030", 1, 2020, 3, 9});
    tambahBuku(d, {"BK-020", "Cloud", "P020", 2, 2020, 2, 2});
    tambahBuku(d, {"BK-040", "algoritma", "P040", 3, 2020, 4, 0});
}

void ujiCari() {
    cout << "--- F5: Pencarian Buku ---\n";
    cek(jumlahCocokJudul(gBuku, "data") == 1
        && judulMengandung("Basis Data Lanjut", "data"),
        "U51 cari potongan judul \"data\"");
    cek(jumlahCocokJudul(gBuku, "pEmRoGrAmAn") == 1
        && jumlahCocokJudul(gBuku, "AN") == 4
        && hurufKecil("BK-Ab") == "bk-ab",
        "U52 pencarian judul tidak peka huruf besar/kecil");
    cek(jumlahCocokJudul(gBuku, "fisika") == 0
        && jumlahCocokJudul(gBuku, "") == 0,
        "U53 judul tidak ditemukan / kata kosong -> 0 hasil");
    DaftarBuku d;
    isiBukuAcak(d);
    urutkanKode(d);
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-040") == 3
        && binarySearchKode(d.data, 0, d.n - 1, "BK-010") == 0
        && binarySearchKode(d.data, 0, d.n - 1, "BK-050") == 4
        && binarySearchKode(d.data, 0, d.n - 1, "BK-030") == 2,
        "U54 binary search rekursif berhasil (awal, tengah, akhir)");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-035") == -1
        && binarySearchKode(d.data, 0, d.n - 1, "BK-001") == -1
        && binarySearchKode(d.data, 0, d.n - 1, "BK-099") == -1,
        "U55 binary search kode tidak ada -> -1");
    DaftarBuku kosong;
    inisialisasi(kosong, KAPASITAS_AWAL);
    cek(binarySearchKode(kosong.data, 0, kosong.n - 1, "BK-001") == -1
        && jumlahCocokJudul(kosong, "a") == 0,
        "U56 pencarian pada array kosong aman");
    bebaskan(kosong);
    bebaskan(d);
}

// ------------------------- F6: Pengurutan -------------------------

static bool recordUtuh(const DaftarBuku& d) {
    for (int i = 0; i < d.n; i++) {
        const Buku& b = d.data[i];
        int angka = stoi(b.kode.substr(3));
        if (b.penulis != "P" + b.kode.substr(3) || b.stok != angka / 10) {
            return false;
        }
    }
    return true;
}

void ujiUrut() {
    cout << "--- F6: Pengurutan Buku ---\n";
    DaftarBuku d;
    isiBukuAcak(d);
    urutkanKode(d);
    bool menaik = true;
    for (int i = 0; i + 1 < d.n; i++) {
        if (!(d.data[i].kode < d.data[i + 1].kode)) menaik = false;
    }
    cek(menaik && d.data[0].kode == "BK-010" && d.data[4].kode == "BK-050",
        "U57 urutkan kode menaik");
    urutkanJudul(d);
    cek(d.data[0].kode == "BK-010" && d.data[1].kode == "BK-040"
        && d.data[2].kode == "BK-030" && d.data[3].kode == "BK-020"
        && d.data[4].kode == "BK-050",
        "U58 urutkan judul A-Z tanpa peka kapital (seri -> kode)");
    urutkanDipinjam(d);
    cek(d.data[0].kode == "BK-030" && d.data[1].kode == "BK-050"
        && d.data[2].kode == "BK-010" && d.data[3].kode == "BK-020"
        && d.data[4].kode == "BK-040" && d.data[0].totalDipinjam == 9,
        "U59 urutkan jumlah dipinjam menurun (seri -> kode)");
    cek(recordUtuh(d) && d.n == 5,
        "U60 seluruh atribut record ikut berpindah (record utuh)");
    Buku x = {"BK-001", "A", "B", 0, 2020, 1, 0};
    Buku y = {"BK-002", "C", "D", 1, 2021, 2, 3};
    tukarBuku(x, y);
    cek(x.kode == "BK-002" && x.judul == "C" && x.totalDipinjam == 3
        && y.kode == "BK-001" && y.penulis == "B",
        "U61 tukarBuku menukar seluruh atribut");
    bebaskan(d);
    DaftarBuku satu;
    inisialisasi(satu, KAPASITAS_AWAL);
    urutkanKode(satu);                    // 0 elemen
    tambahBuku(satu, {"BK-007", "Satu", "S", 0, 2020, 1, 0});
    urutkanJudul(satu);                   // 1 elemen
    cek(satu.n == 1 && satu.data[0].kode == "BK-007",
        "U62 pengurutan array kosong dan satu elemen aman");
    bebaskan(satu);
}

// ------------------------- F7: Laporan Rekap -------------------------

void ujiRekap() {
    cout << "--- F7: Laporan Rekap ---\n";
    DaftarBuku b;
    DaftarAnggota a;
    DaftarTransaksi t;
    inisialisasi(b, KAPASITAS_AWAL);
    inisialisasi(a, KAPASITAS_AWAL);
    inisialisasi(t, KAPASITAS_AWAL);
    int rekap[JML_KATEGORI][JML_BULAN];

    isiRekap(t, b, rekap, 2026);
    cek(totalRekap(rekap) == 0 && kategoriTerpopuler(rekap) == -1,
        "U63 rekap tanpa transaksi: total 0, tidak ada terpopuler");

    tambahBuku(b, {"BK-101", "Pemrograman C++", "A", 0, 2020, 10, 0});
    tambahBuku(b, {"BK-102", "Basis Data", "B", 1, 2020, 10, 0});
    tambahBuku(b, {"BK-103", "Ensiklopedia", "C", 4, 2020, 10, 0});
    tambahAnggota(a, {"AG-101", "Ani", "TI", 0});
    tambahAnggota(a, {"AG-102", "Budi", "TI", 0});
    pinjamBuku(t, b, a, "AG-101", "BK-101", {10, 1, 2026});
    pinjamBuku(t, b, a, "AG-101", "BK-101", {15, 1, 2026});
    pinjamBuku(t, b, a, "AG-101", "BK-102", {2, 3, 2026});
    pinjamBuku(t, b, a, "AG-102", "BK-101", {5, 3, 2026});
    pinjamBuku(t, b, a, "AG-102", "BK-103", {20, 12, 2025});
    pinjamBuku(t, b, a, "AG-102", "BK-102", {7, 3, 2026});

    isiRekap(t, b, rekap, 2026);
    cek(rekap[0][0] == 2 && rekap[0][2] == 1 && rekap[1][2] == 2
        && rekap[4][11] == 0,
        "U64 rekap per kategori x bulan (filter tahun 2026)");
    cek(totalKategori(rekap, 0) == 3 && totalKategori(rekap, 1) == 2
        && totalKategori(rekap, 4) == 0,
        "U65 total baris (per kategori)");
    cek(totalBulan(rekap, 0) == 2 && totalBulan(rekap, 2) == 3
        && totalBulan(rekap, 11) == 0,
        "U66 total kolom (per bulan)");
    cek(totalRekap(rekap) == 5 && kategoriTerpopuler(rekap) == 0,
        "U67 total keseluruhan dan kategori terpopuler (Pemrograman)");
    isiRekap(t, b, rekap);                 // prototipe wajib: semua tahun
    int rekap2025[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap2025, 2025);
    cek(totalRekap(rekap) == 6 && rekap[4][11] == 1
        && totalRekap(rekap2025) == 1 && kategoriTerpopuler(rekap2025) == 4,
        "U68 tahun berbeda tidak tercampur saat difilter");

    // Ubah kategori BK-101 dan hapus BK-103 setelah dikembalikan.
    ubahBuku(b, "BK-101", {"", "Pemrograman C++", "A", 3, 2020, 7, 0});
    kembalikanBuku(t, b, a, 5, {22, 12, 2025});
    bool terhapus = hapusBuku(b, t, "BK-103");
    isiRekap(t, b, rekap, 0);
    cek(terhapus && rekap[0][0] == 2 && rekap[3][0] == 0
        && rekap[4][11] == 1 && totalRekap(rekap) == 6,
        "U69 rekap historis tetap benar setelah buku diubah/dihapus");

    int seri[JML_KATEGORI][JML_BULAN] = {};
    seri[1][5] = 2;
    seri[3][1] = 2;
    cek(kategoriTerpopuler(seri) == 1 && totalRekap(seri) == 4,
        "U70 kategori terpopuler seri -> indeks pertama");
    bebaskan(b);
    bebaskan(a);
    bebaskan(t);
}

// -------------------- F8: Total Denda dan Riwayat --------------------

void ujiDendaRiwayat() {
    cout << "--- F8: Total Denda dan Riwayat ---\n";
    cek(totalDendaRekursif(gTrx.data, gTrx.n) == 3000,
        "U71 total denda rekursif seluruh transaksi = Rp3000");
    Transaksi arr[3];
    arr[0].denda = 1000;
    arr[1].denda = 2000;
    arr[2].denda = 500;
    cek(totalDendaRekursif(arr, 3) == 3500 && totalDendaRekursif(arr, 1) == 1000,
        "U72 total denda rekursif pada array manual");
    cek(totalDendaRekursif(arr, 0) == 0 && totalDendaRekursif(nullptr, 0) == 0,
        "U73 total denda array kosong = 0 (base case)");
    cek(hitungRiwayatRekursif(gTrx.data, gTrx.n, "AG-001") == 3
        && hitungRiwayatRekursif(gTrx.data, gTrx.n, "AG-002") == 1,
        "U74 jumlah riwayat transaksi anggota (rekursif)");
    cek(hitungRiwayatRekursif(gTrx.data, gTrx.n, "AG-003") == 0
        && hitungRiwayatRekursif(nullptr, 0, "AG-001") == 0,
        "U75 anggota tanpa transaksi / array kosong -> 0");
    stringstream tangkap;
    streambuf* asli = cout.rdbuf(tangkap.rdbuf());   // tangkap keluaran
    int baris = tampilRiwayatRekursif(gTrx.data, 0, gTrx.n, "AG-002", gBuku);
    cout.rdbuf(asli);
    string isi = tangkap.str();
    cek(baris == 1 && isi.find("BK-004") != string::npos
        && isi.find("Aktif") != string::npos
        && isi.find("BK-001") == string::npos,
        "U76 tampilRiwayatRekursif menampilkan transaksi milik anggota");
}

// ------------------- Fitur tambahan: penyimpanan berkas -------------------

void ujiPenyimpanan() {
    cout << "--- Fitur Tambahan: Penyimpanan Berkas ---\n";
    tambahBuku(gBuku, {"BK-006", "Judul|Dengan Pemisah", "Nama Panjang Sekali",
                       4, 2018, 1, 0});
    cek(simpanSemua("uji_", gBuku, gAnggota, gTrx)
        && berkasAda("uji_buku.txt") && berkasAda("uji_anggota.txt")
        && berkasAda("uji_transaksi.txt"),
        "U77 simpan data ke tiga berkas teks");

    DaftarBuku b;
    DaftarAnggota a;
    DaftarTransaksi t;
    inisialisasi(b, KAPASITAS_AWAL);
    inisialisasi(a, KAPASITAS_AWAL);
    inisialisasi(t, KAPASITAS_AWAL);
    HasilMuat h = muatSemua("uji_", b, a, t);
    cek(h.berkasAda && h.barisRusak == 0 && h.buku == gBuku.n
        && h.anggota == gAnggota.n && h.transaksi == gTrx.n,
        "U78 muat data: jumlah record sama dan tidak ada baris rusak");
    bool sama = true;
    for (int i = 0; i < 5; i++) sama = sama && bukuSama(b.data[i], gBuku.data[i]);
    for (int i = 0; i < t.n; i++) {
        sama = sama && transaksiSama(t.data[i], gTrx.data[i]);
    }
    cek(sama && b.data[3].judul == "Kalkulus"
        && a.data[0].nama == "Ayu" && a.data[0].prodi == "Teknologi Informasi",
        "U79 seluruh atribut buku dan transaksi sama setelah dimuat");
    cek(b.data[5].judul == "Judul Dengan Pemisah"
        && b.data[5].penulis == "Nama Panjang Sekali",
        "U80 teks berspasi tersimpan; karakter '|' diganti spasi");
    cek(a.data[1].sedangPinjam == 1 && a.data[0].sedangPinjam == 0
        && b.data[3].stok == gBuku.data[3].stok,
        "U81 stok dan jumlah pinjaman konsisten setelah dimuat");
    cek(nomorBerikutnya(t) == 5
        && pinjamBuku(t, b, a, "AG-003", "BK-005", {1, 12, 2026})
        && t.data[t.n - 1].nomor == 5,
        "U82 nomor transaksi tetap unik setelah dimuat ulang");
    bebaskan(b);
    bebaskan(a);
    bebaskan(t);

    inisialisasi(b, KAPASITAS_AWAL);
    inisialisasi(a, KAPASITAS_AWAL);
    inisialisasi(t, KAPASITAS_AWAL);
    h = muatSemua("uji_tidak_ada_", b, a, t);
    cek(!h.berkasAda && b.n == 0 && a.n == 0 && t.n == 0
        && b.data != nullptr,
        "U83 berkas tidak ditemukan -> mulai kosong tanpa error");

    tulisBerkas("uji_rusak_buku.txt",
        "# komentar diabaikan\n"
        "BK-201|Buku Sah|Penulis|0|2020|2|1\n"
        "BK-202|Stok Huruf|Penulis|0|2020|dua|0\n"
        "BK-203|Kolom Kurang|Penulis\n"
        "BK-201|Kode Ganda|Penulis|0|2020|1|0\n"
        "BK-204|Stok Negatif|Penulis|0|2020|-1|0\n");
    tulisBerkas("uji_rusak_anggota.txt",
        "AG-201|Anggota Sah|TI|3\n"
        "AG2O2|ID Salah|TI|0\n");
    tulisBerkas("uji_rusak_transaksi.txt",
        "1|AG-201|BK-201|0|1|12|2026|0|0|0|0|0\n"
        "2|AG-201|BK-201|0|31|2|2026|0|0|0|0|0\n"
        "3|AG-201|BK-999|0|1|12|2026|0|0|0|0|0\n"
        "1|AG-201|BK-201|0|2|12|2026|0|0|0|0|0\n");
    h = muatSemua("uji_rusak_", b, a, t);
    cek(h.berkasAda && b.n == 1 && a.n == 1 && t.n == 1
        && h.barisRusak == 8,
        "U84 baris berkas rusak dilewati (8 baris), data sah tetap dimuat");
    cek(a.data[0].sedangPinjam == 1,
        "U85 sedangPinjam dihitung ulang dari transaksi aktif");
    bebaskan(b);
    bebaskan(a);
    bebaskan(t);

    const string berkas[6] = {"uji_buku.txt", "uji_anggota.txt",
        "uji_transaksi.txt", "uji_rusak_buku.txt", "uji_rusak_anggota.txt",
        "uji_rusak_transaksi.txt"};
    for (int i = 0; i < 6; i++) remove(berkas[i].c_str());
    cek(!berkasAda("uji_buku.txt") && !berkasAda("uji_rusak_buku.txt"),
        "U86 berkas uji dibersihkan (data pengguna tidak tersentuh)");
}

// ------------------------- Pengujian memori -------------------------

void ujiMemori() {
    cout << "--- Pengujian Memori ---\n";
    cek(KAPASITAS_AWAL >= 1 && KAPASITAS_AWAL <= 4,
        "U87 kapasitas awal array maksimal 4");
    DaftarTransaksi t;
    inisialisasi(t, 0);                   // kapasitas tidak sah -> 1
    cek(t.data != nullptr && t.kapasitas == 1 && t.n == 0,
        "U88 inisialisasi dengan kapasitas 0 dikoreksi menjadi 1");
    perbesar(t);
    perbesar(t);
    cek(t.kapasitas == 4 && t.n == 0, "U89 perbesar berulang 1 -> 2 -> 4");
    DaftarAnggota a;
    inisialisasi(a, 1);
    bool batasAman = true;
    for (int i = 1; i <= 40; i++) {
        string id = (i < 10 ? "AG-00" : "AG-0") + to_string(i);
        tambahAnggota(a, {id, "Nama", "Prodi", 0});
        if (a.n > a.kapasitas) batasAman = false;
    }
    cek(batasAman && a.n == 40 && a.kapasitas == 64
        && a.data[39].id == "AG-040",
        "U90 40 penambahan: n tidak pernah melebihi kapasitas");
    bebaskan(t);
    bebaskan(a);
    bebaskan(gBuku);
    bebaskan(gAnggota);
    bebaskan(gTrx);
    cek(t.data == nullptr && a.data == nullptr && gBuku.data == nullptr
        && gAnggota.data == nullptr && gTrx.data == nullptr
        && gTrx.n == 0 && gTrx.kapasitas == 0,
        "U91 seluruh array dibebaskan dan pointer menjadi nullptr");
    bebaskan(gTrx);                       // delete[] nullptr aman
    cek(gTrx.data == nullptr, "U92 bebaskan dua kali tidak double free");
}

int main() {
    ujiBuku();
    ujiAnggota();
    ujiPinjam();
    ujiKembali();
    ujiCari();
    ujiUrut();
    ujiRekap();
    ujiDendaRiwayat();
    ujiPenyimpanan();
    ujiMemori();
    cout << "\n" << lulus << " lulus, " << gagal << " gagal dari "
         << lulus + gagal << " kasus uji\n";
    return gagal == 0 ? 0 : 1;
}
