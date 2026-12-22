
#ifndef EXTI_PRIVATE_H_
#define EXTI_PRIVATE_H_

#include "STD_TYPES.h"

// ----------------- External Interrupt Registers -----------------

#define MCUCR   (*(volatile u8*)(0x55))   // MCU Control Register
#define MCUCSR  (*(volatile u8*)(0x54))   // MCU Control and Status Register
#define GICR    (*(volatile u8*)(0x5B))   // General Interrupt Control Register
#define GIFR    (*(volatile u8*)(0x5A))   // General Interrupt Flag Register

// ----------------- MCUCR Bits for INT0, INT1 Sense Control -----------------
#define ISC00   0
#define ISC01   1
#define ISC10   2
#define ISC11   3

// ----------------- MCUCSR Bits for INT2 Sense Control -----------------
#define ISC2    6

// ----------------- GICR Bits -----------------
#define INT2    5
#define INT0    6
#define INT1    7

// ----------------- GIFR Bits -----------------
#define INTF2   5
#define INTF0   6
#define INTF1   7

#endif /* EXTI_PRIVATE_H_ */