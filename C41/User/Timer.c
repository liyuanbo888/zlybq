#include "Timer.h"

#define T_High0 	0XFF
#define T_Low0 		0xA5

void time0_init(void)
{
	TMOD|=0X01;
	TH0=T_High0;
	TL0=T_Low0;
	ET0=1;//打开定时器0中断允许
	EA=1;//打开总中断
	TR0=1;//打开定时器		
}

void time0() interrupt 1 //定时器0中断函数
{
	TH0=T_High0;
	TL0=T_Low0;
	if(flag)
	{
		BEEP=!BEEP;
	}	
}