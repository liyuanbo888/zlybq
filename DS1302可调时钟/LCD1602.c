#include <REGX52.H>
#include "LCD1602.H"

void Read_Busy()
{
    unsigned char Sta; 
    LCD1602_DB=0xff;
    LCD1602_RS=0;
    LCD1602_RW=1;
    do
    {
        LCD1602_EN=1;
        Sta=LCD1602_DB;
        LCD1602_EN=0; 
    }
		while(Sta&0x80);
}

void Lcd1602_Write_Cmd(unsigned char Cmd)
{
    Read_Busy();
    LCD1602_RS=0;
    LCD1602_RW=0;
    LCD1602_DB=Cmd;
    LCD1602_EN=1;
    LCD1602_EN=0;    
}

void Lcd1602_Write_Data(unsigned char Data) 
{
    Read_Busy();
    LCD1602_RS=1;
    LCD1602_RW=0;
    LCD1602_DB=Data;
    LCD1602_EN=1;
    LCD1602_EN=0;
}

void LcdSetCursor(unsigned char x,unsigned char y) 
{
    unsigned char Address;
    if(y==0)
		{
			Address=0x00+x;
		} 
    else
		{
			Address=0x40+x;
		}
    Lcd1602_Write_Cmd(Address|0x80);
}

void DisplayOneChar(unsigned char X,unsigned char Y,unsigned char DData)
{
 if(Y) 
 {
	 X|=0X40;
 }
 X|=0X80;
 Lcd1602_Write_Cmd(X);
 Lcd1602_Write_Data(DData);
}

void DisplayOneStr(unsigned char X,unsigned char Y,unsigned char DData)
{
	DisplayOneChar(X++,Y,DData/16+'0');
	DisplayOneChar(X,Y,DData%16+'0');
}
void LcdShowStr(unsigned char x,unsigned char y,unsigned char *str)
{
    LcdSetCursor(x,y); 
    while(*str!='\0')
    {
        Lcd1602_Write_Data(*str++);
    }
}

void InitLcd1602() 
{
    Lcd1602_Write_Cmd(0x38); 
    Lcd1602_Write_Cmd(0x0c);
    Lcd1602_Write_Cmd(0x06);
    Lcd1602_Write_Cmd(0x01); 
}
