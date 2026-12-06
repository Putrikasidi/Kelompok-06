# Latihan Tanya Jawab Presentasi SiPus — Kelompok 06

Jawab dulu dengan kata-kata sendiri, baru cocokkan. Dosen menilai apakah kalian **paham**, bukan hafal. Selalu tunjukkan baris kodenya di VS Code ketika menjawab.

## A. Struktur program dan struct

**1. Mengapa program dipecah ke beberapa berkas?**
Agar setiap modul punya tanggung jawab jelas (buku, anggota, transaksi, laporan, penyimpanan), mudah dibagi antaranggota, dan perubahan di satu modul tidak mengganggu modul lain. `sipus.h` menjadi kontrak bersama.

**2. Apa fungsi `#ifndef SIPUS_H ... #endif`?**
*Include guard*: mencegah isi header terbaca dua kali dalam satu berkas sumber, yang akan menyebabkan error definisi ganda struct.

**3. Apa itu struct bersarang dan di mana dipakai?**
Struct yang menjadi atribut struct lain. `Transaksi` berisi `Tanggal tglPinjam` dan `Tanggal tglKembali`. Aksesnya `t.tglPinjam.bulan`.

**4. Mengapa ada atribut `kategori` tambahan di `Transaksi`?**
Agar rekap F7 tetap benar walaupun kategori buku diubah atau bukunya dihapus. Rekap memakai kategori saat buku dipinjam (historis). Atribut wajib lain tidak diubah.

**5. Apa beda `n` dan `kapasitas`?**
`kapasitas` = jumlah slot yang dialokasikan; `n` = jumlah slot yang terisi. Elemen sah hanya `data[0..n-1]`. Selalu `n <= kapasitas`.

## B. Memori dinamis

**6. Jelaskan langkah `perbesar`.**
Alokasikan array baru 2× kapasitas, salin `n` elemen, `delete[]` array lama, arahkan `data` ke array baru, perbarui `kapasitas`.

**7. Mengapa kapasitas digandakan, bukan ditambah 1?**
Jika ditambah 1, setiap penambahan menyalin seluruh array (O(n²) total). Dengan penggandaan, penyalinan jarang terjadi sehingga rata-rata penambahan O(1).

**8. Apa yang terjadi kalau lupa `delete[]`?**
*Memory leak*: memori heap tidak dikembalikan. Valgrind akan melaporkan "definitely lost".

**9. Mengapa setelah `delete[]` pointer diisi `nullptr`?**
Supaya tidak menjadi *dangling pointer*. Memanggil `delete[] nullptr` aman, jadi `bebaskan` dua kali tidak menimbulkan *double free* (diuji U92).

**10. Mengapa `delete[]`, bukan `delete`?**
Karena dialokasikan dengan `new[]` (array). Memasangkan `new[]` dengan `delete` adalah perilaku tak terdefinisi.

**11. Apa bedanya stack dan heap di program ini?**
Variabel lokal dan parameter (termasuk `int rekap[5][12]` di `menuLaporan`) ada di stack dan hilang otomatis. Array buku/anggota/transaksi dibuat dengan `new[]` di heap dan harus dibebaskan manual.

## C. Pointer, reference, const

**12. Mengapa `cariKode` mengembalikan pointer?**
Agar pemanggil bisa mengubah record di dalam array (`p->stok--`) dan bisa memberi tanda "tidak ditemukan" dengan `nullptr`.

**13. Apa yang terjadi bila `pinjamBuku` menerima `DaftarTransaksi t` tanpa `&`?**
Fungsi bekerja pada salinan pembungkus. `t.n++` hanya menambah salinan, sehingga transaksi baru "hilang" setelah fungsi selesai. Lebih parah, jika `perbesar(t)` terjadi, array asli di-`delete[]` sementara pembungkus asli di `main` masih menunjuk ke sana → *dangling pointer* dan *double free* saat `bebaskan`. Karena itu daftar yang diubah wajib dikirim sebagai reference.

