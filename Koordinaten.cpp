#include "Koordinaten.h"
#include "configPlotter.h"


Koordinaten::Koordinaten( float x, float y, float z )
{
	this->x = x;
	this->y = y;
}

float Koordinaten::distance( Koordinaten ziel )
{
	return ( sqrt( pow( ( ziel.x - x), 2 ) + pow( ( ziel.y - y ), 2 ) ) );
}

Koordinaten Koordinaten::KoordinatenToWinkel( void )
{
	float laengeC = sqrt(pow( x, 2 ) + pow( y, 2 ) );
	float alpha   = M_PI - atan2( y, x );

	float phiy = acos( ( pow( laengeA, 2 ) + pow( laengeB, 2 ) - pow( laengeC, 2 ) ) / ( 2.0 * laengeA * laengeB ) );
	float phix = acos( ( pow( laengeA, 2 ) + pow( laengeC, 2 ) - pow( laengeB, 2 ) ) / ( 2.0 * laengeA * laengeC ) );

	phix = alpha - phix;

	return Koordinaten( phix, phiy, 0 );

}

Koordinaten Koordinaten::winkelToSteps( void )
{
	return Koordinaten( ( x + phiOffsetX ) * faktW2S_X, ( y + phiOffsetY ) * faktW2S_Y, 0 );
}



