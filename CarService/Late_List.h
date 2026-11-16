#pragma once
#include "LinkedQueue.h"
#include"Car.h"
#include<cstdlib>


template<class T>
class LATE_list :
    public LinkedQueue <Car*>
{
    int Pcncl;
public:
    void setPcncl(int c) {
        Pcncl = c % 101;
    }
    int getPcncl(){
        return Pcncl;
    }


    int counter() {
        int c = 0;
        Node<Car*>* current = frontPtr;
        while (current != NULL) {
            c++;
            current = current->getNext();
        }
        return c;
    }



    Car* CancelRandomCar(int t) {
        int r = rand() % 101;
        int c = counter();
        if (c == 0) return nullptr;
        if (r > Pcncl) return nullptr;
        Node<Car*>* current = frontPtr;
        int randCar = rand() % c + 1;
        if (c == 1) {
            Car* carToBeRemoved = current->getItem();
            frontPtr = nullptr;
            backPtr = nullptr;
            delete current;
            return carToBeRemoved;
        }
        if (randCar == 1) {
            Car* carToBeRemoved = current->getItem();
            frontPtr = current->getNext();
            delete current;
            return carToBeRemoved;
        }
        
        int i = 2;
        while (!(randCar == i)) {
            i++;
            current = current->getNext();
        } 
        Car* carToBeRemoved = current->getNext()->getItem();
        Node<Car*>* temp = current->getNext();
        current->setNext(temp->getNext());
        carToBeRemoved->setStatus(CNCL);
        carToBeRemoved->setFinishTime(t);
        if (!current->getNext()) { backPtr = current; }
        delete temp;
        return carToBeRemoved;
    }
};

