#include "LED.h"

void LED_on()
{
	LED1 = 0;
}

void LED_off()
{
	LED1 = 1;
}

void LED_turn()
{
	LED1 =!LED1;
}