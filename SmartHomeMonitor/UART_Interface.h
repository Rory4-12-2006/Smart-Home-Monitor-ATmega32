/*
 * UART_Interface.h
 * Created: 9/2025
 * Author: Maryem
 */

#ifndef UART_INTERFACE_H_
#define UART_INTERFACE_H_

#include "STD_TYPES.h"

void USART_Init(u16 UART_Baud_Rate);     // Initialize UART with baud rate
void USART_Transmit(u8 data);            // Send 1 byte
u8   USART_Receive(void);                // Receive 1 byte
void USART_TransmitString(u8* str);      // Send a string

#endif /* UART_INTERFACE_H_ */