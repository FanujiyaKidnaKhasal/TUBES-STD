#include "BST.h"
using namespace std;

adrNode createNode(adrKurir q) {
    adrNode p = new Node;
    p->info = q;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertNode(adrNode &root, adrKurir p) {
    if (root == nullptr) {
        root = createNode(p);
    } else if (p->info.id < root->info->info.id) {
        insertNode(root->left, p);
    } else {
        insertNode(root->right, p);
    }
}

void deleteNode(adrNode &root, string id) {
    if (root != nullptr) {
        if (id < root->info->info.id) {
            deleteNode(root->left, id);
        } else if (id > root->info->info.id) {
            deleteNode(root->right, id);
        } else {
            if (root->left == nullptr) {
                adrNode t = root;
                root = root->right;
                delete t;
            } else if (root->right == nullptr) {
                adrNode t = root;
                root = root->left;
                delete t;
            } else {
                adrNode m = root->right;
                while (m->left != nullptr) {
                    m = m->left;
                }
                root->info = m->info;
                deleteNode(root->right, m->info->info.id);
            }
        }
    }
}

adrNode searchNode(adrNode root, string id) {
    adrNode p = nullptr;
    if (root != nullptr) {
        if (root->info->info.id == id) {
            p = root;
        } else if (id < root->info->info.id) {
            p = searchNode(root->left, id);
        } else {
            p = searchNode(root->right, id);
        }
    }
    return p;
}

void displayNode(adrNode root) {
    if (root != nullptr) {
        displayNode(root->left);
        cout << root->info->info.id << " - " << root->info->info.nama
             << " | Rating: "  << root->info->info.rating << endl;
        displayNode(root->right);
    }
}

void updateKurir(adrNode root, string id, string namaBaru, string noHPBaru, float ratingBaru) {
    adrNode n = searchNode(root, id);
    if (n != nullptr) {
        if (namaBaru != "-") {
            n->info->info.nama = namaBaru;
        }
        if (noHPBaru != "-") {
            n->info->info.noHP = noHPBaru;
        }
        if (ratingBaru >= 0 && ratingBaru <= 5) {
            n->info->info.rating = ratingBaru;
        }
    }
}
