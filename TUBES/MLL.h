#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
using namespace std;

typedef struct elemenRestoran *adrRestoran;
typedef struct elemenKurir *adrKurir;

struct Restoran {
    string id;
    string nama;
    string alamat;
    float rating;
};

struct Kurir {
    string id;
    string nama;
    string noHP;
    float rating;
};

struct elemenRestoran {
    Restoran info;
    adrRestoran next;
    adrRestoran prev;
    adrKurir firstKurir;
};

struct elemenKurir {
    Kurir info;
    adrKurir next;
    adrKurir prev;
};

struct ListRestoran {
    adrRestoran first;
    adrRestoran last;
};

struct PasanganKurir {
    adrKurir kurir;
    adrRestoran restoran;
};

void createListRestoran(ListRestoran &L);
/*  I.S. sembarang
    F.S. terbentuk list restoran kosong */

bool isEmptyRestoran(ListRestoran L);
/*  I.S. ListRestoran L terdefinisi
    F.S. mengembalikan nilai true jika list restoran kosong, false jika sebaliknya */

bool isEmptyKurir(adrRestoran p);
/*  I.S. pointer p terdefinisi
    F.S. mengembalikan nilai true jika list kurir pada restoran p kosong, false jika sebaliknya */

adrRestoran createElemenRestoran(string id, string nama, string alamat, float rating);
/*  I.S. id, nama, alamat, dan rating terdefinisi
    F.S. mengirimkan address dari alokasi sebuah elemen restoran; jika alokasi berhasil
        nilai address tidak nullptr dan jika gagal nilai address nullptr */

adrKurir createElemenKurir(string id, string nama, string noHP, float rating);
/*  I.S. id, nama, noHP, dan rating terdefinisi
    F.S. mengirimkan address dari alokasi sebuah elemen kurir; jika alokasi berhasil
        nilai address tidak nullptr dan jika gagal nilai address nullptr */

void addRestoran(ListRestoran &L, adrRestoran p);
/*  I.S. sembarang, p sudah dialokasikan
    F.S. menempatkan elemen beralamat p pada awal list (insert first) */

void addKurir(adrRestoran &p, adrKurir q);
/*  I.S. sembarang, q sudah dialokasikan
    F.S. menempatkan elemen beralamat q pada akhir list kurir p (insert last) */

void deleteRestoran(ListRestoran &L, string id, adrRestoran &p);
/*  I.S. list mungkin kosong, id restoran terdefinisi
    F.S. jika ada elemen list restoran dengan info.id = id, maka p adalah alamat
        elemen tersebut dan dilepas dari list; list mungkin menjadi kosong.
        jika tidak ada maka p bernilai nullptr dan list tetap */

void deleteKurir(adrRestoran p, string id, adrKurir &q);
/*  I.S. restoran p terdefinisi, id kurir terdefinisi
    F.S. jika ada elemen list kurir pada p dengan info.id = id, maka q adalah alamat
        elemen tersebut dan dilepas dari list kurir; list mungkin menjadi kosong.
        jika tidak ada maka q bernilai nullptr dan list tetap */

adrRestoran searchRestoran(ListRestoran L, string id);
/*  I.S. ListRestoran L dan id terdefinisi
    F.S. mencari apakah ada elemen list restoran dengan info.id = id;
        jika ada mengembalikan address elemen tsb, dan nullptr jika sebaliknya */

adrKurir searchKurir(adrRestoran p, string id);
/*  I.S. restoran p dan id terdefinisi
    F.S. mencari apakah ada elemen list kurir pada p dengan info.id = id;
        jika ada mengembalikan address elemen tsb, dan nullptr jika sebaliknya */

bool restoranAda(ListRestoran L, string id);
/*  I.S. ListRestoran L dan id terdefinisi
    F.S. mengembalikan true jika elemen list restoran dengan info.id = id ada,
        dan false jika tidak ada */

bool kurirAda(ListRestoran L, string id);
/*  I.S. ListRestoran L dan id terdefinisi
    F.S. mengembalikan true jika elemen list kurir dengan info.id = id ada di salah satu restoran,
        dan false jika tidak ada */

void displaySemua(ListRestoran L);
/*  I.S. list mungkin kosong
    F.S. jika list tidak kosong menampilkan semua info restoran dan kurir yang ada pada list */

void updateRestoran(ListRestoran &L, string id, string namaBaru, string alamatBaru, float ratingBaru);
/* I.S. ListRestoran L, id, namaBaru, alamatBaru, dan ratingBaru terdefinisi
   F.S. jika restoran dengan info.id = id ditemukan, maka info.nama, info.alamat, dan info.rating diperbarui
       (nama/alamat "-" atau rating bernilai negatif berarti tidak diubah);
       jika tidak ditemukan, list tetap */

void updateKurir(adrRestoran p, string id, string namaBaru, string noHPBaru, float ratingBaru);
/* I.S. pointer restoran p, id, namaBaru, noHPBaru, dan ratingBaru terdefinisi
   F.S. jika kurir dengan info.id = id ditemukan pada restoran p, maka info.nama,
       info.noHP, dan info.rating diperbarui (otomatis ikut ter-update di BST;
       nama/noHP "-" atau rating bernilai negatif berarti tidak diubah);
       jika tidak ditemukan, list tetap */

int hitungKurir(adrRestoran p);
/*  I.S. pointer p terdefinisi
    F.S. mengembalikan jumlah kurir pada list kurir restoran p */

int hitungRestoran(ListRestoran L);
/*  I.S. ListRestoran L terdefinisi
    F.S. mengembalikan jumlah restoran pada list */

int hitungSemuaKurir(ListRestoran L);
/*  I.S. ListRestoran L terdefinisi
    F.S. mengembalikan jumlah seluruh kurir dari semua restoran pada list */

void filterRestoranRatingTertinggi(ListRestoran L);
/*  I.S. list mungkin kosong
    F.S. menampilkan semua restoran terurut menurun berdasarkan rating (tertinggi ke terendah),
        lengkap dengan jumlah kurir yang dimiliki tiap restoran; urutan list asli tidak berubah */

void filterKurirRatingTertinggi(ListRestoran L);
/*  I.S. list mungkin kosong
    F.S. menampilkan semua kurir terurut menurun berdasarkan rating (tertinggi ke terendah),
        lengkap dengan data restoran asal tiap kurir; urutan list asli tidak berubah */

#endif // MLL_H_INCLUDED
