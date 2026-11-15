#pragma once
#include "LinkedQueue.h"
#include "Car.h"
template <class T>
class IDLE_List :
    public LinkedQueue<Car*>
{
public:
    void insertCar(Car* c) {
        newVT = c->getArrivalTime();
            Node<Car*>* newCar = new Node<Car*>(c);
        if (frontPtr == NULL || frontPtr->getArrivalTime() > c->getArrivalTime()) {
            frontPtr = newCar;
        }
        Node<Car*>* current = frontPtr;
        while (current ->getNext() != NULL) {
            if (current->getNext()->getItem()->getArrivalTime() > c->getArrivalTime()) {
                newCar->setNext(current->getNext());
                current->setNext(newCar);
                return;
            }
            currnt = current->getNext();
        }
    }
};

