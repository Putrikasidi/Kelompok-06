# SiPus — Sistem Peminjaman Perpustakaan Mini

Tugas Besar **Pemrograman dan Struktur Data** — **Kelompok 06**
Program Studi Teknologi Informasi, Fakultas Teknik, Universitas Udayana — 2026

| Peran | Nama | NIM |
|---|---|---|
| Mahasiswa A | Ni Nyoman Giri Putri Kasidi Amurwa Bumi | 260530911150 |
| Mahasiswa B | Kadek Puspa Sari Nitisara Swarananda | 260530911033 |

Repositori: <https://github.com/Putrikasidi/Kelompok-06>

SiPus adalah aplikasi konsol C++17 berbasis menu untuk mengelola buku dan anggota, mencatat peminjaman/pengembalian (7 hari, denda Rp1.000/hari, maksimal 3 buku), mencari dan mengurutkan buku, serta menyusun laporan rekap bulanan. Struktur data inti dibangun manual dengan array of struct dinamis (`new[]`/`delete[]`), tanpa `std::vector`, `std::list`, `std::map`, atau `std::sort`.

## Fitur

| Kode | Fitur | Konsep utama | Berkas |
|---|---|---|---|
| F1 | Kelola buku: tambah, ubah, hapus, tabel | Array dinamis, pembesaran kapasitas | `buku.cpp` |
| F2 | Kelola anggota: tambah, ubah, tabel | Array dinamis, const reference | `anggota.cpp` |
| F3 | Peminjaman (stok, batas 3, keberadaan data) | Pointer/reference | `transaksi.cpp` |
| F4 | Pengembalian, keterlambatan, denda | Struct bersarang `Tanggal`, parameter keluaran | `transaksi.cpp` |
| F5 | Cari potongan judul & cari kode | `std::string::find`, binary search rekursif | `buku.cpp` |
| F6 | Urut kode / judul / jumlah dipinjam | Bubble sort manual, tukar record utuh | `buku.cpp` |
| F7 | Rekap kategori × bulan | `int rekap[5][12]`, nested loop | `laporan.cpp` |
| F8 | Total denda & riwayat anggota | Rekursi pada array of struct | `transaksi.cpp` |
| + | Penyimpanan berkas teks | `<fstream>` | `penyimpanan.cpp` |

## Struktur folder

```text
Kelompok-06/
├── .vscode/            tasks.json, launch.json, settings.json
├── kode/               sipus.h, main.cpp, buku.cpp, anggota.cpp, transaksi.cpp,
│                       laporan.cpp, penyimpanan.cpp, uji.cpp, README.txt
├── data/               buku.txt, anggota.txt, transaksi.txt (data contoh)
├── bukti/              hasil uji, ASan, Valgrind, sesi seluruh menu,
│                       screenshot/ (12 tangkapan layar Windows) (+ milestone2/)
├── dokumen/            panduan pemahaman, tanya jawab, checklist, panduan GitHub
├── Laporan-Kelompok06.docx / .pdf
├── TB-PSD-Kelompok06-Milestone1-2.pdf
├── riwayat_commit.txt
└── tautan_video.txt
```

## Kompilasi dan menjalankan

Dari folder `kode/` (butuh g++ C++17 di PATH):

```bash
g++ -std=c++17 -Wall main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o sipus
g++ -std=c++17 -Wall uji.cpp  buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o uji
.\sipus.exe      # Linux: ./sipus
.\uji.exe        # Linux: ./uji  -> "92 lulus, 0 gagal dari 92 kasus uji"
```

`main.cpp` dan `uji.cpp` tidak dikompilasi bersamaan karena keduanya memiliki `main()`.

**VS Code:** buka folder utama repositori. `Ctrl+Shift+B` untuk build, lalu **Run and Debug (F5)** → *SiPus: Program Utama* atau *SiPus: Pengujian (uji.cpp)*. Alternatif: *Terminal → Run Task → Jalankan SiPus (terminal)*. Hindari tombol "Run C/C++ File" karena hanya mengompilasi satu berkas.

## Pengujian memori (Linux/WSL)

```bash
g++ -std=c++17 -Wall -g -fsanitize=address -fno-omit-frame-pointer uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o uji_asan && ./uji_asan
valgrind --leak-check=full ./uji
valgrind --leak-check=full ./sipus < ../bukti/input_sesi.txt
```

Hasil aktual (25-11-2026, g++ 13.3.0): 92/92 kasus lulus; ASan tanpa laporan; Valgrind `0 errors`, `All heap blocks were freed` untuk `uji` (284 alokasi) dan sesi seluruh menu `sipus` (670 alokasi). Diulang 06-12-2026 di Ubuntu WSL pada laptop kelompok (g++ 15.2.0): ASan `uji_asan` 92/92 lulus, kode keluar 0, tanpa laporan galat (`bukti/asan_wsl_awal.png`, `bukti/asan_wsl_akhir.png`). Lihat folder `bukti/`.

## Penyimpanan data

Data dimuat saat program dibuka dan disimpan otomatis setelah menu 1–6 serta saat keluar. Format: satu record per baris, kolom dipisah `|` (teks berspasi aman). Baris rusak dilewati dan dilaporkan, `sedangPinjam` dihitung ulang dari transaksi aktif, dan nomor transaksi baru = nomor terbesar + 1 sehingga tetap unik.

## Pembagian tugas

- **Mahasiswa A:** F1, F5, F6, binary search rekursif, memori `DaftarBuku`, pengujian silang modul B.
- **Mahasiswa B:** F2, F3, F4, F7, F8, rekursi total denda dan riwayat, memori `DaftarAnggota` dan `DaftarTransaksi`, pengujian silang modul A.
- **Bersama:** rancangan struct, `main.cpp`, integrasi, penyimpanan berkas, pengujian memori, laporan, video.

Asumsi teknis lengkap ada di `kode/README.txt`.

## Penggunaan AI

Sesuai ketentuan akademik, penggunaan alat bantu AI dicantumkan pada laporan akhir. Setiap anggota wajib mampu menjelaskan setiap baris kode.
