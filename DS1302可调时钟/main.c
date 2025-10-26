#include <REGX52.H>
#include "LCD1602.H"
#include "Key.H"
#include "Timer0.H"
#include "CTIME.H"

sbit T_SCLK = P1^0;
sbit T_IO   = P1^1;
sbit T_RST  = P1^2;

#define MAIN_Fosc		11059200UL
#define DS1302_W_ADDR 0x80 
#define DS1302_R_ADDR 0x81

unsigned char KeyNum,MODE,TimeSetSelect,TimeSetFlashFlag;

unsigned char TimeData[7]={50, 58, 23, 11, 9, 4, 25};

void Read_DS1302_Time(unsigned char Address);
void TimeSet(void)
{
	if(KeyNum==2)
	{
		TimeSetSelect++;
		TimeSetSelect%=6;
	}
	if(KeyNum==3)
	{	
		TimeData[TimeSetSelect]++;
		if(TimeData[2]>99){TimeData[2]=0;}//年越界判断
		if(TimeData[4]>12){TimeData[4]=1;}//月越界判断
		if( TimeData[3]==1 || TimeData[3]==3 || TimeData[3]==5 || TimeData[3]==7 || 
			TimeData[3]==8 || TimeData[3]==10 || TimeData[3]==12)//日越界判断
		{
			if(TimeData[3]>31){TimeData[4]=1;}//大月
		}
		else if(TimeData[3]==4 || TimeData[3]==6 || TimeData[3]==9 || TimeData[3]==11)
		{
			if(TimeData[3]>30){TimeData[4]=1;}//小月
		}
		else if(TimeData[4]==2)
		{
			if(TimeData[2]%4==0)
			{
				if(TimeData[2]>29){TimeData[2]=1;}//闰年2月
			}
			else
			{
				if(TimeData[2]>28){TimeData[2]=1;}//平年2月
			}
		}
		if(TimeData[3]>23){TimeData[3]=0;}//时越界判断
		if(TimeData[4]>59){TimeData[4]=0;}//分越界判断
		if(TimeData[5]>59){TimeData[5]=0;}//秒越界判断
	}
	if(KeyNum==4)
	{	
		TimeData[TimeSetSelect]--;
		if(TimeData[2]<0){TimeData[2]=99;}//年越界判断
		if(TimeData[4]<1){TimeData[4]=12;}//月越界判断
		if( TimeData[4]==1 || TimeData[4]==3 || TimeData[4]==5 || TimeData[4]==7 || 
			TimeData[4]==8 || TimeData[4]==10 || TimeData[4]==12)//日越界判断
		{
			if(TimeData[2]<1){TimeData[2]=31;}//大月
			if(TimeData[2]>31){TimeData[2]=1;}
		}
		else if(TimeData[4]==4 || TimeData[4]==6 || TimeData[4]==9 || TimeData[4]==11)
		{
			if(TimeData[2]<1){TimeData[2]=30;}//小月
			if(TimeData[2]>30){TimeData[2]=1;}
		}
		else if(TimeData[4]==2)
		{
			if(TimeData[2]%4==0)
			{
				if(TimeData[2]<1){TimeData[2]=29;}//闰年2月
				if(TimeData[2]>29){TimeData[2]=1;}
			}
			else
			{
				if(TimeData[2]<1){TimeData[2]=28;}//平年2月
				if(TimeData[2]>28){TimeData[2]=1;}
			}
		}
		if(TimeData[3]<0){TimeData[3]=23;}//时越界判断
		if(TimeData[4]<0){TimeData[4]=59;}//分越界判断
		if(TimeData[5]<0){TimeData[5]=59;}//秒越界判断
	}
	if(TimeSetSelect==0&&TimeSetFlashFlag==1)
  {
		DisplayOneChar(7,0,' ');
	}
	else
  {
		DisplayOneStr(5,0,TimeData[6]);
	}
	if(TimeSetSelect==1&&TimeSetFlashFlag==1)
  {
		DisplayOneChar(10,0,' ');
	}
	else
  {
		DisplayOneStr(8,0,TimeData[4]);
	}
	if(TimeSetSelect==2&&TimeSetFlashFlag==1)
  {
		DisplayOneChar(13,0,' ');
	}
	else
  {
		DisplayOneStr(11,0,TimeData[3]);
	}
	if(TimeSetSelect==3&&TimeSetFlashFlag==1)
  {
		DisplayOneChar (8,1,' ');	
	}
	else
  {
		DisplayOneStr(14,0,TimeData[5]);
	}
	if(TimeSetSelect==4&&TimeSetFlashFlag==1)
  {
		DisplayOneChar(11,1,' ');
	}
	else
  {
		DisplayOneStr(6,1,TimeData[2]); 
	}
	if(TimeSetSelect==5&&TimeSetFlashFlag==1)
  {
		DisplayOneChar(11,1,' ');
	}
	else
  {
		DisplayOneStr(9,1,TimeData[1]);
	}
	if(TimeSetSelect==6&&TimeSetFlashFlag==1)
  {
		DisplayOneChar(11,1,' ');
	}
	else
  {
		DisplayOneStr(12,1,TimeData[0]);
	}
}

void Delay_Ms(INT16U ms)
{
     INT16U i;
	 do{
	      i=MAIN_Fosc / 96000; 
		  while(--i); 
     }while(--ms);
}

void TimeShow(void)
{
		Read_DS1302_Time(DS1302_R_ADDR);
		DisplayOneStr (5,0,TimeData[6]);
		DisplayOneChar (7,0,'-');
		DisplayOneStr (8,0,TimeData[4]);
		DisplayOneChar (10,0,'-');
		DisplayOneStr (11,0,TimeData[3]);
		DisplayOneChar (13,0,'-');
		DisplayOneStr (14,0,TimeData[5]);

		DisplayOneStr (6,1,TimeData[2]);
		DisplayOneChar (8,1,':');
		DisplayOneStr (9,1,TimeData[1]); 
		DisplayOneChar (11,1,':');
		DisplayOneStr (12,1,TimeData[0]);
		Delay_Ms(1000);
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

void main()
{
	InitLcd1602();
	Set_DS1302_Time(DS1302_W_ADDR);
	LcdShowStr(0,0,"Date:");
	LcdShowStr(0,1,"Time:");
	
	while(1)
	{
		KeyNum=Key();
		if(KeyNum==1)
		{
			if(MODE==0){MODE=1;TimeSetSelect=0;}
			else if(MODE==1){MODE=0;Set_DS1302_Time(DS1302_W_ADDR);}
		}
		switch(MODE)
		{
			case 0:TimeShow();break;
			case 1:TimeSet();break;
		}
	}
}
void Timer0_Routine() interrupt 1
{
	static unsigned int T0Count;
	TL0 = 0xFF;				//设置定时初始值
	TH0 = 0xFF;				//设置定时初始值
	T0Count++;
	if(T0Count>=500)
	{
		T0Count=0;
		TimeSetFlashFlag=!TimeSetFlashFlag;
	}
}