#include "Delay.h"

void Delay_ms(unsigned int x)		//@11.0592MHz
{
	unsigned char i, j;
	while(x--)
	{
		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	}
}

void Delay_us(unsigned int x)		//@11.0592MHz
{
	while(x--)
	{
		_nop_();
	}
}