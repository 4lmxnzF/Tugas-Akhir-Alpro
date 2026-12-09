# Dokumen Pengujian Program (Testing)
*Judul Program:* Sistem Pelacak Kebiasaan Harian (Daily Habit Tracker)
*File Kode Sumber:* src/Habit.c 

## 1. Lingkungan dan Perintah Kompilasi
- **Bahasa Pemrograman:** C (Standar C11)
- **Compiler:** GCC (MinGW)
- **Perintah Kompilasi:** 
```bash
  gcc -Wall Habit.c -o Habit
  ```
- **Hasil kompilasi:** Berhasil dikompilasi tanpa *error*

## 2.) Tabel Skenario dan Hasil Pengujian Fungsional
Pengujian dilakukan terhadap seluruh fitur utama, yaitu dengan algoritma sorting dan searching manual, pengolahan data evaluasi, serta validasi input pengguna:

| No | Kategori Uji | Skenario Pengujian | Input yang Diberikan | Output yang Diharapkan | Output Aktual | Status |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |

|*1*| **Data Awal & Tampil Data** | Memuat 5 data kebiasaan contoh dan menampilkannya dalam tabel | Jalankan program -> Pilih Menu 1 -> Ketik 0 lalu Enter | Menampilkan tabel 5 kebiasaan bawaan (ID 1 s.d. 5) beserta status Selesai/Belum, lalu berhenti di Ketik 0 lalu Enter untuk kembali ke menu: | Tabel 5 data contoh tampil rapi dan kembali ke menu utama setelah ketik 0 |*LULUS*|

|*2*| **Tambah Data (Valid)** | Menambahkan kebiasaan harian baru dengan input yang sesuai | Pilih Menu 2 -> Nama: Meditasi Malam -> Kategori: Mental -> Durasi: 15 | Muncul pesan [+] Kebiasaan berhasil ditambahkan!, data tersimpan dengan ID = 6, Streak = 0, status Belum | Data ke-6 berhasil masuk ke dalam tabel dengan atribut yang sesuai |*LULUS*|

|*3*| **Validasi Input Durasi** | Memasukkan target durasi tidak valid (<= 0 atau huruf) | Pilih Menu 2 -> Durasi: 0, lalu -10, lalu 20 | Program menolak input 0 dan -10 dengan pesan [!] Durasi harus lebih dari 0. hingga diberi angka 20 | Validasi berjalan sesuai harapan dan meminta input ulang |*LULUS*|

|*4*| **Check-in & Validasi Ganda** | Menandai kebiasaan selesai hari ini dan mencoba check-in ulang pada ID yang sama | Pilih Menu 3 -> Masukkan ID = 2 (Baca Buku), lalu ulangi Menu 3 -> Masukkan ID = 2 | *Uji 1:* Status berubah Selesai dan Streak naik dari 3 hr menjadi 4 hr.<br>*Uji 2:* Ditolak dengan pesan [!] 'Baca Buku' sudah selesai hari ini. | Status dan streak terbarui pada percobaan pertama, serta ditolak pada percobaan kedua |*LULUS*|

|*5*| **Validasi ID Tidak Ada** | Melakukan check-in dengan nomor ID yang tidak terdaftar | Pilih Menu 3 -> Masukkan ID = 99 | Menampilkan pesan [!] ID 99 tidak ditemukan. tanpa mengubah data | Pesan peringatan muncul dan program kembali ke menu utama |*LULUS*|

|*6*| **Sorting Manual (Selection Sort)** | Mengurutkan daftar kebiasaan berdasarkan *Streak Tertinggi dan Target Durasi Tercepat | Pilih Menu 4 -> Pilih 1 (Streak Tertinggi) -> Ketik 0.<br>Ulangi Menu 4 -> Pilih 2 (Durasi Tercepat) -> Ketik 0 | *Opsi 1:* Urut menurun dari 12 hr ke 0 hr.<br>*Opsi 2:* Urut menaik dari 10 mnt ke 45 mnt | Urutan tabel berubah akurat sesuai algoritma Selection Sort |*LULUS*|

|*7*| **Searching Manual (Linear Search)** | Mencari kebiasaan dengan kata kunci yang ada dan kata kunci yang tidak ada | Pilih Menu 5 -> Kata kunci: Coding -> Ketik 0.<br>Ulangi Menu 5 -> Kata kunci: Berenang -> Ketik 0 | *Coding:* Menampilkan [ID 4] Latihan Coding.<br>Berenang:* Menampilkan [!] Tidak ditemukan. | Hasil pencarian sesuai dengan algoritma Linear Search (strstr) |*LULUS*|

|*8*| **Pengolahan Data (Evaluasi)** | Menampilkan laporan skor kedisiplinan dan pengingat kebiasaan belum selesai | Pilih Menu 6 -> Ketik 0 lalu Enter | Menampilkan jumlah selesai, persentase disiplin (%), akumulasi menit positif, streak tertinggi, dan daftar kebiasaan berstatus Belum | Seluruh perhitungan statistik dan daftar pengingat tampil akurat |*LULUS*|

|*9*| **Validasi Menu Utama & Keluar** | Memasukkan karakter huruf, angka di luar rentang (0-6), dan memilih keluar (0) | Input menu: abc, lalu 9, lalu 0 | abc ditolak dengan [!] Masukkan angka 0-6.; 9 ditolak dengan [!] Pilihan salah (0-6).; 0 mengakhiri program | Tidak terjadi infinite loop dan program berhenti bersih saat input 0 |*LULUS*|