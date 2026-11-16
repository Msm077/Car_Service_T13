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
		if (cap <= 0) { capacity = 1; }
		else { capacity = cap; }
		type = this->type;
		stat = this->stat;
	}
};
