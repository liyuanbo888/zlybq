#ifndef __MATRIX_LED_H__
#define __MATRIX_LED_H__

#include <STC89C5xRC.H>
#include "Delay.h"

#define LEDDZ_COL_PORT	P0	//点阵列控制端口

//定义74HC595控制管脚
sbit HC595_SRCLK=P3^6;	//移位寄存器时钟输入
sbit HC595_RCLK=P3^5;		//存储寄存器时钟输入
sbit HC595_SER=P3^4; 		//串行数据输入


void M_LED_Show(unsigned char x);



#endif