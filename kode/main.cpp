// main.cpp - menu utama SiPus dan integrasi F1-F8 (tugas bersama)
// Kelompok 06 - versi final (Milestone 1 s.d. Milestone 4)
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

// ================= Fungsi bantu validasi masukan =================

// Menghapus spasi di awal dan akhir teks.
static string rapikan(const string& s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

// Mengubah huruf kecil menjadi kapital (agar "bk-001" diterima).
static string kapital(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = s[i] - 'a' + 'A';
    }
    return s;
}

// Membaca satu baris. Bernilai false jika masukan berakhir (EOF).
static bool bacaBaris(const string& prompt, string& hasil) {
    cout << prompt;
    string baris;
    if (!getline(cin, baris)) return false;
    hasil = rapikan(baris);
    return true;
}

// Mengubah teks menjadi bilangan bulat utuh; false jika tidak valid.
static bool keAngka(const string& s, int& hasil) {
    istringstream ss(s);
    int nilai;
    char sisa;
    if (!(ss >> nilai) || (ss >> sisa)) return false;
    hasil = nilai;
    return true;
}

// Karakter '|' dipakai sebagai pemisah kolom pada berkas data.
static bool adaPemisah(const string& s) {
    return s.find('|') != string::npos;
}

// Membaca teks yang tidak boleh kosong dan tidak boleh berisi '|'.
static bool bacaTeks(const string& prompt, string& hasil) {
    while (bacaBaris(prompt, hasil)) {
        if (hasil.empty()) {
            cout << "  [!] Masukan tidak boleh kosong.\n";
        } else if (adaPemisah(hasil)) {
            cout << "  [!] Karakter '|' tidak boleh digunakan.\n";
        } else {
            return true;
        }
    }
    return false;
}

// Membaca bilangan bulat dalam rentang [minimum, maksimum].
static bool bacaAngka(const string& prompt, int minimum, int maksimum,
                      int& hasil) {
    string s;
    while (bacaBaris(prompt, s)) {
        if (keAngka(s, hasil) && hasil >= minimum && hasil <= maksimum)
            return true;
        cout << "  [!] Masukkan bilangan bulat " << minimum << " s.d. "
             << maksimum << ".\n";
    }
    return false;
}

// Seperti bacaTeks, tetapi masukan kosong mempertahankan nilai lama.
static bool bacaTeksOpsional(const string& prompt, string& nilai) {
    string s;
    while (bacaBaris(prompt + " [" + nilai + "]: ", s)) {
        if (!adaPemisah(s)) {
            if (!s.empty()) nilai = s;
            return true;
        }
        cout << "  [!] Karakter '|' tidak boleh digunakan.\n";
    }
    return false;
}

// Seperti bacaAngka, tetapi masukan kosong mempertahankan nilai lama.
static bool bacaAngkaOpsional(const string& prompt, int minimum,
                              int maksimum, int& nilai) {
    string s;
    int hasil;
    while (bacaBaris(prompt + " [" + to_string(nilai) + "]: ", s)) {
        if (s.empty()) return true;
        if (keAngka(s, hasil) && hasil >= minimum && hasil <= maksimum) {
            nilai = hasil;
            return true;
        }
        cout << "  [!] Masukkan bilangan bulat " << minimum << " s.d. "
             << maksimum << ".\n";
    }
    return false;
}

// Pointer ke fungsi pemeriksa format (formatKodeValid/formatIdValid).
typedef bool (*Pemeriksa)(const string&);

// Membaca kode berformat BK-xxx atau ID berformat AG-xxx.
static bool bacaKode(const string& prompt, Pemeriksa formatValid,
                     const string& contoh, string& hasil) {
    while (bacaBaris(prompt, hasil)) {
        hasil = kapital(hasil);
        if (formatValid(hasil)) return true;
        cout << "  [!] Format salah. Contoh yang benar: " << contoh
             << ".\n";
    }
    return false;
}

static void tampilkanPilihanKategori() {
    cout << "  Kategori:";
    for (int i = 0; i < JML_KATEGORI; i++) {
        cout << ' ' << i + 1 << '=' << NAMA_KATEGORI[i];
    }
    cout << '\n';
}

