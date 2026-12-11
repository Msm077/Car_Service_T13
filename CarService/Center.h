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
#include <fstream>
#include <iomanip>

using namespace std;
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
	Wait<Car*> COMBO_W_LIST;
	LinkedQueue<Bays*> MECH_F_LIST;
	LinkedQueue<Bays*> ELECTRIC_F_LIST;
	LinkedQueue<Bays*> WASH_F_LIST;
	priQueue<Car*> INSERV_CARS;
	ArrayStack<Car*> CNCL_LIST;
	ArrayStack<Car*> FNSH_LIST;
	bool loaded = false;
	int busyTime[4];
	int totalCars = 0;
	int finishedCount = 0;
	int cancelledCount = 0;
	int onTimeCount = 0;
	int rescheduleCount = 0;
	int totalSlots[4] = { 0, 0, 0, 0 };   // bay capacity per unit type: bays x capacity (indexed by Stype)
	int sumTW = 0, sumTS = 0;           // totals over FINISHED cars
	int fsWait = 0, ssWait = 0;         // total waiting time of FS / SS finished cars
	int fsCount = 0, ssCount = 0;       // number of FS / SS finished cars
	int totalTime = 0;                  // total simulation time = highest FT


public:
	Center() {
			for (int i = 0; i < 4; i++) busyTime[i] = 0;
	}
	static bool chance(int percent) { return rand() % 100 < percent; }
	void PrintScreen(UI& ui, int timestep) {
		if (loaded) {
			ui.printTimestep(timestep, IDLE_LIST, ERLY_LIST, LATE_LIST, REDY_LIST,
				FREE_DU_LIST, DIAG_CARS,
				MECH_W_LIST, ELECTRIC_W_LIST, WASH_W_LIST,
				MECH_F_LIST, ELECTRIC_F_LIST, WASH_F_LIST,
				INSERV_CARS, CNCL_LIST, FNSH_LIST);
		}
	}
	void cancelCar(Car* c, int t) {
		c->setStatus(CNCL);
		c->setFinishTime(t);
		CNCL_LIST.push(c);
		cancelledCount++;
	}

	void createBays(int nDiag = 3, int nMech = 4, int nElec = 4, int nWash = 2, int washCap = 3) {
		for (int i = 1; i <= nDiag; i++) FREE_DU_LIST.enqueue(new Bays("D" + to_string(i), DIAGNOSIS));
		for (int i = 1; i <= nMech; i++) MECH_F_LIST.enqueue(new Bays("MB" + to_string(i), MECH));
		for (int i = 1; i <= nElec; i++) ELECTRIC_F_LIST.enqueue(new Bays("EB" + to_string(i), ELECTRICAL));
		for (int i = 1; i <= nWash; i++) WASH_F_LIST.enqueue(new Bays("WB" + to_string(i), WASHING, washCap));
		for (int i = 0; i < 4; i++) busyTime[i] = 0;
		totalSlots[DIAGNOSIS] = nDiag;
		totalSlots[MECH] = nMech;
		totalSlots[ELECTRICAL] = nElec;
		totalSlots[WASHING] = nWash * washCap;
	}
	void generateServices(Car* c) {
		int nServ = 1 + rand() % 3;
		Service s[3];
		for (int k = 0; k < nServ; k++)
			s[k] = Service((Stype)(rand() % 3), 1 + rand() % 5);
		c->setRequiredServices(s, nServ);
		c->setSequenceType(rand() % 2 ? SS : FS);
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
	// ======================== Msm (Mohammad) ========================

	void Update(UI& ui,
		string in, string out) {
		srand((unsigned)time(nullptr));
		loaded = loadInput(in);
		static int t = 1;
		while (finishedCount + cancelledCount < totalCars) {
			int onTime = moveArrived(t);
			moveErlyToRedy(t, onTime);
			moveLateToRedy(t);
			handleCancel(t);
			handleReschedule(t);
			assignDiagBays(t);
			checkFinishedDiag(t);
			assignServiceBays(t);
			checkFinishedServices(t);
			if (ui.isInteractive()) PrintScreen(ui, t);
			t++;
		}
		ui.resetRunToEnd();
		if (ui.isInteractive()) PrintScreen(ui, t - 1);
		writeOutput(out);
}
	bool loadInput(string file) {
		ifstream open;
		open.open("Inputs\\" + file + ".txt");
		if (!open) { cout << "No File Loaded" << endl;  return false; }
		int nD, nM, nE, nW, washCap;
		int Pcncl, Presc;
		int M;
		int VT, CID, PT, DD;
		open >> nD >> nM >> nE >> nW >> washCap;
		createBays(nD, nM, nE, nW, washCap);
		open >> Pcncl >> Presc;
		LATE_LIST.setPcncl(Pcncl);
		ERLY_LIST.setPresc(Presc);
		open >> M;
		for (int i = 0; i < M; i++) {
			open >> VT >> CID >> PT >> DD;
			IDLE_LIST.enqueue(new Car("C" + to_string(CID), PT, VT, DD, nullptr, 0, SS, nullptr, nullptr, 0));
		}
		totalCars = M;
		return true;
	}
	void assignDiagBays(int t) {
		Car* c = nullptr;
		Bays* b = nullptr;
		while (!FREE_DU_LIST.isEmpty() && !REDY_LIST.isEmpty()) {
			REDY_LIST.dequeue(c);
			FREE_DU_LIST.dequeue(b);
			DIAG_CARS.enqueue(c, -(t + c->getDiagnosisDuration()));
			c->setFinishTime(t + c->getDiagnosisDuration());
			c->setStatus(DIAG);
			b->addCar();
			c->setAB(b);
			busyTime[DIAGNOSIS] += c->getDiagnosisDuration();
		}
	}


	void checkFinishedDiag(int t) {
		Car* c = nullptr; int p;
		while (DIAG_CARS.peek(c, p) && c->getfinishTime() <= t) {
			DIAG_CARS.dequeue(c, p);
			releaseBay(c->getAB());
			c->setAB(nullptr);
			if (rand() % 100 < LATE_LIST.getPcncl()) { cancelCar(c, t); continue; }
			generateServices(c);
			moveToWaitList(c, t);
		}
	}

	// ======================== Haneen ========================

	int moveArrived(int t) {
		int arrived = 0;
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
				arrived++;
			}
		}
		return arrived;
	}

	void handleCancel(int t) {
		Car* c = LATE_LIST.CancelRandomCar(t);   
		if (c != NULL)
			cancelCar(c, t);
	}
	void handleReschedule(int t) {
		Car* c = ERLY_LIST.RemoveRandomCar(t);
		if (c != NULL) {
			rescheduleCount++;
			IDLE_LIST.insertCar(c);
		}
	}
	void checkFinishedServices(int t) {
		Car* c = nullptr; int p;
		while (INSERV_CARS.peek(c, p) && c->getfinishTime() <= t) {
			INSERV_CARS.dequeue(c, p);
			releaseBay(c->getAB());
			c->setAB(nullptr);
			if (c->getAB2() != nullptr) {
				releaseBay(c->getAB2());
				c->setAB2(nullptr);
			}
			if (c->getNextService() >= c->getServiceCount())
				finishCar(c, t);
			else
				moveToWaitList(c, t);
		}
	}

	// ======================== Abdelrahman ========================

	// Moves cars from ONE wait list into the bays of the matching unit.
