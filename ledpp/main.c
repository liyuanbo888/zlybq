#include <REGX52.H>
#include <INTRINS.H>

void Delay500ms(void)	//@12.000MHz
{
	unsigned char data i, j, k;

	_nop_();
	i = 4;
	j = 205;
	k = 187;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

void main()
{
	while(1)
	{
		P1=0xFE;
		Delay500ms();
		P1=0xFD;
		Delay500ms();
		P1=0xFB;
		Delay500ms();
		P1=0xF7;
		Delay500ms();
		P1=0xEF;
		Delay500ms();
		P1=0xDF;
		Delay500ms();
		P1=0xBF;
		Delay500ms();
		P1=0x7F;
		Delay500ms();
	}
}
//void Delay1ms(unsigned int xms)	//@12.000MHz
//{
//	unsigned char data i, j;
//	while(xms)
//	{
//		i = 2;
//	  j = 239;
//		do
//		{
//			while (--j);
//		} while (--i);
//		xms--;
//	}
//}
//void main()
//{
//	while(1)
//	{
//		P1=0xFE;
//		Delay1ms(500);
//		P1=0xFD;
//		Delay1ms(500);
//		P1=0xFB;
//		Delay1ms(500);
//		P1=0xF7;
//		Delay1ms(500);
//		P1=0xEF;
//		Delay1ms(500);
//		P1=0xDF;
//		Delay1ms(500);
//		P1=0xBF;
//		Delay1ms(500);
//		P1=0x7F;
//		Delay1ms(500);
//	}
//}