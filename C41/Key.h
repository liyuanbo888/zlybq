#ifndef __KEY_H_
#define __KEY_H_

#include <STC89C5xRC.H>

//unsigned char Key();
#define KEY1_PRESS	1
#define KEY2_PRESS	2
#define KEY3_PRESS	3
#define KEY4_PRESS	4
#define KEY_UNPRESS	0

sbit KEY1=P3^0;
sbit KEY2=P3^1;
sbit KEY3=P3^2;
sbit KEY4=P3^3;

unsigned char key_scan(void);

#endif