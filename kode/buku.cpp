// buku.cpp - implementasi F1 Kelola Buku, F5 Pencarian, F6 Pengurutan
// (Mahasiswa A). Array of struct dinamis dengan new[]/delete[] dan
// pembesaran kapasitas, binary search rekursif, bubble sort manual.
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
};

// Memotong teks agar muat pada kolom tabel selebar w karakter.
static string potong(const string& s, size_t w) {
    if (s.size() <= w) return s;
    return s.substr(0, w - 2) + "..";
}

// Mengalokasikan array kosong dengan kapasitas awal (minimal 1).
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// Melepaskan memori array dan mengosongkan pembungkus.
void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Menggandakan kapasitas: alokasi baru, salin data, hapus array lama.
void perbesar(DaftarBuku& d) {
    int kapasitasBaru = (d.kapasitas < 1) ? 1 : d.kapasitas * 2;
    Buku* baru = new Buku[kapasitasBaru];
    for (int i = 0; i < d.n; i++) {
        baru[i] = d.data[i];
    }
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapasitasBaru;
}

// Format kode wajib "BK-" diikuti tepat tiga digit, misalnya BK-001.
bool formatKodeValid(const string& kode) {
    if (kode.size() != 6) return false;
    if (kode.substr(0, 3) != "BK-") return false;
    for (int i = 3; i < 6; i++) {
        if (kode[i] < '0' || kode[i] > '9') return false;
    }
    return true;
}

// Memeriksa seluruh atribut buku sebelum disimpan.
bool bukuValid(const Buku& b) {
    return formatKodeValid(b.kode)
        && !b.judul.empty() && !b.penulis.empty()
        && b.kategori >= 0 && b.kategori < JML_KATEGORI
        && b.tahun >= TAHUN_MIN && b.tahun <= TAHUN_MAKS
        && b.stok >= 0 && b.totalDipinjam >= 0;
}

// Mengembalikan indeks buku berkode tertentu, atau -1 jika tidak ada.
int indeksBuku(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) return i;
    }
    return -1;
}

// Mengembalikan pointer ke record buku, atau nullptr jika tidak ada.
Buku* cariKode(DaftarBuku& d, const string& kode) {
    int i = indeksBuku(d, kode);
    return (i == -1) ? nullptr : &d.data[i];
}

// Menambah buku baru; ditolak jika data tidak valid atau kode ganda.
bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!bukuValid(b)) return false;
    if (indeksBuku(d, b.kode) != -1) return false;
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n] = b;
    d.n++;
    return true;
}

// Mengubah judul, penulis, kategori, tahun, dan stok buku.
// Kode (kunci) dan totalDipinjam (statistik) tidak diubah.
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    Buku calon = baru;
    calon.kode = p->kode;
    calon.totalDipinjam = p->totalDipinjam;
    if (!bukuValid(calon)) return false;
    *p = calon;
    return true;
}

// Menghapus buku dan menggeser elemen sesudahnya ke kiri.
bool hapusBuku(DaftarBuku& d, const string& kode) {
    int idx = indeksBuku(d, kode);
    if (idx == -1) return false;
    for (int i = idx; i < d.n - 1; i++) {
        d.data[i] = d.data[i + 1];
    }
    d.n--;
    return true;
}

// Menampilkan seluruh buku dalam bentuk tabel.
void tampilkanBuku(const DaftarBuku& d) {
    const string garis(77, '-');
    cout << "\nDAFTAR BUKU (" << d.n << " data, kapasitas "
         << d.kapasitas << ")\n" << garis << '\n';
    if (d.n == 0) {
        cout << "Belum ada data buku.\n" << garis << '\n';
        return;
    }
    cout << left << setw(4) << "No" << setw(8) << "Kode"
         << setw(21) << "Judul" << setw(15) << "Penulis"
         << setw(12) << "Kategori" << right << setw(5) << "Tahun"
         << setw(5) << "Stok" << setw(7) << "Pinjam" << '\n'
         << garis << '\n';
    for (int i = 0; i < d.n; i++) {
        const Buku& b = d.data[i];
        cout << left << setw(4) << i + 1 << setw(8) << b.kode
             << setw(21) << potong(b.judul, 20)
             << setw(15) << potong(b.penulis, 14)
             << setw(12) << NAMA_KATEGORI[b.kategori]
             << right << setw(5) << b.tahun << setw(5) << b.stok
             << setw(7) << b.totalDipinjam << '\n';
    }
    cout << garis << '\n';
}

// Menghapus buku dengan memeriksa transaksi terlebih dahulu.
// Buku yang masih dipinjam (ada transaksi aktif) tidak boleh dihapus.
// Riwayat transaksi selesai tetap utuh karena transaksi menyimpan
// kodeBuku dan kategori sendiri, bukan pointer ke record buku.
bool hapusBuku(DaftarBuku& d, const DaftarTransaksi& t,
               const string& kode) {
    if (jumlahPinjamAktifBuku(t, kode) > 0) return false;
    return hapusBuku(d, kode);
}

// ======================= F5: Pencarian Buku =======================

// Mengubah seluruh huruf kapital menjadi huruf kecil.
string hurufKecil(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++) {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z') {
            hasil[i] = hasil[i] - 'A' + 'a';
        }
    }
    return hasil;
}

// true jika kata merupakan potongan judul (tidak peka huruf besar/kecil).
// Kata kosong dianggap tidak cocok agar tidak menampilkan semua buku.
bool judulMengandung(const string& judul, const string& kata) {
    if (kata.empty()) return false;
    return hurufKecil(judul).find(hurufKecil(kata)) != string::npos;
}

