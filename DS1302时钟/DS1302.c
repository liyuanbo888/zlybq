#include <REGX52.H>

sbit T_SCLK = P1^0;
sbit T_IO   = P1^1;
sbit T_RST  = P1^2;

#define MAIN_Fosc		11059200UL
#define DS1302_W_ADDR 0x80 
#define DS1302_R_ADDR 0x81

unsigned char TimeData[7]={50, 58, 23, 11, 9, 4, 25};

void Delay_Ms(INT16U ms)
{
	unsigned char i;
     INT16U i;
	 do{
	      i=MAIN_Fosc / 96000; 
		  while(--i); 
     }while(--ms);
}

void DS1302_W_Byte(unsigned char Data)
{
	unsigned char i;
	for(i=0;i<8;i++) 
	{
		T_SCLK=0;
		T_IO=Data&0x01; 
		T_SCLK=1;
		Data>>=1;
	}	
}

unsigned char DS1302_R_Byte()
{
	unsigned char i,Data;
	for(i=0;i<8;i++) 
	{
		T_SCLK=0;	
		Data>>=1; 
		if(T_IO)
		{
			Data|=0x80;
		}
		T_SCLK=1;
	}
	return Data;	
}

void DS1302_W_DAT(unsigned char Cmd, unsigned char Data)
{
	T_RST = 0;
	T_SCLK = 0;
	T_RST = 1;
	DS1302_W_Byte(Cmd);
	DS1302_W_Byte(Data);
}

unsigned char DS1302_R_DAT(unsigned char Cmd)
{
	unsigned char Data;
	T_RST=0;		 	
	T_SCLK=0;
	T_RST=1;
	DS1302_W_Byte(Cmd);
	Data=DS1302_R_Byte();
	return Data;
}

void DS1302_Clear_WP()
{
	DS1302_W_DAT(0x8e,0x00);
}

void DS1302_Set_WP()
{	
	DS1302_W_DAT(0x8e,0x80);
	T_RST=0;
	T_SCLK=0;
}

void Set_DS1302_Time(unsigned char Address)
{
	unsigned char i, j;
	DS1302_Clear_WP();
	for(i=0;i<7;i++)
	{
		j=TimeData[i]/10;
		TimeData[i]%=10;
		TimeData[i]+=j*16;
		DS1302_W_DAT(Address,TimeData[i]);
		Address+=2;
	}
	DS1302_Set_WP();
}

void Read_DS1302_Time(unsigned char Address)
{
	unsigned char i;
	DS1302_Clear_WP(); 
	for(i=0;i<7;i++)
	{
		TimeData[i]=DS1302_R_DAT(Address);
		Address+=2;
	}
	DS1302_Set_WP();
} 

