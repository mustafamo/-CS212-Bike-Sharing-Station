#include "LinkedList.h"

LinkedList::LinkedList() {
    head = nullptr;
    count = 0;
}

LinkedList::~LinkedList() {
    ListNode* current = head;
    while (current != nullptr) {
        ListNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    count = 0;
}

bool LinkedList::insertBike(Bike bike) {
    if (searchBike(bike.id) != nullptr) {
        return false; 
    }
    ListNode* newNode = new ListNode;
    newNode->data = bike;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    }
    else {
        ListNode* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    count++;
    return true;
}

bool LinkedList::deleteBike(int id) {
    if (head == nullptr) {
        return false;
    }

    if (head->data.id == id) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    ListNode* prev = head;
    ListNode* current = head->next;
    while (current != nullptr) {
        if (current->data.id == id) {
            prev->next = current->next;
            delete current;
            count--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

Bike* LinkedList::searchBike(int id) {
    ListNode* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            return &(current->data);
        }
        current = current->next;
    }
    return nullptr;
}

bool LinkedList::updateAvailability(int id, bool available) {
    Bike* bike = searchBike(id);
    if (bike == nullptr) {
        return false;
    }
    bike->isAvailable = available;
    return true;
}

bool LinkedList::updateBikeInfo(int id, string newName, string newType, double newPrice) {
    Bike* bike = searchBike(id);
    if (bike == nullptr) {
        return false;
    }
    bike->name = newName;
    bike->type = newType;
    bike->pricePerHour = newPrice;
    return true;
}

void LinkedList::displayAll() const {
    if (isEmpty()) {
        cout << "Station inventory is empty." << endl;
        return;
    }
    ListNode* current = head;
    while (current != nullptr) {
        current->data.printDetails();
        current = current->next;
    }
}

int LinkedList::copyToArray(Bike arr[], int maxSize) const {
    int i = 0;
    ListNode* current = head;
    while (current != nullptr && i < maxSize) {
        arr[i] = current->data;
        current = current->next;
        i++;
    }
    return i;
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}

int LinkedList::getSize() const {
    return count;
}