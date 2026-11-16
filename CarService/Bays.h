#pragma once
#include<iostream>
#include"DEFS.h"

using namespace std;
class Bays
{
	string name;
	int capacity;
	Stype type;
	Availability stat;
	int count =0;

public:

	Bays(string n, Stype type, int cap = 1) {
		name = n;
		if (cap > 1 && type == WASHING) { 
			capacity = cap;
			stat = FREE;
			
		}
		else { capacity = 1;
		
			this->type = type;
			this->stat = BUSY;
		}
		count++;
	}
	void moreCar() {
		if (count < capacity)
			count++;
		else
			stat = BUSY;
	}
	string getName() const { return name; }

};

	inline ostream& operator<<(ostream& os, const Bays* bay) {
		if (bay == nullptr) return os << "-";
		return os << bay->getName();
	}