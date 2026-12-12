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
};

struct Kurir {
    string id;
    string nama;
    string noHP;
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

void createListRestoran(ListRestoran &L);
bool isEmptyRestoran(ListRestoran L);
bool isEmptyKurir(adrRestoran p);
adrRestoran createElemenRestoran(string id, string nama, string alamat);
adrKurir createElemenKurir(string id, string nama, string noHP);
void addRestoran(ListRestoran &L, adrRestoran p);
void addKurir(adrRestoran &p, adrKurir q);
void deleteRestoran(ListRestoran &L, string id, adrRestoran &p);
void deleteKurir(adrRestoran p, string id, adrKurir &q);
adrRestoran searchRestoran(ListRestoran L, string id);
adrKurir searchKurir(adrRestoran p, string id);
bool restoranAda(ListRestoran L, string id);
bool kurirAda(ListRestoran L, string id);
void displaySemua(ListRestoran L);

#endif // MLL_H_INCLUDED
