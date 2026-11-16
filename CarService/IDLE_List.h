#pragma once
#include "LinkedQueue.h"
#include "Car.h"
template <class T>
class IDLE_List :
    public LinkedQueue<Car*>
{
public:
    void insertCar(Car* c) {
        int newVT = c->getArrivalTime();
        Node<Car*>* newCar = new Node<Car*>(c);
        if (frontPtr == NULL) {
            frontPtr = newCar;
            backPtr = newCar;
        }
        if (frontPtr->getItem()->getArrivalTime() > c->getArrivalTime()){
            Node<Car*>* temp = frontPtr;
            frontPtr = newCar;
            newCar->setNext(temp);
        }
        Node<Car*>* current = frontPtr;
        while (current ->getNext() != NULL) {
            if (current->getNext()->getItem()->getArrivalTime() > c->getArrivalTime()) {
                newCar->setNext(current->getNext());
                current->setNext(newCar);
            }

            
            current = current->getNext();
        }
            if (!newCar->getNext()) { current->setNext(newCar); backPtr = newCar; }
                return;
    }
};

