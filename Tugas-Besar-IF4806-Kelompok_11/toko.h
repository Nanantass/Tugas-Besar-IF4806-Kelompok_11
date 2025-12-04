#ifndef TOKO_H_INCLUDED
#define TOKO_H_INCLUDED
#include <iostream>
using namespace std;
#include "produk.h"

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

void createList(ListToko &L);
addressToko alokasiToko(string nama, string lokasi);
void insertToko(ListToko &L, addressToko P);
void deleteToko(ListToko &L, string namaToko);
addressToko searchToko(ListToko L, string namaToko);
addressToko searchTokoByNomor(ListToko L, int nomor);
void showAllToko(ListToko L);
void menuAdmin();

void insertProduk(addressToko P, addressProduk C);

void menuStudiKasus(ListToko L);

#endif // TOKO_H_INCLUDED
