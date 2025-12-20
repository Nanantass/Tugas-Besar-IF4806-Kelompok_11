#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct elmPemasok *addressPemasok;
struct infotypePemasok {
    int idPemasok;
    string namaPemasok;
};
struct elmPemasok {
    infotypePemasok info;
    addressPemasok next;
};

typedef struct elmProduk *addressProduk;
struct infotypeProduk {
    string nama;
    int harga;
    int stok;
};
struct elmProduk {
    infotypeProduk info;
    addressProduk next;
    addressPemasok firstPemasok;
};

typedef struct elmToko *addressToko;
struct infotypeToko {
    int idToko;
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

typedef struct elmRiwayat *addressRiwayat;
struct elmRiwayat {
    int idPelanggan;
    ListPesanan daftarBelanja;
    addressRiwayat next;
};
struct ListRiwayat {
    addressRiwayat first;
};

void createList(ListToko &L);
addressToko alokasiToko(int id, string nama, string lokasi);
void insertToko(ListToko &L, addressToko P);
void deleteToko(ListToko &L, string namaToko);
addressToko searchToko(ListToko L, string namaToko);
addressToko searchTokoByID(ListToko L, int id);
void showAllToko(ListToko L);

addressProduk alokasiProduk(string nama, int harga, int stok);
void insertProduk(addressToko P, addressProduk C);
void deleteProduk(addressProduk &firstProduk, string namaProduk);
addressProduk searchProduk(addressProduk firstProduk, string namaProduk);
void showProdukDiToko(addressProduk firstProduk, string namaToko);
void updateStokProduk(addressProduk P, int stokBaru);

void insertPemasok(addressProduk P, int idPemasok, string namaPemasok);
void showPemasokProduk(addressProduk P);

void createListPesanan(ListPesanan &L);
addressPesanan alokasiPesanan(string nama, int harga, int qty);
void insertPesanan(ListPesanan &L, string nama, int harga, int qty);
void updatePesanan(ListPesanan &L, string namaProduk, int qtyBaru);
void deletePesanan(ListPesanan &L, string namaProduk);
void showNota(ListPesanan L, int idPelanggan);
int hitungTotalBiaya(ListPesanan L);

void createListRiwayat(ListRiwayat &L);
void insertRiwayat(ListRiwayat &L, int id, ListPesanan keranjang);
void showSemuaRiwayat(ListRiwayat L);

void menuAdmin();
void menuStudiKasus(ListToko L, ListRiwayat &LR);
void connectDataAwal(ListToko &L);

#endif
