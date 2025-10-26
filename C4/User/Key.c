#include "Key.h"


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