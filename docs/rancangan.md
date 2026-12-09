# DOKUMEN RANCANGAN PROGRAM
**Judul Program:** Sistem Pelacak Kebiasaan Harian (Daily Habit Tracker)
**File Kode Sumber:** src/Habit.c 

## 1.) Rancangan struktur data (struct Habit)
Program menggunakan array of struct bernama daftarHabit berkapasitas 30 elemen  untuk menyimpan entitas kebiasaan harian pengguna:

| Nama atribut | Tipe data | Keterangan/Rentang nilai valid |
| :--- | :--- | :--- |
|id| int | Nomor identitas unik kebiasaan (otomatis bertambah mulai dari 1) |
|nama| char[40] | Nama atau deskripsi kebiasaan (contoh: "Olahraga Pagi") |
|kategori| char[20] | Kelompok kebiasaan (Kesehatan, Produktivitas, atau Mental) |
|targetMenit| int | Target durasi pengerjaan per hari dalam satuan menit (> 0) |
|streak| int | Jumlah hari berturut-turut kebiasaan berhasil dilakukan (>= 0) |
|statusHariIni| int | Status pengerjaan hari berjalan (0 = Belum, 1 = Selesai) |

## 2.) Daftar fungsi dan pembagian tanggung jawab
Program dipecah menjadi 8 fungsi modular di luar fungsi utama main() (memenuhi syarat minimal 4 fungsi) agar alur logika terstruktur dan mudah diuji:

- *muatDataContoh(daftar, &jumlah)*: Mengisi 5 data kebiasaan bawaan ke dalam array saat program pertama kali dijalankan agar seluruh fitur dapat langsung didemonstrasikan.
-  *tampilkanHabit(daftar, jumlah, berhenti)*: Menampilkan seluruh daftar kebiasaan dalam bentuk tabel terformat di terminal, dilengkapi pengecekan jika array kosong serta opsi jeda layar.
- *tambahHabit(daftar, &jumlah)*: Menerima input kebiasaan baru dari pengguna dengan validasi kapasitas maksimum (30 item) dan validasi durasi target (> 0 menit).
- *checkInHabit(daftar, jumlah)*: Mencari kebiasaan berdasarkan id, mengubah statusHariIni menjadi 1, serta menambah nilai streak sebanyak +1 (dilengkapi pencegahan check-in ganda).
- *urutkanHabit(daftar, jumlah)*: Mengurutkan isi array secara manual menggunakan algoritma *Selection Sort* berdasarkan pilihan kriteria pengguna (Streak tertinggi atau Target durasi tercepat).
- *cariHabit(daftar, jumlah)*: Mencari kebiasaan berdasarkan potongan kata kunci pada atribut nama secara manual menggunakan algoritma *Linear Search (strstr)*.
- *laporanEvaluasi(daftar, jumlah)*: Mengolah data seluruh kebiasaan untuk menghitung skor persentase kedisiplinan hari ini, total waktu positif (menit), kebiasaan dengan streak tertinggi, serta daftar kebiasaan yang belum dikerjakan hari ini.
- *jedaLayar()*: Menahan tampilan tabel/laporan di terminal dengan konfirmasi input (Ketik 0 lalu Enter) agar hasil tetap terbaca jelas di jendela terminal sebelum kembali ke menu utama.

## 3. Diagram Alur (Flowchart) Program Utama
```text
                       ( MULAI )
                           |
                           v
      +-----------------------------------------+
      | Inisialisasi array daftarHabit[30]      |
      | dan panggil fungsi muatDataContoh()       |
      +-----------------------------------------+
                           |
                           v
   +--> [ Tampilkan Menu Utama (0 - 6) & Baca pilihan ] <---+
   |                       |                                |
   |                       v                                |
   |           /-----------------------\                    |
   |  Tidak   /   Input pilihan valid   \                   |
   +---------<    (angka 0 sampai 6)?    >                  |
  (Pesan      \                         /                   |
   Error)      \-----------------------/                    |
                           | Ya                             |
                           v                                |
               /-----------------------\                    |
              /                         \                   |
             <    pilihan == 0 (Keluar)? >---- Ya ----+     |
              \                         /             |     |
               \-----------------------/              |     |
                           | Tidak                    |     |
                           v                          |     |
      +-----------------------------------------+     |     |
      | Jalankan Fungsi Sesuai Pilihan Menu:    |     |     |
      | 1: tampilkanHabit() + jedaLayar()       |     |     |
      | 2: tambahHabit()                        |     |     |
      | 3: checkInHabit()                       |     |     |
      | 4: urutkanHabit()  [Selection Sort]     |     |     |
      | 5: cariHabit()     [Linear Search]      |     |     |
      | 6: laporanEvaluasi() + jedaLayar()      |     |     |
      +-----------------------------------------+     |     |
                           |                          |     |
                           +--------------------------+     |
                                                            v
                                                       ( SELESAI )
```

## 4. Pseudocode Algoritma Utama