// ===================== F1: menu Kelola Buku =====================

static void menuTambahBuku(DaftarBuku& d) {
    Buku b;
    cout << "\n-- Tambah Buku --\n";
    if (!bacaKode("Kode buku (BK-xxx) : ", formatKodeValid, "BK-001",
                  b.kode)) return;
    if (indeksBuku(d, b.kode) != -1) {
        cout << ">> Gagal: kode " << b.kode << " sudah terdaftar.\n";
        return;
    }
    if (!bacaTeks("Judul              : ", b.judul)) return;
    if (!bacaTeks("Penulis            : ", b.penulis)) return;
    tampilkanPilihanKategori();
    int kat;
    if (!bacaAngka("Kategori (1-5)     : ", 1, JML_KATEGORI, kat)) return;
    b.kategori = kat - 1;
    if (!bacaAngka("Tahun terbit       : ", TAHUN_MIN, TAHUN_MAKS,
                   b.tahun)) return;
    if (!bacaAngka("Stok               : ", 0, 9999, b.stok)) return;
    b.totalDipinjam = 0;
    if (tambahBuku(d, b)) {
        cout << ">> Berhasil: buku " << b.kode << " ditambahkan. (n="
             << d.n << ", kapasitas=" << d.kapasitas << ")\n";
    } else {
        cout << ">> Gagal: data buku tidak valid.\n";
    }
}

static void menuUbahBuku(DaftarBuku& d) {
    string kode;
    cout << "\n-- Ubah Buku --\n";
    if (!bacaKode("Kode buku (BK-xxx) : ", formatKodeValid, "BK-001",
                  kode)) return;
    const Buku* lama = cariKode(d, kode);
    if (lama == nullptr) {
        cout << ">> Gagal: buku " << kode << " tidak ditemukan.\n";
        return;
    }
    cout << "(Tekan Enter untuk mempertahankan nilai lama)\n";
    Buku baru = *lama;
    int kat = baru.kategori + 1;
    if (!bacaTeksOpsional("Judul", baru.judul)) return;
    if (!bacaTeksOpsional("Penulis", baru.penulis)) return;
    tampilkanPilihanKategori();
    if (!bacaAngkaOpsional("Kategori (1-5)", 1, JML_KATEGORI, kat)) return;
    baru.kategori = kat - 1;
    if (!bacaAngkaOpsional("Tahun terbit", TAHUN_MIN, TAHUN_MAKS,
                           baru.tahun)) return;
    if (!bacaAngkaOpsional("Stok", 0, 9999, baru.stok)) return;
    if (ubahBuku(d, kode, baru)) {
        cout << ">> Berhasil: data buku " << kode << " diperbarui.\n";
    } else {
        cout << ">> Gagal: data buku tidak valid.\n";
    }
}

static void menuHapusBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    string kode, jawab;
    cout << "\n-- Hapus Buku --\n";
    if (!bacaKode("Kode buku (BK-xxx) : ", formatKodeValid, "BK-001",
                  kode)) return;
    const Buku* b = cariKode(d, kode);
    if (b == nullptr) {
        cout << ">> Gagal: buku " << kode << " tidak ditemukan.\n";
        return;
    }
    int aktif = jumlahPinjamAktifBuku(t, kode);
    if (aktif > 0) {
        cout << ">> Ditolak: buku " << kode << " sedang dipinjam ("
             << aktif << " transaksi aktif). Buku yang masih dipinjam "
             << "tidak boleh dihapus.\n";
        return;
    }
    cout << "Buku: " << b->judul << " (" << b->penulis << ")\n";
    while (bacaBaris("Yakin menghapus? (y/t): ", jawab)) {
        jawab = kapital(jawab);
        if (jawab == "Y") {
            hapusBuku(d, t, kode);
            cout << ">> Berhasil: buku " << kode << " dihapus. Riwayat "
                 << "transaksinya tetap tersimpan.\n";
            return;
        }
        if (jawab == "T") {
            cout << ">> Penghapusan dibatalkan.\n";
            return;
        }
        cout << "  [!] Jawab dengan y atau t.\n";
    }
}

