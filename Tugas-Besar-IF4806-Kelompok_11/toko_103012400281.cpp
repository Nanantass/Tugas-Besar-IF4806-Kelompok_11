#include "toko.h"

void menuStudiKasus(ListToko L) {
    int pilihan = -1;
    string idPelanggan, namaProd;
    int nomorToko;

    addressToko tokoTerpilih = nullptr;
    ListPesanan keranjang;
    createListPesanan(keranjang);

    while (tokoTerpilih == nullptr) {
        showAllToko(L);
        cout << "Pilih Nomor Toko (cth: 1): ";
        cin >> nomorToko;

        tokoTerpilih = searchTokoByNomor(L, nomorToko);

        if (tokoTerpilih == nullptr) {
            cout << ">> Toko nomor " << nomorToko << " tidak ditemukan.\n";
            char exit;
            cout << "Ingin keluar mode user? (y/n): "; cin >> exit;
            if (exit == 'y') return;
        }
    }

    cout << "\n>> Selamat datang di Indoapril cabang " << tokoTerpilih->info.namaToko << endl;
    cout << "Masukkan ID Pelanggan: ";
    cin >> idPelanggan;

    while (pilihan != 0) {
        cout << "\n--- MENU USER (" << idPelanggan << " Indoapril " << tokoTerpilih->info.namaToko << ") ---" << endl;
        cout << "1. Lihat Produk Toko" << endl;
        cout << "2. Tambahkan Pesanan" << endl;
        cout << "3. Tampilkan Nota & Total" << endl;
        cout << "4. Hapus Item Pesanan" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
             showProdukDiToko(tokoTerpilih->firstProduk, tokoTerpilih->info.namaToko);

        } else if (pilihan == 2) {
            showProdukDiToko(tokoTerpilih->firstProduk, tokoTerpilih->info.namaToko);
            cout << "Ketik Nama Produk persis (cth: Roti): ";
            cin >> namaProd;
            addressProduk P = searchProduk(tokoTerpilih->firstProduk, namaProd);

            if (P != nullptr) {
                int qty;
                cout << "Masukkan Jumlah (Qty): ";
                cin >> qty;
                if (qty <= P->info.stok) {
                     insertPesanan(keranjang, P->info.nama, P->info.harga, qty);
                } else {
                    cout << ">> Stok tidak cukup!" << endl;
                }
            } else {
                cout << ">> Produk tidak valid atau salah ketik!" << endl;
            }

        } else if (pilihan == 3) {
            showNota(keranjang, idPelanggan);
            int total = hitungTotalBiaya(keranjang);
            cout << "TOTAL BAYAR: Rp " << total << endl;

        } else if (pilihan == 4) {
            showNota(keranjang, idPelanggan);
            cout << "Masukkan Nama Produk yang dihapus: ";
            cin >> namaProd;
            deletePesanan(keranjang, namaProd);
        }
    }
}
