#include "Stack.h"

Stack::Stack() {
    topNode = nullptr;
    count = 0;
}

Stack::~Stack() {
    while (!isEmpty()) {
        pop();
    }
}

void Stack::push(Bike bike) {
    StackNode* newNode = new StackNode;
    newNode->data = bike;
    newNode->next = topNode;
    topNode = newNode;
    count++;
}

bool Stack::pop() {
    if (isEmpty()) {
        return false;
    }
    StackNode* temp = topNode;
    topNode = topNode->next;
    delete temp;
    count--;
    return true;
}

bool Stack::peek(Bike& outBike) const {
    if (isEmpty()) {
        return false;
    }
    outBike = topNode->data;
    return true;
}

bool Stack::isEmpty() const {
    return topNode == nullptr;
}

int Stack::size() const {
    return count;
}

void Stack::display() const {
    if (isEmpty()) {
        cout << "No recent bike returns." << endl;
        return;
    }
    StackNode* current = topNode;
    while (current != nullptr) {
        current->data.printDetails();
        current = current->next;
    }
}