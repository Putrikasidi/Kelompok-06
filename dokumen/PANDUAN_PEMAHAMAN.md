# Panduan Memahami Kode SiPus — Kelompok 06

Dokumen ini untuk persiapan presentasi dan tanya jawab individu. Bacalah sambil membuka berkas kode di VS Code. Pertanyaan latihan ada di `TANYA_JAWAB.md`.

---

## 1. Peta berkas dan hubungannya

```text
                 sipus.h  (konstanta, struct, prototipe)
                    │  di-#include oleh semua .cpp
   ┌────────────┬───┴────────┬──────────────┬──────────────┐
buku.cpp   anggota.cpp  transaksi.cpp   laporan.cpp   penyimpanan.cpp
 F1 F5 F6      F2        F3 F4 F8          F7          simpan/muat
   └────────────┴────────────┴──────────────┴──────────────┘
                    │ dipanggil oleh
          main.cpp (menu)   atau   uji.cpp (pengujian)
```

| Berkas | Tanggung jawab | Fungsi penting |
|---|---|---|
| `sipus.h` | "Kontrak" seluruh program: konstanta, 7 struct wajib + `HasilMuat`, semua prototipe | — |
| `buku.cpp` | Data buku, pencarian, pengurutan | `inisialisasi`, `perbesar`, `bebaskan`, `tambahBuku`, `ubahBuku`, `hapusBuku`, `cariKode`, `cariJudul`, `binarySearchKode`, `urutkanBuku` |
| `anggota.cpp` | Data anggota | `tambahAnggota`, `ubahAnggota`, `cariAnggota`, `tampilkanAnggota` |
| `transaksi.cpp` | Tanggal, pinjam, kembali, denda, riwayat | `selisihHari`, `tambahHari`, `pinjamBuku`, `kembalikanBuku`, `hitungDenda`, `totalDendaRekursif`, `tampilRiwayatRekursif` |
| `laporan.cpp` | Rekap 5 × 12 | `isiRekap`, `totalKategori`, `totalBulan`, `kategoriTerpopuler`, `tampilRekap` |
| `penyimpanan.cpp` | Berkas teks | `simpanSemua`, `muatSemua`, `tentukanFolderData` |
| `main.cpp` | Menu dan validasi masukan | `bacaBaris`, `bacaAngka`, `bacaKode`, `bacaTanggal`, `menuPinjam`, `menuKembali`, ... |
| `uji.cpp` | 92 kasus uji | `cek()`, `ujiBuku()` … `ujiMemori()` |

**Kenapa main.cpp dan uji.cpp tidak boleh dikompilasi bersama?** Keduanya punya `int main()`. Linker akan menolak karena ada dua definisi `main` (*multiple definition*).

**Kenapa fungsi bantu di main.cpp diberi `static`?** Agar hanya terlihat di berkas itu dan tidak bentrok dengan fungsi bernama sama di berkas lain (misalnya `potong` ada di beberapa berkas).

---

## 2. Struct

| Struct | Isi | Catatan penting |
|---|---|---|
| `Tanggal` | `hari, bulan, tahun` | Dipakai **bersarang** di `Transaksi` (2 kali) |
| `Buku` | `kode, judul, penulis, kategori, tahun, stok, totalDipinjam` | `kategori` 0–4; di menu ditampilkan 1–5 |
| `Anggota` | `id, nama, prodi, sedangPinjam` | `sedangPinjam` hanya berubah lewat pinjam/kembali |
| `Transaksi` | `nomor, idAnggota, kodeBuku, tglPinjam, tglKembali, selesai, denda, kategori` | `kategori` = tambahan kelompok, kategori buku saat dipinjam |
| `DaftarBuku/Anggota/Transaksi` | `data` (pointer ke array), `n` (jumlah isi), `kapasitas` | Elemen sah hanya indeks `0..n-1` |

**Kenapa Transaksi menyimpan `kodeBuku`, bukan `Buku*`?** Saat array diperbesar, semua buku pindah ke alamat baru. Pointer lama akan menunjuk memori yang sudah dihapus (*dangling pointer*). Kode teks tidak berubah walaupun alamat berubah, jadi aman. Hal yang sama berlaku setelah pengurutan atau penghapusan buku.

---

## 3. Konsep kunci

### Pointer
Variabel yang menyimpan **alamat**. Contoh di `pinjamBuku`:
```cpp
Buku* pBuku = cariKode(b, kodeBk);   // alamat record buku di dalam array
pBuku->stok--;                       // ubah langsung isi array lewat alamat
```
`cariKode` mengembalikan `nullptr` jika buku tidak ada, maka pemanggil wajib memeriksa `if (p == nullptr)`.

### Reference
Nama lain untuk variabel yang sudah ada. `void tambahBuku(DaftarBuku& d, ...)` berarti fungsi bekerja pada daftar asli, bukan salinan. Tanpa `&`, perubahan `d.n++` hilang setelah fungsi selesai.

