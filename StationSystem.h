#pragma once
#include "LinkedList.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"
#include "Algorithms.h"
#include "UI.h"

class StationSystem {
private:
    LinkedList inventory;
    BST bikeTree;
    Queue requestQueue;
    Stack returnStack;

public:
    void seedSampleData();
    void addBike();
    void removeBike();
    void updateBike();
    void searchBike() const;
    void rentBike();
    void returnBike();
    void viewRentalQueue() const;
    void viewRecentReturns() const;
    void popLatestReturn();
    void displayBSTTraversals() const;
    void sortBikesByPrice() const;
    void displayAllBikes() const;
};