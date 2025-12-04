#ifndef LIST_RELASI_H_INCLUDED
#define LIST_RELASI_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;
typedef struct elmProduk *addressProduk;
struct infotypeProduk {
    string nama;
    int harga;
    int stok;
};
struct elmProduk {
    infotypeProduk info;
    addressProduk next;
};

typedef struct elmToko *addressToko;
struct infotypeToko {
    string namaToko;
    string lokasi;
};
struct elmToko {
    infotypeToko info;
    addressToko next;
    addressProduk firstProduk;
};

struct ListToko {
    addressToko first;
};

typedef struct elmPesanan *addressPesanan;
struct infotypePesanan {
    string namaProduk;
    int harga;
    int qty;
    int subtotal;
};
struct elmPesanan {
    infotypePesanan info;
    addressPesanan next;
};
struct ListPesanan {
    addressPesanan first;
};

void createList(ListToko &L);
addressToko alokasiToko(string nama, string lokasi);
void insertToko(ListToko &L, addressToko P);
void deleteToko(ListToko &L, string namaToko);
addressToko searchToko(ListToko L, string namaToko);
addressToko searchTokoByNomor(ListToko L, int nomor);
void showAllToko(ListToko L);
void menuAdmin();
addressProduk alokasiProduk(string nama, int harga, int stok);
void insertProduk(addressToko P, addressProduk C);
void deleteProduk(addressToko P, string namaProduk);
addressProduk searchProduk(addressToko P, string namaProduk);
void showProdukDiToko(addressToko P);
void createListPesanan(ListPesanan &L);
void insertPesanan(ListPesanan &L, string nama, int harga, int qty);
void deletePesanan(ListPesanan &L, string namaProduk);
void showNota(ListPesanan L, string idPelanggan);
int hitungTotalBiaya(ListPesanan L);
void menuStudiKasus(ListToko L);
void connectDataAwal(ListToko &L);
#endif // LIST_RELASI_H_INCLUDED