### const
`const DaftarBuku& d` = boleh dibaca, tidak boleh diubah. Kompilator akan error kalau fungsi mencoba mengubahnya. Dipakai pada semua fungsi pembaca: `tampilkanBuku`, `indeksBuku`, `cariJudul`, `binarySearchKode(const Buku arr[], ...)`, `totalDendaRekursif`, `isiRekap(const DaftarTransaksi&, ...)`.
Catatan: `cariKode` **tidak** const karena mengembalikan `Buku*` yang boleh dipakai untuk mengubah buku. Untuk membaca saja, pakai `indeksBuku` (const).

### new[] dan delete[]
```cpp
d.data = new Buku[4];   // minta memori heap untuk 4 Buku
delete[] d.data;        // kembalikan memori (pakai [] karena array)
d.data = nullptr;       // supaya tidak menjadi dangling pointer
```
Aturan: setiap `new[]` harus punya tepat satu `delete[]`. `delete[] nullptr` aman (tidak melakukan apa-apa), sehingga `bebaskan` dua kali tidak menyebabkan *double free*.

### Array dinamis dan `perbesar`
1. `baru = new Buku[kapasitas * 2]`
2. salin `data[0..n-1]` ke `baru`
3. `delete[] d.data`
4. `d.data = baru; d.kapasitas *= 2`

Dipanggil hanya jika `d.n == d.kapasitas`. Kapasitas: 4 → 8 → 16 → …

### Rekursi dan call stack
Fungsi yang memanggil dirinya sendiri. Wajib punya **base case** (berhenti) dan **recursive case** (masalah dibuat lebih kecil). Setiap pemanggilan membuat *stack frame* baru berisi parameter dan variabel lokalnya; frame dilepas saat fungsi `return`. Tanpa base case → rekursi tanpa akhir → *stack overflow*.

Tiga fungsi rekursif di SiPus:

| Fungsi | Base case | Recursive case |
|---|---|---|
| `binarySearchKode(arr, kiri, kanan, kode)` | `kiri > kanan` → -1; `arr[tengah].kode == kode` → tengah | cari separuh kiri atau kanan |
| `totalDendaRekursif(arr, n)` | `n <= 0` → 0 | `arr[n-1].denda + total(arr, n-1)` |
| `tampilRiwayatRekursif(arr, i, n, id, b)` | `i >= n` → 0 | cetak `arr[i]` jika cocok, lalu proses `i+1` |

### Binary search
Syarat: data **terurut** menurut kode. Setiap langkah membuang separuh data → O(log n). Itu sebabnya menu cari kode memanggil `urutkanKode` dulu. Contoh lengkap call stack ada di laporan Subbab 3.5. Untuk latihan, jalankan menu **6 → 3** (jejak call stack) dan cocokkan dengan hitungan tangan.

Latihan menelusuri: array `BK-001..BK-005`, cari `BK-002`:
- panggilan 1: kiri=0, kanan=4, tengah=2 (BK-003). BK-002 < BK-003 → kiri.
- panggilan 2: kiri=0, kanan=1, tengah=0 (BK-001). BK-002 > BK-001 → kanan.
- panggilan 3: kiri=1, kanan=1, tengah=1 (BK-002) → ditemukan, return 1. Nilai 1 diteruskan ke panggilan 2 lalu 1.

### Sorting (bubble sort)
Bandingkan pasangan bersebelahan; tukar kalau urutannya salah. Setelah putaran ke-k, k elemen terbesar sudah di ujung. Jika satu putaran tanpa pertukaran → sudah terurut, berhenti (`adaTukar`). `tukarBuku` menukar **seluruh struct**, bukan hanya kode.
Kriteria ditentukan oleh **pointer ke fungsi** `PembandingBuku`: `urutkanBuku(d, lebihDuluJudul)`.

### Array dua dimensi
`int rekap[5][12]` — baris = kategori, kolom = bulan. `rekap[k][m]++` untuk tiap transaksi. Parameter ditulis `int rekap[][JML_BULAN]`: jumlah baris boleh kosong, jumlah kolom **wajib** ditulis agar kompilator bisa menghitung alamat `rekap[k][m]`.

### Penyimpanan berkas
- `ofstream f("data/buku.txt"); f << ...;` untuk menulis; `ifstream` + `getline` untuk membaca.
- Pemisah kolom `|` supaya judul berspasi aman. `|` dilarang di masukan.
- Baris rusak dilewati dan dihitung; `sedangPinjam` dihitung ulang dari transaksi aktif; nomor transaksi baru = nomor terbesar + 1.
- Pengujian memakai awalan `uji_` sehingga tidak menyentuh folder `data/`.

### Pengujian memori
- **AddressSanitizer** (`-fsanitize=address`): kompilator menambahkan pemeriksaan; program berhenti dan melapor jika ada akses di luar batas, *use after free*, *double free*, atau kebocoran (LeakSanitizer).
- **Valgrind** (`--leak-check=full`): menjalankan program di mesin virtual dan menghitung setiap alokasi. Hasil SiPus: `670 allocs, 670 frees`, `0 errors`.
- Keduanya dijalankan di Linux/WSL; MinGW Windows umumnya tidak mendukung.

---

## 4. Alur setiap fitur

