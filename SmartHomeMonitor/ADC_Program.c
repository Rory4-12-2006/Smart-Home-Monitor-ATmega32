/*
 * ADC_Program.c
 * Implementation of ADC driver
 */

#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "ADC_Interface.h"
#include "ADC_Private.h"
#include "ADC_Config.h"

/*----------------------------------
 * Function: ADC_Init
 * Desc   : Initialize ADC
 *----------------------------------*/
void ADC_Init(void)
{
    /* Disable ADC before config */
    CLR_BIT(ADCSRA, ADEN);

    /* Select AVCC as Vref (REFS0=1, REFS1=0) */
    SET_BIT(ADMUX, REFS0);
    CLR_BIT(ADMUX, REFS1);

    /* Right adjust result */
    CLR_BIT(ADMUX, ADLAR);

    /* Prescaler = 128 (ADPS2:0=111) */
    ADCSRA |= (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);

    /* Disable ADC interrupt */
    CLR_BIT(ADCSRA, ADIE);

    /* Clear interrupt flag */
    ADCSRA |= (1<<ADIF);

    /* Enable ADC */
    SET_BIT(ADCSRA, ADEN);
}

/*----------------------------------
 * Function: ADC_ChannelSelect
 * Desc   : Select input channel (ADC0 → ADC7)
 *----------------------------------*/
static void ADC_ChannelSelect(u8 channel)
{
    /* Keep upper bits (REFS1:0, ADLAR) and clear lower bits (MUX4:0) */
    ADMUX = (ADMUX & 0xE0) | (channel & 0x1F);
}

/*----------------------------------
 * Function: ADC_StartConversion
 * Desc   : Start conversion
 *----------------------------------*/
static void ADC_StartConversion(void)
{
    SET_BIT(ADCSRA, ADSC);
}

/*----------------------------------
 * Function: ADC_ReadChannel
 * Desc   : Get ADC value (10-bit result)
 *----------------------------------*/
u16 ADC_ReadChannel(u8 channel)
{
    ADC_ChannelSelect(channel);      // choose channel
    ADC_StartConversion();           // start conversion

    /* Wait until conversion complete (ADSC becomes 0 or ADIF becomes 1) */
    while (!(ADCSRA & (1<<ADIF)));

    /* Clear the flag by writing 1 */
    ADCSRA |= (1<<ADIF);

    return ADC;  // 10-bit result from ADC data register
}