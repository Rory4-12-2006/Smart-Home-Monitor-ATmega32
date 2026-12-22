#ifndef EXTI_INTERFACE_H_
#define EXTI_INTERFACE_H_

#include "STD_TYPES.h"

// Sense control macros
#define EXTI_LOW_LEVEL    0
#define EXTI_ANY_CHANGE   1
#define EXTI_FALLING_EDGE 2
#define EXTI_RISING_EDGE  3

// Function Prototypes
void EXTI0_Init(u8 copy_u8ControlSens);
void EXTI0_voidSetCallback(void (*ptr_ext)(void));

#endif /* EXTI_INTERFACE_H_ */