
#ifndef SERVICE_H
#define SERVICE_H
#pragma once

#include<iostream>
using namespace std;


/**
 * A single required service for a car: its type and how long it takes.
 */
class Service {
private:
	string type;
	int duration;
public:
	// Default constructor: needed so we can create arrays of Service with new[].
	Service() : type(""), duration(0) {}
	Service(const string& type, int duration) : type(type), duration(duration) {
		if (type.empty()) {
			cout << "Service type cannot be empty" << endl;
		}
		if (duration <= 0) {
			cout << "Service duration must be positive" << endl;
		}
	}
	void setType(string t) { type = t; }
	void setDuration(int d) { duration = d; }
	const string& getType() const { return type; }
	int getDuration() const { return duration; }

};
#endif // SERVICE_H
