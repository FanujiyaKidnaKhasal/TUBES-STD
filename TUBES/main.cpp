#include <iostream>
#include "MLL.h"
#include "BST.h"

using namespace std;

int main() {
    string idR, namaR, alamat;
    string idK, namaK, noHP;
    ListRestoran L;
    createListRestoran(L);
    adrNode root = nullptr;

    // ===== DATA DUMMY =====
    adrRestoran r1 = createElemenRestoran("R01", "WarungBudi", "JlMerdeka");
    adrRestoran r2 = createElemenRestoran("R02", "AyamGeprek", "JlSudirman");
    adrRestoran r3 = createElemenRestoran("R03", "BaksoMantap", "JlAsia");
    addRestoran(L, r1);
    addRestoran(L, r2);
    addRestoran(L, r3);

    adrKurir k;

    k = createElemenKurir("K04", "Andi", "0811111");
    addKurir(r1, k);
    insertNode(root, k);
    k = createElemenKurir("K02", "Bayu", "0822222");
    addKurir(r1, k);
    insertNode(root, k);
    k = createElemenKurir("K06", "Citra", "0833333");
    addKurir(r1, k);
    insertNode(root, k);

    k = createElemenKurir("K01", "Dewi", "0844444");
    addKurir(r2, k);
    insertNode(root, k);

    k = createElemenKurir("K03", "Eko", "0855555");
    addKurir(r3, k);
    insertNode(root, k);
    k = createElemenKurir("K05", "Fajar", "0866666");
    addKurir(r3, k);
    insertNode(root, k);
    // ======================

    int pilihan = -1;

    while (pilihan != 12) {
        cout << "\n==================================" << endl;
        cout << " FOOD DELIVERY MANAGEMENT SYSTEM" << endl;
        cout << "==================================" << endl;
        cout << "--- MLL ---" << endl;
        cout << "1. Tambah Restoran" << endl;
        cout << "2. Tambah Kurir (MLL + BST)" << endl;
        cout << "3. Tampilkan Semua Data" << endl;
        cout << "4. Hapus Restoran" << endl;
        cout << "5. Hapus Kurir" << endl;
        cout << "6. Cari Restoran" << endl;
        cout << "7. Cari Kurir (MLL)" << endl;
        cout << "8. Update Restoran" << endl;
        cout << "9. Update Kurir" << endl;
        cout << "--- BST ---" << endl;
        cout << "10. Cari Kurir (BST)" << endl;
        cout << "11. Tampilkan Kurir" << endl;
        cout << "12. Keluar" << endl;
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
            if (restoranAda(L, idR)) {
                cout << "ID restoran sudah ada!" << endl;
            } else {
                addRestoran(L, createElemenRestoran(idR, namaR, alamat));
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
                if (kurirAda(L, idK)) {
                    cout << "ID kurir sudah dipakai!" << endl;
                } else {
                    adrKurir q = createElemenKurir(idK, namaK, noHP);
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
                     << p->info.nama << " | " << p->info.alamat << endl;
                adrKurir q = p->firstKurir;
                if (q == nullptr) {
                    cout << "   (tidak ada kurir)" << endl;
                }
                while (q != nullptr) {
                    cout << "   Kurir: " << q->info.id << " | " << q->info.nama
                         << " | " << q->info.noHP << endl;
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
                         << q->info.nama << " | " << q->info.noHP << endl;
                    cout << "Milik restoran: " << p->info.nama << endl;
                }
                p = p->next;
            }
            if (!ketemu) {
                cout << "Kurir tidak ditemukan di MLL!" << endl;
            }
            
        } else if (pilihan == 8) {
            cout << "Masukkan ID Restoran yang ingin diupdate: ";
            cin >> idR;
            adrRestoran p = searchRestoran(L, idR);
            if (p == nullptr) {
                cout << "Restoran tidak ditemukan!" << endl;
            } else {
                cout << "Nama lama: " << p->info.nama << " | Alamat lama: " << p->info.alamat << endl;
                cout << "Nama baru (ketik - jika tidak diubah): ";
                getline(cin >> ws, namaR);
                cout << "Alamat baru (ketik - jika tidak diubah): ";
                getline(cin >> ws, alamat);
                updateRestoran(L, idR, namaR, alamat);
                cout << "Data restoran berhasil diupdate." << endl;
            }

        } else if (pilihan == 9) {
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
                    cout << "Nama lama: " << q->info.nama << " | No HP lama: " << q->info.noHP << endl;
                    cout << "Nama baru (ketik - jika tidak diubah): ";
                    getline(cin >> ws, namaK);
                    cout << "No HP baru (ketik - jika tidak diubah): ";
                    cin >> noHP;
                    updateKurir(p, idK, namaK, noHP);
                    cout << "Data kurir berhasil diupdate (MLL & BST)." << endl;
                }
            }
            
        } else if (pilihan == 10) {
            cout << "Masukkan ID Kurir yang dicari: ";
            cin >> idK;
            adrNode n = searchNode(root, idK);
            if (n == nullptr) {
                cout << "Kurir tidak ditemukan di BST!" << endl;
            } else {
                cout << "Kurir ditemukan: " << n->info->info.id << " | "
                     << n->info->info.nama << " | " << n->info->info.noHP << endl;
                adrRestoran p = L.first;
                while (p != nullptr) {
                    if (searchKurir(p, idK) != nullptr) {
                        cout << "Milik restoran: " << p->info.nama << endl;
                    }
                    p = p->next;
                }
            }

        } else if (pilihan == 11) {
            cout << "---Daftar Kurir (BST, urut ID)---" << endl;
            displayNode(root);

        } else if (pilihan == 12) {
            cout << "Terima kasih telah menggunakan program ini!" << endl;
        } else {
            cout << "Input error!!!" << endl;
        }
    }
    return 0;
}