// Menghitung jumlah buku yang judulnya mengandung kata (untuk pengujian).
int jumlahCocokJudul(const DaftarBuku& d, const string& kata) {
    int jumlah = 0;
    for (int i = 0; i < d.n; i++) {
        if (judulMengandung(d.data[i].judul, kata)) jumlah++;
    }
    return jumlah;
}

// Menampilkan seluruh buku yang judulnya mengandung kata.
void cariJudul(const DaftarBuku& d, const string& kata) {
    const string garis(77, '-');
    cout << "\nHASIL PENCARIAN JUDUL \"" << kata << "\"\n" << garis << '\n';
    int ditemukan = 0;
    for (int i = 0; i < d.n; i++) {
        const Buku& b = d.data[i];
        if (!judulMengandung(b.judul, kata)) continue;
        ditemukan++;
        cout << left << setw(4) << ditemukan << setw(8) << b.kode
             << setw(31) << potong(b.judul, 30)
             << setw(18) << potong(b.penulis, 17)
             << setw(12) << NAMA_KATEGORI[b.kategori]
             << right << setw(4) << b.stok << '\n';
    }
    if (ditemukan == 0) cout << "Tidak ada judul yang cocok.\n";
    cout << garis << '\n' << ">> " << ditemukan << " buku ditemukan.\n";
}

// Binary search REKURSIF pada array yang sudah terurut menurut kode.
// Base case 1: kiri > kanan  -> rentang kosong, kode tidak ada (-1).
// Base case 2: arr[tengah].kode == kode -> ditemukan, kembalikan tengah.
// Recursive case: cari di separuh kiri atau separuh kanan.
int binarySearchKode(const Buku arr[], int kiri, int kanan,
                     const string& kode) {
    if (kiri > kanan) return -1;
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;
    if (kode < arr[tengah].kode) {
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    }
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// Sama seperti binarySearchKode, tetapi mencetak jejak setiap pemanggilan
// agar call stack dapat dilihat saat presentasi.
int binarySearchKodeJejak(const Buku arr[], int kiri, int kanan,
                          const string& kode, int kedalaman) {
    string indentasi(kedalaman * 2, ' ');
    cout << indentasi << "panggilan ke-" << kedalaman + 1 << ": kiri="
         << kiri << " kanan=" << kanan;
    if (kiri > kanan) {
        cout << " -> rentang kosong, kembalikan -1\n";
        return -1;
    }
    int tengah = kiri + (kanan - kiri) / 2;
    cout << " tengah=" << tengah << " (" << arr[tengah].kode << ")";
    if (arr[tengah].kode == kode) {
        cout << " -> DITEMUKAN, kembalikan " << tengah << '\n';
        return tengah;
    }
    int hasil;
    if (kode < arr[tengah].kode) {
        cout << " -> " << kode << " < " << arr[tengah].kode
             << ", cari ke kiri\n";
        hasil = binarySearchKodeJejak(arr, kiri, tengah - 1, kode,
                                      kedalaman + 1);
    } else {
        cout << " -> " << kode << " > " << arr[tengah].kode
             << ", cari ke kanan\n";
        hasil = binarySearchKodeJejak(arr, tengah + 1, kanan, kode,
                                      kedalaman + 1);
    }
    cout << indentasi << "kembali dari panggilan ke-" << kedalaman + 1
         << " dengan nilai " << hasil << '\n';
    return hasil;
}

// ======================= F6: Pengurutan Buku =======================

// Menukar dua record buku secara UTUH (seluruh atribut ikut berpindah).
void tukarBuku(Buku& a, Buku& b) {
    Buku sementara = a;
    a = b;
    b = sementara;
}

// Kode menaik (BK-001, BK-002, ...).
bool lebihDuluKode(const Buku& a, const Buku& b) {
    return a.kode < b.kode;
}

// Judul menaik tanpa membedakan huruf besar/kecil; jika sama, kode menaik.
bool lebihDuluJudul(const Buku& a, const Buku& b) {
    string ja = hurufKecil(a.judul), jb = hurufKecil(b.judul);
    if (ja != jb) return ja < jb;
    return a.kode < b.kode;
}

// Jumlah dipinjam MENURUN (terpopuler di atas); jika sama, kode menaik.
bool lebihDuluDipinjam(const Buku& a, const Buku& b) {
    if (a.totalDipinjam != b.totalDipinjam) {
        return a.totalDipinjam > b.totalDipinjam;
    }
    return a.kode < b.kode;
}

// Bubble sort manual. Pada setiap putaran, pasangan bersebelahan yang
// urutannya salah ditukar. Berhenti lebih awal jika tidak ada pertukaran.
void urutkanBuku(DaftarBuku& d, PembandingBuku lebihDulu) {
    for (int putaran = 0; putaran < d.n - 1; putaran++) {
        bool adaTukar = false;
        for (int j = 0; j < d.n - 1 - putaran; j++) {
            if (lebihDulu(d.data[j + 1], d.data[j])) {
                tukarBuku(d.data[j], d.data[j + 1]);
                adaTukar = true;
            }
        }
        if (!adaTukar) break;
    }
}

void urutkanKode(DaftarBuku& d)     { urutkanBuku(d, lebihDuluKode); }
void urutkanJudul(DaftarBuku& d)    { urutkanBuku(d, lebihDuluJudul); }
void urutkanDipinjam(DaftarBuku& d) { urutkanBuku(d, lebihDuluDipinjam); }
