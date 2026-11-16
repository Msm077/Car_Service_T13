#pragma once
#include "priQueue.h"
#include"Car.h"
#include<cstdlib>


template<class T>
class ERLY_List : 
    public priQueue <Car*>
{
    int Presc;
public:
    void setPresc(int c) {
        Presc = c % 101;
    }
    int getPresc() {
        return Presc;
    }
    int counter() {
        int c = 0;
        priNode<Car*>* current = head;
        while (current != NULL) {
            c++;
            current = current->getNext();
        }
        return c;
    }



    Car* RemoveRandomCar(int t) {   
        int zDummy = 0;
        int r = rand() % 101;
        int c = counter();
        if (c == 0) return nullptr;
        if (r > Presc) return nullptr;
        priNode<Car*>* current = head;
        int randCar = rand() % c+1;

        if (c == 1) {
            Car* carToBeRemoved = current->getItem(zDummy);
            head = nullptr;
            delete current;
            return carToBeRemoved;
        }
        if (randCar == 1) {
            Car* carToBeRemoved = current->getItem(zDummy);
            head = current->getNext();
            delete current;
            return carToBeRemoved;
        }
        int i = 2;
        while (!(randCar == i)) {
            i++;
            current = current->getNext();
        }
        Car* carToBeRemoved = current->getNext()->getItem(zDummy);
        carToBeRemoved->setAppointmentTime(rand() % ((carToBeRemoved->getAppointmentTime() + 50) - carToBeRemoved->getAppointmentTime() + 1) + carToBeRemoved->getAppointmentTime());
        carToBeRemoved->setArrivalTime(rand() % ((t + 50) - t + 1) + t);
        carToBeRemoved->setStatus(IDLE);
        priNode<Car*>* temp = current->getNext();
        current->setNext(temp->getNext());
        delete temp;
        return carToBeRemoved;

        
    }
};

