#include "Queue.h"

Queue::Queue() {
    frontNode = nullptr;
    rearNode = nullptr;
    count = 0;
}

Queue::~Queue() {
    while (!isEmpty()) {
        dequeue();
    }
}

void Queue::enqueue(RentalRequest req) {
    QueueNode* newNode = new QueueNode;
    newNode->data = req;
    newNode->next = nullptr;

    if (isEmpty()) {
        frontNode = newNode;
        rearNode = newNode;
    }
    else {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
}

bool Queue::dequeue() {
    if (isEmpty()) {
        return false;
    }
    QueueNode* temp = frontNode;
    frontNode = frontNode->next;

    if (frontNode == nullptr) {
        rearNode = nullptr;
    }

    delete temp;
    count--;
    return true;
}

bool Queue::front(RentalRequest& outReq) const {
    if (isEmpty()) {
        return false;
    }
    outReq = frontNode->data;
    return true;
}

bool Queue::isEmpty() const {
    return frontNode == nullptr;
}

int Queue::size() const {
    return count;
}

void Queue::display() const {
    if (isEmpty()) {
        cout << "No pending rental requests in the queue." << endl;
        return;
    }
    QueueNode* current = frontNode;
    int pos = 1;
    while (current != nullptr) {
        cout << pos << ". Customer: " << current->data.customerName
            << " | Requested Bike ID: " << current->data.bikeId << endl;
        current = current->next;
        pos++;
    }
}