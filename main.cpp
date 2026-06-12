//*******************************************************************
/*!
 \author Michael Tjukawkin
 \date   08.07.2024
 \brief  Code for a Potter
 */

//*******************************************************************
/*
 Usage:	Code to control a plotter and visualize information of the plotter on a Display
 */
//*******************************************************************
#include "EmbSysLib.h"
#include "Spule.h"
#include "config.h"
#include "Schrittmotor.h"
#include "Arm.h"
#include "vector"
#include "Plotter.h"


int main(void)
{
	std::vector<Plotter::xyz> koordinatenliste =
	{
			{0,0,1},
			{0,5,2},
			{5,5,1},
			{5,0,2},
			{0,0,1},
			{0,0,2},
			{0,0,1}
	};

	unsigned int pos 	   = 0;
	const char* zeichnung  = "Custom";

	Spule 	spule_B_B( motorB_B_Aplus, motorB_B_Aminus );
	Spule 	spule_B_A( motorB_A_Aplus, motorB_A_Aminus );
	Spule 	spule_A_B( motorA_B_Aplus, motorA_B_Aminus );
	Spule 	spule_A_A( motorA_A_Aplus, motorA_A_Aminus );

	Schrittmotor 	motorB( spule_B_B,spule_B_A, taskManager, endschalterB, 520 );
	Schrittmotor 	motorA( spule_A_B,spule_A_A, taskManager, endschalterA, 610 );

	Arm 	arm( motorA, motorB, btnCtrl, btnInit, servo, taskManager );

	Plotter 	plotter( arm, btnStrt, btnRe, servo, taskManager );

  while(1)
  {
	pos = pos % 4;

    switch( enc.getEvent() )
    {
        case 		DigitalEncoder::LEFT:     		pos++;		break;
        default:    		                          			break;
    }

    switch ( pos )
    {
    	case 0:
    		zeichnung = "Custom ";
    		plotter.drawCustom(koordinatenliste);
    		break;
    	case 1:
    		zeichnung = "Dreieck";
    		plotter.drawDreieck();
    		break;
    	case 2:
    		zeichnung = "Viereck";
    		plotter.drawViereck();
    		break;
    	case 3:
    		zeichnung = "Boot   ";
    		plotter.drawBoot();
        default:
        	break;
    }

      disp.printf( 0, 0, "Status: %s",  arm.status);
      disp.printf( 1, 0, "Form:   %s ", zeichnung);
      disp.printf( 2, 0, "X Kor.: %5d", (int) ( 10.0 * arm.xy.x + 100 ) );
      disp.printf( 3, 0, "Y Kor.: %5d", (int) ( 10.0 * arm.xy.y - 170 ) );	//output in mm
      disp.refresh();

  }
}
//EOF
