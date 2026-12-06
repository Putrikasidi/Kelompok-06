# Audit, Matriks Kesesuaian, dan Checklist Akhir — SiPus Kelompok 06

Diperiksa 25 November 2026 terhadap spesifikasi resmi Tugas Besar SiPus (18 halaman) dan dokumen Milestone 1–2 Kelompok 06 (47 halaman).

## 1. Audit pekerjaan sebelumnya (repositori commit `f04e554`)

| Bagian | Temuan audit | Tindakan |
|---|---|---|
| `sipus.h` | Struct dan prototipe wajib lengkap; prototipe F3–F8 sudah ada tetapi belum diimplementasikan | Dipertahankan; ditambah `LAMA_PINJAM`, `Transaksi.kategori`, `HasilMuat`, prototipe F3–F8 dan penyimpanan |
| F1 `buku.cpp` | **Sudah lengkap dan benar** (tambah, ubah, hapus, tabel, validasi, pembesaran). Kekurangan: `hapusBuku` belum menolak buku yang sedang dipinjam (memang bergantung pada transaksi) | Kode lama tidak diubah; ditambah overload `hapusBuku(d, t, kode)` + F5 + F6 |
| F2 `anggota.cpp` | **Ternyata sudah lengkap** (tambah, ubah, tabel, validasi AG-xxx, duplikat, pembesaran, const reference). Pernyataan "F2 baru sebagian" tidak sesuai kode aktual | Tidak diubah |
| `main.cpp` | Validasi masukan sangat baik (getline, EOF aman); menu hanya F1–F2 | Fungsi lama dipertahankan; `bacaTeks` kini menolak `|`; menu 3–9 ditambahkan |
| `uji.cpp` | 25 kasus (U01–U25) lulus | Dipertahankan; ditambah U26–U92 |
| `.vscode/tasks.json` | Memakai path absolut komputer lain (`C:\Users\wahyu prayasa\...\gcc.exe`), memakai `gcc` bukan `g++`, hanya mengompilasi berkas aktif → proyek multi-berkas gagal | Ditulis ulang |
| `.vscode/launch.json` | Kosong | Ditulis ulang |
| `kode/sipus.exe` | Berkas executable ikut di-commit | Dihapus dari repositori, ditambah `.gitignore` |
| `bukti/` | Bukti Milestone 2 | Dipindah ke `bukti/milestone2/` (tidak dihapus) |

## 2. Matriks kesesuaian dan checklist

Status: **(1)** SELESAI DAN TERVERIFIKASI · **(2)** SELESAI, BELUM TERVERIFIKASI · **(3)** PERLU PERBAIKAN · **(4)** MEMERLUKAN TINDAKAN MAHASISWA · **(5)** DIKERJAKAN SENDIRI OLEH MAHASISWA