// Stops when the wait list is empty or no free bay is left, so there is
// no random split and no limit of 6 cars per timestep.
	void assignFromList(Wait<Car*>& waitList, LinkedQueue<Bays*>& freeBays, Stype type, int t) {
		Car* c = nullptr;
		Bays* b = nullptr;
		while (!waitList.isEmpty() && freeBays.peek(b)) { // peek: look at a free bay without removing it
			waitList.dequeue(c); // FCFS: take the car that waited longest
			b->addCar(); // put the car in the bay (increases its count)
			if (!b->isFree()) // bay is now full -> no longer available
				freeBays.dequeue(b); // remove it from the free list
			int dur = c->getCurrentService()->getDuration();// how long this service takes
			c->setAB(b);  // remember which bay serves the car
			c->setStatus(SERV);                             // car is now being served
			c->setFinishTime(t + dur);                      // timestep when this service ends
			INSERV_CARS.enqueue(c, -(t + dur));             // negative priority so the earliest finish is on top
			busyTime[type] += dur;                          // add to bay-utilization statistics
		}
	}
	// Writes the final output file: one line per car (finished or cancelled),
// sorted by finish time from highest to lowest, then the statistics block.
// Format of each line: FT CID PT VT TW TS State
// It empties FNSH_LIST and CNCL_LIST and deletes the cars, so call it once, after the last PrintScreen.
	void writeOutput(const string& file) {
		if (!loaded) { return; }
		ofstream out("Outputs/"+file+".txt");                                          // open (create) the output file
		if (!out) { cout << "Cannot open output file\n"; return; }   // stop if the file can't be created

		priQueue<Car*> sorted;                                       // used only to sort the cars by finish time
		Car* c = nullptr;
		while (FNSH_LIST.pop(c)) sorted.enqueue(c, c->getfinishTime());  // move all finished cars in (priority = FT)
		while (CNCL_LIST.pop(c)) sorted.enqueue(c, c->getfinishTime());  // move all cancelled cars in (FT = cancel time)

		int pri;                                                     // receives the priority on dequeue (not used afterwards)
		bool first = true;                                           // true only for the first car taken out
		while (sorted.dequeue(c, pri)) {                             // highest finish time comes out first
			bool done = (c->getStatus() == FNSH);                    // true = finished, false = cancelled
			int ft = c->getfinishTime();                             // finish time (or cancel time)
			int ts = done ? c->getTotalServiceTime() : 0;            // total service time; 0 for cancelled cars
			int tw = ft - c->getArrivalTime() - ts;                  // total waiting time: TW = FT - VT - TS

			if (first) { totalTime = ft; first = false; }            // first car out has the highest FT = total simulation time

			if (done) {                                              // statistics use finished cars only
				sumTW += tw;                                         // total waiting time of all finished cars
				sumTS += ts;                                         // total service time of all finished cars
				if (c->getSequenceType() == FS) { fsWait += tw; fsCount++; }   // flexible-sequence cars
				else { ssWait += tw; ssCount++; }   // strict-sequence cars
			}

			out << ft << " " << c->getCar_ID() << " " << c->getAppointmentTime() << " "
				<< c->getArrivalTime() << " " << tw << " " << ts << " "
				<< (done ? 'F' : 'C') << "\n";                       // write the car's line: F = Finished, C = Cancelled

			delete c;                                                // free the car after its last use (keep only the delete line that matches your ~Car())
		}
		out << "-----------------------------------------\n";        // dashes line between the car lines and the statistics
		writeStatistics(out);                                        // write the statistics block
		out.close();                                                 // close the file
	}





	// Prints the statistics block after the car lines, in the format of the project description.
	void writeStatistics(ofstream& out) {
		out << fixed << setprecision(1);                 // one decimal place everywhere

		double avgTW = finishedCount ? (double)sumTW / finishedCount : 0;   // guard against divide by zero
		double avgTS = finishedCount ? (double)sumTS / finishedCount : 0;
		double ratio = avgTS ? avgTW / avgTS * 100 : 0;  // wait-to-service ratio as a percentage

		// utilization = busy time / (bay slots x total timesteps)
		double util[4];
		for (int i = 0; i < 4; i++)
			util[i] = (totalSlots[i] && totalTime) ? 100.0 * busyTime[i] / (totalSlots[i] * totalTime) : 0;

		double fsAvg = fsCount ? (double)fsWait / fsCount : 0;
		double ssAvg = ssCount ? (double)ssWait / ssCount : 0;
		double reduction = ssAvg ? (ssAvg - fsAvg) / ssAvg * 100 : 0;       // (SS - FS) / SS

		out << "Total Simulation Time = " << totalTime << " | Total Cars = " << totalCars << "\n";
		out << "Avg Waiting Time (TW) = " << avgTW << " timesteps | Avg Service Time (TS) = " << avgTS << " timesteps\n";
		out << "Average Wait-to-Service Ratio: " << ratio << "% (Avg wait/Avg service)\n";
		out << "Bay Utilization: MB = " << util[MECH] << "%, WB = " << util[WASHING]
			<< "%, EB = " << util[ELECTRICAL] << "%, DB = " << util[DIAGNOSIS] << "%\n";
		out << "Cancellation Rate = " << (totalCars ? 100.0 * cancelledCount / totalCars : 0)
			<< "% | Rescheduling Rate = " << (totalCars ? 100.0 * rescheduleCount / totalCars : 0) << "%\n";
		out << "Flexible Sequence (FS) Average WT: " << fsAvg << " timesteps\n";
		out << "Strict Sequence (SS) Average WT: " << ssAvg << " timesteps\n";
		out << "= " << reduction << "% latency reduction via FS\n";
	}

	// Starts COMBO cars only when a mechanical AND an electrical bay are free at the same timestep.
	void assignCombo(int t) {
		Car* c = nullptr; Bays* mb = nullptr; Bays* eb = nullptr;
		while (!COMBO_W_LIST.isEmpty() && MECH_F_LIST.peek(mb) && ELECTRIC_F_LIST.peek(eb)) {
			COMBO_W_LIST.dequeue(c);
			mb->addCar(); eb->addCar();                    // both bays have capacity 1, so both become full
			MECH_F_LIST.dequeue(mb);                       // remove both from their free lists
			ELECTRIC_F_LIST.dequeue(eb);
			int dur = c->getCurrentService()->getDuration();
			c->setAB(mb); c->setAB2(eb);                   // remember BOTH bays
			c->setStatus(SERV);
			c->setFinishTime(t + dur);
			INSERV_CARS.enqueue(c, -(t + dur));
			busyTime[MECH] += dur; busyTime[ELECTRICAL] += dur;
		}
	}

	// Calls the helper once per unit type (Mechanical, Electrical, Wash) every timestep.
	void assignServiceBays(int t) {
		assignCombo(t);                                                    // combo cars first, so they are not starved
		assignFromList(MECH_W_LIST, MECH_F_LIST, MECH, t);
		assignFromList(ELECTRIC_W_LIST, ELECTRIC_F_LIST, ELECTRICAL, t);
		assignFromList(WASH_W_LIST, WASH_F_LIST, WASHING, t);
	}


	// ======================== Desouky ========================

	// Item 4: el 3arabeyat el ERLY betrooh REDY
	void moveErlyToRedy(int t, int onTimeArrived) {
		Car* c = nullptr;
		int p = 0;
		// awel haga: ay 3arabeya ERlY we el PT bta3ha ga  tetnaqel REDY
		while (ERLY_LIST.peek(c, p) && c->getAppointmentTime() <= t) {
			ERLY_LIST.dequeue(c, p);
			c->setStatus(REDY);
			REDY_LIST.enqueue(c);
			onTimeCount++;                       //  on-time, fa a3edha
		}
		// tany haga (el special case): law REDY fadya we mafish ay on-time car wasalet
		// el timestep dih, ma3rafsh 7ad yedakhal, fa bageeb le7ad 3 3arabeyat ERLY
		// el timestep dih, ma3rafsh 7ad yedakhal, fa bageeb le7ad 3 3arabeyat ERLY
		// 7ata law el PT bta3hom lessa ma gash
		if (REDY_LIST.isEmpty() && onTimeArrived == 0) {
			for (int i = 0; i < 3 && ERLY_LIST.dequeue(c, p); i++) {
				c->setStatus(REDY);
				REDY_LIST.enqueue(c);
			}
		}
	}

	// Item 5: el 3arabeyat el met2akhra betrooh REDY
	void moveLateToRedy(int t) {
		Car* c = nullptr;
		// akher 7aga 2 late cars bas fel timestep, we kol wa7da laazem testanna 3 on-time
		// cars yedkhlo REDY ba3d ma hya dakhlet LATE
		for (int moved = 0; moved < 2 && LATE_LIST.peek(c); moved++) {
			if (onTimeCount - c->getOnTimeMark() < 3 && !(IDLE_LIST.isEmpty() && ERLY_LIST.isEmpty())) break;   // el qaym FIFO, law awel wahda lessa ma gahetsh, elly waraha kaman mestanyin
			LATE_LIST.dequeue(c);
			c->setStatus(REDY);
			REDY_LIST.enqueue(c);
		}
	}

	// Item 10: ba5tar el service elly gaya lel 3arabeya we adeeha dor fel wait list el sah
	void moveToWaitList(Car* c, int t) {
		Service* s = c->getRequiredServices();
		int next = c->getNextService();
		int count = c->getServiceCount();
		if (s == nullptr || next >= count) return;           // mafish services tanya, safety check bas

		if (c->getSequenceType() == FS) {
			// FS: mel services el baqya, ba5od elly el wait list bta3ha a2al wa2t 
			int best = next;
			int bestTotal = waitListOf(s[next].getType())->GetTotalServiceTime();
			for (int i = next + 1; i < count; i++) {
				int total = waitListOf(s[i].getType())->GetTotalServiceTime();
				if (total < bestTotal) {               // '<' mesh '<=' 3ashan law etnein mot3adlin yefdal el awel
					bestTotal = total;
					best = i;
				}
			}
			if (best != next) {                        // b-swap elly ekhtartaha le makan nextService
				Service tmp = s[next];
				s[next] = s[best];
				s[best] = tmp;
			}
		}
		// SS: mafish ekhtiyar, bamshy zay tartib el file we khalas, s[next]

		c->setCurrentService(&s[next]);                  // el pointer da gowa requiredServices nafsaha, mat3mal delete leh abadan
		c->setNextService(next + 1);
		c->setStatus(WAIT);
		waitListOf(s[next].getType())->enqueue(c);
	}

	// helper sghayar lel moveToWaitList: el wait list bta3et el service di meen
	Wait<Car*>* waitListOf(Stype type) {
		switch (type) {
		case MECH:       return &MECH_W_LIST;
		case ELECTRICAL: return &ELECTRIC_W_LIST;
		default:         return &WASH_W_LIST;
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
