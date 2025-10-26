#include <REGX52.H>

sbit OneWire_DQ=P3^7;

unsigned char OneWire_Init(void)
{
	unsigned char data i;
	unsigned char AckBit;
	EA=0;
	OneWire_DQ=1;
	OneWire_DQ=0;
	i = 247;while (--i);//Delay 500ms
  OneWire_DQ=1;
	i = 32;while (--i);//Delay 70ms
	AckBit=OneWire_DQ;
	i = 247;while (--i);//Delay 500ms
	EA=1;
	return AckBit;
}

void OneWire_SendBit(unsigned char Bit)
{
	unsigned char i;
	OneWire_DQ=0;
	i = 4;while (--i);
	OneWire_DQ=Bit;
	i = 24;while (--i);//Delay 50ms
	OneWire_DQ=1;
}

unsigned char OneWire_ReceiveBit(void)
{
	unsigned char Bit;
	unsigned char i;
	OneWire_DQ=0;
	i = 2;while (--i);
  OneWire_DQ=1;
	i = 2;while (--i);
	Bit=OneWire_DQ;
	i = 24;while (--i);//Delay 50ms
	return Bit;
}

void OneWire_SendByte(unsigned char Byte)
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		OneWire_SendBit(Byte&(0x01<<i));
	}
}

unsigned char OneWire_ReceiveByte(void)
{
	unsigned char i;
	unsigned char Byte;
	for(i=0;i<8;i++)
	{
		if(OneWire_ReceiveBit())
		{
			Byte|=(0x01<<i);
		}
	}
	return Byte;
}