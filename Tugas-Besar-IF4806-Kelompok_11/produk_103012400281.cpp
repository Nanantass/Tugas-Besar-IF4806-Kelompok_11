#include "header.h"

void createListPesanan(ListPesanan &L) {
    L.first = nullptr;
}

addressPesanan alokasiPesanan(string nama, int harga, int qty) {
    addressPesanan P = new elmPesanan;
    P->info.namaProduk = nama;
    P->info.harga = harga;
    P->info.qty = qty;
    P->info.subtotal = harga * qty;
    P->next = nullptr;
    return P;
}

void dealokasiPesanan(addressPesanan P) {
    delete P;
}

void insertPesanan(ListPesanan &L, string nama, int harga, int qty) {
    addressPesanan Cek = L.first;
    bool found = false;

    while(Cek != nullptr && !found) {
        if (Cek->info.namaProduk == nama) {
            Cek->info.qty += qty;
            Cek->info.subtotal = Cek->info.harga * Cek->info.qty;
            cout << ">> Produk sudah ada, jumlah ditambahkan!" << endl;
            found = true;
        } else {
            Cek = Cek->next;
        }
    }

    if (!found) {
        addressPesanan P = alokasiPesanan(nama, harga, qty);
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
}

void updatePesanan(ListPesanan &L, string namaProduk, int qtyBaru) {
    addressPesanan P = L.first;
    bool found = false;

    while (P != nullptr && !found) {
        if (P->info.namaProduk == namaProduk) {
            if (qtyBaru <= 0) {
                deletePesanan(L, namaProduk);
            } else {
                P->info.qty = qtyBaru;
                P->info.subtotal = P->info.harga * qtyBaru;
                cout << ">> Jumlah " << namaProduk << " berhasil diubah menjadi " << qtyBaru << endl;
            }
            found = true;
        } else {
            P = P->next;
        }
    }

    if (!found) {
        cout << ">> Produk tidak ditemukan di keranjang." << endl;
    }
}

void deletePesanan(ListPesanan &L, string namaProduk) {
    addressPesanan P = L.first;
    addressPesanan prev = nullptr;
    bool found = false;

    while (P != nullptr && !found) {
        if (P->info.namaProduk == namaProduk) {
            found = true;
        } else {
            prev = P;
            P = P->next;
        }
    }

    if (found) {
        if (P == L.first) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }
        P->next = nullptr;
        dealokasiPesanan(P);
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

void showNota(ListPesanan L, int idPelanggan) {
    cout << "\n========= NOTA PEMBELIAN =========" << endl;
    cout << "ID Pelanggan: " << idPelanggan << endl;
    cout << "----------------------------------" << endl;
    addressPesanan P = L.first;
    if (P == nullptr) cout << "Belum ada pesanan." << endl;

    while (P != nullptr) {
        cout << P->info.namaProduk << " \t x " << P->info.qty
             << "\t = Rp " << P->info.subtotal << endl;
        P = P->next;
    }
    cout << "----------------------------------" << endl;
}
