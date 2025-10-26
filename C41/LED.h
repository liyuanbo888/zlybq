#ifndef __LED_H__
#define __LED_H__

#include <REGX52.H>


sbit LED1=P1^0;

void LED_on();
void LED_off();
void LED_turn();

#endif