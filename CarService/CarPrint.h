#pragma once
#ifndef CAR_PRINT_H
#define CAR_PRINT_H
using namespace std;
// operator<< for Car* and Bays*, used by the lists' print and by the UI.
// Uses only getters. Put in a separate file so that
// Car.h / Car.cpp / Bays.h do not need to be changed for printing.

#include <iostream>
#include <string>
#include "Car.h"
#include "Bays.h"

inline ostream& operator<<(ostream& os, const Bays* bay) {
    if (bay == nullptr) return os << "-";
    return os << bay->getName();
}

// The format follows the car's CURRENT STATUS, so set the status when the car moves:
//   IDLE / ERLY / LATE / REDY -> [CarID, VT, PT]
//   DIAG / SERV               -> [CarID, assigned bay]
//   WAIT                      -> [CarID, duration of its current service]
//   CNCL / FNSH               -> [CarID, finish (or cancel) time]
inline ostream& operator<<(ostream& os, const Car* car) {
    if (car == nullptr) return os << "[null]";

    // Shows C43 whether the stored ID is "43" or "C43"
    const string id = car->getCar_ID();
    os << "[";
    if (id.empty() || id[0] != 'C') os << "C";
    os << id;

    switch (car->getStatus()) {
    case DIAG:
    case SERV:
        os << ", " << car->getAB();
        break;
    case WAIT:
        if (car->getCurrentService() != nullptr)
            os << ", " << car->getCurrentService()->getDuration();
        break;
    case CNCL:
    case FNSH:
        os << ", " << car->getfinishTime();
        break;
    default:   // IDLE, ERLY, LATE, REDY
        os << ", " << car->getArrivalTime() << ", " << car->getAppointmentTime();
        break;
    }
    return os << "]";
}

#endif // CAR_PRINT_H
