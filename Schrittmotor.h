#pragma once
#include "Spule.h"
#include "cmath"
#include "configPlotter.h"

class Schrittmotor : public TaskManager::Task
{
public:
	Schrittmotor( Spule 	  &spuleBIn,
				  Spule 	  &spuleAIn,
				  TaskManager &taskManager,
				  Digital 	  &endschalter,
				  int 		  bereich );

	void init( void );
	void set( int value );
	void gotoPos( int p );
	bool isFinished( void );

public:
	int absPos 	  = 0;
	int targetPos = 0;

private:
	virtual void 	update( void );



private:
	int	pos 	= 0;
	int bereich = 0;

	bool isInit		 = false;
	bool runInitFlag = false;

	DWORD 	cnt = 0;

	Spule &spuleB;
	Spule &spuleA;

	Digital &endschalter;
};



