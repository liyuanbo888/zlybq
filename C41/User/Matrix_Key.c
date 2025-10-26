#include "Matrix_Key.h"

/**
  * @brief  矩阵键盘读取按键键码
  * @param  无
  * @retval KeyNumber 按下按键的键码值
			如果按键按下不放，程序会停留在此函数，松手的一瞬间，返回按键键码，没有按键按下时，返回0
  */
unsigned char MatrixKey()
{
	unsigned char KeyNumber=0;
	
	P1=0xFF;
	P13=0;
	if(P17==0){Delay_ms(20);while(P17==0);Delay_ms(20);KeyNumber=1;}//S1 - 1
	if(P16==0){Delay_ms(20);while(P16==0);Delay_ms(20);KeyNumber=4;}//S5 - 4
	if(P15==0){Delay_ms(20);while(P15==0);Delay_ms(20);KeyNumber=7;}//S9 - 7
	if(P14==0){Delay_ms(20);while(P14==0);Delay_ms(20);KeyNumber=11;}//S13 - *
	
	P1=0xFF;
	P12=0;
	if(P17==0){Delay_ms(20);while(P17==0);Delay_ms(20);KeyNumber=2;}//S2 - 2
	if(P16==0){Delay_ms(20);while(P16==0);Delay_ms(20);KeyNumber=5;}//S6 - 5
	if(P15==0){Delay_ms(20);while(P15==0);Delay_ms(20);KeyNumber=8;}//S10 - 8
	if(P14==0){Delay_ms(20);while(P14==0);Delay_ms(20);KeyNumber=10;}//S14 - 0
	
	P1=0xFF;
	P11=0;
	if(P17==0){Delay_ms(20);while(P17==0);Delay_ms(20);KeyNumber=3;}//S3 - 3
	if(P16==0){Delay_ms(20);while(P16==0);Delay_ms(20);KeyNumber=6;}//S7 - 6
	if(P15==0){Delay_ms(20);while(P15==0);Delay_ms(20);KeyNumber=9;}//S11 - 9
	if(P14==0){Delay_ms(20);while(P14==0);Delay_ms(20);KeyNumber=12;}//S15 - #
	
	P1=0xFF;
	P10=0;
	if(P17==0){Delay_ms(20);while(P17==0);Delay_ms(20);KeyNumber=13;}//S4 - ↑
	if(P16==0){Delay_ms(20);while(P16==0);Delay_ms(20);KeyNumber=14;}//S8 - ↓
	if(P15==0){Delay_ms(20);while(P15==0);Delay_ms(20);KeyNumber=15;}//S12 - Esc
	if(P14==0){Delay_ms(20);while(P14==0);Delay_ms(20);KeyNumber=16;}//S16 - Enter
	
	return KeyNumber;
}
