#include "StationSystem.h"

void StationSystem::seedSampleData() {
    Bike samples[5] = {
        Bike(103, "Giant Escape 3", "Road", 45.0, true),
        Bike(101, "Trek Marlin 5", "Mountain", 60.0, true),
        Bike(105, "Xiaomi E-Bike", "Electric", 90.0, true),
        Bike(102, "BMX Freestyle", "Sport", 35.0, true),
        Bike(104, "City Cruiser", "Hybrid", 40.0, true)
    };
    for (int i = 0; i < 5; i++) {
        inventory.insertBike(samples[i]);
        bikeTree.insert(samples[i]);
    }
}

void StationSystem::addBike() {
    UI::printHeader("ADD NEW BIKE");
    int id = UI::getValidInt("Enter Bike ID (positive integer): ");
    if (id <= 0) {
        UI::printError("Bike ID must be greater than 0.");
        return;
    }
    if (bikeTree.search(id) != nullptr) {
        UI::printError("Duplicate ID! A bike with this ID already exists.");
        return;
    }

    string name = UI::getNonEmptyString("Enter Bike Name: ");
    string type = UI::getNonEmptyString("Enter Bike Type (Road/Mountain/Electric): ");
    double price = UI::getValidDouble("Enter Price Per Hour: ");

    Bike newBike(id, name, type, price, true);
    inventory.insertBike(newBike);
    bikeTree.insert(newBike);
    UI::printSuccess("Bike added to both Linked List inventory and BST index!");
}

void StationSystem::removeBike() {
    UI::printHeader("REMOVE BIKE");
    if (inventory.isEmpty()) {
        UI::printInfo("Inventory is empty. Nothing to remove.");
        return;
    }
    int id = UI::getValidInt("Enter Bike ID to remove: ");
    bool removedList = inventory.deleteBike(id);
    bool removedTree = bikeTree.remove(id);

    if (removedList && removedTree) {
        UI::printSuccess("Bike removed from both Linked List and BST.");
    }
    else {
        UI::printError("Bike ID not found.");
    }
}

void StationSystem::updateBike() {
    UI::printHeader("UPDATE BIKE INFO");
    if (bikeTree.isEmpty()) {
        UI::printInfo("Inventory is empty.");
        return;
    }
    int id = UI::getValidInt("Enter Bike ID to update: ");
    if (bikeTree.search(id) == nullptr) {
        UI::printError("Bike ID not found.");
        return;
    }

    string newName = UI::getNonEmptyString("Enter New Bike Name: ");
    string newType = UI::getNonEmptyString("Enter New Bike Type: ");
    double newPrice = UI::getValidDouble("Enter New Price Per Hour: ");

    inventory.updateBikeInfo(id, newName, newType, newPrice);
    bikeTree.updateBikeInfo(id, newName, newType, newPrice);
    UI::printSuccess("Bike updated consistently in both Linked List and BST!");
}

void StationSystem::searchBike() const {
    UI::printHeader("SEARCH BIKE BY ID (BST)");
    if (bikeTree.isEmpty()) {
        UI::printInfo("BST is empty.");
        return;
    }
    int id = UI::getValidInt("Enter Bike ID to search: ");
    Bike* found = bikeTree.search(id);
    if (found == nullptr) {
        UI::printError("Bike not found.");
    }
    else {
        UI::printTableHeader();
        found->printDetails();
    }
}

void StationSystem::rentBike() {
    UI::printHeader("RENT A BIKE");
    if (bikeTree.isEmpty()) {
        UI::printInfo("No bikes in station.");
        return;
    }
    int id = UI::getValidInt("Enter Bike ID to rent: ");
    Bike* found = bikeTree.search(id);
    if (found == nullptr) {
        UI::printError("Bike ID not found.");
        return;
    }

    string customer = UI::getNonEmptyString("Enter Customer Name: ");
    if (found->isAvailable) {
        inventory.updateAvailability(id, false);
        bikeTree.updateAvailability(id, false);
        UI::printSuccess("Bike rented to " + customer + " (Linked List & BST updated).");
    }
    else {
        UI::printInfo("Bike is currently rented.");
        int choice = UI::getValidInt("Add customer to waiting Queue? (1 = Yes, 0 = No): ");
        if (choice == 1) {
            requestQueue.enqueue(RentalRequest(customer, id));
            UI::printSuccess("Customer added to rental request Queue.");
        }
    }
}

