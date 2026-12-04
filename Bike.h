#pragma once
#include<iostream>
#include<string>
using namespace std;
struct Bike {
	int id;
	string name;
	string type;
	double pricePerHour;
	bool isAvailable;

	Bike();
	Bike(int id, string name, string type, double pricePerHour, bool isAvailable);

	void printDetails() const;
	

};

struct RentalRequest {
	string customerName;
	int bikeId;

	RentalRequest(string customerName, int bikeId);
	RentalRequest();

};