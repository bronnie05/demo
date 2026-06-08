#include <stdio.h>
#include <string.h>

// ========== STRUKTUR DATA ==========
typedef struct {
    int kode;
    char nama[50];
    int harga;
} Menu;

typedef struct {
    int kode_menu;
    int jumlah;
    int total;
} Pesanan;

// ========== DEKLARASI FUNGSI ==========
void tampilkanMenu(Menu m[], int jml);
void buatPesanan(Menu m[], int jmlMenu, Pesanan p[], int *jmlPesan);
void lihatPesanan(Pesanan p[], int jmlPesan, Menu m[]);
void urutkanMenu(Menu m[], int jml);  // sorting
int cariMenu(Menu m[], int jml, char nama[]);  // searching

// ========== PROGRAM UTAMA ==========
int main() {
    Menu daftarMenu[100];
    int jumlahMenu = 5;
    
    Pesanan daftarPesanan[50];
    int jumlahPesanan = 0;
    
    int pilih;
    char namaCari[50];
    int posisi;
    
    // Mengisi data menu
    daftarMenu[0].kode = 1;
    strcpy(daftarMenu[0].nama, "Nasi Goreng");
    daftarMenu[0].harga = 15000;
    
    daftarMenu[1].kode = 2;
    strcpy(daftarMenu[1].nama, "Mie Goreng");
    daftarMenu[1].harga = 12000;
    
    daftarMenu[2].kode = 3;
    strcpy(daftarMenu[2].nama, "Es Teh");
    daftarMenu[2].harga = 3000;
    
    daftarMenu[3].kode = 4;
    strcpy(daftarMenu[3].nama, "Es Jeruk");
    daftarMenu[3].harga = 5000;
    
    daftarMenu[4].kode = 5;
    strcpy(daftarMenu[4].nama, "Ayam Goreng");
    daftarMenu[4].harga = 18000;
    
    do {
        printf("\n===== MENU KANTIN =====\n");
        printf("1. Lihat Menu\n");
        printf("2. Pesan\n");
        printf("3. Lihat Pesanan\n");
        printf("4. Urutkan Menu (termurah dulu)\n");
        printf("5. Cari Menu\n");
        printf("6. Keluar\n");
        printf("Pilihan: ");
        scanf("%d", &pilih);
        
        switch(pilih) {
            case 1:
                tampilkanMenu(daftarMenu, jumlahMenu);
                break;
            case 2:
                buatPesanan(daftarMenu, jumlahMenu, daftarPesanan, &jumlahPesanan);
                break;
            case 3:
                lihatPesanan(daftarPesanan, jumlahPesanan, daftarMenu);
                break;
            case 4:
                urutkanMenu(daftarMenu, jumlahMenu);
                printf("Menu sudah diurutkan!\n");
                tampilkanMenu(daftarMenu, jumlahMenu);
                break;
            case 5:
                printf("Masukkan nama menu: ");
                getchar();
                fgets(namaCari, 50, stdin);
                namaCari[strlen(namaCari)-1] = '\0';
                
                posisi = cariMenu(daftarMenu, jumlahMenu, namaCari);
                if(posisi != -1) {
                    printf("Ditemukan! Kode: %d, Harga: Rp%d\n", 
                           daftarMenu[posisi].kode, daftarMenu[posisi].harga);
                } else {
                    printf("Tidak ditemukan\n");
                }
                break;
            case 6:
                printf("Terima kasih\n");
                break;
            default:
                printf("Pilihan salah!\n");
        }
    } while(pilih != 6);
    
    return 0;
}

// ===== FUNGSI 1: TAMPILKAN MENU =====
void tampilkanMenu(Menu m[], int jml) {
    printf("\n== DAFTAR MENU ==\n");
    for(int i = 0; i < jml; i++) {
        printf("%d. %s - Rp%d\n", m[i].kode, m[i].nama, m[i].harga);
    }
}

// ===== FUNGSI 2: MEMBUAT PESANAN =====
void buatPesanan(Menu m[], int jmlMenu, Pesanan p[], int *jmlPesan) {
    int kode, banyak, found, hargaMenu;
    
    tampilkanMenu(m, jmlMenu);
    
    printf("\nMasukkan kode menu: ");
    scanf("%d", &kode);
    
    // Cari apakah kode ada
    found = 0;
    for(int i = 0; i < jmlMenu; i++) {
        if(m[i].kode == kode) {
            found = 1;
            hargaMenu = m[i].harga;
            break;
        }
    }
    
    if(found == 0) {
        printf("Kode tidak ada!\n");
        return;
    }
    
    printf("Masukkan jumlah: ");
    scanf("%d", &banyak);
    
    // Simpan pesanan
    p[*jmlPesan].kode_menu = kode;
    p[*jmlPesan].jumlah = banyak;
    p[*jmlPesan].total = hargaMenu * banyak;
    
    *jmlPesan = *jmlPesan + 1;
    printf("Pesanan ditambahkan!\n");
}

// ===== FUNGSI 3: LIHAT PESANAN =====
void lihatPesanan(Pesanan p[], int jmlPesan, Menu m[]) {
    int grandTotal = 0;
    
    if(jmlPesan == 0) {
        printf("Belum ada pesanan\n");
        return;
    }
    
    printf("\n== PESANAN ANDA ==\n");
    for(int i = 0; i < jmlPesan; i++) {
        // Cari nama menu berdasarkan kode
        for(int j = 0; j < 100; j++) {
            if(m[j].kode == p[i].kode_menu) {
                printf("%s x%d = Rp%d\n", m[j].nama, p[i].jumlah, p[i].total);
                break;
            }
        }
        grandTotal = grandTotal + p[i].total;
    }
    printf("TOTAL: Rp%d\n", grandTotal);
}

// ===== FUNGSI 4: SORTING (BUBBLE SORT) =====
void urutkanMenu(Menu m[], int jml) {
    Menu temp;
    
    for(int i = 0; i < jml-1; i++) {
        for(int j = 0; j < jml-i-1; j++) {
            if(m[j].harga > m[j+1].harga) {
                // Tukar
                temp = m[j];
                m[j] = m[j+1];
                m[j+1] = temp;
            }
        }
    }
}

// ===== FUNGSI 5: SEARCHING (LINEAR SEARCH) =====
int cariMenu(Menu m[], int jml, char nama[]) {
    for(int i = 0; i < jml; i++) {
        if(strcmp(m[i].nama, nama) == 0) {
            return i;  // Ketemu, balikin posisinya
        }
    }
    return -1;  // Tidak ketemu
}