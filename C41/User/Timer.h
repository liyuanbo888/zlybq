#ifndef __TIMER_H__
#define __TIMER_H__

#include <STC89C5xRC.H>
#include "BEEP.h"
#include "LED.h"


extern unsigned int tone;
extern unsigned char flag;

void time0_init(void);
void time1_init(void);



#endif