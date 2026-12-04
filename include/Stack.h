#pragma once
#include "Bike.h"
struct StackNode {
	Bike data;
	StackNode* next;
};

class Stack {
private:
	int count;
	StackNode* topNode;
public:
	Stack();
	~Stack();
	void push(Bike bike);
	bool pop();
	bool peek(Bike& outBike) const;
	bool isEmpty() const;
	int size() const;
	void display() const;


};

