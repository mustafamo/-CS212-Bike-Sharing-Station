#include "BST.h"

BST::BST() {
    root = nullptr;
    count = 0;
}

BST::~BST() {
    destroyTree(root);
    root = nullptr;
    count = 0;
}

void BST::destroyTree(BSTNode* node) {
    if (node == nullptr) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

BSTNode* BST::insertHelper(BSTNode* node, Bike bike, bool& inserted) {
    if (node == nullptr) {
        BSTNode* newNode = new BSTNode;
        newNode->data = bike;
        newNode->left = nullptr;
        newNode->right = nullptr;
        inserted = true;
        return newNode;
    }

    if (bike.id < node->data.id) {
        node->left = insertHelper(node->left, bike, inserted);
    }
    else if (bike.id > node->data.id) {
        node->right = insertHelper(node->right, bike, inserted);
    }
    else {
        inserted = false; 
    }
    return node;
}

bool BST::insert(Bike bike) {
    bool inserted = false;
    root = insertHelper(root, bike, inserted);
    if (inserted) count++;
    return inserted;
}

BSTNode* BST::findMin(BSTNode* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

BSTNode* BST::deleteHelper(BSTNode* node, int id, bool& deleted) {
    if (node == nullptr) {
        deleted = false;
        return nullptr;
    }

    if (id < node->data.id) {
        node->left = deleteHelper(node->left, id, deleted);
    }
    else if (id > node->data.id) {
        node->right = deleteHelper(node->right, id, deleted);
    }
    else {
        deleted = true;
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }
        else if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        else {
            BSTNode* successor = findMin(node->right);
            node->data = successor->data;
            bool dummy = false;
            node->right = deleteHelper(node->right, successor->data.id, dummy);
        }
    }
    return node;
}

bool BST::remove(int id) {
    bool deleted = false;
    root = deleteHelper(root, id, deleted);
    if (deleted) count--;
    return deleted;
}

BSTNode* BST::searchHelper(BSTNode* node, int id) const {
    if (node == nullptr || node->data.id == id) {
        return node;
    }
    if (id < node->data.id) {
        return searchHelper(node->left, id);
    }
    return searchHelper(node->right, id);
}

Bike* BST::search(int id) const {
    BSTNode* result = searchHelper(root, id);
    if (result == nullptr) return nullptr;
    return &(result->data);
}

bool BST::updateAvailability(int id, bool available) {
    Bike* bike = search(id);
    if (bike == nullptr) return false;
    bike->isAvailable = available;
    return true;
}

bool BST::updateBikeInfo(int id, string newName, string newType, double newPrice) {
    Bike* bike = search(id);
    if (bike == nullptr) return false;
    bike->name = newName;
    bike->type = newType;
    bike->pricePerHour = newPrice;
    return true;
}

void BST::inorderHelper(BSTNode* node) const {
    if (node == nullptr) return;
    inorderHelper(node->left);
    node->data.printDetails();
    inorderHelper(node->right);
}

void BST::preorderHelper(BSTNode* node) const {
    if (node == nullptr) return;
    node->data.printDetails();
    preorderHelper(node->left);
    preorderHelper(node->right);
}

void BST::displayInorder() const {
    if (isEmpty()) {
        cout << "BST is empty." << endl;
        return;
    }
    inorderHelper(root);
}

void BST::displayPreorder() const {
    if (isEmpty()) {
        cout << "BST is empty." << endl;
        return;
    }
    preorderHelper(root);
}

bool BST::isEmpty() const {
    return root == nullptr;
}

int BST::getSize() const {
    return count;
}