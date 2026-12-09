# Usulan Masalah Program Terminal Dengan Bahasa C
**Judul program:** Sistem pelacak kebiasaan harian (*Daily Habit Tracker*)

---  ---

## 1.) Untuk unsur konteks dan pengguna:
- **Lingkungan:** Lingkungan di perkuliahan dan juga tempat tinggal di kos, dirumah dan dimana pun  dalam kegiatan mahasiswa sehari hari
- **Calon pengguna:** Pengguna boleh oleh siapa aja seperti mahasiswa/siswa atau individu yang ingin membangun dan menjaga konsistensi rutinnitas positif seperti olahraga pagi hari, membaca buku/jurnal, belajar, latihan coding, dan lain- lain


## 2.) Unsur masalah dan cara penanganan saat ini:
- **masalah yang terjadi:** Membangun kebiasaan positif sering gagal di tengah jalan karena rutinitas gampang terlewat saat jadwal padat serta tidak adanya catatan pemantauan konsistensi harian(*streak*), akibatnya membuat rasa semangat menjaga kebiasaan nya menurun sebab progres harian tidak terukur dengan jelas
- **Cara penanganan saat ini:** Pengguna umunnya hanya/cuman mengandalkan ingatan atau manandai kalender dinding secara manual. cara ini kurang efektif karena tidak mencatat target durasi per kebiasaannya, sulit mengurutkan rutinitas yang mana yang paling singkat untuk dikerjakan


## 3.) Unsur bukti tahap (Observasi dan percakapan singkat):
- **Pengamatan dan percakapan:** Berdasarkan observasi dan obrolan singkat dengan dua rekan mahasiswa (mahasiswa A dan mahasiswa B), keduanya berniat rutin olahraga ringan 10-15 menit dan belajar codingan setiap hari, namun keduannya mengaku sering berhenti setelah 3-5 hari karena tidak memiliki daftar panatauan harian dan tidak melihat catatan jumlah hari berturut-turut (streak) yang memotivasi mereka dalam konsistensi


## 4.) Unsur solusi dan manfaat program:
- **Solusi yang ditawarkan:** Membuat program berbasis terminal tanpa menggunakan bahasa C (Daily Habit Tracker) untuk mencatat daftar kebiasaan harian, melakukan check-in selesai setiap hari, serta menghitung jumlah hari berturut-turut (streak)
- **Manfaat & Informasi yang Dihasilkan:** Program mengolah catatan kebiasaan menjadi *laporan evaluasi harian* berisi persentase skor kedisiplinan hari ini, total waktu positif yang berhasil dikumpulkan (dalam menit), kebiasaan paling konsisten (streak tertinggi), serta daftar pengingat kebiasaan yang belum dilakukan hari ini


## 5.) Unsur batasan program:
- Program berjalan secara luring (offline) di terminal tanpa tampilan grafis (GUI), koneksi internet, maupun basis data eksternal
- Data disimpan sementara di memori utama (array of struct) dengan kapasitas maksimal *30 kebiasaan* per sesi, dilengkapi *5 data kebiasaan contoh* bawaan
- Pembaruan status selesai (check-in) dan penambahan streak dilakukan secara manual oleh pengguna dalam satu sesi program (tanpa reset tanggal otomatis dari jam sistem)


## 6.) Unsur rencana strukur data, *sorting* dan *searching*:
- **Rencana Data (struct Habit):** Menyimpan atribut id (nomor identitas), nama (nama kebiasaan), kategori (Kesehatan/Produktivitas/Mental), targetMenit (durasi target harian dalam menit), streak (jumlah hari berturut-turut dilakukan), dan statusHariIni (0 = Belum, 1 = Selesai)
- **Rencana Sorting (Pengurutan Manual):** Menggunakan algoritma *Selection Sort* yang ditulis sendiri untuk mengurutkan daftar kebiasaan berdasarkan konsistensi (*streak*) tertinggi atau target durasi tercepat (menit terkecil)
- **Rencana Searching (Pencarian Manual):** Menggunakan algoritma *Linear Search* yang ditulis sendiri menggunakan strstr() untuk mencari kebiasaan tertentu berdasarkan potongan kata kunci nama kebiasaan