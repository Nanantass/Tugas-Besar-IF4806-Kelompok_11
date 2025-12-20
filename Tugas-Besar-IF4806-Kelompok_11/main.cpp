#include "header.h"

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
    ListRiwayat LR;
    createList(LT);
    createListRiwayat(LR);
    connectDataAwal(LT);

    int pU = -1;
    while (pU != 0) {
        cout << "\n===============================\n   APLIKASI TOKO INDOAPRIL\n===============================" << endl;
        cout << "1. Mode Admin\n2. Mode User (Pelanggan)\n3. Lihat Semua Riwayat Pesanan\n0. Keluar\nPilihan: ";
        string in; cin >> in;
        if(in.length() > 0 && in[0] >= '0' && in[0] <= '3') pU = in[0] - '0';
        else pU = -1;

        if (pU == 1) {
            int mA = -1;
            while (mA != 0) {
                menuAdmin();
                string inA; cin >> inA;
                if(inA.length() > 0 && inA[0] >= '0' && inA[0] <= '8') mA = inA[0] - '0';
                else mA = -1;

                if (mA == 1) {
                    string n, l; int id;
                    cout << "Masukkan ID Toko: "; cin >> id;
                    cout << "Nama Toko: "; cin >> n;
                    cout << "Lokasi: "; cin >> l;
                    insertToko(LT, alokasiToko(id, n, l));
                } else if (mA == 5) showAllToko(LT);
                // Tambahkan implementasi menu admin lainnya di sini jika diperlukan
            }
        } else if (pU == 2) menuStudiKasus(LT, LR);
        else if (pU == 3) showSemuaRiwayat(LR);
    }
    return 0;
}
