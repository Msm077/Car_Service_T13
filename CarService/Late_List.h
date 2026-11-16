#pragma once
#include "priQueue.h"
#include"Car.h"
#include<cstdlib>


template<class T>
class LATE_list :
    public priQueue <Car*>
{
    int Pcncl;
public:
    void setPcncl(int c) {
        Presc = c % 100;
    }
    int getPcncl(){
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



    Car* CancelRandomCar(int t) {
        int r = rand() % 101;
        int c = counter();
        if (c == 0) return nullptr;
        if (r > Pcncl) return nullptr;
        priNode<Car*>* current = head;
        int randCar = rand() % c + 1;
        if (c == 1) {
            Car* carToBeRemoved = current->getItem();
            head = nullptr
            delete current;
            return carToBeRemoved;
        }
        if (randCar == 1) {
            Car* carToBeRemoved = current->getItem();
            head = current->getNext();
            delete current;
            return carToBeRemoved;
        }
        
        int i = 2;
        while (!randCar = i) {
            i++;
            current = current->getNext();
        } 
        Car* carToBeRemoved = current->getNext()->getItem();
        Node<Car*>* temp = current->getNext();
        current->setNext(temp->getNext());
        delete temp;
        return carToBeRemoved;
    }
};