| No | Ketentuan PDF | Implementasi / berkas | Bukti | Status | Keterangan |
|---|---|---|---|---|---|
| 1 | F1 kelola buku + tabel, pembesaran | `buku.cpp`, `main.cpp` menu 1 | U01–U17, sesi (BK-005 → kapasitas 8) | (1) | |
| 2 | F2 kelola anggota, const reference | `anggota.cpp`, menu 2 | U18–U25, sesi | (1) | |
| 3 | F3 pinjam: stok, batas 3, keberadaan; pointer/reference | `pinjamBuku`, menu 4 | U26–U37, sesi | (1) | |
| 4 | F4 kembali: Tanggal bersarang, parameter keluaran, denda | `kembalikanBuku`, `hitungDenda`, menu 5 | U38–U50, sesi (Rp15000) | (1) | Kabisat & pergantian tahun diuji |
| 5 | F5 cari judul (tidak peka kapital) + binary search rekursif | `cariJudul`, `binarySearchKode`, menu 6 | U51–U56, sesi | (1) | Versi jejak call stack tersedia |
| 6 | F6 urut kode/judul/dipinjam, manual, record utuh | `urutkanBuku` (bubble sort), menu 3 | U57–U62 | (1) | Arah urutan = asumsi (README) |
| 7 | F7 `rekap[5][12]`, nested loop, param 2D, total, terpopuler | `laporan.cpp`, menu 7 | U63–U70, sesi | (1) | Filter tahun + rekap historis |
| 8 | F8 total denda & riwayat rekursif | `transaksi.cpp`, menu 8 | U71–U76, sesi (Rp21000) | (1) | |
| 9 | Fitur tambahan (a) penyimpanan `<fstream>` | `penyimpanan.cpp`, `data/` | U77–U86, sesi muat ulang | (1) | |
| 10 | Aturan bisnis (BK/AG unik, 3 buku, stok>0, 7 hari, Rp1000, tolak hapus buku dipinjam) | seluruh modul | U06, U20, U35, U32, U42, U37 | (1) | |
| 11 | Struct minimal dipertahankan | `sipus.h` | kompilasi `uji.cpp` contoh spesifikasi | (1) | Hanya penambahan atribut |
| 12 | Array dinamis, `new[]`/`delete[]`, kapasitas awal ≤ 4 | `inisialisasi`/`perbesar`/`bebaskan` ×3 | U87–U92 | (1) | `KAPASITAS_AWAL = 4` |
| 13 | Tanpa vector/list/map/sort | semua berkas | `bukti/kompilasi.txt` (grep) | (1) | |
| 14 | Fungsi pembaca memakai const | `sipus.h` | kompilasi; tinjauan kode | (1) | `cariKode` non-const by design (spesifikasi) |
| 15 | ≥ 2 fungsi rekursif, salah satunya binary search | 3 fungsi rekursif + 1 versi jejak | U54–U56, U71–U76 | (1) | |
| 16 | Validasi seluruh masukan | `main.cpp` | sesi: "abc", kosong, 15, 31/02, `|`, EOF | (1) | |
| 17 | Minimal 3 berkas (sipus.h, modul, main.cpp) | 8 berkas | — | (1) | |
| 18 | Kompilasi tanpa error/warning `-Wall` | — | `bukti/kompilasi.txt` (juga `-Wextra -Wpedantic`) | (1) | Diuji g++ 13.3 Linux |
| 19 | Kompilasi di MinGW Windows (VS Code) | `.vscode/` | `bukti/hasil_uji.png`, `bukti/screenshot/` | (1) | MinGW GCC 15.2, 2 dan 6 Des 2026 |
| 20 | uji.cpp ≥ 15 kasus, semua LULUS | 92 kasus | `bukti/hasil_uji.txt`, `.png` | (1) | |
| 21 | Bukti ASan/Valgrind: uji + sesi seluruh menu | — | `bukti/asan_*.txt`, `valgrind_*.txt`, `.png` | (1) | Dijalankan di Linux; ASan `uji` diulang di Ubuntu WSL laptop kelompok 06-12-2026 (`asan_wsl_*.png`) |
| 22 | Tangkapan layar hasil uji dan program | `bukti/hasil_uji.png`, `bukti/screenshot/01–12` | screenshot asli Windows | (1) | 92 lulus, kode keluar 0 |
| 23 | README.txt (nama, NIM, kompilasi, cara jalan) | `kode/README.txt` | — | (1) | Plus `README.md` |
| 24 | Laporan ≤ 15 halaman, sistematika 1–6, link GitHub, nama & NIM | `Laporan-Kelompok06.pdf/.docx` | 15 halaman (pdfinfo) | (2) | Lihat no. 25–26 |
| 25 | Refleksi masing-masing anggota | Laporan 5.3–5.4 | — | (2) | Draf dibantu AI; pastikan sesuai pengalaman masing-masing |
| 26 | Kontribusi aktual di laporan | Laporan 5.2 | — | (4) | Isi setelah commit |
| 27 | Diagram struktur data | Laporan Gambar 2.1, 2.2 | sesuai kode final | (1) | |
| 28 | Analisis call stack | Laporan 3.5, Tabel 3.2, Gambar 3.1 | dari keluaran `binarySearchKodeJejak` | (1) | |
| 29 | Pembagian tugas A/B | Laporan Tabel 5.1, README | — | (1) | Pembagian tanggung jawab, bukan klaim kerja |
| 30 | Riwayat commit/logbook | `riwayat_commit.txt` | git log asli (1 commit) | (4) | Kedua anggota perlu commit; bernilai 10 poin individu |
| 31 | Pencantuman penggunaan AI | Laporan 5.5, README.md | — | (1) | Hanya Claude |
| 32 | Format ZIP `TB-PSD-Kelompok06.zip` | arsip | daftar isi ZIP | (2) | Tambahkan tautan video sebelum kirim |
| 33 | Tautan GitHub | README, laporan | — | (4) | Pastikan repositori dapat diakses dosen setelah push |
| 34 | Video demo 5–7 menit F1–F8 + validasi gagal | `tautan_video.txt` | — | **(5)** | **VIDEO DEMONSTRASI — DIKERJAKAN SENDIRI OLEH MAHASISWA** |
| 35 | Kedua anggota memahami seluruh kode | `dokumen/PANDUAN_PEMAHAMAN.md`, `TANYA_JAWAB.md` | — | (4) | Latihan modifikasi langsung |

## 3. Daftar tindakan sebelum pengumpulan

1. Build dan jalankan di Windows (`Ctrl+Shift+B`, lalu Run Task "Jalankan Uji"); ambil screenshot asli bila mau.
2. Isi refleksi Mahasiswa A dan B (Laporan 5.3, 5.4) serta kontribusi aktual (5.2); lalu ekspor ulang PDF dari Word dan pastikan tetap ≤ 15 halaman.
3. Commit oleh masing-masing anggota atas bagian yang ditinjau/dikerjakan, push, lalu perbarui `riwayat_commit.txt`.
4. Rekam video, isi `tautan_video.txt`, pastikan tautan dapat diakses dosen.
5. Perbarui berkas di dalam `TB-PSD-Kelompok06.zip` (laporan PDF terbaru, riwayat commit, tautan video).
