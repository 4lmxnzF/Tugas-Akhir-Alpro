# Catatan Proses Pengerjaan Proyek (Daily Habit Tracker)

Dokumen ini berisi catatan perjalanan pengerjaan proyek mulai dari perumusan ide, penyusunan struktur kode dalam bahasa C, kendala teknis yang ditemui saat uji coba, hingga langkah-langkah perbaikannya.


## Tahap 1: perumusan ide dan analisis masalah
Waktu itu saya awalnya mencari ide program terminal yang dekat dengan keseharian mahasiswa/individu dan tidak sekadar kalkulator atau daftar belanja biasa. Dari obrolan singkat dengan dua rekan mahasiswa, muncul masalah yang cukup umum: keinginan untuk rutin berolahraga ringan, membaca buku, atau minum air putih yang cukup setiap hari, tetapi sering berhenti di tengah jalan karena lupa dan tidak terlihat progres konsistensinya.
Dari situlah saya merancang konsep (Daily Habit Tracker) menggunakan bahasa C supaya program benar-benar bermanfaat dan bukan sekedar menyimpan lalu menampilkan data kembali, saya menambahkan atribut 'streak'(penghitung hari berturut-turut) dan 'statusHariIni', serta membuat fitur *Laporan dan Evaluasi Harian* untuk menghitung skor kedisiplinan dalam persen dan total menit produktif.


## Tahap 2: perancangan struktur data dan modularitas
sebelum menulis kode lengkap, saya memecah alur program ke dalam "flowchart" dan 'pseudocode' terlebih dahulu agar logikanya tidak menumpuk di dalam fungsi 'main()'.

- **Struktur Data:** Saya membuat 'struct Habit' berisi 'id', 'nama', 'kategori', 'targetMenit', 'streak', dan 'statusHariIni' dengan kapasitas array 30 data, serta menyiapkan 5 data contoh otomatis melalui 'muatDataContoh()' agar fitur bisa langsung diuji tanpa perlu mengetik data dari nol setiap kali program dibuka.

- **Pemisahan Fungsi:** Program dibagi menjadi 8 fungsi terpisah di luar 'main()' agar setiap fitur punya tanggung jawab yang jelas dan mudah dilacak jika terjadi kesalahan.

- **Algoritma Manual:** Sesuai aturan tugas yang melarang penggunaan 'qsort()'/'bsearch()', saya menulis algoritma **Selection Sort** di fungsi 'urutkanHabit()' (dengan dua opsi urutan: *streak* terbanyak atau durasi tercepat) dan **Linear Search** di fungsi 'cariHabit()' menggunakan 'strstr()'


## Tahap 3: Kendala Teknis & Upaya Perbaikan (*Debugging*)
masa proses menulis kode dan mengujinya di terminal, ada beberapa kendala nyata yang sempat muncul dan berhasil diperbaiki:

### 1. Input Teks ('fgets') Terlewati Setelah Membaca Angka ('scanf')
- **Kendala:** Saat menguji menu **Tambah Kebiasaan Baru**, program langsung melewati pertanyaan 'nama Kebiasaan:' dan melompat ke 'Kategori:'. Hal ini terjadi karena karakter tombol *Enter* ('\n') dari input pilihan menu sebelumnya ('scanf("%d")') masih tertinggal di (input buffer).

- **Perbaikan:** Saya menambahkan pembersih (buffer) 'while (getchar() != '\n');' setiap kali selesai membaca input angka menggunakan 'scanf()', serta memakai 'strcspn(str, "\n")' untuk membuang karakter *newline* di akhir string.

### 2. Tampilan Tabel Menu 1 dan Laporan Menu 6 Langsung Tergeser ke Atas
- **Kendala:** Ketika memilih **Menu 1 (Lihat Daftar Kebiasaan)** atau **Menu 6 (Laporan & Evaluasi)**, program langsung mencetak ulang daftar menu utama tepat di bawahnya. Pada jendela terminal berukuran kecil, hasil tabel dan laporan langsung terdorong keluar layar ke atas sehingga terlihat seperti tidak muncul.
- **Perbaikan:** Saya membuat fungsi bantuan 'jedaLayar()' yang meminta konfirmasi 'Ketik 0 lalu Enter untuk kembali ke menu:' di akhir tampilan Menu 1, Menu 4, Menu 5, dan Menu 6. Dengan begitu, layar berhenti sejenak sehingga hasil bisa dibaca dengan jelas sebelum kembali ke menu utama.

### 3. Kendala Jalur Eksekusi di Panel *Output* Editor
- **Kendala:** Saat pertama kali menjalankan program lewat tombol pintas di editor kode, input angka yang diketik pada prompt 'Pilih (0-6):' tidak masuk ke program saat menekan *Enter* karena panel yang terbuka adalah tab *Output* yang bersifat *read-only*.
- **Perbaikan:** Mengubah pengaturan agar program berjalan langsung di tab **Terminal** interaktif dan mengompilasinya secara manual menggunakan perintah "gcc -Wall daily_habit.c -o daily_habit"

### 4. Pencegahan *Check-in* Ganda dan *Infinite Loop* Menu
- **Kendala:** Pada versi awal, pengguna bisa melakukan *check-in* berkali-kali pada kebiasaan yang sama di hari yang sama sehingga nilai 'streak' bertambah tidak wajar. Selain itu, jika tidak sengaja mengetik huruf pada pilihan menu, perulangan 'while' berjalan tanpa henti (infinite loop).
- **Perbaikan:** Menambahkan pengecekan kondisi 'if (daftar[i].statusHariIni == 1)' di fungsi 'checkInHabit()' untuk menolak *check-in* ulang, serta memeriksa nilai kembalian 'if (scanf("%d", &pilihan) != 1)' di 'main()' agar input non-angka ditangani dengan aman.


## Kesimpulan Proses
Melalui pengerjaan proyek ini, saya belajar bagaimana mengubah masalah kebiasaan sehari-hari menjadi struktur data dan algoritma yang terintegrasi, terutama dalam mengelola (input buffer) di bahasa C, merancang validasi agar program tahan terhadap input yang salah, serta menguji setiap skenario fitur secara sistematis.