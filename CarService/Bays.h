#pragma once
#include<iostream>
#include"DEFS.h"

using namespace std;
class Bays
{
	string name;
	int capacity;
	Stype type;
	Availability stat = FREE;
	int count =0;

public:
	Bays(string n, Stype type, int cap = 1) {
		name = n;
		if (cap > 1 && type == WASHING) { capacity = cap; }
		else { capacity = 1; }
		this->type = type;
	}
	void addCar() {
		count++;
		if (count == capacity)
		{
			stat = BUSY;
		}
	}
	void removeCar() {
		if (count > 0) {
			count--;
			stat = FREE;
		}
	}
	int getCount() {
		return count;
	}
	Stype getType() {
		return type;
	}
	
	int getCount() const { return count; }
	int getCapacity() const { return capacity; }
	int getRemaining() const { return capacity - count; }  
	bool isFree() const { return count < capacity; }
	Stype getType() const { return type; }
	string getName() const { return name; }
};

inline ostream& operator<<(ostream& os, const Bays* bay) {
	if (bay == nullptr) return os << "-";
	return os << bay->getName();
}