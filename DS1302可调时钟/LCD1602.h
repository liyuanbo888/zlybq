#ifndef __LCD1602_H__
#define __LCD1602_H__

typedef unsigned char INT8U;
typedef unsigned char uchar;
typedef unsigned char uint8;

typedef unsigned int INT16U;
typedef unsigned int uint;

#define LCD1602_DB  P0 
sbit LCD1602_RS = P3^5;
sbit LCD1602_RW = P3^6;
sbit LCD1602_EN = P3^4;	 

void Read_Busy();
void Lcd1602_Write_Cmd(unsigned char Cmd);
void Lcd1602_Write_Data(unsigned char Data);
void LcdSetCursor(unsigned char x,unsigned char y);
void DisplayOneChar(unsigned char X,unsigned char Y,unsigned char DData);
void DisplayOneStr(unsigned char X,unsigned char Y,unsigned char DData);
void LcdShowStr(unsigned char x,unsigned char y,unsigned char *str);
void InitLcd1602();

#endif

