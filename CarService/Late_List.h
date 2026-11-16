#pragma once
#include "priQueue.h"
#include"Car.h"
#include<cstdlib>


template<class T>
class LATE_list :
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



    Car* CancelRandomCar(int t) {
        int r = rand() % 101;
        int c = counter();
        if (c == 0) return;
        if (r > Pcncl) return;
        priNode<Car*>* current = head;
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

