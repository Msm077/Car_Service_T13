
#ifndef SERVICE_H
#define SERVICE_H
#pragma once

#include<iostream>
#include "DEFS.h"
using namespace std;


/**
 * A single required service for a car: its type and how long it takes.
 */
class Service {
private:
	Stype type;
	int duration;
public:
	Service() : type(WASHING), duration(0) {}
	Service(const Stype& type, int duration) : type(type), duration(duration) {
		if (duration <= 0) {
			cout << "Service duration must be positive" << endl;
		}
	}
	void setType(Stype t) { type = t; }
	void setDuration(int d) { duration = d; }
	const Stype& getType() const { return type; }
	int getDuration() const { return duration; }

};
#endif // SERVICE_H
