#include <stdio.h>

typedef struct
{
    int kode;
    char nama[50];
    int harga;
    
}menu;

typedef struct 
{
    int kode_menu;
    int jumlah;
    int total_harga;
}pesanan;

// ----- DEKLARASI FUNGSI -----
void tampilkan_menu();
void buat_pesanan();
void total();

int main() {
    menu daftar_menu[100];
    int jumlah_menu = 5;
    
    pesanan daftar_pesanan[50];
    int jumlah_pesanan = 0;

    int pilih;
    char nama_cari[50];
    int posisi;

    // mengisi data menu
    daftar_menu[0].kode = 1;
    strcpy (daftar_menu[0].nama, "Nasi Goreng");
    daftar_menu[0].harga = 15000;

    daftar_menu[1].kode = 2;
    strcpy (daftar_menu[1].nama, "Mie Goreng");
    daftar_menu[1].harga = 12000;

    daftar_menu[2].kode = 3;
    strcpy (daftar_menu[2].nama, "Es Teh");
    daftar_menu[2].harga = 3000;

    daftar_menu[3].kode = 4;
    strcpy (daftar_menu[3].nama, "Es Jeruk");
    daftar_menu[3].harga = 5000;

    daftar_menu[4].kode = 5;
    strcpy (daftar_menu[4].nama, "Ayam Goreng");
    daftar_menu[4].harga = 18000;

    do
    {
        printf("\n===== MENU KANTIN =====\n");
        printf("1.daftar menu\n");
        printf("2.pesan\n");
        printf("3.total\n");
        scanf("%d", &pilih);

        switch (pilih)
        {
        case 1:
            tampilkan_menu();
            break;
        case 2:
            buat_pesanan();
            break;
        case 3:
            total();
            break;
        default:
            printf("Pilihan tidak valid!\n");
            break;
        }
    } while (pilih != 3);
    

}
void tampilkan_menu() {


}

void buat_pesanan() {

}

void total() {

}

int main() {


    return 0;
}