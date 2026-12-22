/*
 * Smart Home Monitor
 * ATmega32 at 1 MHz, simulated in Proteus
 *
 * Author : Maryem Hany
 */

#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "ADC_Interface.h"
#include "LCD_Interface.h"

/* Sensors: ADC channels on PORTA */
#define TEMP_CH      0   /* LM35, 10 mV per degree */
#define GAS_CH       1
#define FLAME_CH     2
#define LIGHT_CH     3
#define RAIN_CH      4

/* Outputs on PORTB */
#define FAN_MOTOR    PB0
#define MOTOR_A      PB1
#define MOTOR_B      PB2
#define BUZZER       PB3
#define LED_RED      PB4
#define LED_GREEN    PB5

#define SENSOR_LIMIT 512   /* half of the 10-bit range, about 2.5 V */
#define FAN_ON_TEMP  300   /* 30.0 C, in tenths of a degree */

static void set_output(u8 pin, u8 on)
{
	if (on)
		PORTB |= (1 << pin);
	else
		PORTB &= ~(1 << pin);
}

/* Every text is exactly as wide as its place on the 16x4 LCD, so it covers the old one. */
static void show(u8 row, u8 col, const char *text)
{
	Lcd_Goto_Row_Column(row, col);
	Lcd_DisplayStr((u8 *)text);
}

int main(void)
{
	char line[17];   /* 16 characters + null */

	DDRB |= (1 << FAN_MOTOR) | (1 << MOTOR_A) | (1 << MOTOR_B)
	      | (1 << BUZZER) | (1 << LED_RED) | (1 << LED_GREEN);
	PORTB = 0x00;

	LCD_voidInit();
	ADC_Init();

	while (1)
	{
		/* Tenths of a degree in whole numbers: printf on AVR prints "?" for floats by default. */
		u16 temp = (ADC_ReadChannel(TEMP_CH) * 5000UL) / 1024;
		u8 gas   = ADC_ReadChannel(GAS_CH)   > SENSOR_LIMIT;
		u8 fire  = ADC_ReadChannel(FLAME_CH) > SENSOR_LIMIT;
		u8 day   = ADC_ReadChannel(LIGHT_CH) > SENSOR_LIMIT;
		u8 rain  = ADC_ReadChannel(RAIN_CH)  > SENSOR_LIMIT;
		u8 alarm = gas || fire;

		set_output(FAN_MOTOR, temp > FAN_ON_TEMP);

		/* One decision for both dangers, so the buzzer never drops out while the alarm is on. */
		set_output(BUZZER, alarm);
		set_output(LED_RED, alarm);
		set_output(LED_GREEN, !alarm);

		/* The motor turns one way by day and the other way at night. Both pins are never on together. */
		set_output(day ? MOTOR_B : MOTOR_A, 0);
		set_output(day ? MOTOR_A : MOTOR_B, 1);

		snprintf(line, sizeof(line), "Temp: %3u.%u C    ", temp / 10, temp % 10);
		show(0, 0, line);
		show(1, 0, gas ? "Gas: LEAK!  " : "Gas: Normal ");
		show(1, 12, fire ? "FIRE" : "    ");
		show(2, 0, day ? "Light: Day      " : "Light: Night    ");
		show(3, 0, rain ? "Rain: Yes       " : "Rain: No        ");

		_delay_ms(500);
	}
}
