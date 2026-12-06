# Panduan Menjalankan Program dan Memperbarui GitHub — SiPus Kelompok 06

## 1. Menjalankan di Windows + VS Code

**Syarat sekali saja:** folder `bin` MinGW (yang berisi `g++.exe` dan `gdb.exe`) harus ada di PATH Windows.
Cek di terminal VS Code (`Ctrl+``):

```powershell
g++ --version
gdb --version
```

Jika "tidak dikenali", tambahkan folder bin MinGW (misalnya `C:\...\MinGW\bin`) ke *Environment Variables → Path*, lalu tutup dan buka lagi VS Code.

| Cara | Langkah |
|---|---|
| Tombol Run (F5) | Buka **folder utama** `Kelompok-06` (File → Open Folder). Panel *Run and Debug* → pilih **SiPus: Program Utama** → ▶. Program terbuka di jendela konsol. Pilih **SiPus: Pengujian (uji.cpp)** untuk menjalankan 92 kasus uji. |
| Build saja | `Ctrl+Shift+B` (task *Build SiPus*) → menghasilkan `kode\sipus.exe` |
| Terminal VS Code | *Terminal → Run Task* → **Jalankan SiPus (terminal)** atau **Jalankan Uji (terminal)** |
| Manual | `cd kode` lalu perintah kompilasi di bawah |

```powershell
cd kode
g++ -std=c++17 -Wall main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o sipus
g++ -std=c++17 -Wall uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o uji
.\uji.exe
.\sipus.exe
```

Jangan pakai tombol segitiga **"Run C/C++ File"** di pojok kanan atas editor: tombol itu hanya mengompilasi berkas yang sedang dibuka sehingga muncul error *undefined reference*.

Masukan tanggal: `3 11 2026` (boleh `3/11/2026`). Data tersimpan di folder `data/`. Untuk kembali ke data contoh, salin ulang tiga berkas `data/*.txt` dari ZIP.

## 2. Pengujian memori (opsional, perlu Linux atau WSL)

Bukti sudah ada di folder `bukti/`. Jika ingin mengulang sendiri di WSL/Ubuntu:

```bash
sudo apt install g++ valgrind
cd kode
g++ -std=c++17 -Wall -g -fsanitize=address -fno-omit-frame-pointer uji.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o uji_asan && ./uji_asan
g++ -std=c++17 -Wall -g main.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp penyimpanan.cpp -o sipus
valgrind --leak-check=full ./sipus < ../bukti/input_sesi.txt > /dev/null
```

Jalankan sesi `sipus` pada **salinan** folder data jika tidak ingin data contoh berubah.

## 3. Perubahan berkas dibanding repositori

| Kategori | Berkas |
|---|---|
| Dipertahankan tanpa perubahan | `kode/anggota.cpp`, `TB-PSD-Kelompok06-Milestone1-2.pdf`, seluruh bukti lama (dipindah ke `bukti/milestone2/`) |
| Diperbaiki / dilengkapi | `kode/sipus.h` (prototipe final, `LAMA_PINJAM`, `Transaksi.kategori`, `HasilMuat`), `kode/buku.cpp` (F1 lama utuh + overload hapus aman + F5 + F6), `kode/main.cpp` (validasi lama utuh + `|` ditolak + menu 3–9 + simpan otomatis), `kode/uji.cpp` (U01–U25 utuh + U26–U92), `kode/README.txt`, `.vscode/tasks.json`, `.vscode/launch.json` |
| Baru | `kode/transaksi.cpp`, `kode/laporan.cpp`, `kode/penyimpanan.cpp`, `data/*.txt`, `bukti/*` (hasil final), `.vscode/settings.json`, `README.md`, `.gitignore`, `Laporan-Kelompok06.docx/.pdf`, `riwayat_commit.txt`, `tautan_video.txt`, `dokumen/*.md` |
| Tidak digunakan lagi | `kode/sipus.exe` — executable tidak boleh diunggah dan akan dibuat ulang saat build (diabaikan oleh `.gitignore`) |

## 4. Memperbarui repositori lewat VS Code

1. Ekstrak `Kelompok-06-GitHub-Ready.zip`, lalu **salin isinya menimpa** folder repositori lokal kalian (folder yang berisi `.git`). Jangan menyalin ke folder baru.
2. Hapus `kode/sipus.exe` di folder lokal jika masih ada.
3. Buka terminal di folder utama repositori:

```bash
git status                     # lihat berkas yang berubah
git switch -c penyelesaian-sipus   # cabang kerja (opsional tetapi disarankan)
git diff kode/buku.cpp         # tinjau perubahan satu per satu
git rm --cached kode/sipus.exe # hanya jika git masih melacak exe
```

4. **Commit sesuai pekerjaan dan peninjauan yang benar-benar dilakukan.** Riwayat commit dinilai (10 poin individu), jadi sebaiknya setiap anggota meninjau modulnya, lalu meng-commit dari akun GitHub masing-masing. Usulan pemecahan commit yang jujur (pesan menyebut bantuan AI):

```bash
git add .gitignore kode/sipus.exe
git commit -m "Hapus executable dari repositori dan tambah .gitignore"

git add kode/sipus.h kode/transaksi.cpp kode/laporan.cpp
git commit -m "F3, F4, F7, F8: transaksi, denda, rekap, rekursi (dibantu AI, ditinjau)"

git add kode/buku.cpp
git commit -m "F5, F6: binary search rekursif, bubble sort, hapus buku aman (dibantu AI, ditinjau)"

git add kode/penyimpanan.cpp kode/main.cpp data/
git commit -m "Fitur tambahan penyimpanan berkas dan integrasi menu F1-F8"

git add kode/uji.cpp bukti/
git commit -m "Perluas uji.cpp menjadi 92 kasus; bukti ASan dan Valgrind"

git add .vscode/ kode/README.txt README.md dokumen/ Laporan-Kelompok06.* tautan_video.txt
git commit -m "Konfigurasi VS Code, README, laporan akhir, panduan"
```

5. Kirim ke GitHub (tanpa `--force`):

```bash
git push -u origin penyelesaian-sipus
```

Lalu buat *Pull Request* ke `main` di GitHub dan *merge*, atau jika kelompok sepakat langsung ke `main`:

```bash
git switch main
git merge penyelesaian-sipus
git push origin main
```

6. Perbarui riwayat commit lalu commit lagi:

```bash
git log --all --pretty=format:"%h | %an | %ad | %s" --date=format:"%Y-%m-%d %H:%M" > riwayat_commit.txt
git add riwayat_commit.txt
git commit -m "Perbarui riwayat_commit.txt"
git push
```

Anggota kedua: `git clone https://github.com/Putrikasidi/Kelompok-06.git` (atau `git pull` jika sudah punya), kerjakan/tinjau bagiannya, lalu `git add`, `git commit`, `git push` dari akunnya sendiri. Pemilik repositori perlu menambahkan anggota kedua sebagai *collaborator* (Settings → Collaborators).

## 5. Menyiapkan arsip pengumpulan

`TB-PSD-Kelompok06.zip` sudah disiapkan dengan struktur resmi. Sebelum dikirim, perbarui di dalamnya: `Laporan-Kelompok06.pdf` (setelah refleksi diisi), `riwayat_commit.txt` (setelah push), dan `tautan_video.txt` (setelah video selesai).
