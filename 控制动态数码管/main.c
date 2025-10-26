#include <REGX52.H>

sbit WE=P2^7;
sbit DU=P2^6;

unsigned char NixieTable[]={0xBF,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

void Delay(unsigned int xms)	//@12.000MHz
{
	unsigned char data i, j;
	while(xms)
	{
		i = 2;
	  j = 239;
		do
		{
			while (--j);
		} while (--i);
		xms--;
	}
}

void Nixie(unsigned char Location,Number)
{
	switch(Location)
	{
		case 1:WE=1;P0=0xFE;WE=0;DU=1;break;
		case 2:WE=1;P0=0xFD;WE=0;DU=1;break;
		case 3:WE=1;P0=0xFB;WE=0;DU=1;break;
		case 4:WE=1;P0=0xF7;WE=0;DU=1;break;
		case 5:WE=1;P0=0xEF;WE=0;DU=1;break;
		case 6:WE=1;P0=0xDF;WE=0;DU=1;break;
		case 7:WE=1;P0=0xBF;WE=0;DU=1;break;
		case 8:WE=1;P0=0x7F;WE=0;DU=1;break;
	}
	P0=NixieTable[Number];
	Delay(1);
	P0=0x00;
}

void main()
{

	while(1)
	{
		Nixie(1,1);
		Nixie(2,2);
		Nixie(3,3);
		Nixie(4,4);
		Nixie(5,5);
		Nixie(6,6);
		Nixie(7,7);
		Nixie(8,8);
	}
}

