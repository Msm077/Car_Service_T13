#pragma once
#include"Car.h"
#include"LinkedQueue.h"
template <class T>
class Wait:public LinkedQueue<Car*>
{
public:
	int GetTotalServiceTime() {
		int sT = 0;
		Node<Car*>* current = frontPtr;
		while (current) {
			sT = sT + current->getItem()->getCurrentService()->getDuration();
		current = current->getNext();
		}
		return sT;
	}
};

