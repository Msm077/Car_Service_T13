#pragma once
#include<iostream>
using namespace std;
#include "Service.h"
#include "ArrayStack.h"

class Car
{
public:
    /** Car status codes from the spec. */
    enum class Status {
        IDLE,   // hasn't arrived yet (VT > current timestep)
        ERLY,   // arrived before its PT (VT < PT)
        LATE,   // arrived after its PT (VT > PT)
        REDY,   // ready to be moved to the diagnosis unit
        DIAG,   // being checked by the diagnosis unit
        WAIT,   // waiting for a service to start
        SERV,   // being served (in a service bay)
        CNCL,   // cancelled
        FNSH    // finished ALL services
    };
    /* SS = must follow the required service order, FS = any order allowed. */
    enum class SequenceType {
        SS,
        FS
    };
private:
	string Car_ID;
    int appointmentTime;        // PT
    int arrivalTime;            // VT
    int diagnosisDuration;      // DD
    Service* requiredServices;  // dynamically allocated array of services
    int serviceCount;           // how many services are in the array
    SequenceType sequenceType;
    Status status;

	
public:
    // services = array of Service, serviceCount = how many are in it
     Car(string cid, int appointmentTime, int arrivalTime, int diagnosisDuration,
            const Service * services, int serviceCount, SequenceType sequenceType);

    // Because the car owns a dynamic array, it needs these three:
    Car(const Car& other);              // copy constructor
    Car& operator=(const Car& other);   // copy assignment
    ~Car();                             // destructor

    /*
     Call once per timestep. If the car has arrived, move it from IDLE to
     ERLY or LATE depending on how VT compares to PT.
     (VT == PT isn't defined in the spec; here it counts as ERLY, i.e. not late.)
    */
    void updateArrivalStatus(int currentTimestep);


    // ---------- Getters ----------
    string getCar_ID() const;
    int getAppointmentTime() const;
    int getArrivalTime() const;
    int getDiagnosisDuration() const;
    SequenceType getSequenceType() const;
    Status getStatus() const;
    int getServiceCount() const;
    const Service& getService(int index) const;


    // ---------- Setters ----------
    void setCar_ID(string newCid);
    void setAppointmentTime(int newPT);
    void setArrivalTime(int newVT);
    void setDiagnosisDuration(int newDD);
    void setSequenceType(SequenceType newType);
    void setStatus(Status newStatus);
    // Replaces the whole service list (copies the given array)
    void setRequiredServices(const Service* services, int count);

};

