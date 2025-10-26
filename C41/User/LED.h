#ifndef __LED_H__
#define __LED_H__

#include <STC89C5xRC.H>

//LEDÒý½Å
sbit LED1=P2^0;

void LED_on();
void LED_off();
void LED_turn();

#endif