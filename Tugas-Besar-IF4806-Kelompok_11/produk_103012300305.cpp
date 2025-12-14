#include "header.h"

addressProduk alokasiProduk(string nama, int harga, int stok) {
    addressProduk P = new elmProduk;
    P->info.nama = nama;
    P->info.harga = harga;
    P->info.stok = stok;
    P->next = nullptr;
    P->firstPemasok = nullptr;
    return P;
}

void dealokasiProduk(addressProduk P) {
    delete P;
}

void insertProduk(addressToko P, addressProduk C) {
    if (P != nullptr) {
        if (P->firstProduk == nullptr) {
            P->firstProduk = C;
        } else {
            addressProduk Q = P->firstProduk;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = C;
        }
    }
}

void deleteProduk(addressProduk &firstProduk, string namaProduk) {
    if (firstProduk != nullptr) {
        addressProduk C = firstProduk;
        addressProduk prev = nullptr;
        bool found = false;

        while (C != nullptr && !found) {
            if (C->info.nama == namaProduk) {
                found = true;
            } else {
                prev = C;
                C = C->next;
            }
        }

        if (found) {
            if (C == firstProduk) {
                firstProduk = C->next;
            } else {
                prev->next = C->next;
            }
            C->next = nullptr;
            dealokasiProduk(C);
            cout << "Produk berhasil dihapus." << endl;
        } else {
            cout << "Produk tidak ditemukan." << endl;
        }
    }
}

addressProduk searchProduk(addressProduk firstProduk, string namaProduk) {
    addressProduk C = firstProduk;
    addressProduk found = nullptr;

    while (C != nullptr && found == nullptr) {
        if (C->info.nama == namaProduk) {
            found = C;
        } else {
            C = C->next;
        }
    }
    return found;
}

void showProdukDiToko(addressProduk firstProduk, string namaToko) {
    cout << "\nProduk di Toko " << namaToko << ":" << endl;
    addressProduk C = firstProduk;
    if (C == nullptr) {
        cout << "- Belum ada produk -" << endl;
    }
    while (C != nullptr) {
        cout << "- " << C->info.nama
             << " | Rp " << C->info.harga
             << " | Stok: " << C->info.stok << endl;
        C = C->next;
    }
}

void updateStokProduk(addressProduk P, int stokBaru) {
    if (P != nullptr) {
        P->info.stok = stokBaru;
        cout << ">> Stok " << P->info.nama << " berhasil diupdate menjadi " << stokBaru << endl;
    }
}

void insertPemasok(addressProduk P, int idPemasok, string namaPemasok) {
    if (P != nullptr) {
        addressPemasok S = new elmPemasok;
        S->info.idPemasok = idPemasok;
        S->info.namaPemasok = namaPemasok;
        S->next = P->firstPemasok;
        P->firstPemasok = S;
        cout << ">> Pemasok " << namaPemasok << " ditambahkan ke produk " << P->info.nama << endl;
    }
}

void showPemasokProduk(addressProduk P) {
    if (P != nullptr) {
        cout << "Daftar Pemasok untuk " << P->info.nama << ": ";
        addressPemasok S = P->firstPemasok;
        if (S == nullptr) cout << "(Tidak ada)";
        while (S != nullptr) {
            cout << "[" << S->info.namaPemasok << "] ";
            S = S->next;
        }
        cout << endl;
    }
}
