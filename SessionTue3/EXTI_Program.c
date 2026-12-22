/*
 * EXTI_Program.c
 * External Interrupt 0 Driver
 */

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "EXTI_Interface.h"
#include "EXTI_Private.h"
#include "EXTI_Config.h"

// Needed register definitions (if not already in another header)
#define DDRD   (*(volatile u8*)(0x31))
#define SREG   (*(volatile u8*)(0x5F))

// Global pointer to function (callback)
static void (*EXTI0_CallBack)(void) = 0;

/*----------------------------------------------
 * Function: EXTI0_Init
 * Desc: Initialize external interrupt 0 with the selected control sense
 *----------------------------------------------*/
void EXTI0_Init(u8 copy_u8ControlSens)
{
    // 1. Select Sense Control for INT0
    switch(copy_u8ControlSens)
    {
        case EXTI_LOW_LEVEL:
            CLR_BIT(MCUCR, ISC00);
            CLR_BIT(MCUCR, ISC01);
            break;

        case EXTI_ANY_CHANGE:
            SET_BIT(MCUCR, ISC00);
            CLR_BIT(MCUCR, ISC01);
            break;

        case EXTI_FALLING_EDGE:
            CLR_BIT(MCUCR, ISC00);
            SET_BIT(MCUCR, ISC01);
            break;

        case EXTI_RISING_EDGE:
            SET_BIT(MCUCR, ISC00);
            SET_BIT(MCUCR, ISC01);
            break;
    }

    // 2. Set INT0 pin (PD2) as input
    CLR_BIT(DDRD, 2);

    // 3. Enable INT0
    SET_BIT(GICR, INT0);

    // 4. Enable global interrupts
    SET_BIT(SREG, 7);
}

/*----------------------------------------------
 * Function: EXTI0_voidSetCallback
 * Desc: Assign a user-defined function to run when INT0 occurs
 *----------------------------------------------*/
void EXTI0_voidSetCallback(void (*ptr_ext)(void))
{
    if(ptr_ext != 0)
    {
        EXTI0_CallBack = ptr_ext;
    }
}

/*----------------------------------------------
 * ISR for INT0
 *----------------------------------------------*/
void __vector_1(void) __attribute__((signal));
void __vector_1(void)
{
    if(EXTI0_CallBack != 0)
    {
        EXTI0_CallBack();
    }
}