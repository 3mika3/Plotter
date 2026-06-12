#pragma once
#include "Schrittmotor.h"
#include "Koordinaten.h"


class Arm : public TaskManager::Task
{
public:
	Arm( Schrittmotor &motorAIn,
		 Schrittmotor &motorBIn,
		 Digital 	  &btnCtrlIn,
		 Digital      &btnInit,
		 AnalogOutPWM &servoIn,
		 TaskManager  &taskManager );

	void init( void );
	void gotoCoordinates( Koordinaten ziel );
	void reset( void );
	bool isReady( void );

public:
	bool control     = false;
	bool initialized = false;

	const char* status = "Press init";

    Koordinaten xy;

    Schrittmotor &motorA;
    Schrittmotor &motorB;

private:
	virtual void update( void );

private:
    int distance = 0;
    int	n 		 = 0;
	int N 		 = 0;

	Koordinaten start;
    Koordinaten ziel;

	Digital  &btnCtrl;	//stop, resume-button
    Digital  &btnInit;

    AnalogOutPWM &servo;
};
