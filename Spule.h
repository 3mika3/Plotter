#pragma once
#include "EmbSysLib.h"

using namespace EmbSysLib::Dev;


class Spule {
public:
	Spule( Digital &plusIn, Digital &minusIn );

	void set( int status );

private:
	Digital &plus;
	Digital &minus;

};



