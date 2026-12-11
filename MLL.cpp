#include "MLL.h"
using namespace std;

void createListRestoran(ListRestoran &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyRestoran(ListRestoran L) {
    return L.first == nullptr;
}

bool isEmptyKurir(adrRestoran p) {
    return p->firstKurir == nullptr;
}

adrRestoran createElemenRestoran(string id, string nama, string alamat) {
    adrRestoran p = new elemenRestoran;
    p->info.id = id;
    p->info.nama = nama;
    p->info.alamat = alamat;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstKurir = nullptr;
    return p;
}

adrKurir createElemenKurir(string id, string nama, string noHP) {
    adrKurir q = new elemenKurir;
    q->info.id = id;
    q->info.nama = nama;
    q->info.noHP = noHP;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void addRestoran(ListRestoran &L, adrRestoran p) {
    if (p != nullptr) {
        if (isEmptyRestoran(L)) {
            L.first = p;
            L.last = p;
        } else {
            L.last->next = p;
            p->prev = L.last;
            L.last = p;
        }
    }
}

void addKurir(adrRestoran &p, adrKurir q) {
    if (p != nullptr && q != nullptr) {
        if (isEmptyKurir(p)) {
            p->firstKurir = q;
        } else {
            adrKurir r = p->firstKurir;

            while (r->next != nullptr) {
                r = r->next;
            }

            r->next = q;
            q->prev = r;
        }
    }`
}

void deleteRestoran(ListRestoran &L, string id, adrRestoran &p) {
    p = nullptr;
    adrRestoran r = L.first;
    while (r != nullptr && r->info.id != id) {
        r = r->next;
    }
    if (r != nullptr) {
        p = r;
        if (r == L.first && r == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else if (r == L.first) {
            L.first = r->next;
            L.first->prev = nullptr;
        } else if (r == L.last) {
            L.last = r->prev;
            L.last->next = nullptr;
        } else {
            r->prev->next = r->next;
            r->next->prev = r->prev;
        }
        p->next = nullptr;
        p->prev = nullptr;
    }
}

void deleteKurir(adrRestoran p, string id, adrKurir &q) {
    q = nullptr;
    if (p != nullptr) {
        adrKurir r = p->firstKurir;
        while (r != nullptr && r->info.id != id) {
            r = r->next;
        }
        if (r != nullptr) {
            q = r;
            if (r == p->firstKurir) {
                p->firstKurir = r->next;
                if (p->firstKurir != nullptr) {
                    p->firstKurir->prev = nullptr;
                }
            } else {
                r->prev->next = r->next;

                if (r->next != nullptr) {
                    r->next->prev = r->prev;
                }
            }
            q->next = nullptr;
            q->prev = nullptr;
        }
    }
}

