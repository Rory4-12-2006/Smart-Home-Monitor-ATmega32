#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Interface.h"
#include "LED_Interface.h"

void LED_Init(u8 Port, u8 Pin) {
    SetPinDirection(Port, Pin, PIN_OUTPUT);
}

void LED_On(u8 Port, u8 Pin) {
    SetPinValue(Port, Pin, PIN_HIGH);
}

void LED_Off(u8 Port, u8 Pin) {
    SetPinValue(Port, Pin, PIN_LOW);
}

//void LED_Toggle(u8 Port, u8 Pin) {
   /// TogglePinValue(Port, Pin);
//}
