#include <REGX52.H>
#include "Delay.H"

sbit RCK=P3^6;
sbit SCK=P3^5;
sbit SER=P3^4;

void _74HC595_WriteByte(unsigned char Byte)
{
	unsigned char i;
	SCK = 0;
	RCK = 0;
	for(i=0; i<8; i++)
	{
	 if(Byte&0x01)
	 {
		 SER=1;
	 }
	 else
	 {
		 SER=0;
	 }
	 Byte>>=1;
	 SCK = 1;
	 SCK = 0;
	 }	
}

void MatrixLED_ShowRow(unsigned char Row,Data)
{
	unsigned char Temp;
	Temp=0x01<<Row;
	_74HC595_WriteByte(Data);
  _74HC595_WriteByte(Temp);
  RCK = 1; 
  RCK = 0;
}

void main()
{
	unsigned char j;
	while(1)
	{
			MatrixLED_ShowRow(0,0xEF);
		  MatrixLED_ShowRow(1,0x01);
  	  MatrixLED_ShowRow(2,0x6D);
		  MatrixLED_ShowRow(3,0x01);
		  MatrixLED_ShowRow(4,0x6D);
		  MatrixLED_ShowRow(5,0x01);
		  MatrixLED_ShowRow(6,0xEE);
  	  MatrixLED_ShowRow(7,0xE0);
	}
}
