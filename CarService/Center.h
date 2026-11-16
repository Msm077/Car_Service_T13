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


public:
	void Update() {

	}
	void Test() {


	}
	void PrintScreen(UI& ui, int timestep) {
		ui.printTimestep(timestep, IDLE_LIST, ERLY_LIST, LATE_LIST, REDY_LIST,
			FREE_DU_LIST, DIAG_CARS,
			MECH_W_LIST, ELECTRIC_W_LIST, WASH_W_LIST,
			MECH_F_LIST, ELECTRIC_F_LIST, WASH_F_LIST,
			INSERV_CARS, CNCL_LIST, FNSH_LIST);
	}

};


