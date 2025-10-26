#ifndef __LCD1602_H__
#define __LCD1602_H__

sbit LCD1602_RS = P3^5;
sbit LCD1602_RW = P3^6;
sbit LCD1602_EN = P3^4;	 
#define LCD1602_DB  P0 
//用户调用函数：
void LCD_Init();
void LCD_ShowChar(unsigned char Line,unsigned char Column,char Char);
void LCD_ShowString(unsigned char Line,unsigned char Column,char *String);
void LCD_ShowNum(unsigned char Line,unsigned char Column,unsigned int Number,unsigned char Length);
void LCD_ShowSignedNum(unsigned char Line,unsigned char Column,int Number,unsigned char Length);
void LCD_ShowHexNum(unsigned char Line,unsigned char Column,unsigned int Number,unsigned char Length);
void LCD_ShowBinNum(unsigned char Line,unsigned char Column,unsigned int Number,unsigned char Length);
void LCD_ShowCharlist(unsigned char Line,unsigned char Column,char *String,unsigned char length);
void LCD_Fill(unsigned char color);
void DisplayOneChar(unsigned char X,unsigned char Y,unsigned char DData);
void DisplayOneStr(unsigned char X,unsigned char Y,unsigned char DData);
void Lcd1602_Write_Cmd(unsigned char Cmd);
void Lcd1602_Write_Data(unsigned char Data);

#endif
