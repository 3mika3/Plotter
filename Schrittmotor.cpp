#include "Schrittmotor.h"


Schrittmotor::Schrittmotor( Spule       &spuleBIn,
							Spule       &spuleAIn,
							TaskManager &taskManager,
							Digital     &endschalterIn,
							int         bereich )
: spuleB	 ( spuleBIn ),
  spuleA	 ( spuleAIn ),
  endschalter( endschalterIn )
{
	taskManager.add( this );
	this->bereich = bereich;
}

void Schrittmotor::init( void )
{
  runInitFlag = true;
}

void Schrittmotor::set( int value )
{
	if (value != 0) {
	    pos += ( value > 0 ) ? 1 : -1;
	    spuleB.set( pollreihenfolge[ pos & 7 ] );
	    spuleA.set( pollreihenfolge[ ( pos + 6 ) & 7 ] );
	}
}

void Schrittmotor::gotoPos( int p )
{
	if( ( p > bereich ) | (p < 0 ) )
	{
		return;
	}
	targetPos = p;
}

bool Schrittmotor::isFinished( void )
{
	if( !isInit || absPos != targetPos )
	{
		return false;
	}
	return true;
}

void Schrittmotor::update( void )
{
  if( runInitFlag )
  {
    if( endschalter.get() )
    {
      runInitFlag = false;
      isInit 	  = true;
      absPos 	  = 0;
    }
    else
    {
      set( -1 );
    }
  }
  if( isInit )
  {
	 if( absPos < targetPos )
	 {
		 set( +1 );
		 absPos++;
	 }
	 else if( absPos > targetPos )
	 {
		 set( -1 );
		 absPos--;
	 }
  }
}
