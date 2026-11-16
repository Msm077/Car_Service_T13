#pragma once
#include<iostream>
using namespace std;
#include "Service.h"
#include "DEFS.h"
#include "Bays.h"
#include "LinkedQueue.h"

class Car
{
private:
    string Car_ID;
    int appointmentTime;        // PT
    int arrivalTime;            // VT
    int diagnosisDuration;      // DD
    int finishTime;
    Bays* AssignedBay;
    Service* currentService;  // dynamically allocated array of services
    int serviceCount;           // how many services are in the array
    SequenceType sequenceType;
    Status status;
    Service* requiredServices;


public:

    Car(string Car_ID, int appointmentTime, int arrivalTime, int diagnosisDuration,
        const Service* services, int serviceCount, SequenceType sequenceType, Bays* AssignedBay, Service* currentService, int finishTime);
    Car(const Car& other);
    Car& operator=(const Car& other);
    ~Car();

    // ---------- Getters ----------
    string getCar_ID() const { return Car_ID; }
    int getAppointmentTime() const { return appointmentTime; }
    int getArrivalTime() const { return arrivalTime; }
    int getfinishTime() const { return finishTime; }
    Bays* getAB() const { return AssignedBay; }
    int getDiagnosisDuration() const { return diagnosisDuration; }
    SequenceType getSequenceType() const { return sequenceType; }
    Status getStatus() const { return status; }
    int getServiceCount() const { return serviceCount; }
    Service* getCurrentService() const { return currentService;}
    


    // ---------- Setters ----------
    void setCar_ID(string newCid) { Car_ID = newCid; }
    void setAppointmentTime(int newPT) { appointmentTime = newPT; }
    void setArrivalTime(int newVT) { arrivalTime = newVT; }
    void setFinishTime(int newVT) { finishTime = newVT; }
    void setAB(Bays* s) { AssignedBay = s; }
    void setDiagnosisDuration(int newDD) { diagnosisDuration = newDD; }
    void setSequenceType(SequenceType newType) { sequenceType = newType; }
    void setCurrentService(Service* s) { currentService = s; }
    void setStatus(Status newStatus) { status = newStatus; }
    // Replaces the whole service list (copies the given array)
    void setRequiredServices(const Service* services, int count);

};

ostream& operator<<(ostream& os, const Car* car);
