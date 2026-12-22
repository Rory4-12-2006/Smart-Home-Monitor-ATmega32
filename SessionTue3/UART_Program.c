/*
 * UART_Program.c
 * Created: 9/2025
 * Author: Maryem
 */

#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "UART_Private.h"
#include "UART_Interface.h"

#define F_CPU 8000000UL   // 8 MHz (adjust if using another clock)

void USART_Init(u16 UART_BaudRate)
{
    u8 LOC_Var =0;
    u16 BAUD_PRESCALE= (((F_CPU / (UART_BaudRate * 16UL))) - 1);

    
    /*	Speed mode Double		*/
    CLR_BIT(UCSRA, 1);
    /* Set baud rate */
    UBRRH=(u8)(BAUD_PRESCALE>>8);
    UBRRL=(u8)BAUD_PRESCALE;

    /* Enable receiver and transmitter Tx Rx 	*/
    SET_BIT( UCSRB , 3 );
    SET_BIT( UCSRB , 4 );

    
    
    /*Asynchronous Mode*/
    CLR_BIT(LOC_Var,6);

    /*	Parity mode Disabled  	*/
    CLR_BIT(LOC_Var, 4 );
    CLR_BIT(LOC_Var, 5 );

    /*	Stop bit -> one Bits */
    CLR_BIT( LOC_Var , 3 );
    /*Select 8-bits Data*/
    SET_BIT( LOC_Var , 1 );
    SET_BIT( LOC_Var , 2 );
    CLR_BIT( UCSRB , 2);
    /*Write Value in UCSRC Register */
    SET_BIT(LOC_Var,7);
    /*Store UCSRC Register */
    UCSRC = LOC_Var;

}

void USART_Transmit(u8 data)
{
    // Wait until buffer is empty
    while (GET_BIT(UCSRA, UDRE) == 0);

    // Put data into buffer, sends the data
    UDR = data;
}

u8 USART_Receive(void)
{
    // Wait until data is received
    while (GET_BIT(UCSRA, RXC) == 0);

    // Get and return received data from buffer
    return UDR;
}

void USART_TransmitString(u8* str)
{
    while (*str != '\0')
    {
        USART_Transmit(*str);
        str++;
    }
}