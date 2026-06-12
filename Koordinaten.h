#pragma once

#include "cmath"

class Koordinaten
{
public:
	Koordinaten( float x, float y, float z );

	bool operator==( Koordinaten s )
	{
		return x == s.x && y == s.y;
	}

	void operator=( Koordinaten s )
	{
		x = s.x;
		y = s.y;
	}

	Koordinaten operator+( Koordinaten s )
	{
		Koordinaten ret( x + s.x, y + s.y, 0 );
		return( ret );
	}

	Koordinaten operator-( Koordinaten s )
	{
		Koordinaten ret( x - s.x, y - s.y, 0 );
		return( ret );
	}

	Koordinaten operator*( float a )
	{
		Koordinaten ret( x * a, y * a, 0 );
		return( ret );
	}

	float distance( Koordinaten k );
	Koordinaten KoordinatenToWinkel( void );
	Koordinaten winkelToSteps( void );

public:
	float x;
	float y;
};
