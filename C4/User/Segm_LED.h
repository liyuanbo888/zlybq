/**************************************************************************************
P2^2;P2^3;P2^4;
P0
***************************************************************************************/
#ifndef __LED_SEGMENT_H__
#define __LED_SEGMENT_H__

#include <STC89C5xRC.H>
#include "Delay.h"

#define SMG_A_DP_PORT	P0

sbit LSA=P2^2;
sbit LSB=P2^3;
sbit LSC=P2^4;


extern unsigned char gsmg_code[];

extern unsigned char buffer[8];

void buffer_write(unsigned int x);
void SegmLED_Show(void);


														 

#endif