=====================================================================
 SiPus - Sistem Peminjaman Perpustakaan Mini
 Tugas Besar Pemrograman dan Struktur Data - KELOMPOK 06
 Program Studi Teknologi Informasi, Fakultas Teknik
 Universitas Udayana - 2026
=====================================================================

ANGGOTA KELOMPOK
  Mahasiswa A : Ni Nyoman Giri Putri Kasidi Amurwa Bumi - 260530911150
  Mahasiswa B : Kadek Puspa Sari Nitisara Swarananda   - 260530911033

REPOSITORI
  https://github.com/Putrikasidi/Kelompok-06

DESKRIPSI
  SiPus adalah aplikasi konsol berbasis menu untuk petugas perpustakaan:
  mengelola buku dan anggota, mencatat peminjaman dan pengembalian
  (lama pinjam 7 hari, denda Rp1.000/hari, maksimal 3 buku per anggota),
  mencari dan mengurutkan buku, serta menyusun laporan rekap bulanan.
  Data disimpan ke berkas teks sehingga tidak hilang saat program ditutup.

FITUR
  F1 Kelola buku (tambah, ubah, hapus, tampil tabel)       buku.cpp
  F2 Kelola anggota (tambah, ubah, tampil tabel)           anggota.cpp
  F3 Peminjaman buku (validasi stok, batas 3, keberadaan)  transaksi.cpp
  F4 Pengembalian buku (keterlambatan dan denda)           transaksi.cpp
  F5 Pencarian judul (tidak peka kapital) dan kode
     (binary search rekursif)                              buku.cpp
  F6 Pengurutan kode / judul / jumlah dipinjam
     (bubble sort manual, menukar record utuh)             buku.cpp
  F7 Laporan rekap kategori x bulan, array 2D rekap[5][12] laporan.cpp
  F8 Total denda rekursif dan riwayat transaksi rekursif   transaksi.cpp
  Fitur tambahan (a): penyimpanan berkas dengan <fstream>   penyimpanan.cpp

BERKAS DI FOLDER kode/
  sipus.h          konstanta, struct, dan seluruh prototipe fungsi
  main.cpp         menu utama, submenu, validasi masukan
  buku.cpp         F1, F5, F6 + memori DaftarBuku          (Mahasiswa A)
  anggota.cpp      F2 + memori DaftarAnggota               (Mahasiswa B)
  transaksi.cpp    F3, F4, F8 + memori DaftarTransaksi     (Mahasiswa B)
  laporan.cpp      F7 laporan rekap                        (Mahasiswa B)
  penyimpanan.cpp  simpan/muat berkas teks                 (bersama)
  uji.cpp          92 kasus uji otomatis dengan fungsi cek()

KEBUTUHAN
  - Kompilator GCC/MinGW yang mendukung C++17 (diuji: g++ 13.3.0 Linux;
    proyek dikembangkan dengan MinGW GCC 15.2.0 di Windows)
  - g++ dapat dipanggil dari terminal (folder bin MinGW ada di PATH)

KOMPILASI (jalankan dari folder kode/)
  Program utama:
    g++ -std=c++17 -Wall main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o sipus
  Pengujian:
    g++ -std=c++17 -Wall uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o uji
  Catatan: main.cpp dan uji.cpp tidak boleh dikompilasi bersamaan karena
  keduanya memiliki fungsi main().

MENJALANKAN PROGRAM
  Dari folder kode/   : .\sipus.exe        (Linux: ./sipus)
  Dari folder utama   : .\kode\sipus.exe   (Linux: ./kode/sipus)
  Program mencari folder data/ (dari folder utama) atau ../data/ (dari
  folder kode). Jika tidak ada, berkas dibuat di folder aktif.
  Tanggal dimasukkan dengan format: hari bulan tahun, misalnya 3 11 2026
  (3/11/2026 dan 3-11-2026 juga diterima).

MENJALANKAN PENGUJIAN
  .\uji.exe   (Linux: ./uji)
  Keluaran: [LULUS]/[GAGAL] per kasus, lalu "92 lulus, 0 gagal ...".
  Kode keluar 0 jika semua lulus, 1 jika ada yang gagal.
  Pengujian memakai berkas sementara uji_*.txt di folder aktif dan
  menghapusnya kembali, sehingga data di folder data/ tidak tersentuh.

