#pragma once
#include "priQueue.h"
#include"Car.h"
#include<cstdlib>
#include "IDLE_List.h"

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
            if (c == 1|| randCar==1) {
                Car* carToBeRemoved = current->getItem();
                //carToBeRemoved->setAppointmentTime(rand() % (INT16_MAX - t + 1) + t);
                //carToBeRemoved->setArrivalTime(rand() % (INT16_MAX - t + 1) + t)
                head = current->getNext();
                delete current;
                return carToBeRemoved;
            }
            int i = 0;
            while (i < c) {
                i++;
                current = current->getNext();
           }
            Car* carToBeRemoved = current->getItem();
            head = current->getNext();
            delete current;
            return carToBeRemoved;

        
    }
};

