#include <REGX52.H>
#include "OneWire.h"

#define DS18B02_SKIP_ROM           0xCC
#define DS18B02_CONVERT_T          0x44
#define DS18B02_READ_SCRATCHPAD    0xBE

void DS18B20_ConvertT(void)
{
	OneWire_Init();
	OneWire_SendByte(DS18B02_SKIP_ROM);
	OneWire_SendByte(DS18B02_CONVERT_T);
}

float DS18B20_ReadT(void)
{
	unsigned char TLSB,TMSB;
	int Temp;
	float T;
	OneWire_Init();
	OneWire_SendByte(DS18B02_SKIP_ROM);
	OneWire_SendByte(DS18B02_READ_SCRATCHPAD);
	TLSB=OneWire_ReceiveByte();
	TMSB=OneWire_ReceiveByte();
	Temp=(TLSB<<8)|TMSB;
	T=Temp/16.0;
	return T;
}