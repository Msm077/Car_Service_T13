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
        if (frontPtr == nullptr) {
            frontPtr = newCar;
            backPtr = newCar;
            return;
        }
        if (frontPtr->getItem()->getArrivalTime() > c->getArrivalTime()){
            newCar->setNext(frontPtr);  
            frontPtr = newCar;
            return;
        }
        Node<Car*>* current = frontPtr;
        while (current ->getNext() != nullptr && current->getNext()->getItem()->getArrivalTime() <= c->getArrivalTime()) {
            current = current->getNext();
        }
        newCar->setNext(current->getNext());
        current->setNext(newCar);
        if (newCar->getNext() == nullptr) backPtr = newCar;
    }
};

