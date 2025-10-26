#include "Segm_LED.h"

unsigned char gsmg_code[]={
	0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,
	0x7f,0x6f,0x77,0x7c,0x39,0x5e,0x79,0x71
};

unsigned char buffer[8] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};

void buffer_write(unsigned int x)
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		switch(x%10)
		{
			case 0: buffer[7-i] = 0x3f; break;
			case 1: buffer[7-i] = 0x06; break;
			case 2: buffer[7-i] = 0x5b; break;
			case 3: buffer[7-i] = 0x4f; break;
			case 4: buffer[7-i] = 0x66; break;
			case 5: buffer[7-i] = 0x6d; break;
			case 6: buffer[7-i] = 0x7d; break;
			case 7: buffer[7-i] = 0x07; break;
			case 8: buffer[7-i] = 0x7f; break;
			case 9: buffer[7-i] = 0x6f; break;
			default: break;
		}
		x/=10;
	}
}

void SegmLED_Show(void)
{
	unsigned char i=0;

	for(i=0;i<8;i++)
	{
	  switch(i)//位选
		{
			case 0: LSC=1;LSB=1;LSA=1;break;
			case 1: LSC=1;LSB=1;LSA=0;break;
			case 2: LSC=1;LSB=0;LSA=1;break;
			case 3: LSC=1;LSB=0;LSA=0;break;
			case 4: LSC=0;LSB=1;LSA=1;break;
			case 5: LSC=0;LSB=1;LSA=0;break;
			case 6: LSC=0;LSB=0;LSA=1;break;
			case 7: LSC=0;LSB=0;LSA=0;break;
		}
		SMG_A_DP_PORT=buffer[i];//传送段选数据
		Delay_us(8);//延时一段时间，等待显示稳定
		SMG_A_DP_PORT=0x00;//消音
	}
}