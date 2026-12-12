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
void insertNode(adrNode &root, adrKurir p);
void deleteNode(adrNode &root, string id);
adrNode searchNode(adrNode root , string id);
void displayNode(adrNode root);

#endif // BST_H_INCLUDED
