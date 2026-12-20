#include <iostream>
#include "MLL.h"
#include "BST.h"

using namespace std;

int main() {
    string idR, namaR, alamat;
    string idK, namaK, noHP;
    float rating, ratingK;
    ListRestoran L;
    createListRestoran(L);
    adrNode root = nullptr;

    // DATA DUMMY
    adrRestoran r1 = createElemenRestoran("R01", "WarungBudi", "JlMerdeka", 4.5);
    adrRestoran r2 = createElemenRestoran("R02", "AyamGeprek", "JlSudirman", 4.8);
    adrRestoran r3 = createElemenRestoran("R03", "BaksoMantap", "JlAsia", 4.2);
    addRestoran(L, r1);
    addRestoran(L, r2);
    addRestoran(L, r3);

    adrKurir k;

    k = createElemenKurir("K04", "Andi", "0811111", 4.6);
    addKurir(r1, k);
    insertNode(root, k);
    k = createElemenKurir("K02", "Bayu", "0822222", 4.2);
    addKurir(r1, k);
    insertNode(root, k);
    k = createElemenKurir("K06", "Citra", "0833333", 4.9);
    addKurir(r1, k);
    insertNode(root, k);

    k = createElemenKurir("K01", "Dewi", "0844444", 4.7);
    addKurir(r2, k);
    insertNode(root, k);

    k = createElemenKurir("K03", "Eko", "0855555", 4.0);
    addKurir(r3, k);
    insertNode(root, k);
    k = createElemenKurir("K05", "Fajar", "0866666", 4.8);
    addKurir(r3, k);
    insertNode(root, k);

    int pilihan = -1;
    while (pilihan != 13) {
        cout << "\n==================================" << endl;
        cout << " FOOD DELIVERY MANAGEMENT SYSTEM" << endl;
        cout << "==================================" << endl;
        cout << "1. Tambah Restoran" << endl;
        cout << "2. Tambah Kurir (MLL + BST)" << endl;
        cout << "3. Tampilkan Semua Data" << endl;
        cout << "4. Hapus Restoran" << endl;
        cout << "5. Hapus Kurir (MLL + BST)" << endl;
        cout << "6. Cari Restoran" << endl;
        cout << "7. Cari Kurir (MLL)" << endl;
        cout << "8. Cari Kurir (BST)" << endl;
        cout << "9. Update Restoran" << endl;
        cout << "10. Update Kurir (MLL + BST)" << endl;
        cout << "11. Tampilkan Kurir" << endl;
        cout << "12. Filter Rating Tertinggi" << endl;
        cout << "13. Keluar" << endl;
        cout << "==================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "Masukkan ID Restoran: ";
            cin >> idR;
            cout << "Masukkan Nama Restoran: ";
            cin >> namaR;
            cout << "Masukkan Alamat Restoran: ";
            cin >> alamat;
            cout << "Masukkan Rating Restoran (0 - 5): ";
            cin >> rating;
            if (rating < 0 || rating > 5) {
                cout << "Rating harus antara 0 sampai 5!" << endl;
            } else if (restoranAda(L, idR)) {
                cout << "ID restoran sudah ada!" << endl;
            } else {
                addRestoran(L, createElemenRestoran(idR, namaR, alamat, rating));
            }

        } else if (pilihan == 2) {
            cout << "Masukkan ID Restoran: ";
            cin >> idR;
            adrRestoran p = searchRestoran(L, idR);
            if (p == nullptr) {
                cout << "Restoran tidak ditemukan!" << endl;
            } else {
                cout << "Masukkan ID Kurir: ";
                cin >> idK;
                cout << "Masukkan Nama Kurir: ";
                cin >> namaK;
                cout << "Masukkan No HP: ";
                cin >> noHP;
                cout << "Masukkan Rating Kurir (0 - 5): ";
                cin >> ratingK;
                if (ratingK < 0 || ratingK > 5) {
                    cout << "Rating harus antara 0 sampai 5!" << endl;
                } else if (kurirAda(L, idK)) {
                    cout << "ID kurir sudah dipakai!" << endl;
                } else {
                    adrKurir q = createElemenKurir(idK, namaK, noHP, ratingK);
                    addKurir(p, q);
                    insertNode(root, q);
                }
            }

        } else if (pilihan == 3) {
            cout << "---Daftar Restoran dan Kurir---" << endl;
            displaySemua(L);

        } else if (pilihan == 4) {
            cout << "Masukkan ID Restoran yang ingin dihapus: ";
            cin >> idR;
            adrRestoran p;
            deleteRestoran(L, idR, p);
            if (p == nullptr) {
                cout << "Restoran tidak ditemukan!" << endl;
            } else {
                adrKurir q = p->firstKurir;
                while (q != nullptr) {
                    adrKurir next = q->next;
                    deleteNode(root, q->info.id);
                    delete q;
                    q = next;
                }
                delete p;
                cout << "Restoran dan semua kurirnya dihapus." << endl;
            }

        } else if (pilihan == 5) {
            cout << "Masukkan ID Restoran: ";
            cin >> idR;
            cout << "Masukkan ID Kurir yang ingin dihapus: ";
            cin >> idK;
            adrRestoran p = searchRestoran(L, idR);
            if (p == nullptr) {
                cout << "Restoran tidak ditemukan!" << endl;
            } else {
                adrKurir q;
                deleteKurir(p, idK, q);
                if (q == nullptr) {
                    cout << "Kurir tidak ditemukan!" << endl;
                } else {
                    deleteNode(root, idK);
                    delete q;
                    cout << "Kurir dihapus dari MLL dan BST." << endl;
                }
            }

        } else if (pilihan == 6) {
            cout << "Masukkan ID Restoran yang dicari: ";
            cin >> idR;
            adrRestoran p = searchRestoran(L, idR);
            if (p == nullptr) {
                cout << "Restoran tidak ditemukan!" << endl;
            } else {
                cout << "Restoran ditemukan: " << p->info.id << " | "
                     << p->info.nama << " | " << p->info.alamat << " | Rating: " << p->info.rating
                     << " | Jumlah Kurir: " << hitungKurir(p) << endl;
                adrKurir q = p->firstKurir;
                if (q == nullptr) {
                    cout << "   (tidak ada kurir)" << endl;
                }
                while (q != nullptr) {
                    cout << "   Kurir: " << q->info.id << " | " << q->info.nama
                         << " | " << q->info.noHP << " | Rating: " << q->info.rating << endl;
                    q = q->next;
                }
            }

        } else if (pilihan == 7) {
            cout << "Masukkan ID Kurir yang dicari: ";
            cin >> idK;
            bool ketemu = false;
            adrRestoran p = L.first;
            while (p != nullptr && !ketemu) {
                adrKurir q = searchKurir(p, idK);
                if (q != nullptr) {
                    ketemu = true;
                    cout << "Kurir ditemukan: " << q->info.id << " | "
                         << q->info.nama << " | " << q->info.noHP << " | Rating: " << q->info.rating << endl;
                    cout << "Milik restoran: " << p->info.nama << endl;
                }
                p = p->next;
            }
            if (!ketemu) {
                cout << "Kurir tidak ditemukan di MLL!" << endl;
            }

        } else if (pilihan == 8) {
            cout << "Masukkan ID Kurir yang dicari: ";
            cin >> idK;
            adrNode n = searchNode(root, idK);
            if (n == nullptr) {
                cout << "Kurir tidak ditemukan di BST!" << endl;
            } else {
                cout << "Kurir ditemukan: " << n->info->info.id << " | "
                     << n->info->info.nama << " | " << n->info->info.noHP << " | Rating: " << n->info->info.rating << endl;
                adrRestoran p = L.first;
                while (p != nullptr) {
                    if (searchKurir(p, idK) != nullptr) {
                        cout << "Milik restoran: " << p->info.nama << endl;
                    }
                    p = p->next;
                }
            }

        } else if (pilihan == 9) {
            cout << "Masukkan ID Restoran yang ingin diupdate: ";
            cin >> idR;
            adrRestoran p = searchRestoran(L, idR);
            if (p == nullptr) {
                cout << "Restoran tidak ditemukan!" << endl;
            } else {
                cout << "Nama lama: " << p->info.nama << " | Alamat lama: " << p->info.alamat
                     << " | Rating lama: " << p->info.rating << endl;
                cout << "Nama baru (ketik - jika tidak diubah): ";
                cin >> namaR;
                cout << "Alamat baru (ketik - jika tidak diubah): ";
                cin >> alamat;
                cout << "Rating baru 0 - 5 (ketik -1 jika tidak diubah): ";
                cin >> rating;
                updateRestoran(L, idR, namaR, alamat, rating);
                cout << "Data restoran berhasil diupdate." << endl;
            }

        } else if (pilihan == 10) {
            cout << "Masukkan ID Restoran: ";
            cin >> idR;
            adrRestoran p = searchRestoran(L, idR);
            if (p == nullptr) {
                cout << "Restoran tidak ditemukan!" << endl;
            } else {
                cout << "Masukkan ID Kurir yang ingin diupdate: ";
                cin >> idK;
                adrKurir q = searchKurir(p, idK);
                if (q == nullptr) {
                    cout << "Kurir tidak ditemukan!" << endl;
                } else {
                    cout << "Nama lama: " << q->info.nama << " | No HP lama: " << q->info.noHP
                         << " | Rating lama: "  << q->info.rating << endl;
                    cout << "Nama baru (ketik - jika tidak diubah): ";
                    cin >> namaK;
                    cout << "No HP baru (ketik - jika tidak diubah): ";
                    cin >> noHP;
                    cout << "Rating baru 0 - 5 (ketik -1 jika tidak diubah): ";
                    cin >> ratingK;

                    updateKurir(p, idK, namaK, noHP, ratingK);
                    updateKurir(root, idK, namaK, noHP, ratingK);

                    cout << "Data kurir berhasil diupdate (MLL & BST)." << endl;
                }
            }



        } else if (pilihan == 11) {
            cout << "---Daftar Kurir (Inorder)---" << endl;
            displayNode(root);

        } else if (pilihan == 12) {
            int sub;
            cout << "---Filter Rating Tertinggi---" << endl;
            cout << "1. Restoran (beserta jumlah kurir)" << endl;
            cout << "2. Kurir (beserta restoran asal)" << endl;
            cout << "Pilih: ";
            cin >> sub;
            if (sub == 1) {
                cout << "---Restoran Rating Tertinggi (Menurun)---" << endl;
                filterRestoranRatingTertinggi(L);
            } else if (sub == 2) {
                cout << "---Kurir Rating Tertinggi (Menurun)---" << endl;
                filterKurirRatingTertinggi(L);
            } else {
                cout << "Input error!!!" << endl;
            }

        } else if (pilihan == 13) {
            cout << "Terima kasih telah menggunakan program ini!" << endl;
        } else {
            cout << "Input error!!!" << endl;
        }
    }
    return 0;
}
