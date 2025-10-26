#include <STC89C5xRC.H>
#include "LCD1602.h"
#include "Delay.h"

//引脚定义
//sbit DS1302_SCLK=P1^0;
//sbit DS1302_IO=P1^1;
//sbit DS1302_CE=P1^2;
sbit T_SCLK = P1^0;
sbit T_IO   = P1^1;
sbit T_RST  = P1^2;

////寄存器写入地址/指令定义
//#define DS1302_SECOND		0x80
//#define DS1302_MINUTE		0x82
//#define DS1302_HOUR			0x84
//#define DS1302_DATE			0x86
//#define DS1302_MONTH		0x88
//#define DS1302_DAY			0x8A
//#define DS1302_YEAR			0x8C
//#define DS1302_WP			0x8E

#define MAIN_Fosc		11059200UL
#define DS1302_W_ADDR 0x80 
#define DS1302_R_ADDR 0x81

//时间数组，索引0~6分别为年、月、日、时、分、秒、星期
//unsigned char DS1302_Time[]={19,11,16,12,59,55,6};
unsigned char TimeData[7]={50, 58, 23, 11, 9, 4, 25};

/**
  * @brief  DS1302初始化
  * @param  无
  * @retval 无
  */
void DS1302_Init(void)
{
	T_RST=0;
	T_SCLK=0;
}

/**
  * @brief  DS1302写一个字节
  * @param  Command 命令字/地址
  * @param  Data 要写入的数据
  * @retval 无
  */
//void DS1302_WriteByte(unsigned char Command,Data)
//{
//	unsigned char i;
//	DS1302_CE=1;
//	for(i=0;i<8;i++)
//	{
//		DS1302_IO=Command&(0x01<<i);
//		DS1302_SCLK=1;
//		DS1302_SCLK=0;
//	}
//	for(i=0;i<8;i++)
//	{
//		DS1302_IO=Data&(0x01<<i);
//		DS1302_SCLK=1;
//		DS1302_SCLK=0;
//	}
//	DS1302_CE=0;
//}

///**
//  * @brief  DS1302读一个字节
//  * @param  Command 命令字/地址
//  * @retval 读出的数据
//  */
//unsigned char DS1302_ReadByte(unsigned char Command)
//{
//	unsigned char i,Data=0x00;
//	Command|=0x01;	//将指令转换为读指令
//	DS1302_CE=1;
//	for(i=0;i<8;i++)
//	{
//		DS1302_IO=Command&(0x01<<i);
//		DS1302_SCLK=0;
//		DS1302_SCLK=1;
//	}
//	for(i=0;i<8;i++)
//	{
//		DS1302_SCLK=1;
//		DS1302_SCLK=0;
//		if(DS1302_IO){Data|=(0x01<<i);}
//	}
//	DS1302_CE=0;
//	DS1302_IO=0;	//读取后将IO设置为0，否则读出的数据会出错
//	return Data;
//}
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

///**
//  * @brief  DS1302设置时间，调用之后，DS1302_Time数组的数字会被设置到DS1302中
//  * @param  无
//  * @retval 无
//  */
//void DS1302_SetTime(void)
//{
//	DS1302_WriteByte(DS1302_WP,0x00);
//	DS1302_WriteByte(DS1302_YEAR,DS1302_Time[0]/10*16+DS1302_Time[0]%10);//十进制转BCD码后写入
//	DS1302_WriteByte(DS1302_MONTH,DS1302_Time[1]/10*16+DS1302_Time[1]%10);
//	DS1302_WriteByte(DS1302_DATE,DS1302_Time[2]/10*16+DS1302_Time[2]%10);
//	DS1302_WriteByte(DS1302_HOUR,DS1302_Time[3]/10*16+DS1302_Time[3]%10);
//	DS1302_WriteByte(DS1302_MINUTE,DS1302_Time[4]/10*16+DS1302_Time[4]%10);
//	DS1302_WriteByte(DS1302_SECOND,DS1302_Time[5]/10*16+DS1302_Time[5]%10);
//	DS1302_WriteByte(DS1302_DAY,DS1302_Time[6]/10*16+DS1302_Time[6]%10);
//	DS1302_WriteByte(DS1302_WP,0x80);
//}

///**
//  * @brief  DS1302读取时间，调用之后，DS1302中的数据会被读取到DS1302_Time数组中
//  * @param  无
//  * @retval 无
//  */
//void DS1302_ReadTime(void)
//{
//	unsigned char Temp;
//	Temp=DS1302_ReadByte(DS1302_YEAR);
//	DS1302_Time[0]=Temp/16*10+Temp%16;//BCD码转十进制后读取
//	Temp=DS1302_ReadByte(DS1302_MONTH);
//	DS1302_Time[1]=Temp/16*10+Temp%16;
//	Temp=DS1302_ReadByte(DS1302_DATE);
//	DS1302_Time[2]=Temp/16*10+Temp%16;
//	Temp=DS1302_ReadByte(DS1302_HOUR);
//	DS1302_Time[3]=Temp/16*10+Temp%16;
//	Temp=DS1302_ReadByte(DS1302_MINUTE);
//	DS1302_Time[4]=Temp/16*10+Temp%16;
//	Temp=DS1302_ReadByte(DS1302_SECOND);
//	DS1302_Time[5]=Temp/16*10+Temp%16;
//	Temp=DS1302_ReadByte(DS1302_DAY);
//	DS1302_Time[6]=Temp/16*10+Temp%16;
//}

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


//	InitLcd1602();
//	Set_DS1302_Time(DS1302_W_ADDR);
//	LcdShowStr(0,0,"Date:");
//	LcdShowStr(0,1,"Time:");
void Show_DS1302_SetTime()
{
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
		Delay_ms(1000);	
}
					
