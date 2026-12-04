/*
engine.h

Created on : 24-Feb-2026
Author     : Rohit Jadhav
*/

#ifndef __ENGINE_H
#define __ENGINE_H
void Select_line(unsigned int address);
void Control_line(unsigned int address);
unsigned char Read_pin(void);
void card_read();
void led_test();
void diode_test();
unsigned short int Card_select(void);
#endif
