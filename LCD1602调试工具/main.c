#include <REGX52.H>
#include <LCD1602.h>

void main()
{
	LCD_Init();
	while(1)
	{
		//LCD_ShowString(1,1,"Hello!");
		LCD_ShowNum(1,1,3158,4);
	}
}