#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "MLL.h"
#include <iostream>
using namespace std;

typedef struct Node *adrNode;
struct Node {
    adrKurir info;
    adrNode left;
    adrNode right;
};

adrNode createNode(adrKurir q);
/* I.S. pointer q terdefinisi
   F.S. mengirimkan address dari alokasi sebuah elemen node tree dengan info q;
        jika alokasi berhasil maka nilai address tidak nullptr dan jika gagal nilai address nullptr */

void insertNode(adrNode &root, adrKurir p);
/* I.S. root tree bisa saja kosong
   F.S. memasukkan node dengan info p ke dalam tree terurut sesuai konsep binary search tree */

void deleteNode(adrNode &root, string id);
/* I.S. root tree mungkin kosong, id kurir terdefinisi
   F.S. menghapus node dengan ID = id dari tree jika ditemukan */

adrNode searchNode(adrNode root , string id);
/* I.S. root tree mungkin kosong, id kurir terdefinisi
   F.S. mencari apakah ada elemen tree dengan info->info.id = id;
        jika ada mengembalikan address elemen tsb, dan nullptr jika sebaliknya */

void displayNode(adrNode root);
/* I.S. root tree mungkin kosong
   F.S. menampilkan tree (ID, nama, dan rating kurir) secara InOrder */

void updateKurir(adrNode root, string id, string namaBaru, string noHPBaru, float ratingBaru);
/* I.S. pointer root, id, namaBaru, noHPBaru, dan ratingBaru terdefinisi
   F.S. jika kurir dengan info.id = id ditemukan pada tree, maka info.nama,
       info.noHP, dan info.rating diperbarui (otomatis ikut ter-update di MLL;
       nama/noHP "-" atau rating bernilai negatif berarti tidak diubah);
       jika tidak ditemukan, tree tetap */

#endif // BST_H_INCLUDED
