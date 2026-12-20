#include "MLL.h"
#include <iomanip>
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

adrRestoran createElemenRestoran(string id, string nama, string alamat, float rating) {
    adrRestoran p = new elemenRestoran;
    p->info.id = id;
    p->info.nama = nama;
    p->info.alamat = alamat;
    p->info.rating = rating;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstKurir = nullptr;
    return p;
}

adrKurir createElemenKurir(string id, string nama, string noHP, float rating) {
    adrKurir q = new elemenKurir;
    q->info.id = id;
    q->info.nama = nama;
    q->info.noHP = noHP;
    q->info.rating = rating;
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
            p->next = L.first;
            L.first->prev = p;
            L.first = p;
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
    }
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

adrRestoran searchRestoran(ListRestoran L, string id) {
    adrRestoran p = L.first;
    while (p != nullptr && p->info.id != id) {
        p = p->next;
    }
    return p;
}

adrKurir searchKurir(adrRestoran p, string id) {
    adrKurir q = nullptr;
    if (p != nullptr) {
        q = p->firstKurir;
        while (q != nullptr && q->info.id != id) {
            q = q->next;
        }
    }
    return q;
}

bool restoranAda(ListRestoran L, string id) {
    return searchRestoran(L, id) != nullptr;
}

bool kurirAda(ListRestoran L, string id) {
    bool ada = false;
    adrRestoran p = L.first;
    while (p != nullptr && !ada) {
        if (searchKurir(p, id) != nullptr) {
            ada = true;
        }
        p = p->next;
    }
    return ada;
}

void displaySemua(ListRestoran L) {
    adrRestoran p = L.first;
    while (p != nullptr) {
        cout << "Restoran: " << p->info.id << " | " << p->info.nama
             << " | " << p->info.alamat << " | Rating: " << p->info.rating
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
        p = p->next;
    }
}

void updateRestoran(ListRestoran &L, string id, string namaBaru, string alamatBaru, float ratingBaru) {
    adrRestoran p = searchRestoran(L, id);
    if (p != nullptr) {
        if (namaBaru != "-") {
            p->info.nama = namaBaru;
        }
        if (alamatBaru != "-") {
            p->info.alamat = alamatBaru;
        }
        if (ratingBaru >= 0 && ratingBaru <= 5) {
            p->info.rating = ratingBaru;
        }
    }
}

void updateKurir(adrRestoran p, string id, string namaBaru, string noHPBaru, float ratingBaru) {
    adrKurir q = searchKurir(p, id);
    if (q != nullptr) {
        if (namaBaru != "-") {
            q->info.nama = namaBaru;
        }
        if (noHPBaru != "-") {
            q->info.noHP = noHPBaru;
        }
        if (ratingBaru >= 0 && ratingBaru <= 5) {
            q->info.rating = ratingBaru;
        }
    }
}

int hitungKurir(adrRestoran p) {
    int jumlah = 0;
    if (p != nullptr) {
        adrKurir q = p->firstKurir;
        while (q != nullptr) {
            jumlah++;
            q = q->next;
        }
    }
    return jumlah;
}

int hitungRestoran(ListRestoran L) {
    int jumlah = 0;
    adrRestoran p = L.first;
    while (p != nullptr) {
        jumlah++;
        p = p->next;
    }
    return jumlah;
}

void filterRestoranRatingTertinggi(ListRestoran L) {
    int n = hitungRestoran(L);
    if (n == 0) {
        cout << "Belum ada restoran." << endl;
    } else {
        adrRestoran *arr = new adrRestoran[n];
        adrRestoran p = L.first;
        int i = 0;
        while (p != nullptr) {
            arr[i] = p;
            i++;
            p = p->next;
        }

        for (int j = 1; j < n; j++) {
            adrRestoran temp = arr[j];
            int k = j - 1;
            while (k >= 0 && arr[k]->info.rating < temp->info.rating) {
                arr[k + 1] = arr[k];
                k--;
            }
            arr[k + 1] = temp;
        }

        for (i = 0; i < n; i++) {
            cout << i + 1 << ". " << arr[i]->info.id << " | " << arr[i]->info.nama
                 << " | " << arr[i]->info.alamat
                 << " | Rating: " << arr[i]->info.rating
                 << " | Jumlah Kurir: " << hitungKurir(arr[i]) << endl;
        }
        delete[] arr;
    }
}

int hitungSemuaKurir(ListRestoran L) {
    int jumlah = 0;
    adrRestoran p = L.first;
    while (p != nullptr) {
        jumlah = jumlah + hitungKurir(p);
        p = p->next;
    }
    return jumlah;
}

struct PasanganKurir {
    adrKurir kurir;
    adrRestoran restoran;
};

void filterKurirRatingTertinggi(ListRestoran L) {
    int n = hitungSemuaKurir(L);
    if (n == 0) {
        cout << "Belum ada kurir." << endl;
    } else {
        PasanganKurir *arr = new PasanganKurir[n];
        int i = 0;
        adrRestoran p = L.first;
        while (p != nullptr) {
            adrKurir q = p->firstKurir;
            while (q != nullptr) {
                arr[i].kurir = q;
                arr[i].restoran = p;
                i++;
                q = q->next;
            }
            p = p->next;
        }

        for (int j = 1; j < n; j++) {
            PasanganKurir temp = arr[j];
            int k = j - 1;
            while (k >= 0 && arr[k].kurir->info.rating < temp.kurir->info.rating) {
                arr[k + 1] = arr[k];
                k--;
            }
            arr[k + 1] = temp;
        }

        for (i = 0; i < n; i++) {
            cout << i + 1 << ". " << arr[i].kurir->info.id << " | " << arr[i].kurir->info.nama
                 << " | " << arr[i].kurir->info.noHP
                 << " | Rating: "  << arr[i].kurir->info.rating << endl;
            cout << "   Restoran asal: " << arr[i].restoran->info.id << " | "
                 << arr[i].restoran->info.nama << " | " << arr[i].restoran->info.alamat << endl;
        }
        delete[] arr;
    }
}
