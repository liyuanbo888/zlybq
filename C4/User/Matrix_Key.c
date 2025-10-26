#include "Matrix_Key.h"
#include <REGX52.H>

sbit P3_7=P3^7;
sbit P3_6=P3^6;
sbit P3_5=P3^5;
sbit P3_4=P3^4;
sbit P3_3=P3^3;
sbit P3_2=P3^2;
sbit P3_1=P3^1;
sbit P3_0=P3^0;

/**
  * @brief  矩阵键盘读取按键键码
  * @param  无
  * @retval KeyNumber 按下按键的键码值
			如果按键按下不放，程序会停留在此函数，松手的一瞬间，返回按键键码，没有按键按下时，返回0
  */
unsigned char MatrixKey()
{
	unsigned char KeyNumber=0;
	
	P3=0xFF;
	P3_7=0;
	if(P3_0==0){Delay_ms(20);while(P3_0==0);Delay_ms(20);KeyNumber=4;}
	if(P3_1==0){Delay_ms(20);while(P3_1==0);Delay_ms(20);KeyNumber=8;}
	if(P3_2==0){Delay_ms(20);while(P3_2==0);Delay_ms(20);KeyNumber=12;}
	if(P3_3==0){Delay_ms(20);while(P3_3==0);Delay_ms(20);KeyNumber=16;}
	P3=0xFF;
	P3_6=0;
	if(P3_0==0){Delay_ms(20);while(P3_0==0);Delay_ms(20);KeyNumber=3;}
	if(P3_1==0){Delay_ms(20);while(P3_1==0);Delay_ms(20);KeyNumber=7;}
	if(P3_2==0){Delay_ms(20);while(P3_2==0);Delay_ms(20);KeyNumber=11;}
	if(P3_3==0){Delay_ms(20);while(P3_3==0);Delay_ms(20);KeyNumber=15;}
	P3=0xFF;
	P3_5=0;
	if(P3_0==0){Delay_ms(20);while(P3_0==0);Delay_ms(20);;KeyNumber=2;}
	if(P3_1==0){Delay_ms(20);while(P3_1==0);Delay_ms(20);;KeyNumber=6;}
	if(P3_2==0){Delay_ms(20);while(P3_2==0);Delay_ms(20);;KeyNumber=10;}
	if(P3_3==0){Delay_ms(20);while(P3_3==0);Delay_ms(20);;KeyNumber=14;}
	P3=0xFF;
	P3_4=0;
	if(P3_0==0){Delay_ms(20);while(P3_0==0);Delay_ms(20);KeyNumber=1;}
	if(P3_1==0){Delay_ms(20);while(P3_1==0);Delay_ms(20);KeyNumber=5;}
	if(P3_2==0){Delay_ms(20);while(P3_2==0);Delay_ms(20);KeyNumber=9;}
	if(P3_3==0){Delay_ms(20);while(P3_3==0);Delay_ms(20);KeyNumber=13;}
	
	return KeyNumber;
}
