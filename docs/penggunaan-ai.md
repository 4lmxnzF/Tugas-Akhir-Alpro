# Pernyataan Penggunaan AI dan Daftar Pustaka

## Pernyataan Kejujuran Akademik
Saya menyatakan bahwa program *Sistem Pelacak Kebiasaan Harian (Daily Habit Tracker)* pada file [src/Habit.c] beserta seluruh dokumen pendukung di dalam repositori ini merupakan hasil pekerjaan, uji coba, dan pemahaman saya sendiri, selama pengerjaan proyek, saya menggunakan bantuan AI sebatas sebagai rekan diskusi untuk rapikan kerangka dokumentasi dan mencari solusi saat menemui kendala teknis di bahasa C. seluruh baris kode telah saya tulis ulang, uji langsung di terminal, perbaiki ketika muncul kendala tampilan/input, dan saya pahami sepenuhnya alur logikanya.


## Rincian Bantuan AI yang Digunakan
Berikut adalah beberapa bagian diskusi bersama AI yang paling membantu selama proses pengerjaan proyek ini:
- *Mematangkan Ide & Pengolahan Data:* Saya berdiskusi untuk memastikan ide *Daily Habit Tracker* tidak hanya sebatas menyimpan daftar tugas biasa, sehingga ditambahkan fitur penghitung 'streak' (hari berturut-turut) dan menu evaluasi untuk menghitung persentase skor kedisiplinan harian serta akumulasi waktu positif

- *Menyelesaikan Kendala *Input Buffer* & Jeda Layar:** Saya menanyakan penyebab fungsi 'fgets()' yang sering terlewati setelah 'scanf("%d")' akibat sisa tombol *Enter* ('\n'), serta cara menahan tampilan tabel pada Menu 1 dan laporan pada Menu 6 agar tidak langsung tergeser ke atas layar terminal. Dari diskusi tersebut, saya menerapkan pembersih *buffer* 'while (getchar() != '\n');' dan fungsi 'jedaLayar()'

- *Menyusun Kerangka Dokumentasi:* Saya meminta contoh kerangka format untuk dokumen usulan masalah, *pseudocode*, skenario pengujian, dan laporan akhir agar seluruh poin penilaian di panduan tugas tercakup dengan rapih


## Sumber kode dan pustaka yang digunakan
Program ini ditulis murni menggunakan bahasa C standar tanpa memakai pustaka pihak ketiga maupun fungsi pengurutan/pencarian siap pakai seperti 'qsort()'/'bsearch()'. Berikut adalah pustaka standar dan referensi yang saya gunakan:

### 1. Pustaka Standar Bahasa C (*C Standard Library*)
- `<stdio.h>`
  Digunakan di seluruh fungsi (`main`, `tampilkanHabit`, `tambahHabit`, `checkInHabit`, `urutkanHabit`, `cariHabit`, `laporanEvaluasi`, dan `jedaLayar`) untuk menampilkan teks serta tabel ke layar (`printf`), membaca input angka maupun teks (`scanf`, `fgets`), dan membersihkan sisa karakter di *input buffer* (`getchar`).

- `<string.h>`
  -> Fungsi **`strcspn()`** digunakan pada `tambahHabit()` dan `cariHabit()` untuk menghapus karakter *newline* (`\n`) di akhir teks yang dibaca oleh `fgets()`.
  -> Fungsi **`strstr()`** digunakan pada fungsi `cariHabit()` untuk mencocokkan potongan kata kunci yang diketik pengguna dengan nama kebiasaan di dalam array pada algoritma *Linear Search*.

### 2. Referensi Video Tutorial & Modul Belajar
- Video YouTube *"To-do list app in C tutorial"* ([https://youtube.com/watch?v=AvVzfpQAQuE](https://youtube.com/watch?v=AvVzfpQAQuE)):
  Dijadikan referensi untuk memahami konsep dasar pengelompokan data tugas menggunakan 'typedef struct', penyusunan struktur menu berulang memakai perulangan 'while' dan 'switch-case', serta teknik pembacaan string menggunakan 'fgets()', penghapusan karakter '\n' dengan 'strcspn()', dan pembersihan *buffer* dengan 'getchar()'

- Video YouTube *"Let's Build a Todo list application using C"* ([https://youtube.com/watch?v=rWZpX0jWw0I](https://youtube.com/watch?v=rWZpX0jWw0I)):
  Dijadikan referensi tambahan untuk memahami alur kerja menu interaktif berbasis konsol, validasi input angka menggunakan 'scanf()' agar tidak terjadi *infinite loop* saat pengguna salah memasukkan huruf, serta logika penandaan status selesai (*mark completed*) yang kemudian diadaptasi menjadi fitur *check-in* harian dan penghitung *streak*

- **Materi & Modul Perkuliahan Dasar Pemrograman:**
  Digunakan sebagai acuan utama dalam menyusun penyimpanan array statis ('struct Habit daftarHabit[30]') serta mengimplementasikan algoritma pengurutan (**Selection Sort**) dan pencarian (**Linear Search**) dengan manual