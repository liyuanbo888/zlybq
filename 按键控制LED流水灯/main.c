#include <REGX52.H>
#include "Timer0.H"
#include "Key.H"
#include <INTRINS.H>

unsigned char KeyNum,LedMode=0;

void main()
{
	P1=0xFE;
  Timer0_Init();
	while(1)
	{
		KeyNum=Key();
		if(KeyNum)
		{
			if(KeyNum==1)
			{
				LedMode++;
				if(LedMode>=2)
				{
					LedMode=0;	
				}
		  }
		}
			
	}
}

void Timer0_Routine() interrupt 1
{
	static unsigned int T0Count;
	TL0 = 0xFF;				//设置定时初始值
	TH0 = 0xFF;				//设置定时初始值
	T0Count++;
	if(T0Count>=500)
  {
		T0Count=0;
		if(LedMode==0)
		{
		P1=_crol_(P1,1);
		}
		if(LedMode==1)
		{
		P1=_cror_(P1,1);
		}
	}
}

        