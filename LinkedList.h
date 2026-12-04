#pragma once
#include "Bike.h"

struct ListNode {
    Bike data;
    ListNode* next;
};

class LinkedList {
private:
    ListNode* head;
    int count;

public:
    LinkedList();
    ~LinkedList();

    bool insertBike(Bike bike);
    bool deleteBike(int id);
    Bike* searchBike(int id);
    bool updateAvailability(int id, bool available);
    bool updateBikeInfo(int id, string newName, string newType, double newPrice);

    void displayAll() const;
    int copyToArray(Bike arr[], int maxSize) const;
    bool isEmpty() const;
    int getSize() const;
};
