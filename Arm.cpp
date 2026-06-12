#include "Arm.h"
#include "configPlotter.h"


Arm::Arm( Schrittmotor &motorAIn,
		  Schrittmotor &motorBIn,
		  Digital      &btnCtrlIn,
		  Digital      &btnInitIn,
		  AnalogOutPWM &servoIn,
		  TaskManager  &taskManager )
: xy	  ( -6,10, 0 ),
  motorA  ( motorAIn ),
  motorB  ( motorBIn ),
  start	  (  0, 0, 0 ),
  ziel	  (  0, 0, 0 ),
  btnCtrl ( btnCtrlIn ),
  btnInit ( btnInitIn ),
  servo   ( servoIn )
{
	taskManager.add( this );
}

void Arm::init( void )
{
	motorA.init();
	motorB.init();
}

bool Arm::isReady( void )
{
	return motorA.isFinished() && motorB.isFinished() && ziel == xy;
}

void Arm::gotoCoordinates( Koordinaten zielIn )
{

	Koordinaten offset( offsetX, offsetY, 0 );
	start = xy;
	ziel  = zielIn + offset;
	N     = start.distance( ziel ) / 0.05;		//number of steps
	n 	  = 0;									//step-counter

}

void Arm::reset( void )
{
	status           = "Reset      ";
	motorB.targetPos = motorB.absPos;
	motorA.targetPos = motorA.absPos;
	ziel             = xy;
}

void Arm::update( void )
{
	if( btnCtrl.getEvent() == Digital::ACTIVATED && initialized )
	{
		control = !control;										//invert control
		status  = control ? "Bearbeitung" : "Pausiert    ";		//changing status depends on control
	}

	if( motorA.isFinished() && motorB.isFinished() && N != 0 && n <= N && control )
	{
		xy = start + ( ziel - start ) * ( ( float ) n / N );	//next coordinates to go

		Koordinaten temp(0,0,0);

		temp = xy.KoordinatenToWinkel();
		temp = temp.winkelToSteps();

		motorA.gotoPos(temp.x);
		motorB.gotoPos(temp.y);

		n++;
	}

    if( btnInit.getEvent() == Digital::ACTIVATED )
    {
    	status      = "Initializing";
    	servo.set(up);						//raise the pen
    	control     = true;
    	init();
      	initialized = true;
    	gotoCoordinates( ursprung );

    }

    if( isReady() && ( initialized ) )
    {
    	status = "Bereit      ";
    }
}


