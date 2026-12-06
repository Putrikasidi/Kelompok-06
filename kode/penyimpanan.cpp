// penyimpanan.cpp - fitur tambahan (a): penyimpanan berkas dengan <fstream>
// (tanggung jawab bersama). Data disimpan ke berkas teks agar tidak hilang
// ketika program ditutup.
//
// Format setiap berkas: satu record per baris, kolom dipisah karakter '|'
// sehingga teks yang mengandung spasi tetap aman. Baris yang diawali '#'
// adalah komentar. Contoh baris buku.txt:
//   BK-001|Dasar Pemrograman C++|Budi Santoso|0|2023|3|2
#include <fstream>
#include <sstream>
#include <cstdio>
#include "sipus.h"
using namespace std;

const int MAKS_KOLOM = 12;   // kolom terbanyak (berkas transaksi)

// Mengganti karakter pemisah/baris baru agar format berkas tidak rusak.
static string bersihkan(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++) {
        if (hasil[i] == '|' || hasil[i] == '\n' || hasil[i] == '\r') {
            hasil[i] = ' ';
        }
    }
    return hasil;
}

// Memecah baris menjadi kolom berdasarkan '|'. Mengembalikan jumlah
// kolom, atau -1 jika kolom lebih banyak dari maks (baris rusak).
static int pecah(const string& baris, string kolom[], int maks) {
    int jumlah = 0;
    string isi;
    for (size_t i = 0; i <= baris.size(); i++) {
        if (i == baris.size() || baris[i] == '|') {
            if (jumlah >= maks) return -1;
            kolom[jumlah] = isi;
            jumlah++;
            isi = "";
        } else if (baris[i] != '\r') {   // abaikan CR dari berkas Windows
            isi += baris[i];
        }
    }
    return jumlah;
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

// true jika baris kosong atau komentar.
static bool lewati(const string& baris) {
    return baris.empty() || baris == "\r" || baris[0] == '#';
}

// ============================ SIMPAN ============================

bool simpanBuku(const string& namaBerkas, const DaftarBuku& d) {
    ofstream f(namaBerkas);
    if (!f) return false;
    f << "# SiPus buku: kode|judul|penulis|kategori|tahun|stok|totalDipinjam\n";
    for (int i = 0; i < d.n; i++) {
        const Buku& b = d.data[i];
        f << b.kode << '|' << bersihkan(b.judul) << '|'
          << bersihkan(b.penulis) << '|' << b.kategori << '|' << b.tahun
          << '|' << b.stok << '|' << b.totalDipinjam << '\n';
    }
    return f.good();
}

bool simpanAnggota(const string& namaBerkas, const DaftarAnggota& d) {
    ofstream f(namaBerkas);
    if (!f) return false;
    f << "# SiPus anggota: id|nama|prodi|sedangPinjam\n";
    for (int i = 0; i < d.n; i++) {
        const Anggota& a = d.data[i];
        f << a.id << '|' << bersihkan(a.nama) << '|' << bersihkan(a.prodi)
          << '|' << a.sedangPinjam << '\n';
    }
    return f.good();
}

bool simpanTransaksi(const string& namaBerkas, const DaftarTransaksi& d) {
    ofstream f(namaBerkas);
    if (!f) return false;
    f << "# SiPus transaksi: nomor|idAnggota|kodeBuku|kategori|"
         "hariPinjam|bulanPinjam|tahunPinjam|hariKembali|bulanKembali|"
         "tahunKembali|selesai|denda\n";
    for (int i = 0; i < d.n; i++) {
        const Transaksi& t = d.data[i];
        f << t.nomor << '|' << t.idAnggota << '|' << t.kodeBuku << '|'
          << t.kategori << '|' << t.tglPinjam.hari << '|'
          << t.tglPinjam.bulan << '|' << t.tglPinjam.tahun << '|'
          << t.tglKembali.hari << '|' << t.tglKembali.bulan << '|'
          << t.tglKembali.tahun << '|' << (t.selesai ? 1 : 0) << '|'
          << t.denda << '\n';
    }
    return f.good();
}

// Menyimpan ketiga daftar. awalan adalah folder diakhiri '/', misalnya
// "data/", atau awalan nama berkas seperti "uji_" pada pengujian.
bool simpanSemua(const string& awalan, const DaftarBuku& b,
                 const DaftarAnggota& a, const DaftarTransaksi& t) {
    bool ok1 = simpanBuku(awalan + "buku.txt", b);
    bool ok2 = simpanAnggota(awalan + "anggota.txt", a);
    bool ok3 = simpanTransaksi(awalan + "transaksi.txt", t);
    return ok1 && ok2 && ok3;
}

// ============================= MUAT =============================

// Memuat buku. Baris rusak/duplikat dilewati dan dihitung.
// Mengembalikan false jika berkas tidak ada.
static bool muatBuku(const string& namaBerkas, DaftarBuku& d,
                     int& rusak) {
    ifstream f(namaBerkas);
    if (!f) return false;
    string baris, k[MAKS_KOLOM];
    while (getline(f, baris)) {
        if (lewati(baris)) continue;
        Buku b;
        if (pecah(baris, k, MAKS_KOLOM) != 7
            || !keAngka(k[3], b.kategori) || !keAngka(k[4], b.tahun)
            || !keAngka(k[5], b.stok) || !keAngka(k[6], b.totalDipinjam)) {
            rusak++;
            continue;
        }
        b.kode = k[0];
        b.judul = k[1];
        b.penulis = k[2];
        if (!tambahBuku(d, b)) rusak++;   // tambahBuku juga memvalidasi
    }
    return true;
}

static bool muatAnggota(const string& namaBerkas, DaftarAnggota& d,
                        int& rusak) {
    ifstream f(namaBerkas);
    if (!f) return false;
    string baris, k[MAKS_KOLOM];
    while (getline(f, baris)) {
        if (lewati(baris)) continue;
        Anggota a;
        if (pecah(baris, k, MAKS_KOLOM) != 4
            || !keAngka(k[3], a.sedangPinjam)) {
            rusak++;
            continue;
        }
        a.id = k[0];
        a.nama = k[1];
        a.prodi = k[2];
        if (!tambahAnggota(d, a)) rusak++;
    }
    return true;
}

// Memeriksa kebenaran satu transaksi hasil baca berkas.
static bool transaksiSah(const Transaksi& t, const DaftarTransaksi& d,
                         const DaftarBuku& b, const DaftarAnggota& a) {
    if (t.nomor <= 0 || indeksTransaksi(d, t.nomor) != -1) return false;
    if (!formatIdValid(t.idAnggota) || !formatKodeValid(t.kodeBuku)) {
        return false;
    }
    if (t.kategori < 0 || t.kategori >= JML_KATEGORI) return false;
    if (!tanggalValid(t.tglPinjam) || t.denda < 0) return false;
    if (t.selesai) {
        return tanggalValid(t.tglKembali)
            && selisihHari(t.tglPinjam, t.tglKembali) >= 0;
    }
    // Transaksi aktif wajib merujuk buku dan anggota yang masih ada.
    return t.denda == 0 && indeksBuku(b, t.kodeBuku) != -1
        && indeksAnggota(a, t.idAnggota) != -1;
}

static bool muatTransaksi(const string& namaBerkas, DaftarTransaksi& d,
                          const DaftarBuku& b, const DaftarAnggota& a,
                          int& rusak) {
    ifstream f(namaBerkas);
    if (!f) return false;
    string baris, k[MAKS_KOLOM];
    while (getline(f, baris)) {
        if (lewati(baris)) continue;
        Transaksi t;
        int selesai = -1;
        bool ok = pecah(baris, k, MAKS_KOLOM) == 12
            && keAngka(k[0], t.nomor) && keAngka(k[3], t.kategori)
            && keAngka(k[4], t.tglPinjam.hari)
            && keAngka(k[5], t.tglPinjam.bulan)
            && keAngka(k[6], t.tglPinjam.tahun)
            && keAngka(k[7], t.tglKembali.hari)
            && keAngka(k[8], t.tglKembali.bulan)
            && keAngka(k[9], t.tglKembali.tahun)
            && keAngka(k[10], selesai) && keAngka(k[11], t.denda)
            && (selesai == 0 || selesai == 1);
        if (!ok) {
            rusak++;
            continue;
        }
        t.idAnggota = k[1];
        t.kodeBuku = k[2];
        t.selesai = (selesai == 1);
        if (!t.selesai) t.tglKembali = {0, 0, 0};
        if (!transaksiSah(t, d, b, a)) {
            rusak++;
            continue;
        }
        if (d.n == d.kapasitas) perbesar(d);
        d.data[d.n] = t;
        d.n++;
    }
    return true;
}

// Memuat ketiga berkas ke daftar yang SUDAH diinisialisasi dan kosong.
// Berkas yang belum ada tidak dianggap kesalahan (program mulai kosong).
// Setelah dimuat, sedangPinjam setiap anggota dihitung ulang dari
// transaksi aktif agar selalu konsisten.
HasilMuat muatSemua(const string& awalan, DaftarBuku& b,
                    DaftarAnggota& a, DaftarTransaksi& t) {
    HasilMuat h = {false, 0, 0, 0, 0};
    bool ada1 = muatBuku(awalan + "buku.txt", b, h.barisRusak);
    bool ada2 = muatAnggota(awalan + "anggota.txt", a, h.barisRusak);
    bool ada3 = muatTransaksi(awalan + "transaksi.txt", t, b, a,
                              h.barisRusak);
    for (int i = 0; i < a.n; i++) {
        int aktif = 0;
        for (int j = 0; j < t.n; j++) {
            if (!t.data[j].selesai && t.data[j].idAnggota == a.data[i].id) {
                aktif++;
            }
        }
        a.data[i].sedangPinjam = aktif;
    }
    h.berkasAda = ada1 || ada2 || ada3;
    h.buku = b.n;
    h.anggota = a.n;
    h.transaksi = t.n;
    return h;
}

// Menentukan folder data: "data/" jika program dijalankan dari folder
// utama repository, "../data/" jika dijalankan dari folder kode.
// Jika keduanya tidak dapat ditulisi, data disimpan di folder aktif.
string tentukanFolderData() {
    const string kandidat[2] = {"data/", "../data/"};
    for (int i = 0; i < 2; i++) {
        string uji = kandidat[i] + ".cek_tulis";
        ofstream f(uji);
        if (f) {
            f.close();
            remove(uji.c_str());
            return kandidat[i];
        }
    }
    return "";
}
