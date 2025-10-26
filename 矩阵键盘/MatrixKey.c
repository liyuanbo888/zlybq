#include <REGX52.H>
#include "Delay.H"

unsigned char MatrixKey()
{
	unsigned char KeyNumber=0;
	
	P3=0xFF;
	P3_7=0;
	if(P3_0==0){Delay(20);while(P3_0==0);Delay(20);KeyNumber=9;}
	if(P3_1==0){Delay(20);while(P3_1==0);Delay(20);KeyNumber=13;}
	if(P3_2==0){Delay(20);while(P3_2==0);Delay(20);KeyNumber=17;}
	if(P3_3==0){Delay(20);while(P3_3==0);Delay(20);KeyNumber=21;}
	P3=0xFF;
	P3_6=0;
	if(P3_0==0){Delay(20);while(P3_0==0);Delay(20);KeyNumber=8;}
	if(P3_1==0){Delay(20);while(P3_1==0);Delay(20);KeyNumber=12;}
	if(P3_2==0){Delay(20);while(P3_2==0);Delay(20);KeyNumber=16;}
	if(P3_3==0){Delay(20);while(P3_3==0);Delay(20);KeyNumber=20;}
	P3=0xFF;
	P3_5=0;
	if(P3_0==0){Delay(20);while(P3_0==0);Delay(20);KeyNumber=7;}
	if(P3_1==0){Delay(20);while(P3_1==0);Delay(20);KeyNumber=11;}
	if(P3_2==0){Delay(20);while(P3_2==0);Delay(20);KeyNumber=15;}
	if(P3_3==0){Delay(20);while(P3_3==0);Delay(20);KeyNumber=19;}
	P3=0xFF;
	P3_4=0;
	if(P3_0==0){Delay(20);while(P3_0==0);Delay(20);KeyNumber=6;}
	if(P3_1==0){Delay(20);while(P3_1==0);Delay(20);KeyNumber=10;}
	if(P3_2==0){Delay(20);while(P3_2==0);Delay(20);KeyNumber=14;}
	if(P3_3==0){Delay(20);while(P3_3==0);Delay(20);KeyNumber=18;}
	
	return KeyNumber;
}