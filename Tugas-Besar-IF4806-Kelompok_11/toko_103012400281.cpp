#include "header.h"

void createListRiwayat(ListRiwayat &L) {
    L.first = nullptr;
}

void insertRiwayat(ListRiwayat &L, int id, ListPesanan keranjang) {
    addressRiwayat P = new elmRiwayat;
    P->idPelanggan = id;
    P->daftarBelanja = keranjang;
    P->next = L.first;
    L.first = P;
}

void showSemuaRiwayat(ListRiwayat L) {
    addressRiwayat P = L.first;
    cout << "\n=== SEMUA RIWAYAT PESANAN PELANGGAN ===" << endl;
    if (P == nullptr) cout << "Belum ada riwayat belanja." << endl;
    while (P != nullptr) {
        showNota(P->daftarBelanja, P->idPelanggan);
        cout << "TOTAL BAYAR: Rp " << hitungTotalBiaya(P->daftarBelanja) << endl;
        P = P->next;
    }
}

void menuStudiKasus(ListToko L, ListRiwayat &LR) {
    int pilihan = -1;
    int idPelanggan;
    string namaProd, inputTokoID;
    addressToko tokoTerpilih = nullptr;
    ListPesanan keranjang;
    createListPesanan(keranjang);

    while (tokoTerpilih == nullptr) {
        showAllToko(L);
        cout << "Masukkan ID Toko yang ingin dikunjungi: "; cin >> inputTokoID;
        int idTokoInt = 0;
        bool isDigit = true;
        for(int i=0; i<inputTokoID.length(); i++) if(inputTokoID[i] < '0' || inputTokoID[i] > '9') isDigit = false;
        if(isDigit && inputTokoID.length() > 0) {
            for(int j=0; j<inputTokoID.length(); j++) idTokoInt = idTokoInt * 10 + (inputTokoID[j] - '0');
            tokoTerpilih = searchTokoByID(L, idTokoInt);
        }
        if (tokoTerpilih == nullptr) {
            cout << ">> Toko tidak ditemukan." << endl;
            char exit; cout << "Ingin keluar mode user? (y/n): "; cin >> exit;
            if (exit == 'y') return;
        }
    }

    bool validID = false;
    while (!validID) {
        string inputID;
        cout << "Masukkan ID Pelanggan (Angka): "; cin >> inputID;
        bool isAllDigit = true;
        for(int k=0; k<inputID.length(); k++) if(inputID[k] < '0' || inputID[k] > '9') isAllDigit = false;
        if (isAllDigit && inputID.length() > 0) {
            idPelanggan = 0;
            for(int j=0; j<inputID.length(); j++) idPelanggan = idPelanggan * 10 + (inputID[j] - '0');
            validID = true;
        } else cout << ">> ID salah! Harap masukkan angka yang valid." << endl;
    }

    while (pilihan != 0) {
        cout << "\n--- MENU USER (" << idPelanggan << " @ " << tokoTerpilih->info.namaToko << ") ---" << endl;
        cout << "1. Lihat Produk Toko" << endl;
        cout << "2. Tambahkan Pesanan" << endl;
        cout << "3. Tampilkan Nota & Total" << endl;
        cout << "4. Ubah Pesanan (Update Qty)" << endl;
        cout << "5. Hapus Item Pesanan" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilihan: ";
        string inP; cin >> inP;
        if(inP.length() > 0 && inP[0] >= '0' && inP[0] <= '5') pilihan = inP[0] - '0';
        else pilihan = -1;

        if (pilihan == 1) showProdukDiToko(tokoTerpilih->firstProduk, tokoTerpilih->info.namaToko);
        else if (pilihan == 2) {
            showProdukDiToko(tokoTerpilih->firstProduk, tokoTerpilih->info.namaToko);
            cout << "Ketik Nama Produk persis: "; cin >> namaProd;
            addressProduk P = searchProduk(tokoTerpilih->firstProduk, namaProd);
            if (P != nullptr) {
                if (P->info.stok <= 0) cout << ">> Stok habis" << endl;
                else {
                    string inQ; cout << "Masukkan Jumlah (Qty): "; cin >> inQ;
                    int qty = 0; bool qV = true;
                    for(int i=0; i<inQ.length(); i++) if(inQ[i] < '0' || inQ[i] > '9') qV = false;
                    if(qV && inQ.length() > 0) {
                        for(int i=0; i<inQ.length(); i++) qty = qty * 10 + (inQ[i] - '0');
                        int qK = 0; addressPesanan c = keranjang.first;
                        while(c != nullptr) { if(c->info.namaProduk == namaProd) qK = c->info.qty; c = c->next; }
                        if (qty + qK <= P->info.stok) insertPesanan(keranjang, P->info.nama, P->info.harga, qty);
                        else cout << ">> Stok habis" << endl;
                    }
                }
            }
        } else if (pilihan == 3) {
            showNota(keranjang, idPelanggan);
            cout << "TOTAL BAYAR: Rp " << hitungTotalBiaya(keranjang) << endl;
        } else if (pilihan == 4) {
            showNota(keranjang, idPelanggan);
            cout << "Masukkan Nama Produk yang ingin diubah: "; cin >> namaProd;
            addressProduk P = searchProduk(tokoTerpilih->firstProduk, namaProd);
            if (P != nullptr) {
                if (P->info.stok <= 0) cout << ">> Stok habis" << endl;
                else {
                    string inQb; cout << "Masukkan Jumlah Baru: "; cin >> inQb;
                    int qtyB = 0; bool qVb = true;
                    for(int i=0; i<inQb.length(); i++) if(inQb[i] < '0' || inQb[i] > '9') qVb = false;
                    if(qVb && inQb.length() > 0) {
                        for(int i=0; i<inQb.length(); i++) qtyB = qtyB * 10 + (inQb[i] - '0');
                        if (qtyB <= P->info.stok) updatePesanan(keranjang, namaProd, qtyB);
                        else cout << ">> Stok habis" << endl;
                    }
                }
            }
        } else if (pilihan == 5) {
            showNota(keranjang, idPelanggan);
            cout << "Masukkan Nama Produk yang dihapus: "; cin >> namaProd;
            deletePesanan(keranjang, namaProd);
        }
    }
    if (keranjang.first != nullptr) insertRiwayat(LR, idPelanggan, keranjang);
}
