#ifndef LED_INTERFACE_H_
#define LED_INTERFACE_H_
#include "DIO_Interface.h"

void LED_Init(u8 Port, u8 Pin);
void LED_On(u8 Port, u8 Pin);
void LED_Off(u8 Port, u8 Pin);
void LED_Toggle(u8 Port, u8 Pin);

#endif