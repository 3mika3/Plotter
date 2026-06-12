#pragma once
#include "iostream"
#include "vector"
#include "Koordinaten.h"
#include "Arm.h"
#include "limits"


class Plotter : public TaskManager::Task
{
public:
	struct xyz {
		float x;
		float y;
		float z;
	};

public:
	Plotter( Arm 		  &armIn,
			 Digital 	  &btnStrtIn,
			 Digital 	  &btnReIn,
			 AnalogOutPWM &servoIn,
			 TaskManager  &taskManager );

	void drawCustom( std::vector<xyz> koordinatenlisteIn );
	void drawDreieck( void );
	void drawViereck( void );
	void drawBoot( void );

private:
	bool coordinateCheck( Koordinaten koordinate );
	virtual void update( void );

private:
	std::vector<xyz> koordinatenliste;

	Arm &arm;

	Digital &btnStrt;
	Digital &btnRe;

	AnalogOutPWM &servo;

	bool canStart 		   = false;
	bool invalidCoordinate = false;

	int index = 0;
};
