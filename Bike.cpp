#include "Bike.h"
#include <iomanip>

Bike::Bike() {
    id = 0;
    name = "";
    type = "";
    pricePerHour = 0.0;
    isAvailable = true;
}

Bike::Bike(int id, string name, string type, double pricePerHour, bool isAvailable) {
    this->id = id;
    this->name = name;
    this->type = type;
    this->pricePerHour = pricePerHour;
    this->isAvailable = isAvailable;
}

void Bike::printDetails() const {
    cout << left << setw(6) << id
        << setw(18) << name
        << setw(14) << type
        << setw(10) << pricePerHour
        << (isAvailable ? "Available" : "Rented") << endl;
}

RentalRequest::RentalRequest() {
    customerName = "";
    bikeId = 0;
}

RentalRequest::RentalRequest(string customerName, int bikeId) {
    this->customerName = customerName;
    this->bikeId = bikeId;
}