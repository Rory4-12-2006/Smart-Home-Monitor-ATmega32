/*
 * SessionTue3.c
 *
 * Created: 9/10/2025 6:33:48 PM
 * Author : Maryem_Hany
 */ 
/*
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Interface.h"
#include "LCD_Interface.h"
#include "UART_Interface.h"
#include <util/delay.h>

int main(void)
{
	u8 data;   // variable to store received data

	LCD_voidInit();              // Initialize LCD
	USART_Init(9600);            // Initialize UART with 9600 baud rate

	// Print welcome message once
	Lcd_Goto_Row_Column(0, 0);
	Lcd_DisplayStr((u8*)"Hello UART");

	while (1)
	{
		// 1. Transmit 'a'
		USART_Transmit('a');

		// 2. Receive a byte
		data = USART_Receive();

		// 3. Display the received character on LCD (second row)
		Lcd_Goto_Row_Column(1, 0);
		Lcd_DisplayChr(data);

		_delay_ms(500);
	}
}

#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Interface.h"
#include "UART_Interface.h"
#include <util/delay.h>

int main(void)
{
	u8 receivedData;

	// Switch on PA0
	SetPinDirection(PORTA_ID, 0, PIN_INPUT);
	SetPinValue(PORTA_ID, 0, PIN_HIGH); // enable pull-up

	// LED on PA1
	SetPinDirection(PORTA_ID, 1, PIN_OUTPUT);

	USART_Init(9600);

	while (1)
	{
		// 1. Read switch state
		if (GetPinValue(PORTA_ID, 0) == 0)  // pressed (active low)
		{
			USART_Transmit('1');
		}
		else
		{
			USART_Transmit('0');
		}

		// 2. Receive data from the other MCU
		receivedData = USART_Receive();

		// 3. Control LED depending on other MCU’s switch
		if (receivedData == '1')
		{
			SetPinValue(PORTA_ID, 1, PIN_LOW); // LED ON
		}
		else
		{
			SetPinValue(PORTA_ID, 1, PIN_HIGH);  // LED OFF
		}

		_delay_ms(100);
	}
}
#define F_CPU 8000000UL
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "ADC_Interface.h"
#include "UART_Interface.h"
#include <util/delay.h>
//Send unsigned integer as ASCII string + newline 
static void USART_SendNumberNL(u16 value)
{
	char buf[6];
	u8 i = 0;
	if (value == 0) {
		USART_Transmit('0');
		} else {
		while (value > 0 && i < sizeof(buf)) {
			buf[i++] = (value % 10) + '0';
			value /= 10;
		}
		while (i--) USART_Transmit(buf[i]);
	}
	USART_Transmit('\n');  // newline = end of value
}

int main(void)
{
	u16 adcVal;

	ADC_Init();
	ADC_ChannelSelect(0);      // PA0 (ADC0)
	USART_Init(9600);

	while (1)
	{
		adcVal = ADC_ReadValue();   // read raw ADC 0–1023
		USART_SendNumberNL(adcVal); // send it
		_delay_ms(300);             // adjust refresh speed
	}
}
#define F_CPU 8000000UL
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "ADC_Interface.h"
#include "UART_Interface.h"
#include <util/delay.h>

int main(void)
{
	u16 adcVal = 0;
	u8 highByte, lowByte;

	ADC_Init();
	USART_Init(9600);

	while (1)
	{
		adcVal = ADC_ReadValue();     
		highByte = (adcVal >> 8);     
		lowByte  = adcVal & 0xFF;    

		USART_Transmit(highByte);     
		USART_Transmit(lowByte);      

		_delay_ms(200);               
	}
}*/
/*
#define F_CPU 8000000UL
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "UART_Interface.h"
#include "LCD_Interface.h"
#include <util/delay.h>

int main(void)
{
	u16 adcVal;
	u8 highByte, lowByte;

	LCD_voidInit();
	USART_Init(9600);

	while (1)
	{
		highByte = USART_Receive();
		lowByte  = USART_Receive();
		adcVal   = ((u16)highByte << 8) | lowByte;   

		Lcd_Goto_Row_Column(0,0);
		Lcd_DisplayStr((u8*)"Sensor:     ");

		Lcd_Goto_Row_Column(1,0);
		Lcd_Displaynum(adcVal);      

		_delay_ms(200);
	}
}
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Interface.h"
#include "ADC_Interface.h"
#include "UART_Interface.h"
#include <util/delay.h>

int main(void)
{
	u16 adcVal = 0;
	u16 temperature = 0;

	// Initialize ADC and UART
	ADC_Init();
	USART_Init(9600);

	while (1)
	{
		// Read value from channel 0 (LM35 sensor connected to ADC0)
		adcVal = ADC_ReadValue();

		// Convert ADC value to temperature in °C
		// Formula: Temp = (ADC_value * 500) / 1024
		temperature = (adcVal * 500UL) / 1024;

		// Transmit temperature value through UART
		USART_Transmit((u8)temperature);

		_delay_ms(300);  // Small delay to avoid flooding UART
	}
}
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Interface.h"
#include "UART_Interface.h"
#include "LCD_Interface.h"
#include <util/delay.h>

int main(void)
{
	u8 tempValue = 0;

	// Initialize LCD and UART
	LCD_voidInit();
	USART_Init(9600);

	while (1)
	{
		// Receive temperature value from UART
		tempValue = USART_Receive();

		// Display text on LCD
		Lcd_Goto_Row_Column(0, 0);
		Lcd_DisplayStr((u8*)"Temperature:");

		// Display the temperature number
		Lcd_Goto_Row_Column(1, 0);
		Lcd_Displaynum(tempValue);

		Lcd_DisplayStr((u8*)" C");

		_delay_ms(300); // Update every 300 ms
	}
}*/
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "LCD_Interface.h"
#include "ADC_Interface.h"

