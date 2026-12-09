#include <stdio.h>
#include <string.h>

#define Maks_habit 30

typedef struct {
    int id;
    char nama[40];
    char kategori[20];
    int targetMenit;
    int streak;
    int statusHariIni; // 0: Belum, 1: Selesai
} Habit;

void muatDataContoh(Habit daftar[], int *jumlah);
void tampilkanHabit(Habit daftar[], int jumlah, int berhenti);
void tambahHabit(Habit daftar[], int *jumlah);
void checkInHabit(Habit daftar[], int jumlah);
void urutkanHabit(Habit daftar[], int jumlah);
void cariHabit(Habit daftar[], int jumlah);
void laporanEvaluasi(Habit daftar[], int jumlah);
void jedaLayar();

int main() {
    Habit daftarHabit[Maks_habit];
    int jumlahHabit = 0;
    int pilihan = -1;

    muatDataContoh(daftarHabit, &jumlahHabit);

    while (pilihan != 0) {
        printf("\n=== DAILY HABIT TRACKER ===\n");
        printf("1. Lihat Daftar Kebiasaan\n");
        printf("2. Tambah Kebiasaan Baru\n");
        printf("3. Check-in Selesai Hari Ini\n");
        printf("4. Urutkan Kebiasaan\n");
        printf("5. Cari Kebiasaan\n");
        printf("6. Laporan & Evaluasi Harian\n");
        printf("0. Keluar\n");
        printf("Pilih (0-6): ");

        if (scanf("%d", &pilihan) != 1) {
            while (getchar() != '\n');
            printf("[!] Masukkan angka 0-6.\n");
            pilihan = -1;
            continue;
        }
        while (getchar() != '\n');

        switch (pilihan) {
            case 1: tampilkanHabit(daftarHabit, jumlahHabit, 1); break;
            case 2: tambahHabit(daftarHabit, &jumlahHabit); break;
            case 3: checkInHabit(daftarHabit, jumlahHabit); break;
            case 4: urutkanHabit(daftarHabit, jumlahHabit); break;
            case 5: cariHabit(daftarHabit, jumlahHabit); break;
            case 6: laporanEvaluasi(daftarHabit, jumlahHabit); break;
            case 0: printf("Program selesai. Tetap konsisten!\n"); break;
            default: printf("[!] Pilihan salah (0-6).\n");
        }
    }

    return 0;
}

// Jeda layar dengan input angka agar terminal kecil tidak tergeser otomatis
void jedaLayar() {
    int k;
    printf("\nKetik 0 lalu Enter untuk kembali ke menu: ");
    scanf("%d", &k);
    while (getchar() != '\n');
}

// 1. Memuat 5 data contoh
void muatDataContoh(Habit daftar[], int *jumlah) {
    Habit contoh[5] = {
        {1, "Olahraga Pagi", "Kesehatan", 20, 5, 0},
        {2, "Baca Buku", "Produktivitas", 30, 3, 0},
        {3, "Latihan Coding", "Produktivitas", 45, 7, 0},
        {4, "Jurnal Malam", "Mental", 15, 7, 0},
        {5, "Belajar bahasa", "Produktivitas", 50, 6, 0}
    };
    for (int i = 0; i < 5; i++) {
        daftar[i] = contoh[i];
    }
    *jumlah = 5;
}

// 2. Tampilkan daftar kebiasaan (format ringkas agar muat di layar kecil)
void tampilkanHabit(Habit daftar[], int jumlah, int berhenti) {
    if (jumlah == 0) {
        printf("\n[!] Daftar kebiasaan kosong.\n");
        if (berhenti) jedaLayar();
        return;
    }

    printf("\nID | Nama Kebiasaan   | Kategori      | Target | Streak | Status\n");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%-2d | %-16s | %-13s | %2d mnt | %2d hr  | %s\n",
               daftar[i].id,
               daftar[i].nama,
               daftar[i].kategori,
               daftar[i].targetMenit,
               daftar[i].streak,
               daftar[i].statusHariIni ? "Selesai" : "Belum");
    }

    if (berhenti) {
        jedaLayar();
    }
}

// 3. Tambah kebiasaan baru
void tambahHabit(Habit daftar[], int *jumlah) {
    if (*jumlah >= Maks_habit) {
        printf("\n[!] Kapasitas penuh (maksimal %d).\n", Maks_habit);
        return;
    }

    Habit baru;
    baru.id = (*jumlah == 0) ? 1 : daftar[*jumlah - 1].id + 1;
    baru.streak = 0;
    baru.statusHariIni = 0;

    printf("\nNama Kebiasaan: ");
    fgets(baru.nama, sizeof(baru.nama), stdin);
    baru.nama[strcspn(baru.nama, "\n")] = 0;

    printf("Kategori (Kesehatan/Produktivitas/Mental): ");
    fgets(baru.kategori, sizeof(baru.kategori), stdin);
    baru.kategori[strcspn(baru.kategori, "\n")] = 0;

    do {
        printf("Target Durasi dalam menit (> 0): ");
        if (scanf("%d", &baru.targetMenit) != 1) {
            while (getchar() != '\n');
            baru.targetMenit = 0;
        }
        if (baru.targetMenit <= 0) {
            printf("[!] Durasi harus lebih dari 0.\n");
        }
    } while (baru.targetMenit <= 0);
    while (getchar() != '\n');

    daftar[*jumlah] = baru;
    (*jumlah)++;
    printf("[+] Kebiasaan berhasil ditambahkan!\n");
}