VISUAL STUDIO CODE
  - Buka folder utama repositori (bukan folder kode/) di VS Code.
  - Ctrl+Shift+B           : build program utama (Build SiPus).
  - Run and Debug (F5) -> pilih "SiPus: Program Utama" atau
    "SiPus: Pengujian (uji.cpp)". Program terbuka di jendela konsol.
  - Terminal > Run Task -> "Jalankan SiPus (terminal)" atau
    "Jalankan Uji (terminal)" untuk menjalankan di terminal VS Code.
  - Jangan memakai tombol segitiga "Run C/C++ File" bawaan ekstensi,
    karena tombol itu hanya mengompilasi satu berkas.

PENGUJIAN MEMORI (Linux / WSL)
  AddressSanitizer:
    g++ -std=c++17 -Wall -g -fsanitize=address -fno-omit-frame-pointer uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o uji_asan
    ./uji_asan
    g++ -std=c++17 -Wall -g -fsanitize=address -fno-omit-frame-pointer main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o sipus_asan
    ./sipus_asan < ../bukti/input_sesi.txt
  Valgrind:
    valgrind --leak-check=full ./uji
    valgrind --leak-check=full ./sipus < ../bukti/input_sesi.txt
  Hasil aktual tersimpan di folder bukti/. Catatan: MinGW di Windows
  umumnya tidak mendukung -fsanitize=address dan Valgrind tidak tersedia
  di Windows, sehingga pemeriksaan memori dijalankan di Linux/WSL.

PENYIMPANAN DATA
  data/buku.txt       kode|judul|penulis|kategori|tahun|stok|totalDipinjam
  data/anggota.txt    id|nama|prodi|sedangPinjam
  data/transaksi.txt  nomor|idAnggota|kodeBuku|kategori|hari|bulan|tahun
                      pinjam|hari|bulan|tahun kembali|selesai|denda
  - Data dimuat otomatis saat program dibuka.
  - Data disimpan otomatis setelah menu 1-6 selesai dan saat keluar.
  - Baris rusak dilewati dan dilaporkan; sedangPinjam dihitung ulang
    dari transaksi aktif; nomor transaksi baru = nomor terbesar + 1.
  - Karakter '|' tidak boleh dipakai pada teks masukan.

PEMBAGIAN TUGAS
  Mahasiswa A : F1, F5, F6, binary search rekursif, memori DaftarBuku,
                pengujian silang modul Mahasiswa B
  Mahasiswa B : F2, F3, F4, F7, F8, total denda & riwayat rekursif,
                memori DaftarAnggota & DaftarTransaksi, pengujian silang
                modul Mahasiswa A
  Bersama     : rancangan struct, main.cpp, integrasi, fitur penyimpanan,
                pengujian memori, laporan, video

ASUMSI TEKNIS
  1. Kode BK-xxx/ID AG-xxx = 3 huruf awalan, tanda hubung, tepat 3 digit;
     huruf kecil otomatis diubah menjadi kapital.
  2. Tahun terbit 1500-2026; stok 0-9999; kategori 1-5 di menu (0-4 di
     array): Pemrograman, Basis Data, Jaringan, Matematika, Umum.
  3. stok = eksemplar yang tersedia di rak saat ini.
  4. Tanggal transaksi sah pada tahun 2000-2100, termasuk tahun kabisat.
  5. Kembali pada hari ke-7 atau lebih awal tidak didenda; hari ke-8 dan
     seterusnya didenda Rp1.000 per hari terlambat.
  6. Arah pengurutan: kode menaik, judul A-Z (tidak peka kapital), jumlah
     dipinjam menurun; nilai seri diurutkan menurut kode.
  7. Rekap F7 berdasarkan tanggal pinjam dan kategori buku SAAT dipinjam
     (atribut tambahan Transaksi.kategori). Tersedia filter tahun.
  8. Kategori terpopuler yang seri ditampilkan semuanya.
  9. Pencarian kode mengurutkan data menurut kode terlebih dahulu karena
     binary search mensyaratkan data terurut.
 10. Buku yang sedang dipinjam tidak dapat dihapus; buku yang pernah
     dipinjam boleh dihapus dan riwayat transaksinya tetap tersimpan.
 11. Anggota tidak dapat dihapus (spesifikasi F2 hanya tambah, ubah,
     tampil); sedangPinjam hanya berubah melalui transaksi.
