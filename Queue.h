#pragma once
#include "Bike.h"

struct QueueNode {
    RentalRequest data;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    Queue();
    ~Queue();
    void enqueue(RentalRequest req);
    bool dequeue();
    bool front(RentalRequest& outReq) const;
    bool isEmpty() const;
    int size() const;
    void display() const;
};
