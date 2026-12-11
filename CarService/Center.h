#pragma once
#include "IDLE_List.h"
#include "ERLY_List.h"
#include "Late_List.h"
#include "Car.h"
#include "DEFS.h"
#include "Wait.h"
#include "ArrayStack.h"
#include "Bays.h"
#include "UI.h"
#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
class Center
{

	IDLE_List<Car*> IDLE_LIST;
	LATE_list<Car*> LATE_LIST;
	ERLY_List<Car*> ERLY_LIST;
	LinkedQueue<Car*> REDY_LIST;
	LinkedQueue<Bays*> FREE_DU_LIST;
	priQueue<Car*> DIAG_CARS;
	Wait<Car*> MECH_W_LIST;
	Wait<Car*> ELECTRIC_W_LIST;
	Wait<Car*> WASH_W_LIST;
	LinkedQueue<Bays*> MECH_F_LIST;
	LinkedQueue<Bays*> ELECTRIC_F_LIST;
	LinkedQueue<Bays*> WASH_F_LIST;
	priQueue<Car*> INSERV_CARS;
	ArrayStack<Car*> CNCL_LIST;
	ArrayStack<Car*> FNSH_LIST;
	int busyTime[4];
	int totalCars = 0;
	int finishedCount = 0;
	int cancelledCount = 0;
	int onTimeCount = 0;
	int rescheduleCount = 0;


public:
	Center(int nDiag = 3, int nMech = 4, int nElec = 4, int nWash = 2, int washCap = 3) {
		for (int i = 1; i <= nDiag; i++) FREE_DU_LIST.enqueue(new Bays("D" + to_string(i), DIAGNOSIS));
		for (int i = 1; i <= nMech; i++) MECH_F_LIST.enqueue(new Bays("MB" + to_string(i), MECH));
		for (int i = 1; i <= nElec; i++) ELECTRIC_F_LIST.enqueue(new Bays("EB" + to_string(i), ELECTRICAL));
		for (int i = 1; i <= nWash; i++) WASH_F_LIST.enqueue(new Bays("WB" + to_string(i), WASHING, washCap));
		for (int i = 0; i < 4; i++) busyTime[i] = 0;
	}
	static bool chance(int percent) { return rand() % 100 < percent; }
	void PrintScreen(UI& ui, int timestep) {
		ui.printTimestep(timestep, IDLE_LIST, ERLY_LIST, LATE_LIST, REDY_LIST,
			FREE_DU_LIST, DIAG_CARS,
			MECH_W_LIST, ELECTRIC_W_LIST, WASH_W_LIST,
			MECH_F_LIST, ELECTRIC_F_LIST, WASH_F_LIST,
			INSERV_CARS, CNCL_LIST, FNSH_LIST);
	}
	void Update() {

	}
	int moveArrived(int t) {
		
		Car* c;
		while (IDLE_LIST.peek(c) && c->getArrivalTime() <= t) {
			IDLE_LIST.dequeue(c);
			if (c->getAppointmentTime() > c->getArrivalTime()) {
				c->setStatus(ERLY);
				ERLY_LIST.enqueue(c, -c->getAppointmentTime());
			}
			else if (c->getAppointmentTime() < c->getArrivalTime()) {
				c->setStatus(LATE);
				c->setOnTimeMark(onTimeCount);
				LATE_LIST.enqueue(c);
			}
			else {
				c->setStatus(REDY);
				REDY_LIST.enqueue(c);
				onTimeCount++;
			}
		}
		return onTimeCount;
	}

	void handleCancel(int t) {
		Car* c = LATE_LIST.CancelRandomCar(t);   
		if (c != NULL)
			cancelCar(c, t);
	}

	void cancelCar(Car* c, int t) {
		c->setStatus(CNCL);
		c->setFinishTime(t);     
		CNCL_LIST.push(c);     
		cancelledCount++;
	}

	void handleReschedule(int t){
		Car* c = ERLY_LIST.RemoveRandomCar(t);
		if (c != NULL) {
			rescheduleCount++;
			IDLE_LIST.insertCar(c);
		}
	}


	~Center() {
		Bays* b;
		while (FREE_DU_LIST.dequeue(b)) delete b;
		while (MECH_F_LIST.dequeue(b)) delete b;
		while (ELECTRIC_F_LIST.dequeue(b)) delete b;
		while (WASH_F_LIST.dequeue(b)) delete b;
		}
};
//////////////////////////////////////////////////////////////////////////////////////
////////////The Test we made in 1.2, I felt it is a shame to delete tbh///////////////
//////////////////////////////////////////////////////////////////////////////////////