static void menuBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n----- Kelola Buku -----\n"
             << "1. Tambah Buku\n2. Ubah Buku\n3. Hapus Buku\n"
             << "4. Tampilkan Buku\n0. Kembali\n";
        if (!bacaAngka("Pilihan: ", 0, 4, pilihan)) return;
        switch (pilihan) {
            case 1: menuTambahBuku(d); break;
            case 2: menuUbahBuku(d);   break;
            case 3: menuHapusBuku(d, t); break;
            case 4: tampilkanBuku(d);  break;
        }
        if (!cin) return;
    }
}

// =================== F2: menu Kelola Anggota ===================

static void menuTambahAnggota(DaftarAnggota& d) {
    Anggota a;
    cout << "\n-- Tambah Anggota --\n";
    if (!bacaKode("ID anggota (AG-xxx): ", formatIdValid, "AG-001",
                  a.id)) return;
    if (indeksAnggota(d, a.id) != -1) {
        cout << ">> Gagal: ID " << a.id << " sudah terdaftar.\n";
        return;
    }
    if (!bacaTeks("Nama               : ", a.nama)) return;
    if (!bacaTeks("Program studi      : ", a.prodi)) return;
    a.sedangPinjam = 0;
    if (tambahAnggota(d, a)) {
        cout << ">> Berhasil: anggota " << a.id << " ditambahkan. (n="
             << d.n << ", kapasitas=" << d.kapasitas << ")\n";
    } else {
        cout << ">> Gagal: data anggota tidak valid.\n";
    }
}

static void menuUbahAnggota(DaftarAnggota& d) {
    string id;
    cout << "\n-- Ubah Anggota --\n";
    if (!bacaKode("ID anggota (AG-xxx): ", formatIdValid, "AG-001",
                  id)) return;
    const Anggota* lama = cariAnggota(d, id);
    if (lama == nullptr) {
        cout << ">> Gagal: anggota " << id << " tidak ditemukan.\n";
        return;
    }
    cout << "(Tekan Enter untuk mempertahankan nilai lama)\n";
    Anggota baru = *lama;
    if (!bacaTeksOpsional("Nama", baru.nama)) return;
    if (!bacaTeksOpsional("Program studi", baru.prodi)) return;
    if (ubahAnggota(d, id, baru)) {
        cout << ">> Berhasil: data anggota " << id << " diperbarui.\n";
    } else {
        cout << ">> Gagal: data anggota tidak valid.\n";
    }
}

static void menuAnggota(DaftarAnggota& d) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n----- Kelola Anggota -----\n"
             << "1. Tambah Anggota\n2. Ubah Anggota\n"
             << "3. Tampilkan Anggota\n0. Kembali\n";
        if (!bacaAngka("Pilihan: ", 0, 3, pilihan)) return;
        switch (pilihan) {
            case 1: menuTambahAnggota(d); break;
            case 2: menuUbahAnggota(d);   break;
            case 3: tampilkanAnggota(d);  break;
        }
        if (!cin) return;
    }
}

// ============== Fungsi bantu tanggal dan konfirmasi ==============

// Membaca tanggal "hh bb tttt" (boleh juga hh/bb/tttt atau hh-bb-tttt).
static bool bacaTanggal(const string& prompt, Tanggal& hasil) {
    string s;
    while (bacaBaris(prompt, s)) {
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] == '/' || s[i] == '-') s[i] = ' ';
        }
        istringstream ss(s);
        Tanggal t;
        char sisa;
        if ((ss >> t.hari >> t.bulan >> t.tahun) && !(ss >> sisa)
            && tanggalValid(t)) {
            hasil = t;
            return true;
        }
        cout << "  [!] Tanggal tidak valid. Contoh: 3 11 2026 (tahun "
             << TAHUN_TRX_MIN << "-" << TAHUN_TRX_MAKS << ").\n";
    }
    return false;
}

// ================ F3 dan F6: Daftar dan Urutkan Buku ================

