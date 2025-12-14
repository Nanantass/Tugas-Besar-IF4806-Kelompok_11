#include <iostream>
#include "header.h"
using namespace std;

void connectDataAwal(ListToko &L) {
    addressToko T1 = alokasiToko(101, "Bojongsoang", "Jl. Raya Bojongsoang");
    insertToko(L, T1);
    addressToko T2 = alokasiToko(102, "Cimahi", "Jl. Jendral Amir Machmud");
    insertToko(L, T2);
    addressToko T3 = alokasiToko(103, "PasirKoja", "Jl. Terusan Pasir Koja");
    insertToko(L, T3);
    addressToko T4 = alokasiToko(104, "Lembang", "Jl. Raya Lembang");
    insertToko(L, T4);
    addressToko T5 = alokasiToko(105, "Dago", "Jl. Ir. H. Djuanda");
    insertToko(L, T5);

    insertProduk(T1, alokasiProduk("Roti", 12000, 10));
    insertProduk(T1, alokasiProduk("Susu", 18000, 20));
    insertProduk(T5, alokasiProduk("Kopi", 25000, 15));
    insertProduk(T5, alokasiProduk("Teh", 5000, 50));
}

int main() {
    ListToko LT;
    createList(LT);
    connectDataAwal(LT);

    int pilihanUtama = -1;

    while (pilihanUtama != 0) {
        cout << "\n===============================" << endl;
        cout << "   APLIKASI TOKO INDOAPRIL" << endl;
        cout << "===============================" << endl;
        cout << "1. Mode Admin" << endl;
        cout << "2. Mode User (Pelanggan)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihanUtama;

        if (pilihanUtama == 1) {
            int menuAdm = -1;
            while (menuAdm != 0) {
                menuAdmin();
                cin >> menuAdm;
                if (menuAdm == 1) {
                    string n, l;
                    int id;
                    cout << "Masukkan ID Toko (Angka Unik): "; cin >> id;
                    cout << "Nama Toko: "; cin >> n;
                    cout << "Lokasi: "; cin >> l;

                    if (searchTokoByID(LT, id) == nullptr) {
                        insertToko(LT, alokasiToko(id, n, l));
                        cout << ">> Toko berhasil dibuat!" << endl;
                    } else {
                        cout << ">> Gagal! ID Toko sudah ada." << endl;
                    }

                } else if (menuAdm == 5) {
                    showAllToko(LT);
                } else if (menuAdm == 2) {
                    string nt, np; int h, s;
                    cout << "Nama Toko Target: "; cin >> nt;
                    addressToko T = searchToko(LT, nt);
                    if (T != nullptr) {
                        cout << "Nama Produk: "; cin >> np;
                        cout << "Harga: "; cin >> h;
                        cout << "Stok: "; cin >> s;
                        insertProduk(T, alokasiProduk(np, h, s));
                    }
                }
            }

        } else if (pilihanUtama == 2) {
            menuStudiKasus(LT);
        }
    }

    cout << "Terima kasih telah menggunakan aplikasi ini." << endl;
    return 0;
}
