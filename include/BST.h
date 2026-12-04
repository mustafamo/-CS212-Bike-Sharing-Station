#pragma once
#include "Bike.h"

struct BSTNode {
    Bike data;
    BSTNode* left;
    BSTNode* right;
};

class BST {
private:
    BSTNode* root;
    int count;

    BSTNode* insertHelper(BSTNode* node, Bike bike, bool& inserted);
    BSTNode* deleteHelper(BSTNode* node, int id, bool& deleted);
    BSTNode* findMin(BSTNode* node) const;
    BSTNode* searchHelper(BSTNode* node, int id) const;
    void inorderHelper(BSTNode* node) const;
    void preorderHelper(BSTNode* node) const;
    void destroyTree(BSTNode* node);

public:
    BST();
    ~BST();

    bool insert(Bike bike);
    bool remove(int id);
    Bike* search(int id) const;
    bool updateAvailability(int id, bool available);
    bool updateBikeInfo(int id, string newName, string newType, double newPrice);

    void displayInorder() const;
    void displayPreorder() const;
    bool isEmpty() const;
    int getSize() const;
};
