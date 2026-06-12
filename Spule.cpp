#include "Spule.h"


Spule::Spule(Digital &plusIn, Digital &minusIn)
: plus (plusIn),
  minus(minusIn)
{
}

void Spule::set( int status )
{
    plus.set( status > 0 ? 1 : 0 );
    minus.set( status < 0 ? 1 : 0 );
}



