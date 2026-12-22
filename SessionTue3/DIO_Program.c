#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Private.h"
#include "DIO_Interface.h"

void SetPinDirection(u8 PortId, u8 PinId, u8 Direction)
{
    switch(PortId)
    {
        case PORTA_ID:
            if(Direction == PIN_OUTPUT) SET_BIT(DDRA_REG, PinId);
            else CLR_BIT(DDRA_REG, PinId);
            break;

        case PORTB_ID:
            if(Direction == PIN_OUTPUT) SET_BIT(DDRB_REG, PinId);
            else CLR_BIT(DDRB_REG, PinId);
            break;

        case PORTC_ID:
            if(Direction == PIN_OUTPUT) SET_BIT(DDRC_REG, PinId);
            else CLR_BIT(DDRC_REG, PinId);
            break;

        case PORTD_ID:
            if(Direction == PIN_OUTPUT) SET_BIT(DDRD_REG, PinId);
            else CLR_BIT(DDRD_REG, PinId);
            break;
    }
}

void SetPinValue(u8 PortId, u8 PinId, u8 Value)
{
    switch(PortId)
    {
        case PORTA_ID:
            if(Value == PIN_HIGH) SET_BIT(PORTA_REG, PinId);
            else CLR_BIT(PORTA_REG, PinId);
            break;

        case PORTB_ID:
            if(Value == PIN_HIGH) SET_BIT(PORTB_REG, PinId);
            else CLR_BIT(PORTB_REG, PinId);
            break;

        case PORTC_ID:
            if(Value == PIN_HIGH) SET_BIT(PORTC_REG, PinId);
            else CLR_BIT(PORTC_REG, PinId);
            break;

        case PORTD_ID:
            if(Value == PIN_HIGH) SET_BIT(PORTD_REG, PinId);
            else CLR_BIT(PORTD_REG, PinId);
            break;
    }
}

u8 GetPinValue(u8 PortId, u8 PinId)
{
    u8 result = 0;

    switch(PortId)
    {
        case PORTA_ID: result = GET_BIT(PINA_REG, PinId); break;
        case PORTB_ID: result = GET_BIT(PINB_REG, PinId); break;
        case PORTC_ID: result = GET_BIT(PINC_REG, PinId); break;
        case PORTD_ID: result = GET_BIT(PIND_REG, PinId); break;
    }

    return result;
}