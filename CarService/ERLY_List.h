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
        Presc = c;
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
        int r = rand() % 101;
        int c = counter();
        if (c == 0) return;
        if (r > Presc) return;
        priNode<Car*>* current = head;

        int randCar = rand() % c+1;
            int i = 0;
            while (i < c) {
                i++;
                current = current->getNext();
           }
            Car* carToBeRemoved = current->getItem();
            carToBeRemoved->setAppointmentTime(rand() % ((carToBeRemoved->getAppointmentTime() + 50) - carToBeRemoved->getAppointmentTime() + 1) + carToBeRemoved->getAppointmentTime());
            carToBeRemoved->setArrivalTime(rand() % ((t + 50) - t + 1) + t)
            head = current->getNext();
            delete current;
            return carToBeRemoved;

        
    }
};

