/**************************************************************************************
P2^2;P2^3;P2^4;控制138译码器实现位选
P0控制每一段
***************************************************************************************/
#ifndef __LED_SEGMENT_H__
#define __LED_SEGMENT_H__

#include <STC89C5xRC.H>
#include "Delay.h"

//使用宏定义数码管段码口
#define SMG_A_DP_PORT	P0

//定义数码管位选信号控制脚
sbit LSA=P2^2;
sbit LSB=P2^3;
sbit LSC=P2^4;

//共阴极数码管显示0~F的段码数据
//0-9 a-f
extern unsigned char gsmg_code[];

extern unsigned char buffer[8];

void buffer_write(unsigned int x);
void SegmLED_Show(void);


														 

#endif