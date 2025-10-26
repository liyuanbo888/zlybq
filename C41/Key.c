#include <STC89C5xRC.H>
#include "Delayy.h"
#include "Key.h"

//unsigned char Key()
//{
//	unsigned char KeyNumber=0;
//	
//	if(P3_0==0){Delay(20);while(P3_0==0);Delay(20);KeyNumber=1;}
//	if(P3_1==0){Delay(20);while(P3_1==0);Delay(20);KeyNumber=2;}
//	if(P3_2==0){Delay(20);while(P3_2==0);Delay(20);KeyNumber=3;}
//	if(P3_3==0){Delay(20);while(P3_3==0);Delay(20);KeyNumber=4;}

//	return KeyNumber;
//}
unsigned char key_scan()
{
	if(KEY1==0)
	{
		//while(KEY1==0);
		return KEY1_PRESS;
	}
	else if(KEY2==0)
	{
		//while(KEY2==0);
		return KEY2_PRESS;
	}
	else if(KEY3==0)
	{
		//while(KEY3==0);
		return KEY3_PRESS;
	}
	else if(KEY4==0)
	{
		//while(KEY4==0);
		return KEY4_PRESS;
	}
	else
	{
		return KEY_UNPRESS;		
	}
}