### A. Pseudocode Sorting Manual (urutkanHabit — Selection Sort)
```text
PROSEDUR urutkanHabit(daftar[], jumlah)
    JIKA jumlah < 2 MAKA
        TAMPILKAN "Data terlalu sedikit"
        KEMBALI
    AKHIR JIKA

    TAMPILKAN pilihan kriteria (1 = Streak Tertinggi, 2 = Target Durasi Tercepat)
    BACA pilih

    JIKA pilih != 1 DAN pilih != 2 MAKA
        TAMPILKAN "Pilihan tidak valid"
        KEMBALI
    AKHIR JIKA

    UNTUK i <- 0 SAMPAI jumlah - 2 LAKUKAN
        idx <- i
        UNTUK j <- i + 1 SAMPAI jumlah - 1 LAKUKAN
            JIKA (pilih == 1 DAN daftar[j].streak > daftar[idx].streak) ATAU
                 (pilih == 2 DAN daftar[j].targetMenit < daftar[idx].targetMenit) MAKA
                idx <- j
            AKHIR JIKA
        AKHIR UNTUK

        JIKA idx != i MAKA
            temp <- daftar[i]
            daftar[i] <- daftar[idx]
            daftar[idx] <- temp
        AKHIR JIKA
    AKHIR UNTUK

    TAMPILKAN "Berhasil diurutkan!"
    PANGGIL tampilkanHabit(daftar, jumlah, 1)
AKHIR PROSEDUR
```

### B. Pseudocode Searching Manual (cariHabit — Linear Search)
```text
PROSEDUR cariHabit(daftar[], jumlah)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Daftar kosong"
        KEMBALI
    AKHIR JIKA

    BACA kunci
    ada <- 0

    UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
        JIKA kunci TERDAPAT DI DALAM daftar[i].nama MAKA
            TAMPILKAN id, nama, kategori, targetMenit, streak, dan statusHariIni
            ada <- ada + 1
        AKHIR JIKA
    AKHIR UNTUK

    JIKA ada == 0 MAKA
        TAMPILKAN "Tidak ditemukan"
    AKHIR JIKA

    PANGGIL jedaLayar()
AKHIR PROSEDUR
```

### C. Pseudocode Check-in & Pembaruan Streak (checkInHabit)
```text
PROSEDUR checkInHabit(daftar[], jumlah)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Daftar kosong"
        KEMBALI
    AKHIR JIKA

    PANGGIL tampilkanHabit(daftar, jumlah, 0)
    BACA idCari
    ketemu <- 0

    UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
        JIKA daftar[i].id == idCari MAKA
            ketemu <- 1
            JIKA daftar[i].statusHariIni == 1 MAKA
                TAMPILKAN "Kebiasaan sudah selesai hari ini"
            SELAIN ITU
                daftar[i].statusHariIni <- 1
                daftar[i].streak <- daftar[i].streak + 1
                TAMPILKAN "Selesai! Streak bertambah +1"
            AKHIR JIKA
            HENTIKAN PERULANGAN
        AKHIR JIKA
    AKHIR UNTUK

    JIKA ketemu == 0 MAKA
        TAMPILKAN "ID tidak ditemukan"
    AKHIR JIKA
AKHIR PROSEDUR
```

### D. Pseudocode Pengolahan Data Bermakna (laporanEvaluasi)
```text
PROSEDUR laporanEvaluasi(daftar[], jumlah)
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Belum ada data"
        PANGGIL jedaLayar()
        KEMBALI
    AKHIR JIKA

    selesai <- 0
    totalMenit <- 0
    idxTop <- 0

    UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
        JIKA daftar[i].statusHariIni == 1 MAKA
            selesai <- selesai + 1
            totalMenit <- totalMenit + daftar[i].targetMenit
        AKHIR JIKA

        JIKA daftar[i].streak > daftar[idxTop].streak MAKA
            idxTop <- i
        AKHIR JIKA
    AKHIR UNTUK

    persen <- (selesai / jumlah) * 100
    TAMPILKAN selesai, jumlah, persen, totalMenit, dan daftar[idxTop]
    TAMPILKAN daftar kebiasaan dengan statusHariIni == 0
    PANGGIL jedaLayar()
AKHIR PROSEDUR
```

## 5. Catatan Kendala dan Upaya Perbaikan (Progres Pengerjaan)
1. **Kendala Tampilan Menu 1 dan Menu 6 Langsung Tergeser ke Atas Layar:**
   - Masalah: Karena Menu 1 (tampilkanHabit) dan Menu 6 (laporanEvaluasi) tidak meminta input lanjutan setelah mencetak hasil, menu utama langsung muncul kembali dan mendorong output tabel/laporan keluar dari jendela terminal berukuran kecil.
   - Perbaikan: Menambahkan fungsi jedaLayar() yang meminta konfirmasi input (Ketik 0 lalu Enter untuk kembali ke menu) sehingga tampilan hasil tetap tertahan dan mudah dibaca pengguna.
2. **Kendala *Buffer Input antara scanf() dan fgets():**
   - Masalah: Karakter newline (\n) yang tertinggal di input buffer setelah membaca angka dengan scanf("%d") menyebabkan fgets() pada input nama kebiasaan dan kata kunci pencarian terlewati.
   - Perbaikan: Menambahkan pembersih buffer while (getchar() != '\n'); setiap kali selesai membaca angka dengan scanf() serta menghapus karakter \n dengan strcspn().
3. **Kendala *Check-in Ganda & Input Menu Non-Angka:**
   - Masalah: Pengguna dapat melakukan check-in lebih dari sekali pada hari yang sama sehingga streak bertambah tidak wajar, serta input huruf pada prompt menu memicu infinite loop.