#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Interface.h"
#include "SWITCH_Interface.h"

void SWITCH_Init(u8 Port, u8 Pin) {
    SetPinDirection(Port, Pin, PIN_INPUT);
    SetPinValue(Port, Pin, PIN_HIGH); // enable internal pull-up
}

u8 SWITCH_Read(u8 Port, u8 Pin) {
    return GetPinValue(Port, Pin);
}