**14. Mengapa `tampilkanBuku` memakai `const DaftarBuku&`?**
Fungsi hanya membaca. `&` menghindari penyalinan, `const` menjamin data tidak diubah (dicek kompilator). Ini ketentuan wajib 4.1e.

**15. Di mana parameter keluaran dipakai?**
`hitungDenda(pinjam, kembali, int& hariTerlambat, int& denda)`: dua hasil dikirim lewat reference karena fungsi hanya bisa `return` satu nilai.

**16. Mengapa transaksi tidak menyimpan `Buku*`?**
Alamat record berubah saat array diperbesar, diurutkan, atau elemen dihapus/digeser. Kode teks tetap sama, jadi transaksi selalu bisa menemukan bukunya.

## D. Rekursi dan binary search

**17. Sebutkan base case dan recursive case `binarySearchKode`.**
Base case: `kiri > kanan` → -1 (tidak ada); `arr[tengah].kode == kode` → `tengah`. Recursive: kode lebih kecil → `(kiri, tengah-1)`, lebih besar → `(tengah+1, kanan)`.

**18. Mengapa harus diurutkan dulu?**
Binary search membuang separuh data berdasarkan perbandingan dengan elemen tengah. Itu hanya benar jika data terurut menurut kode.

**19. Telusuri pencarian BK-004 pada BK-001..BK-005.**
Panggilan 1: kiri 0, kanan 4, tengah 2 (BK-003), BK-004 > BK-003 → kanan. Panggilan 2: kiri 3, kanan 4, tengah 3 (BK-004) → ketemu, return 3. Nilai 3 kembali ke panggilan 1, lalu ke pemanggil.

**20. Berapa kedalaman maksimum stack binary search?**
Sekitar ⌊log₂ n⌋ + 2 frame (termasuk frame yang menemukan rentang kosong). Untuk 5 data: 4 frame.

**21. Mengapa `tengah = kiri + (kanan - kiri) / 2`, bukan `(kiri + kanan) / 2`?**
Hasilnya sama, tetapi bentuk pertama menghindari *overflow* bila `kiri + kanan` sangat besar. Kebiasaan aman.

**22. Bagaimana `totalDendaRekursif` bekerja untuk n = 3?**
`total(3) = denda[2] + total(2)`, `total(2) = denda[1] + total(1)`, `total(1) = denda[0] + total(0)`, `total(0) = 0` (base case). Hasil dijumlahkan saat kembali ke atas.

**23. Apa bedanya riwayat rekursif dengan perulangan biasa?**
Hasilnya sama. Versi rekursif memproses elemen `i` lalu menyerahkan sisa `i+1..n-1` ke pemanggilan berikutnya, sesuai ketentuan F8 (fungsi rekursif pada array of struct). Kekurangannya, memakai stack O(n).

**24. Apa yang terjadi jika base case dihapus?**
Rekursi tidak berhenti; stack penuh (*stack overflow*) dan program crash, atau mengakses `arr[-1]` di luar batas.

## E. Algoritma lain

**25. Jelaskan bubble sort di `urutkanBuku`.**
Bandingkan pasangan bersebelahan; tukar jika urutan salah. Setelah tiap putaran, elemen "terbesar" berada di ujung. Jika satu putaran tanpa tukar, berhenti. Terburuk O(n²), terbaik O(n).

**26. Apa maksud "menukar record utuh"?**
`tukarBuku` menukar seluruh struct (kode, judul, penulis, stok, dst.), bukan hanya kodenya, sehingga data tidak tertukar antarbuku (diuji U60, U61).

**27. Apa fungsi `PembandingBuku`?**
Pointer ke fungsi pembanding. Satu fungsi `urutkanBuku` bisa dipakai untuk semua kriteria dengan mengirim `lebihDuluKode`, `lebihDuluJudul`, atau `lebihDuluDipinjam`.

**28. Bagaimana pencarian judul tidak peka huruf besar/kecil?**
Judul dan kata kunci sama-sama diubah ke huruf kecil dengan `hurufKecil`, lalu dicek `judul.find(kata) != string::npos`.