// Outputs
#define FAN_MOTOR   PB0
#define MOTOR_A     PB1
#define MOTOR_B     PB2
#define BUZZER      PB3
#define LED_RED     PB4
#define LED_GREEN   PB5

void io_init(void) {
	// All outputs on PORTB
	DDRB |= (1<<FAN_MOTOR) | (1<<MOTOR_A) | (1<<MOTOR_B)
	| (1<<BUZZER) | (1<<LED_RED) | (1<<LED_GREEN);
	PORTB = 0x00;
}

int main(void) {
	io_init();
	LCD_voidInit();
	ADC_Init();

	char buffer[21]; // 20 chars + null

	while (1) {
		// ---- Read sensors ----
		uint16_t tempVal  = ADC_ReadChannel(0);  // LM35 on ADC0
		uint16_t gasVal   = ADC_ReadChannel(1);  // Gas on ADC1
		uint16_t fireVal  = ADC_ReadChannel(2);  // Flame on ADC2
		uint16_t ldrVal   = ADC_ReadChannel(3);  // LDR on ADC3
		uint16_t rainVal  = ADC_ReadChannel(4);  // Rain on ADC4

		float tempC = (tempVal * 5.0 / 1024.0) * 100.0;  // LM35 °C

		// ===== Row 1: Temperature =====
		Lcd_Goto_Row_Column(0,0);
		sprintf(buffer,"Temp: %.1fC       ", tempC);
		Lcd_DisplayStr(buffer);

		if (tempC > 30.0)
		PORTB |= (1<<FAN_MOTOR);
		else
		PORTB &= ~(1<<FAN_MOTOR);

		// ===== Row 2: Gas and Fire =====
		// Show gas status
		Lcd_Goto_Row_Column(1,0);
		if (gasVal > 512) {
			Lcd_DisplayStr("Gas: LEAK!       ");
			PORTB |= (1<<BUZZER)|(1<<LED_RED);
			PORTB &= ~(1<<LED_GREEN);
			} else {
			Lcd_DisplayStr("Gas: Normal      ");
			PORTB |= (1<<LED_GREEN);
			PORTB &= ~((1<<BUZZER)|(1<<LED_RED));
		}

		// Show fire status at right of row 2 (col 12)
		Lcd_Goto_Row_Column(1,12);
		if (fireVal > 512) {
			Lcd_DisplayStr("FIRE! ");
			PORTB |= (1<<BUZZER)|(1<<LED_RED);
			PORTB &= ~(1<<LED_GREEN);
			} else {
			Lcd_DisplayStr("      ");
		}

		// ===== Row 3: LDR Day/Night =====
		Lcd_Goto_Row_Column(2,0);
		if (ldrVal > 512) {
			Lcd_DisplayStr("LDR: Day         ");
			PORTB |= (1<<MOTOR_A);
			PORTB &= ~(1<<MOTOR_B);
			} else {
			Lcd_DisplayStr("LDR: Night       ");
			PORTB |= (1<<MOTOR_B);
			PORTB &= ~(1<<MOTOR_A);
		}

		// ===== Row 4: Rain =====
		Lcd_Goto_Row_Column(3,0);
		if (rainVal > 512)
		Lcd_DisplayStr("Rain Detected    ");
		else
		Lcd_DisplayStr("No Rain          ");

		_delay_ms(500);
	}
}