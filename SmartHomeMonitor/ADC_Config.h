/*
 * ADC_Config.h
 * Configuration file for ADC driver
 */

#ifndef ADC_CONFIG_H_
#define ADC_CONFIG_H_

/*----------------------------------
   Voltage Reference Selection
   Options:
   1) AREF_PIN
   2) AVCC_5V
   3) INTERNAL_2_56V
----------------------------------*/
#define ADC_REF_SELECTION    AVCC_5V


/*----------------------------------
   Adjustment of ADC Result
   Options:
   1) RIGHT_ADJUST
   2) LEFT_ADJUST
----------------------------------*/
#define ADC_RESULT_ADJUST    RIGHT_ADJUST


/*----------------------------------
   Prescaler Selection
   Options:
   1) ADC_PRESCALER_2
   2) ADC_PRESCALER_4
   3) ADC_PRESCALER_8
   4) ADC_PRESCALER_16
   5) ADC_PRESCALER_32
   6) ADC_PRESCALER_64
   7) ADC_PRESCALER_128
----------------------------------*/
#define ADC_PRESCALER    ADC_PRESCALER_128

#endif /* ADC_CONFIG_H_ */