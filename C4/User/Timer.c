#include "Timer.h"

#define T_High0 	0xFF
#define T_Low0 		0xFF

void time0_init(void)
{
	//TMOD|=0X01;
	TMOD &= 0xF0;			//设置定时器模式
  TMOD |= 0x01;			//设置定时器模式
	TH0=T_High0;
	TL0=T_Low0;
	TF0 = 0;	
	ET0=1;
	EA=1;
	TR0=1;	
	TF0 = 0;
}

void time0() interrupt 1
{
	TH0=T_High0;
	TL0=T_Low0;
	if(flag)
	{
		BEEP=!BEEP;
	}	
}