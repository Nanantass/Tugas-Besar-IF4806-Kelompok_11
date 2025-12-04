#include "toko.h"

void createListPesanan(ListPesanan &L) {
    L.first = nullptr;
}

void insertPesanan(ListPesanan &L, string nama, int harga, int qty) {
    addressPesanan P = new elmPesanan;
    P->info.namaProduk = nama;
    P->info.harga = harga;
    P->info.qty = qty;
    P->info.subtotal = harga * qty;
    P->next = nullptr;

    if (L.first == nullptr) {
        L.first = P;
    } else {
        addressPesanan Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << ">> Berhasil masuk keranjang!" << endl;
}

void deletePesanan(ListPesanan &L, string namaProduk) {
    addressPesanan P = L.first;
    addressPesanan prev = nullptr;

    while (P != nullptr && P->info.namaProduk != namaProduk) {
        prev = P;
        P = P->next;
    }

    if (P != nullptr) {
        if (P == L.first) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }
        delete P;
        cout << ">> Item " << namaProduk << " dihapus dari pesanan." << endl;
    } else {
        cout << ">> Item tidak ditemukan di pesanan." << endl;
    }
}

int hitungTotalBiaya(ListPesanan L) {
    int total = 0;
    addressPesanan P = L.first;
    while (P != nullptr) {
        total = total + P->info.subtotal;
        P = P->next;
    }
    return total;
}

void showNota(ListPesanan L, string idPelanggan) {
    cout << "\n========= NOTA PEMBELIAN =========" << endl;
    cout << "ID Pelanggan: " << idPelanggan << endl;
    cout << "----------------------------------" << endl;
    addressPesanan P = L.first;
    if (P == nullptr) cout << "Belum ada pesanan." << endl;

    while (P != nullptr) {
        cout << P->info.namaProduk << " x " << P->info.qty
             << " = Rp " << P->info.subtotal << endl;
        P = P->next;
    }
    cout << "----------------------------------" << endl;
}
