#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 30
#define MAX_DRAFT 20

typedef struct {
    char judul[50];
    char penulis[50];
    int stok;
    int totalStok;
    int durasi;
    char peminjam[30];
} Buku;

typedef struct {
    char judul[50];
    char penulis[50];
    char pengaju[30];
} Draft;

Buku perpus[MAX];
Draft drafts[MAX_DRAFT];
int jumlah = 10;
int jumlahDraft = 0;

int containsIgnoreCase(const char *hay, const char *needle) {
    char h[100], n[100];
    int i;
    for (i = 0; hay[i] && i < 99; i++) h[i] = tolower(hay[i]); h[i] = '\0';
    for (i = 0; needle[i] && i < 99; i++) n[i] = tolower(needle[i]); n[i] = '\0';
    return strstr(h, n) != NULL;
}

void inisialisasiData() {
    char *judul[10] = {"Laskar Pelangi","Bumi Manusia","Filosofi Teras","Atomic Habits",
                       "Negeri 5 Menara","Dilan 1990","Pulang","Home","Alibaba","Bumi"};
    char *penulis[10] = {"Andrea Hirata","Pramoedya","Henry Manampiring","James Clear",
                         "Ahmad Fuadi","Pidi Baiq","Leila S. Chudori","Stephen Curry","Gary Nee","Tere Liye"};
    
    for (int i = 0; i < 10; i++) {
        strcpy(perpus[i].judul, judul[i]);
        strcpy(perpus[i].penulis, penulis[i]);
        perpus[i].stok = 5; perpus[i].durasi = 0;
        strcpy(perpus[i].peminjam, "-");
    }
     // 2. Isi Data Draft Awal (3 Buku)
    strcpy(drafts[0].judul, "Clean Code");
    strcpy(drafts[0].penulis, "Robert C. Martin");
    strcpy(drafts[0].pengaju, "user");

    strcpy(drafts[1].judul, "Rich Dad Poor Dad");
    strcpy(drafts[1].penulis, "Robert Kiyosaki");
    strcpy(drafts[1].pengaju, "budi");

    strcpy(drafts[2].judul, "Cantik Itu Luka");
    strcpy(drafts[2].penulis, "Eka Kurniawan");
    strcpy(drafts[2].pengaju, "siti");

    jumlahDraft = 3; // Set jumlah draft menjadi 3}
}
// Fungsi untuk mencari buku berdasarkan judul (case-insensitive)
int cariBuku(char *key) {
    for (int i = 0; i < jumlah; i++)
        if (strcasecmp(perpus[i].judul, key) == 0) return i;
    return -1;
}
// Fungsi untuk menampilkan daftar buku
void tampilData() {
    if (jumlah == 0) { printf("Data kosong.\n"); return; }
    printf("\n%-3s %-25s %-20s %-10s %-6s %-15s\n","No","Judul","Penulis","Stok","Hari","Peminjam");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlah; i++)
        printf("%-3d %-25s %-20s %-10d %-6d %-15s\n", i+1, perpus[i].judul, perpus[i].penulis,
               perpus[i].stok, perpus[i].durasi, perpus[i].peminjam);
}
// Fungsi untuk mencari buku berdasarkan judul (case-insensitive)
void cariMenu() {
    char key[50];
    printf("Cari judul: "); scanf(" %[^\n]", key);
    int found = 0;
    for (int i = 0; i < jumlah; i++)
        if (containsIgnoreCase(perpus[i].judul, key)) {
            printf("%-25s | %-20s | %s\n", perpus[i].judul, perpus[i].penulis,
                   perpus[i].stok==0?"Tersedia":"Dipinjam");
            found = 1;
        }
    if (!found) printf("Buku tidak ditemukan.\n");
}
// Fungsi untuk menambahkan buku (admin)
void tambahBuku() {
    // Cek kapasitas array utama
    if (jumlah >= MAX) { 
        printf("Kapasitas perpustakaan penuh (maks %d buku).\n", MAX); 
        return; 
    }

    int opsi;
    printf("\n=== MENU TAMBAH BUKU ===\n");
    printf("1. Tambah dari Draft Pengajuan Pengguna\n");
    printf("2. Tambah Buku Manual\n");
    printf("0. Kembali ke Menu Utama\n");
    printf("Pilih opsi (0-2): "); 
    scanf("%d", &opsi);

    if (opsi == 1) {
        // --- OPSI 1: TAMBAH DARI DRAFT ---
        if (jumlahDraft == 0) {
            printf("Saat ini tidak ada draft pengajuan dari pengguna.\n");
            return;
        }
        
        printf("\n=== DAFTAR DRAFT PENGAJUAN ===\n");
        for (int i = 0; i < jumlahDraft; i++) {
            printf("%d. %s - %s (Diajukan oleh: %s)\n", i+1, drafts[i].judul, drafts[i].penulis, drafts[i].pengaju);
        }
        printf("0. Batal\n");
        
        int pilih;
        printf("Pilih nomor draft yang ingin disetujui: "); 
        scanf("%d", &pilih);
        
        if (pilih > 0 && pilih <= jumlahDraft) {
            // Masukkan ke array utama
            Buku *b = &perpus[jumlah];
            strcpy(b->judul, drafts[pilih-1].judul);
            strcpy(b->penulis, drafts[pilih-1].penulis);
            printf("Stok    : "); 
            scanf("%d", &b->stok);
            b->totalStok = b->stok;
            b->durasi = 0;
            strcpy(b->peminjam, "-");
            jumlah++;
            
            // Hapus dari array draft (geser elemen ke kiri)
            for (int j = pilih-1; j < jumlahDraft-1; j++) {
                drafts[j] = drafts[j+1];
            }
            jumlahDraft--;
            
            printf("Berhasil! Buku dari draft telah ditambahkan ke perpustakaan.\n");
        } else {
            printf("Dibatalkan atau nomor tidak valid.\n");
        }
        
    } else if (opsi == 2) {
        // --- OPSI 2: TAMBAH MANUAL ---
        Buku *b = &perpus[jumlah];
        printf("\n--- INPUT BUKU MANUAL ---\n");
        printf("Judul   : "); 
        scanf(" %[^\n]", b->judul);
        printf("Penulis : "); 
        scanf(" %[^\n]", b->penulis);
        printf("Stok    : "); 
        scanf("%d", &b->stok);
        b->totalStok = b->stok;
        
        b->durasi = 0;
        strcpy(b->peminjam, "-");
        jumlah++;
        
        printf("Buku berhasil ditambahkan secara manual (stok: %d).\n", b->stok);
    } else {
        printf("Kembali ke menu utama.\n");
    }
}
// Fungsi untuk menghapus buku berdasarkan judul
void hapusBuku() {
    char key[50];
    printf("Judul buku yang dihapus: "); scanf(" %[^\n]", key);
    int i = cariBuku(key);
    if (i == -1) { printf("Buku tidak ditemukan.\n"); return; }
    
    // Validasi: Jika stok saat ini kurang dari total stok, berarti ada yang dipinjam
    if (perpus[i].stok < perpus[i].totalStok) { 
        printf("Buku tidak bisa dihapus karena masih ada yang dipinjam.\n"); 
        return; 
    }
    
    for (int j = i; j < jumlah-1; j++) perpus[j] = perpus[j+1];
    jumlah--;
    printf("Buku berhasil dihapus.\n");
}
// Fungsi untuk mengajukan buku baru (hanya untuk pengguna)
void ajukanBuku(char *user) {
    if (jumlahDraft >= MAX_DRAFT) { printf("Draft penuh.\n"); return; }
    Draft *d = &drafts[jumlahDraft];
    printf("Judul buku yang diajukan: "); scanf(" %[^\n]", d->judul);
    printf("Penulis                 : "); scanf(" %[^\n]", d->penulis);
    strcpy(d->pengaju, user);
    jumlahDraft++;
    printf("Pengajuan tersimpan di draft. Menunggu persetujuan admin.\n");
}
// Fungsi untuk meminjam buku
void pinjamBuku(char *user) {
    char key[50];
    printf("Judul buku: "); scanf(" %[^\n]", key);
    int i = cariBuku(key);
    if (i == -1) { printf("Buku tidak ditemukan.\n"); return; }
    
    if (perpus[i].stok <= 0) { 
        printf("Stok buku habis, tidak dapat dipinjam.\n"); 
        return; 
    }
    
    // Otomatis kurangi 1
    perpus[i].stok -= 1;
    strcpy(perpus[i].peminjam, user);
    printf("Berhasil meminjam 1 buku. Sisa stok: %d\n", perpus[i].stok);
}
// Fungsi untuk mengembalikan buku
void kembaliBuku() {
    char key[50];
    printf("Judul buku: "); scanf(" %[^\n]", key);
    int i = cariBuku(key);
    if (i == -1) { printf("Buku tidak ditemukan.\n"); return; }
    
    // Validasi jika stok sudah penuh, berarti tidak ada yang dipinjam
    if (perpus[i].stok >= perpus[i].totalStok) {
        printf("Semua stok buku ini sudah ada di perpustakaan (tidak ada yang dipinjam).\n");
        return;
    }
    
    // Otomatis tambah 1
    perpus[i].stok += 1;
    
    // Jika stok sudah kembali penuh, hapus nama peminjam
    if (perpus[i].stok == perpus[i].totalStok) {
        strcpy(perpus[i].peminjam, "-");
    }
    
    printf("Berhasil mengembalikan 1 buku. Stok sekarang: %d\n", perpus[i].stok);
}
// Fungsi login sederhana
int login(char *role, char *username) {
    char u[20], p[20];
    printf("Username: "); scanf("%s", u);
    printf("Password: "); scanf("%s", p);
    if (!strcmp(u,"admin") && !strcmp(p,"admin123")) { strcpy(role,"admin"); strcpy(username,u); return 1; }
    if (!strcmp(u,"user")  && !strcmp(p,"user123"))  { strcpy(role,"user");  strcpy(username,u); return 1; }
    return 0;
}
// Fungsi utama
int main() {
    inisialisasiData();
    char role[10], username[20];
    printf("=================================\n");
    printf("          S H E L F Y\n");
    printf("  Aplikasi Perpustakaan Mini\n");
    printf("=================================\n");
    if (!login(role, username)) { printf("Login gagal.\n"); return 0; }
    printf("Login berhasil sebagai %s.\n", role);

    int pilih;
    do {
        printf("\n=== MENU %s (%s) ===\n", "SHELFY", role);
        printf("1. Tampilkan Data Buku\n2. Cari Buku\n");
        if (!strcmp(role, "admin")) {
            printf("3. Tambah Buku\n");
            printf("4. Hapus Buku\n");
            printf("5. Pinjam Buku\n6. Kembalikan Buku\n");
            printf("0. Keluar\n");
        } else {
            printf("3. Ajukan Buku\n");
            printf("4. Pinjam Buku\n5. Kembalikan Buku\n");
            printf("0. Keluar\n");
        }
        printf("Pilih: "); scanf("%d", &pilih);

        if (!strcmp(role, "admin")) {
            switch (pilih) {
                case 1: tampilData(); break;
                case 2: cariMenu(); break;
                case 3: tambahBuku(); break;
                case 4: hapusBuku(); break;
                case 5: pinjamBuku(username); break;
                case 6: kembaliBuku(); break;
                case 0: printf("Keluar dari Shelfy.\n"); break;
                default: printf("Pilihan tidak valid.\n");
            }
        } else {
            switch (pilih) {
                case 1: tampilData(); break;
                case 2: cariMenu(); break;
                case 3: ajukanBuku(username); break;
                case 4: pinjamBuku(username); break;
                case 5: kembaliBuku(); break;
                case 0: printf("Keluar dari Shelfy.\n"); break;
                default: printf("Pilihan tidak valid.\n");
            }
        }
    } while (pilih != 0);
    return 0;
}