| Fitur | Menu | Alur singkat |
|---|---|---|
| F1 | 1 | Tambah: baca kode → cek format & duplikat → baca judul, penulis, kategori, tahun, stok → `tambahBuku` (validasi ulang, `perbesar` bila penuh). Ubah: Enter = nilai lama, kode & totalDipinjam tidak berubah. Hapus: cek transaksi aktif → konfirmasi y/t → geser elemen ke kiri |
| F2 | 2 | Seperti F1; anggota baru `sedangPinjam = 0`; tidak ada hapus |
| F3 | 4 | Baca ID, kode, tanggal → `alasanTolakPinjam` (anggota ada? buku ada? tanggal sah? stok > 0? sedangPinjam < 3?) → catat transaksi, stok−1, totalDipinjam+1, sedangPinjam+1, tampil jatuh tempo |
| F4 | 5 | Tampil transaksi aktif → baca nomor & tanggal → `alasanTolakKembali` (ada? belum selesai? tanggal sah dan ≥ tanggal pinjam?) → `hitungDenda` → stok+1, sedangPinjam−1, simpan tanggal & denda, selesai |
| F5 | 6 | Judul: huruf kecil + `find`. Kode: `urutkanKode` lalu `binarySearchKode` (atau versi jejak) |
| F6 | 3 | Pilih kriteria → `urutkanKode/Judul/Dipinjam` → tampil tabel |
| F7 | 7 | Baca tahun (0 = semua) → `isiRekap` → `tampilRekap` dengan total dan terpopuler |
| F8 | 8 | Total denda rekursif; riwayat anggota rekursif; transaksi aktif/selesai/semua |
| Simpan | otomatis | Muat saat mulai; simpan setelah menu 1–6 dan saat keluar/EOF |

Rumus denda: `lama = selisihHari(pinjam, kembali)`; `terlambat = lama > 7 ? lama − 7 : 0`; `denda = terlambat × 1000`.

---

## 5. Jika dosen meminta modifikasi langsung

Semua aturan bisnis berupa konstanta di **`sipus.h`**, jadi perubahan cukup di satu tempat lalu kompilasi ulang dan jalankan `uji`.

| Permintaan | Yang diubah | Dampak dan hal yang perlu dicek |
|---|---|---|
| Batas pinjam jadi 5 | `const int MAKS_PINJAM = 5;` | `alasanTolakPinjam` dan `anggotaValid` otomatis ikut. Hasil uji nyata: **82 lulus, 10 gagal** (U21, U35, U36, U39, U40, U42, U44, U71, U74, U82). Penyebab awal hanya U21 (sedangPinjam 4 kini sah) dan U35 (buku ke-4 kini diterima); sisanya gagal berantai karena transaksi tambahan mengubah data uji berikutnya → perbarui U21 (pakai 6) dan U35 (pinjam 5 buku dulu, tolak yang ke-6) |
| Denda jadi Rp2.000 | `const int DENDA_HARIAN = 2000;` | `hitungDenda` ikut. Hasil uji nyata: **89 lulus, 3 gagal** (U43, U49, U71) karena memakai angka tetap 12000, 2000, 3000. U42 tetap lulus karena memakai `3 * DENDA_HARIAN` |
| Lama pinjam 14 hari | `const int LAMA_PINJAM = 14;` | Jatuh tempo, keterlambatan berubah. Data denda lama di berkas tidak dihitung ulang (denda disimpan saat pengembalian) |
| Kapasitas awal 2 | `const int KAPASITAS_AWAL = 2;` | Pembesaran terjadi lebih cepat (2 → 4 → 8). Hasil uji nyata: **92 lulus**. Spesifikasi: kapasitas awal **maksimal 4** (dicek U87) |
| Urutan kode menurun | `lebihDuluKode`: `return a.kode > b.kode;` | **Hati-hati:** binary search mengandalkan urutan menaik. Jika diubah, menu cari kode harus memakai fungsi urut menaik terpisah atau `binarySearchKode` dibalik perbandingannya |
| Kriteria urut baru, mis. tahun terbit | Tambah `bool lebihDuluTahun(const Buku& a, const Buku& b) { return a.tahun < b.tahun; }`, prototipenya di `sipus.h`, lalu tambah pilihan 5 di `menuDaftarBuku` yang memanggil `urutkanBuku(d, lebihDuluTahun)` | Ubah batas `bacaAngka("Pilihan: ", 0, 5, ...)` |
| Kategori jadi 6 (mis. "Elektronika") | `JML_KATEGORI = 6;` dan tambah `"Elektronika"` di `NAMA_KATEGORI` (buku.cpp) | Array `rekap` otomatis 6 × 12; menu kategori 1–6 ikut. Hasil uji nyata: **88 lulus, 4 gagal** (U08 karena kategori 5 kini sah, lalu U14–U16 berantai karena BK-009 ikut masuk) → di U08 ganti kategori 5 menjadi 6 |

Langkah aman setiap modifikasi: ubah → `Ctrl+Shift+B` → jalankan uji → baca kasus yang gagal → putuskan apakah kode atau harapan uji yang perlu diubah.
