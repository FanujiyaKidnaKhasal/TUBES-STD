#include "MLL.h"
#include <iostream>

using namespace std;

int main() {
    int idr;
    string namar, alamat, noTelp;
    int idk;
    string namak, noHP;
    ListRestoran L;
    createListRestoran(L);

    int pilihan = -1;

    while (pilihan != 6) {
        cout << "\n==================================" << endl;
        cout << " FOOD DELIVERY MANAGEMENT SYSTEM" << endl;
        cout << "==================================" << endl;
        cout << "1. Tambah Restoran" << endl;
        cout << "2. Tambah Kurir" << endl;
        cout << "3. Tampilkan Semua Data" << endl;
        cout << "4. Hapus Restoran" << endl;
        cout << "5. Hapus Kurir" << endl;
        cout << "6. Keluar" << endl;
        cout << "==================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1 ){
            adrRestoran createElemenRestoran(string idr, string namar, string alamat, string noTelp);
            void addRestoran(ListRestoran &L, adrRestoran p);
            cout << "Masukkan ID Restoran: ";
            cin >> idr >> endl;
            cout << "Masukkan Nama Restoran: ";
            cin >> namar >> endl;
            cout << "Masukkan Alamat Restoran: ";
            cin >> alamat >> endl;
            cout << "Masukkan No Telepon Restoran: ";
            cin >> noTelp >> endl;

        }else if (pilihan == 2){
            adrKurir createElemenKurir(string idk, string namak, string noHP);
            void addKurir(adrRestoran &p, adrKurir q)
            cout << "Masukan idk kurir: ";
            cin >> idk >> endl;
            cout << "Masukan nama kurir: ";
            cin >> namak >> endl;
            cout << "Masukan noHP: ";
            cin >> noHP >> endl;

        }else if (pilihan == 3){
            cout << "---Daftar Restoran dan Kurir---" << endl;


        }else if (pilihan == 4){
            cout << "Masukkan ID Restoran yang ingin dihapus: ";
            cin >> idr;
            deleteRestoran(L, idr, p);
        }else if (pilihan == 5){

        }else if (pilihan == 6){
            cout << "Terima kasih telah menggunakan program ini!" << endl;
        }else {
            cout << "Input error!!!"
        }
    return 0;
    }
}