**29. Bagaimana menghitung selisih hari antarbulan dan tahun kabisat?**
`nomorHari` mengubah tanggal menjadi nomor urut hari (memperhitungkan jumlah hari tiap bulan dan aturan kabisat), lalu dua nomor dikurangkan. Contoh: 28/12/2026 → 04/01/2027 = 7 hari.

**30. Kapan pengembalian didenda?**
Jika lama pinjam lebih dari 7 hari. Hari ke-7 tepat waktu (U41). Pinjam 05/11, kembali 15/11 = 10 hari → terlambat 3 → Rp3.000 (U42).

**31. Jelaskan `rekap[5][12]`.**
Baris kategori, kolom bulan. Untuk setiap transaksi (sesuai filter tahun): `rekap[kategori][bulan-1]++`. Total baris/kolom/keseluruhan dihitung dengan perulangan (bersarang).

**32. Mengapa parameter ditulis `int rekap[][JML_BULAN]`?**
Kompilator perlu tahu panjang baris (jumlah kolom) untuk menghitung alamat `rekap[k][m] = awal + k*12 + m`. Jumlah baris boleh dikosongkan.

**33. Bagaimana jika dua kategori sama-sama terpopuler?**
`kategoriTerpopuler` mengembalikan indeks pertama, tetapi `tampilRekap` menampilkan semua kategori yang nilainya sama (contoh sesi: Pemrograman, Basis Data, Jaringan).

## F. Validasi, penyimpanan, pengujian

**34. Bagaimana program menangani masukan huruf pada pilihan angka?**
Semua masukan dibaca per baris dengan `getline`, lalu `keAngka` memakai `istringstream` dan menolak sisa karakter. Jika gagal, pesan `[!]` dan diminta ulang. Program tidak memakai `cin >> int` langsung sehingga `cin` tidak masuk keadaan gagal.

**35. Apa yang terjadi saat masukan berakhir (EOF / Ctrl+Z)?**
`bacaBaris` mengembalikan `false`; setiap menu keluar; `main` menyimpan data dan membebaskan memori lalu selesai normal (diuji dengan `/dev/null`).

**36. Mengapa buku yang sedang dipinjam tidak bisa dihapus, tetapi yang pernah dipinjam boleh?**
Aturan bisnis melarang menghapus buku yang masih dipinjam (ada transaksi aktif). Buku yang semua transaksinya selesai boleh dihapus; riwayat aman karena transaksi menyimpan kode dan kategori sendiri.

**37. Bagaimana nomor transaksi tetap unik setelah program dibuka ulang?**
`nomorBerikutnya` mencari nomor terbesar dari semua transaksi yang dimuat, lalu +1 (U82).

**38. Bagaimana jika berkas data rusak?**
Setiap baris dipecah dan divalidasi; baris yang salah format, duplikat, tanggal tidak sah, atau merujuk buku/anggota yang tidak ada dilewati dan dihitung (U84). `sedangPinjam` dihitung ulang dari transaksi aktif (U85).

**39. Mengapa pengujian tidak merusak data asli?**
Pengujian memakai berkas berawalan `uji_` di folder aktif dan menghapusnya setelah selesai (U86), tidak menyentuh `data/`.

**40. Apa arti exit code `uji`?**
`return gagal == 0 ? 0 : 1;` — 0 jika semua lulus, 1 jika ada yang gagal, sehingga bisa dipakai otomatis oleh skrip.

**41. Apa yang dibuktikan AddressSanitizer dan Valgrind?**
Tidak ada kebocoran, akses di luar batas array, *use after free*, atau *double free* selama 92 kasus uji dan satu sesi seluruh menu. Valgrind: jumlah alokasi = jumlah dealokasi (670 = 670).

**42. Apa kelemahan program yang kalian sadari?**
Pencarian ID/kode masih linear O(n); bubble sort lambat untuk data besar; cari kode mengubah urutan daftar; perubahan di submenu baru disimpan setelah kembali ke menu utama.
