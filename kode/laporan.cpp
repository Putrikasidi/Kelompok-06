// laporan.cpp - implementasi F7 Laporan Rekap Peminjaman (Mahasiswa B).
// Array 2D int rekap[JML_KATEGORI][JML_BULAN], perulangan bersarang,
// dan parameter array dua dimensi.
#include <iostream>
#include <iomanip>
#include "sipus.h"
using namespace std;

const string NAMA_BULAN[JML_BULAN] = {
    "Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
    "Jul", "Agu", "Sep", "Okt", "Nov", "Des"
};

// Rekap seluruh tahun (prototipe wajib dari spesifikasi).
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN]) {
    isiRekap(t, b, rekap, 0);
}

// Mengisi rekap[kategori][bulan] berdasarkan TANGGAL PINJAM.
// tahun = 0 berarti semua tahun; selain itu hanya tahun tersebut,
// agar bulan yang sama dari tahun berbeda tidak tercampur.
// Kategori diambil dari transaksi (kategori saat dipinjam). Jika kosong
// (misalnya data lama), kategori dicari dari daftar buku.
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun) {
    for (int k = 0; k < JML_KATEGORI; k++) {        // kosongkan tabel
        for (int m = 0; m < JML_BULAN; m++) {
            rekap[k][m] = 0;
        }
    }
    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];
        if (tahun != 0 && tr.tglPinjam.tahun != tahun) continue;
        int k = tr.kategori;
        if (k < 0 || k >= JML_KATEGORI) {
            int ib = indeksBuku(b, tr.kodeBuku);
            if (ib == -1) continue;               // tidak dapat ditentukan
            k = b.data[ib].kategori;
        }
        int m = tr.tglPinjam.bulan - 1;
        if (m < 0 || m >= JML_BULAN) continue;
        rekap[k][m]++;
    }
}

// Total satu baris (satu kategori).
int totalKategori(const int rekap[][JML_BULAN], int kategori) {
    int total = 0;
    for (int m = 0; m < JML_BULAN; m++) total += rekap[kategori][m];
    return total;
}

// Total satu kolom (satu bulan).
int totalBulan(const int rekap[][JML_BULAN], int bulan) {
    int total = 0;
    for (int k = 0; k < JML_KATEGORI; k++) total += rekap[k][bulan];
    return total;
}

// Total seluruh sel (perulangan bersarang).
int totalRekap(const int rekap[][JML_BULAN]) {
    int total = 0;
    for (int k = 0; k < JML_KATEGORI; k++) {
        for (int m = 0; m < JML_BULAN; m++) {
            total += rekap[k][m];
        }
    }
    return total;
}

// Indeks kategori dengan total terbesar; -1 jika belum ada transaksi.
// Jika ada nilai sama, dikembalikan indeks terkecil (yang pertama).
int kategoriTerpopuler(const int rekap[][JML_BULAN]) {
    int terbaik = -1, nilaiTerbaik = 0;
    for (int k = 0; k < JML_KATEGORI; k++) {
        int total = totalKategori(rekap, k);
        if (total > nilaiTerbaik) {
            nilaiTerbaik = total;
            terbaik = k;
        }
    }
    return terbaik;
}

// Tampilan rekap tanpa keterangan tahun (prototipe wajib).
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]) {
    tampilRekap(rekap, namaKategori, 0);
}

// Menampilkan tabel rekap lengkap dengan total baris, total kolom,
// total keseluruhan, dan kategori terpopuler (semua jika seri).
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[], int tahun) {
    const string garis(13 + 4 * JML_BULAN + 7, '-');
    cout << "\nREKAP PEMINJAMAN "
         << (tahun == 0 ? string("SEMUA TAHUN") : to_string(tahun))
         << " (berdasarkan tanggal pinjam)\n" << garis << '\n';
    cout << left << setw(13) << "Kategori" << right;
    for (int m = 0; m < JML_BULAN; m++) cout << setw(4) << NAMA_BULAN[m];
    cout << setw(7) << "Total" << '\n' << garis << '\n';

    for (int k = 0; k < JML_KATEGORI; k++) {
        cout << left << setw(13) << namaKategori[k] << right;
        for (int m = 0; m < JML_BULAN; m++) cout << setw(4) << rekap[k][m];
        cout << setw(7) << totalKategori(rekap, k) << '\n';
    }
    cout << garis << '\n' << left << setw(13) << "Total" << right;
    for (int m = 0; m < JML_BULAN; m++) cout << setw(4) << totalBulan(rekap, m);
    cout << setw(7) << totalRekap(rekap) << '\n' << garis << '\n';

    int terbaik = kategoriTerpopuler(rekap);
    if (terbaik == -1) {
        cout << ">> Belum ada transaksi pada periode ini.\n";
        return;
    }
    int nilai = totalKategori(rekap, terbaik);
    cout << ">> Kategori terpopuler: ";
    bool pertama = true;
    for (int k = 0; k < JML_KATEGORI; k++) {     // tampilkan semua yang seri
        if (totalKategori(rekap, k) == nilai) {
            cout << (pertama ? "" : ", ") << namaKategori[k];
            pertama = false;
        }
    }
    cout << " (" << nilai << " peminjaman)\n";
}