static void menuDaftarBuku(DaftarBuku& d) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n----- Daftar dan Urutkan Buku -----\n"
             << "1. Tampilkan Buku (urutan saat ini)\n"
             << "2. Urutkan berdasarkan Kode (menaik)\n"
             << "3. Urutkan berdasarkan Judul (A-Z)\n"
             << "4. Urutkan berdasarkan Jumlah Dipinjam (terbanyak)\n"
             << "0. Kembali\n";
        if (!bacaAngka("Pilihan: ", 0, 4, pilihan)) return;
        switch (pilihan) {
            case 1: break;
            case 2: urutkanKode(d);
                    cout << ">> Buku diurutkan berdasarkan kode.\n"; break;
            case 3: urutkanJudul(d);
                    cout << ">> Buku diurutkan berdasarkan judul.\n"; break;
            case 4: urutkanDipinjam(d);
                    cout << ">> Buku diurutkan berdasarkan jumlah "
                            "dipinjam.\n"; break;
        }
        if (pilihan != 0) tampilkanBuku(d);
        if (!cin) return;
    }
}

// ========================= F3: Pinjam Buku =========================

static void menuPinjam(DaftarTransaksi& t, DaftarBuku& b,
                       DaftarAnggota& a) {
    string idAg, kodeBk;
    Tanggal tgl;
    cout << "\n-- Pinjam Buku (maksimal " << MAKS_PINJAM << " buku, "
         << LAMA_PINJAM << " hari) --\n";
    if (!bacaKode("ID anggota  (AG-xxx) : ", formatIdValid, "AG-001",
                  idAg)) return;
    if (!bacaKode("Kode buku   (BK-xxx) : ", formatKodeValid, "BK-001",
                  kodeBk)) return;
    if (!bacaTanggal("Tanggal (hh bb tttt) : ", tgl)) return;

    string alasan = alasanTolakPinjam(b, a, idAg, kodeBk, tgl);
    if (!alasan.empty() || !pinjamBuku(t, b, a, idAg, kodeBk, tgl)) {
        cout << ">> Ditolak: " << alasan << ".\n";
        return;
    }
    const Transaksi& baru = t.data[t.n - 1];
    const Buku* pb = cariKode(b, kodeBk);
    const Anggota* pa = cariAnggota(a, idAg);
    cout << ">> Berhasil. Nomor transaksi: " << baru.nomor << '\n'
         << ">> Batas kembali: "
         << formatTanggal(tambahHari(tgl, LAMA_PINJAM)) << " ("
         << LAMA_PINJAM << " hari)\n"
         << ">> Sisa stok " << pb->kode << ": " << pb->stok << ", "
         << pa->nama << " sedang meminjam " << pa->sedangPinjam << "/"
         << MAKS_PINJAM << " buku.\n";
}

// ======================= F4: Kembalikan Buku =======================

static void menuKembali(DaftarTransaksi& t, DaftarBuku& b,
                        DaftarAnggota& a) {
    int nomor;
    Tanggal tgl;
    cout << "\n-- Kembalikan Buku --\n";
    tampilkanTransaksi(t, b, 1);
    if (!bacaAngka("Nomor transaksi      : ", 1, 999999, nomor)) return;
    if (!bacaTanggal("Tanggal (hh bb tttt) : ", tgl)) return;

    string alasan = alasanTolakKembali(t, nomor, tgl);
    if (!alasan.empty() || !kembalikanBuku(t, b, a, nomor, tgl)) {
        cout << ">> Ditolak: " << alasan << ".\n";
        return;
    }
    const Transaksi& tr = t.data[indeksTransaksi(t, nomor)];
    int terlambat, denda;
    hitungDenda(tr.tglPinjam, tr.tglKembali, terlambat, denda);
    cout << ">> Berhasil. Buku " << tr.kodeBuku << " dikembalikan oleh "
         << tr.idAnggota << ".\n"
         << ">> Tanggal pinjam  : " << formatTanggal(tr.tglPinjam) << '\n'
         << ">> Jatuh tempo     : "
         << formatTanggal(tambahHari(tr.tglPinjam, LAMA_PINJAM)) << '\n'
         << ">> Lama pinjam     : "
         << selisihHari(tr.tglPinjam, tr.tglKembali) << " hari\n"
         << ">> Keterlambatan   : " << terlambat << " hari\n"
         << ">> Denda           : Rp" << denda << '\n';
}

// ========================== F5: Cari Buku ==========================

