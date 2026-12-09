# To-Do List Kebiasaan Harian (Daily Habit Tracker)


Proyek ini adalah program berbasis terminal yang ditulis menggunakan bahasa C untuk membantu membangun dan menjaga konsistensi kebiasaan baik sehari-hari. ide program ini berangkat dari masalah sederhana yang sering dialami mahasiswa/individu: berniat rutin berolahraga, membaca buku, atau minum air putih yang cukup, tetapi sering terlewat di tengah jadwal kuliah karena tidak ada catatan pemantauan progres harian (streak)

dengan aplikasi ini, pengguna bisa mencatat daftar kebiasaan harian lengkap dengan target durasinya, melakukan (check-in) setiap kali selesai mengerjakannya, melihat urutan prioritas rutinitas, mencari kebiasaan tertentu, hingga memantau skor kedisiplinan harian.


## Struktur folder repository
supaya keliatan rapi dan gampang diperiksa, seluruh file proyek dibagi ke dalam susunan folder berikut:

- `src/Habit.c` = kode sumber utama program dalam bahasa C.
- `docs/usulan-masalah.md`= dokumen latar belakang masalah, observasi pengguna, dan batasan program (Tahap 1).
- `docs/rancangan.md` = rancangan struktur data, pembagian fungsi, *flowchart*, dan *pseudocode* algoritma (Tahap 2).
- `docs/pengujian.md` = skenario dan hasil uji coba (*testing*) fitur serta validasi input.
- `docs/laporan-akhir.md` = ringkasan hasil pengerjaan, kendala yang ditemui, dan rencana pengembangan (Tahap 3).
- `docs/penggunaan-ai.md` = pernyataan kejujuran akademik, rincian bantuan AI, dan daftar pustaka yang dipakai.
- `README.md` = penjelasan ringkas proyek, cara menjalankan program, dan tautan video demo.


## Fitur utama dan teknis program
dengan program ini berjalan sepenuhnya di terminal secara luring (*offline*) tanpa tampilan grafis maupun database eksternal, dengan spesifikasi teknis sebagai berikut:

- Penyimpanan data: menggunakan *array of struct* (`struct Habit`) berkapasitas 30 kebiasaan. Saat program pertama kali dijalankan, 5 data kebiasaan contoh otomatis dimuat agar seluruh fitur bisa langsung dicoba.

- Struktur modular: logika program dipecah ke dalam 8 fungsi terpisah di luar `main()`, mulai dari menampilkan tabel, menambah kebiasaan, *check-in*, pengurutan, pencarian, hingga laporan evaluasi.

- Pengurutan manual (*Selection Sort*): Pengguna dapat mengurutkan daftar kebiasaan berdasarkan tingkat konsistensi (*streak* terbanyak) atau durasi tercepat (menit terkecil) agar mudah memilih rutinitas yang ingin dikerjakan lebih dulu.

- Pencarian manual (*Linear Search*): pengguna bisa mencari kebiasaan tertentu cukup dengan mengetikkan potongan kata kuncinya.

- Laporan dana evaluasi harian: program menghitung otomatis persentase skor kedisiplinan hari ini, total waktu positif yang terkumpul dalam menit, kebiasaan dengan rekor *streak* tertinggi, serta daftar pengingat kebiasaan yang belum dikerjakan hari ini.

- Validasi input: dilengkapi pengecekan agar program tidak *error* saat pengguna salah memasukkan huruf pada menu angka, menolak durasi bernilai nol/negatif, serta mencegah *check-in* ganda pada kebiasaan yang sudah selesai hari ini.


## Cara kompilasi dan menjalankan program
pastikan *compiler* bahasa C seperti **GCC** atau **MinGW** sudah terpasang di perangkat kamu.

1.) Buka terminal, lalu masuk ke folder `src`:
   ```bash
   cd src
   ```

2.) Kompilasi file kode sumbernya:
   ```bash
   gcc -Wall Habit.c -o Habit
   ```

3.) Jalankan program yang sudah dikompilasi:
   - *Jika memakai Windows (CMD / PowerShell / Terminal VS Code):*
     ```bash
     Habit.exe
     ```
   - *Jika memakai Linux atau macOS:*
     ```bash
     ./Habit
     ```


## Video demonstrasi dan penjelasan kode
- Tautan Video: https://youtube.com/watch?v=h8__G6QEwbs&si=C7dYmwI8RXS5jS1H
- Durasi Video: 4:25
