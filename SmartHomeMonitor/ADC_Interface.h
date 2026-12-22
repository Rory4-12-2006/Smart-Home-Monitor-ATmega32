/*
 * ADC_Interface.h
 * Public interface for ADC driver
 */

#ifndef ADC_INTERFACE_H_
#define ADC_INTERFACE_H_

#include "STD_TYPES.h"

/*----------------------------------
 * Function Prototypes
 *----------------------------------*/

/**
 * @brief Initialize the ADC peripheral.
 *        - Vref = AVCC
 *        - Right adjust result
 *        - Prescaler = 128
 *        - Interrupt disabled
 */
void ADC_Init(void);

/**
 * @brief Read a value from a specific ADC channel.
 * 
 * @param channel ADC channel number (0 to 7 for ADC0 to ADC7).
 * @return u16 10-bit ADC conversion result.
 */
u16 ADC_ReadChannel(u8 channel);

#endif /* ADC_INTERFACE_H_ */