static void menuCari(DaftarBuku& d) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n----- Cari Buku -----\n"
             << "1. Cari berdasarkan potongan judul\n"
             << "2. Cari berdasarkan kode (binary search rekursif)\n"
             << "3. Cari kode dan tampilkan jejak call stack\n"
             << "0. Kembali\n";
        if (!bacaAngka("Pilihan: ", 0, 3, pilihan)) return;
        if (pilihan == 1) {
            string kata;
            if (!bacaTeks("Kata kunci judul : ", kata)) return;
            cariJudul(d, kata);
        } else if (pilihan == 2 || pilihan == 3) {
            string kode;
            if (!bacaKode("Kode buku (BK-xxx): ", formatKodeValid, "BK-001",
                          kode)) return;
            urutkanKode(d);   // binary search mensyaratkan data terurut
            cout << "(Data buku diurutkan berdasarkan kode terlebih "
                    "dahulu.)\n";
            int pos = (pilihan == 2)
                ? binarySearchKode(d.data, 0, d.n - 1, kode)
                : binarySearchKodeJejak(d.data, 0, d.n - 1, kode, 0);
            if (pos == -1) {
                cout << ">> Buku " << kode << " tidak ditemukan.\n";
            } else {
                const Buku& b = d.data[pos];
                cout << ">> Ditemukan pada indeks " << pos << ":\n"
                     << "   Kode     : " << b.kode << '\n'
                     << "   Judul    : " << b.judul << '\n'
                     << "   Penulis  : " << b.penulis << '\n'
                     << "   Kategori : " << NAMA_KATEGORI[b.kategori] << '\n'
                     << "   Tahun    : " << b.tahun << '\n'
                     << "   Stok     : " << b.stok << '\n'
                     << "   Dipinjam : " << b.totalDipinjam << " kali\n";
            }
        }
        if (!cin) return;
    }
}

// ======================= F7: Laporan Bulanan =======================

static void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    int tahun;
    cout << "\n-- Laporan Rekap Peminjaman --\n";
    while (true) {
        if (!bacaAngka("Tahun rekap (0 = semua tahun): ", 0, TAHUN_TRX_MAKS,
                       tahun)) return;
        if (tahun == 0 || tahun >= TAHUN_TRX_MIN) break;
        cout << "  [!] Tahun harus 0 atau " << TAHUN_TRX_MIN << "-"
             << TAHUN_TRX_MAKS << ".\n";
    }
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, tahun);
    tampilRekap(rekap, NAMA_KATEGORI, tahun);
}

// ================= F8: Total Denda dan Riwayat =================

static void menuDendaRiwayat(const DaftarTransaksi& t, const DaftarBuku& b,
                             const DaftarAnggota& a) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n----- Total Denda dan Riwayat Transaksi -----\n"
             << "1. Total denda seluruh transaksi (rekursif)\n"
             << "2. Riwayat transaksi anggota (rekursif)\n"
             << "3. Transaksi aktif\n"
             << "4. Transaksi selesai\n"
             << "5. Semua transaksi\n"
             << "0. Kembali\n";
        if (!bacaAngka("Pilihan: ", 0, 5, pilihan)) return;
        if (pilihan == 1) {
            cout << ">> Total denda " << t.n << " transaksi: Rp"
                 << totalDendaRekursif(t.data, t.n) << '\n';
        } else if (pilihan == 2) {
            string id;
            if (!bacaKode("ID anggota (AG-xxx): ", formatIdValid, "AG-001",
                          id)) return;
            int ia = indeksAnggota(a, id);   // hanya membaca: versi const
            const Anggota* p = (ia == -1) ? nullptr : &a.data[ia];
            if (p == nullptr) {
                cout << ">> Anggota " << id << " tidak terdaftar.\n";
            } else {
                const string garis(91, '-');
                cout << "\nRIWAYAT TRANSAKSI " << p->id << " - " << p->nama
                     << " (" << p->prodi << ")\n" << garis << '\n';
                int jumlah = tampilRiwayatRekursif(t.data, 0, t.n, id, b);
                if (jumlah == 0) cout << "Anggota belum memiliki transaksi.\n";
                cout << garis << '\n' << ">> " << jumlah << " transaksi, "
                     << p->sedangPinjam << " buku masih dipinjam.\n";
            }
        } else if (pilihan >= 3) {
            tampilkanTransaksi(t, b, pilihan == 3 ? 1 : (pilihan == 4 ? 2 : 0));
        }
        if (!cin) return;
    }
}

