#pragma once
#include<iostream>
#include"DEFS.h"

using namespace std;
class Bays
{
	string name;
	int capacity;
	Stype type;
	Status stat;

public:

	Bays(string n, Stype type, Status stat, int cap = 1) {
		name = n;
		if (cap > 1 && type == WASHING) { capacity = cap; }
		else { capacity = 1; }
		this->type = type;
		this->stat = stat;
	}
	string getName() const { return name; }
};

	inline ostream& operator<<(ostream& os, const Bays* bay) {
		if (bay == nullptr) return os << "-";
		return os << bay->getName();
	}