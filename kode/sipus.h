// sipus.h - definisi tipe data dan prototipe fungsi SiPus
// Kelompok 06 - Versi final (Milestone 1 s.d. Milestone 4)
// Mahasiswa A: Ni Nyoman Giri Putri Kasidi Amurwa Bumi (260530911150)
// Mahasiswa B: Kadek Puspa Sari Nitisara Swarananda   (260530911033)
#ifndef SIPUS_H
#define SIPUS_H
#include <string>
using namespace std;

// ===================== Konstanta =====================
const int JML_KATEGORI   = 5;     // Ukuran baris rekap
const int JML_BULAN      = 12;    // Ukuran kolom rekap
const int MAKS_PINJAM    = 3;     // Batas buku/anggota
const int DENDA_HARIAN   = 1000;  // Rupiah per hari
const int KAPASITAS_AWAL = 4;     // Kapasitas awal array (maks. 4)
const int TAHUN_MIN      = 1500;  // Batas bawah tahun terbit
const int TAHUN_MAKS     = 2026;  // Batas atas tahun terbit
const int LAMA_PINJAM    = 7;     // Lama peminjaman (hari)
const int TAHUN_TRX_MIN  = 2000;  // Batas bawah tahun transaksi
const int TAHUN_TRX_MAKS = 2100;  // Batas atas tahun transaksi

// Nama kategori buku, indeks 0..JML_KATEGORI-1 (didefinisikan di buku.cpp)
extern const string NAMA_KATEGORI[JML_KATEGORI];
// Nama bulan singkat, indeks 0..JML_BULAN-1 (didefinisikan di laporan.cpp)
extern const string NAMA_BULAN[JML_BULAN];

// ================== Definisi Struct ==================
struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;          // Format "BK-001"
    string judul;
    string penulis;
    int    kategori;      // 0..JML_KATEGORI-1
    int    tahun;
    int    stok;          // Eksemplar tersedia
    int    totalDipinjam; // Untuk statistik
};

struct Anggota {
    string id;            // Format "AG-001"
    string nama;
    string prodi;
    int    sedangPinjam;  // Maksimum MAKS_PINJAM
};

struct Transaksi {
    int     nomor;
    string  idAnggota;
    string  kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;   // Diisi saat buku kembali
    bool    selesai;
    int     denda;
    int     kategori;     // TAMBAHAN: kategori buku saat dipinjam (rekap
                          // historis tetap benar walau buku diubah/dihapus)
};

// Pembungkus array dinamis: alamat, isi, kapasitas
struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

// Ringkasan hasil memuat berkas (fitur tambahan penyimpanan)
struct HasilMuat {
    bool berkasAda;   // true jika minimal satu berkas data ditemukan
    int  buku, anggota, transaksi;  // jumlah record yang berhasil dimuat
    int  barisRusak;  // jumlah baris yang dilewati karena rusak
};

// Pointer ke fungsi pembanding dua buku (dipakai pengurutan F6).
// Bernilai true jika a harus berada SEBELUM b.
typedef bool (*PembandingBuku)(const Buku& a, const Buku& b);

// ============ Modul Buku - F1, F5, F6 (Mahasiswa A) - buku.cpp ============
void  inisialisasi(DaftarBuku& d, int kapasitasAwal);
void  bebaskan(DaftarBuku& d);
void  perbesar(DaftarBuku& d);
bool  formatKodeValid(const string& kode);
bool  bukuValid(const Buku& b);
bool  tambahBuku(DaftarBuku& d, const Buku& b);
bool  ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru);
bool  hapusBuku(DaftarBuku& d, const string& kode);
bool  hapusBuku(DaftarBuku& d, const DaftarTransaksi& t,
                const string& kode);   // menolak buku yang sedang dipinjam
Buku* cariKode(DaftarBuku& d, const string& kode);
int   indeksBuku(const DaftarBuku& d, const string& kode);
void  tampilkanBuku(const DaftarBuku& d);

// F5 Pencarian
string hurufKecil(const string& s);
bool   judulMengandung(const string& judul, const string& kata);
int    jumlahCocokJudul(const DaftarBuku& d, const string& kata);
void   cariJudul(const DaftarBuku& d, const string& kata);
int    binarySearchKode(const Buku arr[], int kiri,
                        int kanan, const string& kode);
