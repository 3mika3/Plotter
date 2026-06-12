#include "Plotter.h"
#include "configPlotter.h"


Plotter::Plotter( Arm &armIn,
				  Digital 	   &btnStrtIn,
				  Digital      &btnReIn,
				  AnalogOutPWM &servoIn,
				  TaskManager  &taskManager )
: arm		( armIn ),
  btnStrt	( btnStrtIn ),
  btnRe		( btnReIn ),
  servo		( servoIn )
{
	taskManager.add( this );
}
void Plotter::drawCustom( std::vector<xyz> koordinatenlisteIn )
{
	koordinatenliste = koordinatenlisteIn;
}

void Plotter::drawDreieck( void )
{
	koordinatenliste =
	{
			{  0, 0, down },
			{  0, 5, stay },
			{ 10, 0, stay },
			{  0, 0, stay },
			{  0, 0, up   }
	};
}

void Plotter::drawViereck( void )
{
	koordinatenliste =
	{
			{ 0, 4, down },
			{ 4, 4, stay },
			{ 4, 0, stay },
			{ 0, 0, stay },
			{ 0, 0, up   }
	};
}

void Plotter::drawBoot( void )
{
	koordinatenliste =
	{
			{ 2,   0,   up   },
			{ 6,   0,   down },
			{ 6.5, 1,   stay },
			{ 3,   1,   stay },
			{ 3,   7,   stay },
			{ 3,   6.7, up   },
			{ 5.6, 6.5, down },
			{ 3,   6.3, stay },
			{ 3,   6,   up   },
			{ 0.8, 1.8, down },
			{ 2.8, 1.6, stay },
			{ 3.2, 1.6, up   },
			{ 3.2, 5,   down },
			{ 5,   6,   stay },
			{ 6,   1.5, stay },
			{ 3.3, 1.5, stay },
			{ 3,   1,   up   },
			{ 0.5, 1.5, down },
			{ 2,   0,   stay },
			{ 0,   0,   up   },
			{ 0,   0,   up   }
	};
}

bool Plotter::coordinateCheck( Koordinaten koordinate )
{
	return  (    0 < koordinate.x &&  koordinate.x < 15
			  && 0 < koordinate.y &&  koordinate.y < 10 );
}

void Plotter::update( void )
{
	if(    canStart
		&& ( index < static_cast<int>( koordinatenliste.size() ) )
		&& arm.isReady()
		&& arm.initialized )
	{
		arm.status = "Bearbeitung";
		servo.set( koordinatenliste[ index ].z );													//Raise/lower the pen
		Koordinaten koordinate( koordinatenliste[ index ].x, koordinatenliste[ index ].y, 0 );

		if( !coordinateCheck( koordinate ) )
		{
			invalidCoordinate = true;
		}
		arm.gotoCoordinates( koordinate );
		index++;

	}

	if( btnStrt.getEvent() == Digital::ACTIVATED )
	{
		index 	  = 0;
		canStart  = true;
	}

	if( index == static_cast<int>( koordinatenliste.size() ) && arm.control == true )
	{
		arm.status = "Bereit      ";
		canStart   = false;
	}

	if( btnRe.getEvent() == Digital::ACTIVATED || invalidCoordinate )
	{
		invalidCoordinate = false;
		index 			  = std::numeric_limits<int>::max();
		arm.reset();
		servo.set(2);
		arm.gotoCoordinates( ursprung );
	}
}
