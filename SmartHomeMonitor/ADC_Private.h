/*
 * ADC_Private.h
 * Author: Maryem Hany Mostafa
 * Description: Private file for ADC driver – defines registers and bit positions
 */

#ifndef ADC_PRIVATE_H_
#define ADC_PRIVATE_H_

#include "STD_TYPES.h"

#define ADC (*(volatile u16 *)0x24)

/* ------------------- ADC Registers ------------------- */
#define ADMUX   (*(volatile u8*)0x27)   // ADC Multiplexer Selection Register
#define ADCSRA  (*(volatile u8*)0x26)   // ADC Control and Status Register A
#define ADCH    (*(volatile u8*)0x25)   // ADC Data Register High Byte
#define ADCL    (*(volatile u8*)0x24)   // ADC Data Register Low Byte
#define SFIOR   (*(volatile u8*)0x50)   // Special Function IO Register

/* ------------------- ADMUX Bits ------------------- */
#define REFS1   7
#define REFS0   6
#define ADLAR   5
#define MUX4    4
#define MUX3    3
#define MUX2    2
#define MUX1    1
#define MUX0    0

/* ------------------- ADCSRA Bits ------------------- */
#define ADEN    7   // ADC Enable
#define ADSC    6   // Start Conversion
#define ADATE   5   // Auto Trigger Enable
#define ADIF    4   // Interrupt Flag
#define ADIE    3   // Interrupt Enable
#define ADPS2   2   // Prescaler Select Bits
#define ADPS1   1
#define ADPS0   0

/* ------------------- SFIOR Bits ------------------- */
#define ADTS2   7
#define ADTS1   6
#define ADTS0   5

#endif /* ADC_PRIVATE_H_ */