/* void giveRandomService(Car* c, Stype t) {
		delete c->getCurrentService();
		c->setCurrentService(new Service(t, 1 + rand() % 5));
	}
	void sendToRandomWait(Car* c) {
		c->setStatus(WAIT);
		int r = rand() % 100;
		if (r < 60) { giveRandomService(c, MECH);       MECH_W_LIST.enqueue(c); }
		else if (r < 90) { giveRandomService(c, ELECTRICAL); ELECTRIC_W_LIST.enqueue(c); }
		else { giveRandomService(c, WASHING);    WASH_W_LIST.enqueue(c); }
	}
	void cancelCar(Car* c, int t) {
		c->setStatus(CNCL);
		c->setFinishTime(t);
		CNCL_LIST.push(c);
		cancelledCount++;
	}
	void finishCar(Car* c, int t) {
		c->setStatus(FNSH);
		c->setFinishTime(t);
		FNSH_LIST.push(c);
		finishedCount++;
	}
	void releaseBay(Bays* b) {
		bool wasFull = !b->isFree();
		b->removeCar();
		if (!wasFull) return;
		switch (b->getType()) {
		case MECH:       MECH_F_LIST.enqueue(b);     break;
		case ELECTRICAL: ELECTRIC_F_LIST.enqueue(b); break;
		case WASHING:    WASH_F_LIST.enqueue(b);     break;
		default:         FREE_DU_LIST.enqueue(b);    break;
		}
	}


	void generateCars(int n) {
		int vt = 1;
		for (int i = 1; i <= n; i++) {
			vt += rand() % 3;
			int pt = vt + rand() % 11 - 5;
			if (pt < 1) pt = 1;
			int nServ = 1 + rand() % 3;
			Service s[3];
			for (int k = 0; k < nServ; k++)
				s[k] = Service((Stype)(rand() % 3), 1 + rand() % 5);
			Car* c = new Car(to_string(i), pt, vt, 1 + rand() % 5, s, nServ,
				rand() % 2 ? SS : FS, nullptr, nullptr, 0);
			IDLE_LIST.enqueue(c);
		}
		totalCars = n;
	}

	void Test(UI& ui, int n = 1000) {
		srand((unsigned)time(nullptr));
		LATE_LIST.setPcncl(10);
		generateCars(n);

		int t = 1;
		while (finishedCount + cancelledCount < totalCars) {
			Car* c = nullptr;
			Bays* b = nullptr;
			int p = 0;

			for (int i = 0; i < 50 && IDLE_LIST.dequeue(c); i++) {
				switch (rand() % 3) {
				case 0: c->setStatus(LATE); LATE_LIST.enqueue(c); break;
				case 1: c->setStatus(ERLY); ERLY_LIST.enqueue(c, -c->getAppointmentTime()); break;
				default: c->setStatus(REDY); REDY_LIST.enqueue(c); break;
				}
			}
			for (int i = 0; i < 6 && ERLY_LIST.dequeue(c, p); i++) {
				c->setStatus(REDY);
				REDY_LIST.enqueue(c);
			}
			c = LATE_LIST.CancelRandomCar(t);
			if (c) cancelCar(c, t);
			for (int i = 0; i < 6 && LATE_LIST.dequeue(c); i++) {
				c->setStatus(REDY);
				REDY_LIST.enqueue(c);
			}
			while (!FREE_DU_LIST.isEmpty() && !REDY_LIST.isEmpty()) {
				FREE_DU_LIST.dequeue(b);
				REDY_LIST.dequeue(c);
				b->addCar();
				c->setAB(b);
				c->setStatus(DIAG);
				c->setFinishTime(t + 3);
				DIAG_CARS.enqueue(c, -(t + 3));
			}
			while (DIAG_CARS.peek(c, p) && c->getfinishTime() <= t) {
				DIAG_CARS.dequeue(c, p);
				releaseBay(c->getAB());
				c->setAB(nullptr);
				if (chance(20)) cancelCar(c, t);
				else sendToRandomWait(c);
			}

			for (int i = 0; i < 6; i++) {
				int r = rand() % 100;
				Wait<Car*>* wl;
				LinkedQueue<Bays*>* fl;
				if (r < 60) { wl = &MECH_W_LIST;     fl = &MECH_F_LIST; }
				else if (r < 90) { wl = &ELECTRIC_W_LIST; fl = &ELECTRIC_F_LIST; }
				else { wl = &WASH_W_LIST;     fl = &WASH_F_LIST; }
				if (wl->isEmpty() || !fl->peek(b)) continue;
				wl->dequeue(c);
				b->addCar();
				if (!b->isFree()) fl->dequeue(b);
				c->setAB(b);
				c->setStatus(SERV);
				c->setFinishTime(t + 4);
				INSERV_CARS.enqueue(c, -(t + 4));
			}

			while (INSERV_CARS.peek(c, p) && c->getfinishTime() <= t) {
				INSERV_CARS.dequeue(c, p);
				releaseBay(c->getAB());
				c->setAB(nullptr);
				if (chance(40)) finishCar(c, t);
				else sendToRandomWait(c);
			}

			if (ui.isInteractive()) PrintScreen(ui, t);
			t++;
		}
		ui.resetRunToEnd();
		if (ui.isInteractive()) PrintScreen(ui, t - 1);

		Car* c;
		while (CNCL_LIST.pop(c)) { delete c->getCurrentService(); delete c; }
		while (FNSH_LIST.pop(c)) { delete c->getCurrentService(); delete c; }
	}



	void PrintScreen(UI& ui, int timestep) {
		ui.printTimestep(timestep, IDLE_LIST, ERLY_LIST, LATE_LIST, REDY_LIST,
			FREE_DU_LIST, DIAG_CARS,
			MECH_W_LIST, ELECTRIC_W_LIST, WASH_W_LIST,
			MECH_F_LIST, ELECTRIC_F_LIST, WASH_F_LIST,
			INSERV_CARS, CNCL_LIST, FNSH_LIST);
	}
	*/
