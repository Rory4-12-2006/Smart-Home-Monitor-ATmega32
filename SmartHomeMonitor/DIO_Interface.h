
#ifndef DIO_INTERFACE_H_
#define DIO_INTERFACE_H_
#include "STD_TYPES.h"
#include "BIT_MATH.h"
// Direction macros
#define PIN_OUTPUT   1
#define PIN_INPUT    0

// Value macros
#define PIN_HIGH     1
#define PIN_LOW      0

// Port IDs
#define PORTA_ID   0
#define PORTB_ID   1
#define PORTC_ID   2
#define PORTD_ID   3

// Function Prototypes
void SetPinDirection(u8 PortId, u8 PinId, u8 Direction);
void SetPinValue(u8 PortId, u8 PinId, u8 Value);
u8   GetPinValue(u8 PortId, u8 PinId);

#endif /* DIO_INTERFACE_H_ */


