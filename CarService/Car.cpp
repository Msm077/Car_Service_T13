#include "Car.h"


Car::Car(string Car_ID, int appointmentTime, int arrivalTime, int diagnosisDuration,
    const Service* services, int serviceCount, SequenceType sequenceType)
    : Car_ID(Car_ID),
    appointmentTime(appointmentTime),
    arrivalTime(arrivalTime),
    diagnosisDuration(diagnosisDuration),
    requiredServices(nullptr),
    serviceCount(serviceCount),
    sequenceType(sequenceType),
    status(Status::IDLE)                  // every car starts as not-yet-arrived
{
    if (diagnosisDuration < 0) {
        cout << "Diagnosis duration cannot be negative"<< endl;
    }
    if (serviceCount < 0 || (serviceCount > 0 && services == nullptr)) {
        cout <<"Invalid services array"<< endl;
    }
    if (serviceCount > 0) {
        requiredServices = new Service[serviceCount];
        for (int i = 0; i < serviceCount; ++i) {
            requiredServices[i] = services[i];
        }
    }
}

// Copy constructor: make our own copy of the other car's array
Car::Car(const Car& other)
    : Car_ID(other.Car_ID),
    appointmentTime(other.appointmentTime),
    arrivalTime(other.arrivalTime),
    diagnosisDuration(other.diagnosisDuration),
    requiredServices(nullptr),
    serviceCount(other.serviceCount),
    sequenceType(other.sequenceType),
    status(other.status)
{
    if (serviceCount > 0) {
        requiredServices = new Service[serviceCount];
        for (int i = 0; i < serviceCount; ++i) {
            requiredServices[i] = other.requiredServices[i];
        }
    }
}

// Copy assignment
Car& Car::operator=(const Car& other) {
    if (this == &other) return *this;

    // build the new array first, then free the old one
    Service* newArray = nullptr;
    if (other.serviceCount > 0) {
        newArray = new Service[other.serviceCount];
        for (int i = 0; i < other.serviceCount; ++i) {
            newArray[i] = other.requiredServices[i];
        }
    }
    delete[] requiredServices;

    Car_ID = other.Car_ID;
    appointmentTime = other.appointmentTime;
    arrivalTime = other.arrivalTime;
    diagnosisDuration = other.diagnosisDuration;
    requiredServices = newArray;
    serviceCount = other.serviceCount;
    sequenceType = other.sequenceType;
    status = other.status;
    return *this;
}

// Destructor: free the array
Car::~Car() {
    delete[] requiredServices;
}

void Car::updateArrivalStatus(int currentTimestep) {
    if (status == Status::IDLE && arrivalTime <= currentTimestep) {
        status = (arrivalTime > appointmentTime) ? Status::LATE : Status::ERLY;
    }
}

// ---------- Getters ----------
string Car::getCar_ID() const { return Car_ID; }
int Car::getAppointmentTime() const { return appointmentTime; }
int Car::getArrivalTime() const { return arrivalTime; }
int Car::getDiagnosisDuration() const { return diagnosisDuration; }
Car::SequenceType Car::getSequenceType() const { return sequenceType; }
Car::Status Car::getStatus() const { return status; }
int Car::getServiceCount() const { return serviceCount; }

const Service& Car::getService(int index) const {
    if (index < 0 || index >= serviceCount) {
        cout << "Service index out of range"<< endl;
    }
    return requiredServices[index];
}

// ---------- Setter ----------

void Car::setCar_ID(string newCid) { Car_ID = newCid; }

void Car::setAppointmentTime(int newPT) { appointmentTime = newPT; }

void Car::setArrivalTime(int newVT) { arrivalTime = newVT; }

void Car::setDiagnosisDuration(int newDD) {
    if (newDD < 0) {
        cout<<"Diagnosis duration cannot be negative"<< endl;
    }
    diagnosisDuration = newDD;
}

void Car::setSequenceType(SequenceType newType) { sequenceType = newType; }

void Car::setStatus(Status newStatus) { status = newStatus; }

void Car::setRequiredServices(const Service* services, int count) {
    if (count < 0 || (count > 0 && services == nullptr)) {
        cout<<"Invalid services array"<< endl;
    }

    // build the new array first, then free the old one
    Service* newArray = nullptr;
    if (count > 0) {
        newArray = new Service[count];
        for (int i = 0; i < count; ++i) {
            newArray[i] = services[i];
        }
    }
    delete[] requiredServices;
    requiredServices = newArray;
    serviceCount = count;
}
