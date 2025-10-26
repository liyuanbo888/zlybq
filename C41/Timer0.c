#include "Timer0.h"

void Timer0_Init(void)		//1微秒@12.000MHz
{
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x01;			//设置定时器模式
	TL0 = 0xFF;				//设置定时初始值
	TH0 = 0xFF;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	ET0=1;
  EA=1;
	PT0=0;	//定时器0开始计时
}

//定时器中断模板
//void Timer0_Routine() interrupt 1
//{
//	static unsigned int T0Count;
//	TL0 = 0xFF;				//设置定时初始值
//	TH0 = 0xFF;				//设置定时初始值
//	T0Count++;
//	if(T0Count>=1000)
//	{
//		T0Count=0;
//	}
//}
void time0() interrupt 1
{
	TH0=0xFF;
	TL0=0xFF;
	if(flag)
	{
		BEEP=!BEEP;
	}	
}