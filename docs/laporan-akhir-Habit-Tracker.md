# Laporan Akhir Proyek Program Terminal dengan Bahasa C
**Judul Program:** To-Do List Kebiasaan Harian (*Daily Habit Tracker*)


## 1. Ringkasan Masalah dan Solusi
Mahasiswa/siswa dan individu sering kesulitan mempertahankan kebiasaan positif harian(seperti olahraga ringan, membaca buku, dan minum air putih) karena jadwal yang padat serta tidak adanya alat pantau progres yang terukur. Mengandalkan ingatan atau kalender fisik membuat pengguna sulit melihat tingkat konsistensi (*streak*) maupun mengevaluasi kebiasaan yang paling sering terlewat.

Program **Daily Habit Tracker** (src/Habit.c) dirancang sebagai aplikasi berbasis terminal (*CLI*) dalam bahasa C untuk membantu pengguna:
- Mencatat daftar kebiasaan harian lengkap dengan kategori dan target durasi (menit).
- Melakukan *check-in* harian untuk menandai kebiasaan selesai sekaligus menambah jumlah *streak*.
- Mengurutkan daftar kebiasaan berdasarkan konsistensi (*streak*) tertinggi atau durasi tercepat menggunakan algoritma *Selection Sort*.
- Mencari kebiasaan tertentu berdasarkan potongan kata kunci menggunakan algoritma *Linear Search*.
- Melihat *laporan evaluasi harian* berupa skor persentase kedisiplinan, akumulasi waktu produktif (menit), rekor kebiasaan paling konsisten, dan daftar kebiasaan yang belum dikerjakan.


## 2. Skenario dan hasil pengujian (*testing*)
Program telah dikompilasi menggunakan GCC (`gcc -Wall Habit.c -o Habit`) tanpa error maupun warning, dan diuji pada skenario berikut:

| No | Skenario Pengujian | Input / Langkah Uji | Keluaran yang Diharapkan | Hasil Uji |
| :--- | :--- | :--- | :--- | :--- |
|1| Menampilkan data contoh bawaan | Jalankan program, pilih Menu `1` | Menampilkan tabel berisi 5 kebiasaan contoh beserta status `[v] Selesai`/`[ ] Belum` | **Berhasil** |
|2| Menambah kebiasaan baru (valid) | Pilih Menu `2`, isi nama *"Meditasi Malam"*, kategori *"Mental"*, durasi `15` | Kebiasaan tersimpan dengan `ID = 6`, `Streak = 0`, status `[ ] Belum` | **Berhasil** |
|3| Validasi target durasi tidak valid | Pilih Menu `2`, masukkan durasi `0` lalu `-5` | Menampilkan pesan `[!] Target durasi harus lebih dari 0 menit` dan meminta input ulang | **Berhasil** |
|4| *Check-in* harian & pencegahan *check-in* ganda | Pilih Menu `3`, masukkan `ID = 2` (Belum), lalu ulangi Menu `3` dengan `ID = 2` | Pertama: status jadi `[v] Selesai` & `streak` naik `3 -> 4`. Kedua: ditolak dengan pesan sudah di-*check-in* | **Berhasil** |
|5| Pengurutan manual (*Selection Sort*) | Pilih Menu `4`, pilih opsi `1` (*Streak Tertinggi*) | Tabel terurut menurun dari `streak` terbesar (`12 hari`) ke terkecil (`0 hari`) | **Berhasil** |
|6| Pencarian manual (*Linear Search*) | Pilih Menu `5`, cari `"Coding"` lalu uji kata yang tidak ada `"Berenang"` | `"Coding"` menampilkan `[ID 4] Latihan Coding Mandiri`; `"Berenang"` menampilkan pesan tidak ditemukan | **Berhasil** |
|7| Evaluasi laporan & validasi input salah | Pilih Menu `6`; lalu masukkan huruf `"abc"` dan angka `9` pada prompt menu | Menu `6` menampilkan skor disiplin (%), total menit, *streak* tertinggi, & daftar belum selesai; input salah ditangani tanpa *infinite loop* | **Berhasil** |


## 3. Catatan proses pengerjaan (kendala dan solusi)
1. **Penanganan *Buffer* Input (`scanf` vs `fgets`):** Pada pengujian awal, pembacaan teks nama kebiasaan menggunakan `fgets()` terlewati karena karakter *newline* (`\n`) tertinggal setelah `scanf("%d")`. Masalah ini diselesaikan dengan menambahkan `while (getchar() != '\n');` setelah membaca input angka.
2. **Pencegahan *Check-in* Ganda:** Agar pengguna tidak memanipulasi jumlah *streak* dengan melakukan *check-in* berkali-kali pada hari yang sama, ditambahkan validasi kondisi `if (daftar[i].statusHariIni == 1)` di dalam fungsi `checkInHabit()`.
3. **Pencegahan *Infinite Loop* pada Menu:** Menambahkan pengecekan nilai kembalian `if (scanf("%d", &pilihan) != 1)` agar program tetap aman apabila pengguna tidak sengaja memasukkan karakter huruf.


## 4. Batasan dan rencana pengembangan lanjutan
* **Batasan:** Penyimpanan data masih bersifat sementara di memori utama (*array of struct*) dengan kapasitas maksimal 30 kebiasaan, sehingga perubahan selama sesi program tidak tersimpan permanen saat aplikasi ditutup.
* **Pengembangan Lanjutan:** Menambahkan penyimpanan data ke file eksternal (`habit_data.txt`) menggunakan `fopen()`, `fprintf()`, dan `fscanf()`, serta pencatatan tanggal otomatis menggunakan pustaka `<time.h>` untuk mereset status harian secara otomatis.
*