int    binarySearchKodeJejak(const Buku arr[], int kiri, int kanan,
                             const string& kode, int kedalaman);

// F6 Pengurutan (bubble sort manual, menukar record utuh)
void tukarBuku(Buku& a, Buku& b);
bool lebihDuluKode(const Buku& a, const Buku& b);
bool lebihDuluJudul(const Buku& a, const Buku& b);
bool lebihDuluDipinjam(const Buku& a, const Buku& b);
void urutkanBuku(DaftarBuku& d, PembandingBuku lebihDulu);
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);

// ========== Modul Anggota - F2 (Mahasiswa B) - anggota.cpp ==========
void     inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void     bebaskan(DaftarAnggota& d);
void     perbesar(DaftarAnggota& d);
bool     formatIdValid(const string& id);
bool     anggotaValid(const Anggota& a);
bool     tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool     ubahAnggota(DaftarAnggota& d, const string& id,
                     const Anggota& baru);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
int      indeksAnggota(const DaftarAnggota& d, const string& id);
void     tampilkanAnggota(const DaftarAnggota& d);

// ===== Modul Transaksi - F3, F4, F8 (Mahasiswa B) - transaksi.cpp =====
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
void perbesar(DaftarTransaksi& d);

// Tanggal
bool    tahunKabisat(int tahun);
int     jumlahHariBulan(int bulan, int tahun);
bool    tanggalValid(const Tanggal& t);
long    nomorHari(const Tanggal& t);
int     selisihHari(const Tanggal& awal, const Tanggal& akhir);
Tanggal tambahHari(const Tanggal& t, int jumlah);
string  formatTanggal(const Tanggal& t);

// F3 Peminjaman
int    nomorBerikutnya(const DaftarTransaksi& t);
int    jumlahPinjamAktifBuku(const DaftarTransaksi& t, const string& kode);
string alasanTolakPinjam(const DaftarBuku& b, const DaftarAnggota& a,
                         const string& idAg, const string& kodeBk,
                         const Tanggal& tgl);
bool   pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                  DaftarAnggota& a, const string& idAg,
                  const string& kodeBk, const Tanggal& tgl);

// F4 Pengembalian
int    indeksTransaksi(const DaftarTransaksi& t, int nomor);
void   hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                   int& hariTerlambat, int& denda);   // parameter keluaran
string alasanTolakKembali(const DaftarTransaksi& t, int nomor,
                          const Tanggal& tgl);
bool   kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                      DaftarAnggota& a, int nomor,
                      const Tanggal& tgl);

// F8 Total denda dan riwayat (rekursif)
int  totalDendaRekursif(const Transaksi arr[], int n);
int  hitungRiwayatRekursif(const Transaksi arr[], int n,
                           const string& idAg);
int  tampilRiwayatRekursif(const Transaksi arr[], int i, int n,
                           const string& idAg, const DaftarBuku& b);
void tampilkanTransaksi(const DaftarTransaksi& t, const DaftarBuku& b,
                        int filter);   // 0 = semua, 1 = aktif, 2 = selesai

// ============ Modul Laporan - F7 (Mahasiswa B) - laporan.cpp ============
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b, int rekap[][JML_BULAN]);
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun);  // tahun 0 = semua
int  totalKategori(const int rekap[][JML_BULAN], int kategori);
int  totalBulan(const int rekap[][JML_BULAN], int bulan);
int  totalRekap(const int rekap[][JML_BULAN]);
int  kategoriTerpopuler(const int rekap[][JML_BULAN]);
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[], int tahun);

// ===== Fitur tambahan: penyimpanan berkas (bersama) - penyimpanan.cpp =====
bool      simpanBuku(const string& namaBerkas, const DaftarBuku& d);
bool      simpanAnggota(const string& namaBerkas, const DaftarAnggota& d);
bool      simpanTransaksi(const string& namaBerkas,
                          const DaftarTransaksi& d);
bool      simpanSemua(const string& awalan, const DaftarBuku& b,
                      const DaftarAnggota& a, const DaftarTransaksi& t);
HasilMuat muatSemua(const string& awalan, DaftarBuku& b,
                    DaftarAnggota& a, DaftarTransaksi& t);
string    tentukanFolderData();

#endif