// ========================== Program utama ==========================

static void tampilkanIdentitas() {
    cout << "==================================================\n"
         << "          SISTEM PEMINJAMAN PERPUSTAKAAN\n"
         << "                      SiPus\n"
         << "                   KELOMPOK 06\n"
         << "==================================================\n"
         << "Pemrograman dan Struktur Data - Teknologi Informasi\n"
         << "Fakultas Teknik, Universitas Udayana - 2026\n"
         << "A: Ni Nyoman Giri Putri Kasidi Amurwa Bumi (260530911150)\n"
         << "B: Kadek Puspa Sari Nitisara Swarananda   (260530911033)\n"
         << "==================================================\n";
}

// Menyimpan seluruh data ke berkas dan melaporkan jika gagal.
static void simpanData(const string& folder, const DaftarBuku& b,
                       const DaftarAnggota& a, const DaftarTransaksi& t) {
    if (!simpanSemua(folder, b, a, t)) {
        cout << "  [!] Peringatan: data gagal disimpan ke folder \""
             << folder << "\".\n";
    }
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, KAPASITAS_AWAL);       // Kapasitas awal kecil agar
    inisialisasi(anggota, KAPASITAS_AWAL);    // pembesaran dapat teruji
    inisialisasi(transaksi, KAPASITAS_AWAL);

    tampilkanIdentitas();
    string folder = tentukanFolderData();
    HasilMuat hasil = muatSemua(folder, buku, anggota, transaksi);
    cout << "Folder data: " << (folder.empty() ? "(folder aktif)" : folder)
         << '\n';
    if (!hasil.berkasAda) {
        cout << ">> Berkas data belum ada. Program dimulai dengan data "
                "kosong.\n";
    } else {
        cout << ">> Data dimuat: " << hasil.buku << " buku, "
             << hasil.anggota << " anggota, " << hasil.transaksi
             << " transaksi.\n";
        if (hasil.barisRusak > 0) {
            cout << "  [!] " << hasil.barisRusak << " baris rusak/tidak "
                    "valid dilewati.\n";
        }
    }

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n==================================================\n"
             << "           SISTEM PEMINJAMAN PERPUSTAKAAN\n"
             << "                       SiPus\n"
             << "==================================================\n"
             << "1. Kelola Buku\n"
             << "2. Kelola Anggota\n"
             << "3. Daftar dan Urutkan Buku\n"
             << "4. Pinjam Buku\n"
             << "5. Kembalikan Buku\n"
             << "6. Cari Buku\n"
             << "7. Laporan Bulanan\n"
             << "8. Total Denda dan Riwayat Transaksi\n"
             << "9. Informasi Kelompok\n"
             << "0. Keluar\n"
             << "==================================================\n";
        if (!bacaAngka("Masukkan pilihan: ", 0, 9, pilihan)) break;
        switch (pilihan) {
            case 1: menuBuku(buku, transaksi);                     break;
            case 2: menuAnggota(anggota);                          break;
            case 3: menuDaftarBuku(buku);                          break;
            case 4: menuPinjam(transaksi, buku, anggota);          break;
            case 5: menuKembali(transaksi, buku, anggota);         break;
            case 6: menuCari(buku);                                break;
            case 7: menuLaporan(transaksi, buku);                  break;
            case 8: menuDendaRiwayat(transaksi, buku, anggota);    break;
            case 9: tampilkanIdentitas();                          break;
        }
        // Simpan otomatis setelah menu yang dapat mengubah data.
        if (pilihan >= 1 && pilihan <= 6) {
            simpanData(folder, buku, anggota, transaksi);
        }
        if (!cin) break;  // Masukan berakhir (EOF): keluar dengan aman
    }

    simpanData(folder, buku, anggota, transaksi);
    bebaskan(buku);       // Wajib: tidak boleh ada kebocoran memori
    bebaskan(anggota);
    bebaskan(transaksi);
    cout << "\nData tersimpan. Terima kasih telah menggunakan SiPus.\n";
    return 0;
}
