#ifndef SWITCH_INTERFACE_H_
#define SWITCH_INTERFACE_H_
#include "STD_TYPES.h"
#include "DIO_Interface.h"


void SWITCH_Init(u8 Port, u8 Pin);
u8 SWITCH_Read(u8 Port, u8 Pin);

#endif