void StationSystem::returnBike() {
    UI::printHeader("RETURN A BIKE");
    if (bikeTree.isEmpty()) {
        UI::printInfo("No bikes in station.");
        return;
    }
    int id = UI::getValidInt("Enter Bike ID being returned: ");
    Bike* found = bikeTree.search(id);
    if (found == nullptr) {
        UI::printError("Bike ID not found.");
        return;
    }
    if (found->isAvailable) {
        UI::printInfo("This bike is already available at the station.");
        return;
    }

    inventory.updateAvailability(id, true);
    bikeTree.updateAvailability(id, true);
    returnStack.push(*found);
    UI::printSuccess("Bike returned and pushed onto Recent Returns Stack.");

    RentalRequest nextReq;
    if (requestQueue.front(nextReq) && nextReq.bikeId == id) {
        requestQueue.dequeue();
        inventory.updateAvailability(id, false);
        bikeTree.updateAvailability(id, false);
        UI::printInfo("Waiting customer '" + nextReq.customerName + "' was at the front of the Queue and automatically received this bike!");
    }
}

void StationSystem::viewRentalQueue() const {
    UI::printHeader("RENTAL REQUEST QUEUE (FIFO)");
    cout << UI::WHITE_BOLD << "Pending requests: " << requestQueue.size() << UI::RESET << endl;
    requestQueue.display();
}

void StationSystem::viewRecentReturns() const {
    UI::printHeader("RECENT BIKE RETURNS (STACK - LIFO)");
    cout << UI::WHITE_BOLD << "Total returns in stack: " << returnStack.size() << UI::RESET << endl;
    Bike topBike;
    if (returnStack.peek(topBike)) {
        cout << UI::YELLOW_BOLD << "Most recent return (Top):" << UI::RESET << endl;
        UI::printTableHeader();
        topBike.printDetails();
        cout << endl;
    }
    returnStack.display();
}

void StationSystem::popLatestReturn() {
    UI::printHeader("INSPECT & POP LATEST RETURN");
    Bike topBike;
    if (!returnStack.peek(topBike)) {
        UI::printInfo("Return stack is empty. Nothing to pop.");
        return;
    }
    returnStack.pop();
    UI::printSuccess("Popped Bike ID " + to_string(topBike.id) + " (" + topBike.name + ") from the Stack.");
}

void StationSystem::displayBSTTraversals() const {
    UI::printHeader("BST TRAVERSALS (INORDER & PREORDER)");
    cout << UI::YELLOW_BOLD << "--- Inorder Traversal (Sorted by ID) ---" << UI::RESET << endl;
    UI::printTableHeader();
    bikeTree.displayInorder();

    cout << "\n" << UI::YELLOW_BOLD << "--- Preorder Traversal ---" << UI::RESET << endl;
    UI::printTableHeader();
    bikeTree.displayPreorder();
}

void StationSystem::sortBikesByPrice() const {
    UI::printHeader("BIKES SORTED BY PRICE (MERGE SORT)");
    int n = inventory.getSize();
    if (n == 0) {
        UI::printInfo("Inventory is empty.");
        return;
    }
    Bike* arr = new Bike[n];
    inventory.copyToArray(arr, n);
    mergeSortByPrice(arr, 0, n - 1);

    UI::printTableHeader();
    for (int i = 0; i < n; i++) {
        arr[i].printDetails();
    }
    delete[] arr;
}

void StationSystem::displayAllBikes() const {
    UI::printHeader("ALL STATION BIKES & SYSTEM COUNTS");
    cout << UI::WHITE_BOLD << "Inventory Count: " << inventory.getSize()
        << " | BST Count: " << bikeTree.getSize()
        << " | Queue Size: " << requestQueue.size()
        << " | Stack Size: " << returnStack.size() << UI::RESET << "\n\n";
    UI::printTableHeader();
    inventory.displayAll();
}