// 4. Check-in selesai hari ini
void checkInHabit(Habit daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Daftar kosong.\n");
        return;
    }

    int idCari, ketemu = 0;
    tampilkanHabit(daftar, jumlah, 0);
    printf("\nMasukkan ID kebiasaan yang selesai: ");
    if (scanf("%d", &idCari) != 1) {
        while (getchar() != '\n');
        printf("[!] ID harus berupa angka.\n");
        return;
    }
    while (getchar() != '\n');

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].id == idCari) {
            ketemu = 1;
            if (daftar[i].statusHariIni == 1) {
                printf("[!] '%s' sudah selesai hari ini.\n", daftar[i].nama);
            } else {
                daftar[i].statusHariIni = 1;
                daftar[i].streak++;
                printf("[+] '%s' selesai! Streak sekarang: %d hari.\n",
                       daftar[i].nama, daftar[i].streak);
            }
            break;
        }
    }

    if (!ketemu) {
        printf("[!] ID %d tidak ditemukan.\n", idCari);
    }
}

// 5. Sorting manual (Selection Sort)
void urutkanHabit(Habit daftar[], int jumlah) {
    if (jumlah < 2) {
        printf("\n[!] Data terlalu sedikit.\n");
        return;
    }

    int pilih;
    printf("\nUrutkan berdasarkan:\n");
    printf("1. Streak Tertinggi\n");
    printf("2. Target Durasi Tercepat\n");
    printf("Pilih (1-2): ");
    if (scanf("%d", &pilih) != 1 || (pilih != 1 && pilih != 2)) {
        while (getchar() != '\n');
        printf("[!] Pilihan tidak valid.\n");
        return;
    }
    while (getchar() != '\n');

    for (int i = 0; i < jumlah - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (pilih == 1 && daftar[j].streak > daftar[idx].streak) {
                idx = j;
            } else if (pilih == 2 && daftar[j].targetMenit < daftar[idx].targetMenit) {
                idx = j;
            }
        }
        if (idx != i) {
            Habit temp = daftar[i];
            daftar[i] = daftar[idx];
            daftar[idx] = temp;
        }
    }

    printf("[+] Berhasil diurutkan!\n");
    tampilkanHabit(daftar, jumlah, 1);
}

// 6. Searching manual (Linear Search)
void cariHabit(Habit daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Daftar kosong.\n");
        return;
    }

    char kunci[40];
    int ada = 0;
    printf("\nKata kunci nama kebiasaan: ");
    fgets(kunci, sizeof(kunci), stdin);
    kunci[strcspn(kunci, "\n")] = 0;

    printf("\nHasil pencarian '%s':\n", kunci);
    for (int i = 0; i < jumlah; i++) {
        if (strstr(daftar[i].nama, kunci) != NULL) {
            printf("- [ID %d] %s (%s) | %d mnt | Streak: %d hr | %s\n",
                   daftar[i].id, daftar[i].nama, daftar[i].kategori,
                   daftar[i].targetMenit, daftar[i].streak,
                   daftar[i].statusHariIni ? "Selesai" : "Belum");
            ada++;
        }
    }

    if (ada == 0) {
        printf("[!] Tidak ditemukan.\n");
    }
    jedaLayar();
}

// 7. Pengolahan data bermakna (Evaluasi & Laporan)
void laporanEvaluasi(Habit daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[!] Belum ada data.\n");
        jedaLayar();
        return;
    }

    int selesai = 0, totalMenit = 0, idxTop = 0;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].statusHariIni == 1) {
            selesai++;
            totalMenit += daftar[i].targetMenit;
        }
        if (daftar[i].streak > daftar[idxTop].streak) {
            idxTop = i;
        }
    }

    float persen = ((float)selesai / jumlah) * 100.0;

    printf("\n=== LAPORAN EVALUASI HARIAN ===\n");
    printf("Selesai Hari Ini   : %d / %d (%.1f%%)\n", selesai, jumlah, persen);
    printf("Total Waktu Positif: %d menit\n", totalMenit);
    printf("Streak Tertinggi   : %s (%d hari)\n", daftar[idxTop].nama, daftar[idxTop].streak);
    printf("\nBelum Dikerjakan Hari Ini:\n");

    int belum = 0;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].statusHariIni == 0) {
            printf(" - %s (%d mnt)\n", daftar[i].nama, daftar[i].targetMenit);
            belum++;
        }
    }
    if (belum == 0) {
        printf(" - Semua kebiasaan hari ini sudah selesai!\n");
    }

    jedaLayar();
}