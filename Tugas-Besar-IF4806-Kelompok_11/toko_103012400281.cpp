#include "header.h"

void menuStudiKasus(ListToko L) {
    int pilihan = -1;
    int idPelanggan;
    string namaProd;
    int idTokoDipilih;

    addressToko tokoTerpilih = nullptr;
    ListPesanan keranjang;
    createListPesanan(keranjang);

    while (tokoTerpilih == nullptr) {
        showAllToko(L);
        cout << "Masukkan ID Toko yang ingin dikunjungi: ";
        cin >> idTokoDipilih;

        tokoTerpilih = searchTokoByID(L, idTokoDipilih);

        if (tokoTerpilih == nullptr) {
            cout << ">> Toko dengan ID " << idTokoDipilih << " tidak ditemukan.\n";
            char exit;
            cout << "Ingin keluar mode user? (y/n): "; cin >> exit;
            if (exit == 'y') return;
        }
    }

    cout << "\n>> Selamat datang di Indoapril cabang " << tokoTerpilih->info.namaToko << endl;

    bool validID = false;
    while (!validID) {
        cout << "Masukkan ID Pelanggan (Angka): ";
        cin >> idPelanggan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ">> ID salah! Harap masukkan angka yang valid." << endl;
        } else {
            validID = true;
        }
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
                    cout << ">> Stok tidak cukup! Sisa: " << P->info.stok << endl;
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
            cout << "Masukkan Nama Produk yang ingin diubah: ";
            cin >> namaProd;

            addressProduk P = searchProduk(tokoTerpilih->firstProduk, namaProd);

            if (P != nullptr) {
                int qtyBaru;
                cout << "Masukkan Jumlah Baru: "; cin >> qtyBaru;
                if (qtyBaru <= P->info.stok) {
                    updatePesanan(keranjang, namaProd, qtyBaru);
                } else {
                    cout << ">> Gagal ubah! Stok toko hanya tersedia: " << P->info.stok << endl;
                }
            } else {
                cout << ">> Produk tidak ditemukan di data toko." << endl;
            }

        } else if (pilihan == 5) {
            showNota(keranjang, idPelanggan);
            cout << "Masukkan Nama Produk yang dihapus: ";
            cin >> namaProd;
            deletePesanan(keranjang, namaProd);
        }
    }
}
