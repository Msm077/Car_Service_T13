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
    int nextService;
    int onTimeMark;
    Bays* AssignedBay;
    Service* currentService;  
    int serviceCount;          
    SequenceType sequenceType;
    Status status;
    Service* requiredServices;
    Bays* AssignedBay2 = nullptr;      // second bay, used only by COMBO cars

public:

    Car(string Car_ID, int appointmentTime, int arrivalTime, int diagnosisDuration,
        const Service* services, int serviceCount, SequenceType sequenceType,
        Bays* AssignedBay, Service* currentService, int finishTime, int nextService=0, int onTimeMark=0);
    Car(const Car& other);
    Car& operator=(const Car& other);
    ~Car();

    // ---------- Getters ----------
    string getCar_ID() const { return Car_ID; }
    int getAppointmentTime() const { return appointmentTime; }
    int getArrivalTime() const { return arrivalTime; }
    int getfinishTime() const { return finishTime; }
    int getNextService() const { return nextService; }
    int getOnTimeMark() const { return onTimeMark; }
    Bays* getAB() const { return AssignedBay; }
    int getDiagnosisDuration() const { return diagnosisDuration; }
    SequenceType getSequenceType() const { return sequenceType; }
    Status getStatus() const { return status; }
    int getServiceCount() const { return serviceCount; }
    Service* getCurrentService() const { return currentService;}
    Bays* getAB2() const { return AssignedBay2; }
    Service* getRequiredServices() const { return requiredServices; }

    int getTotalServiceTime() const {
        int sum = 0;
        for (int i = 0; i < serviceCount; i++) {
            sum += requiredServices[i].getDuration();
        }
        return sum;
    }


    // ---------- Setters ----------
    void setCar_ID(string newCid) { Car_ID = newCid; }
    void setAppointmentTime(int newPT) { appointmentTime = newPT; }
    void setArrivalTime(int newVT) { arrivalTime = newVT; }
    void setFinishTime(int newVT) { finishTime = newVT; }
    void setNextService(int ns) { nextService = ns; }
    void setOnTimeMark(int onTime) { onTimeMark = onTime; }
    void setAB(Bays* s) { AssignedBay = s; }
    void setDiagnosisDuration(int newDD) { diagnosisDuration = newDD; }
    void setSequenceType(SequenceType newType) { sequenceType = newType; }
    void setCurrentService(Service* s) { currentService = s; }
    void setStatus(Status newStatus) { status = newStatus; }
    void setAB2(Bays* s) { AssignedBay2 = s; }
    void setRequiredServices(Service* services, int count) {
        delete[] requiredServices;
        requiredServices = nullptr;
        serviceCount = count;
        nextService = 0;
        if (count > 0) {
            requiredServices = new Service[count];
            for (int i = 0; i < count; ++i) requiredServices[i] = services[i];
        }
    }


};

ostream& operator<<(ostream& os, const Car* car);
