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
        int r = rand() % 100;
        int c = counter();
        if (c == 0) return nullptr;
        if (r >= Presc) return nullptr;
        priNode<Car*>* current = head;
        int randCar = rand() % c+1;
        Car* carToBeRemoved = nullptr;
        int zDummy = 0;
        if (c == 1 || randCar == 1) {
            carToBeRemoved = current->getItem(zDummy);
            head = current->getNext();
            delete current;
        }
        else {
            int i = 2;
            while (i < randCar) {
                i++;
                current = current->getNext();
            }
            carToBeRemoved = current->getNext()->getItem(zDummy);
            priNode<Car*>* temp = current->getNext();
            current->setNext(temp->getNext());
            delete temp;
        }
        carToBeRemoved->setAppointmentTime(carToBeRemoved->getAppointmentTime() + 1 + rand() % 50);
        carToBeRemoved->setArrivalTime(t + 1 + rand() % 50);                                         
        carToBeRemoved->setStatus(IDLE);
        return carToBeRemoved;

        
    }
};

