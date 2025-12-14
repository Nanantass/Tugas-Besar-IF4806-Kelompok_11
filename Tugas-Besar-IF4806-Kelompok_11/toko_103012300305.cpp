#include "header.h"

void createList(ListToko &L) {
    L.first = nullptr;
}

addressToko alokasiToko(int id, string nama, string lokasi) {
    addressToko P = new elmToko;
    P->info.idToko = id;
    P->info.namaToko = nama;
    P->info.lokasi = lokasi;
    P->next = nullptr;
    P->firstProduk = nullptr;
    return P;
}

void dealokasiToko(addressToko P) {
    delete P;
}

void insertToko(ListToko &L, addressToko P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        addressToko Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteToko(ListToko &L, string namaToko) {
    addressToko P = L.first;
    addressToko prev = nullptr;
    bool found = false;

    while (P != nullptr && !found) {
        if (P->info.namaToko == namaToko) {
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
        dealokasiToko(P);
        cout << "Toko " << namaToko << " berhasil dihapus." << endl;
    } else {
        cout << "Toko tidak ditemukan." << endl;
    }
}

addressToko searchToko(ListToko L, string namaToko) {
    addressToko P = L.first;
    addressToko found = nullptr;

    while (P != nullptr && found == nullptr) {
        if (P->info.namaToko == namaToko) {
            found = P;
        } else {
            P = P->next;
        }
    }
    return found;
}

addressToko searchTokoByID(ListToko L, int id) {
    addressToko P = L.first;
    addressToko found = nullptr;

    while (P != nullptr && found == nullptr) {
        if (P->info.idToko == id) {
            found = P;
        } else {
            P = P->next;
        }
    }
    return found;
}

void showAllToko(ListToko L) {
    addressToko P = L.first;
    cout << "\n=== DAFTAR CABANG TOKO INDOAPRIL ===" << endl;
    if (P == nullptr) {
        cout << "Belum ada data toko." << endl;
    }
    while (P != nullptr) {
        cout << "ID: " << P->info.idToko << " | Nama: " << P->info.namaToko
             << " (" << P->info.lokasi << ")" << endl;
        P = P->next;
    }
    cout << "====================================" << endl;
}

void menuAdmin() {
    cout << "\n--- MENU ADMIN ---" << endl;
    cout << "1. Tambah Toko" << endl;
    cout << "2. Tambah Produk ke Toko" << endl;
    cout << "3. Hapus Toko" << endl;
    cout << "4. Hapus Produk" << endl;
    cout << "5. Lihat Semua Data" << endl;
    cout << "6. Update Stok Produk" << endl;
    cout << "7. Tambah Pemasok Produk" << endl;
    cout << "8. Lihat Pemasok Produk" << endl;
    cout << "0. Kembali" << endl;
    cout << "Pilihan: ";
}
