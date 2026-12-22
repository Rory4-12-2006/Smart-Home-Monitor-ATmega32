/*
 * UART_Private.h
 * Created: 9/2025
 * Author: Maryem
 */

#ifndef UART_PRIVATE_H_
#define UART_PRIVATE_H_

/* ---------------------------------------
   UART Registers (from ATmega32 datasheet)
   --------------------------------------- */

// USART I/O Data Register
#define UDR     *((volatile u8*)0x2C)

// USART Control and Status Register A
#define UCSRA   *((volatile u8*)0x2B)
#define RXC     7   // Receive Complete
#define TXC     6   // Transmit Complete
#define UDRE    5   // Data Register Empty
#define FE      4   // Frame Error
#define DOR     3   // Data OverRun
#define PE      2   // Parity Error
#define U2X     1   // Double the UART Transmission Speed
#define MPCM    0   // Multi-processor Communication Mode

// USART Control and Status Register B
#define UCSRB   *((volatile u8*)0x2A)
#define RXCIE   7   // RX Complete Interrupt Enable
#define TXCIE   6   // TX Complete Interrupt Enable
#define UDRIE   5   // USART Data Register Empty Interrupt Enable
#define RXEN    4   // Receiver Enable
#define TXEN    3   // Transmitter Enable
#define UCSZ2   2   // Character Size bit 2
#define RXB8    1   // Receive Data Bit 8
#define TXB8    0   // Transmit Data Bit 8

// USART Control and Status Register C
#define UCSRC   *((volatile u8*)0x40)
#define URSEL   7   // Register Select (must be 1 to write UCSRC)
#define UMSEL   6   // Mode Select (0=Asynchronous, 1=Synchronous)
#define UPM1    5   // Parity Mode
#define UPM0    4
#define USBS    3   // Stop Bit Select
#define UCSZ1   2   // Character Size
#define UCSZ0   1
#define UCPOL   0   // Clock Polarity

// USART Baud Rate Registers
#define UBRRH   *((volatile u8*)0x40)  // Shares address with UCSRC (URSEL differentiates)
#define UBRRL   *((volatile u8*)0x29)

#endif /* UART_PRIVATE_H_ */