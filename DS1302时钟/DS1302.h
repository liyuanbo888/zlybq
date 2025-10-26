#ifndef __DS1302_H__
#define __DS1302_H__

void Delay_Ms(INT16U ms);
void DS1302_W_Byte(unsigned char Data);
unsigned char DS1302_R_Byte();
void DS1302_W_DAT(unsigned char Cmd, unsigned char Data);
unsigned char DS1302_R_DAT(unsigned char Cmd);
void DS1302_Clear_WP();
void DS1302_Set_WP();
void Set_DS1302_Time(unsigned char Address);
void Read_DS1302_Time(unsigned char Address);
	
#endif