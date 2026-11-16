#pragma once
#include "IDLE_List.h"
#include "ERLY_List.h"
#include "Late_List.h"
#include "Car.h"
#include "DEFS.h"
#include "Wait.h"
#include "ArrayStack.h"
#include "Bays.h"
class Center
{

	IDLE_List<Car*> IDLE_LIST;
	LATE_list<Car*> LATE_LIST;
	ERLY_List<Car*> ERLY_LIST;
	LinkedQueue<Car*> REDY_LIST;
	LinkedQueue<Car*> FREE_DU_LIST;
	priQueue<Car*> DIAG_CARS;
	Wait<Bays*> MECH_W_LIST;
	Wait<Bays*> ELECTRIC_W_LIST;
	Wait<Bays*> WASH_W_LIST;
	LinkedQueue<Car*> MECH_F_LIST;
	LinkedQueue<Car*> ELECTRIC_F_LIST;
	LinkedQueue<Car*> WASH_F_LIST;
	priQueue<Car*> INSERV_CARS;
	ArrayStack<Car*> CNCL_LIST;
	ArrayStack<Car*> FNSH_LIST;


public:
	void Update() {

	}


};

Center::Center()
{
}

Center::~Center()
{
}

