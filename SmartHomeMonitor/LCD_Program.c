/*
 * LCD_Program.c
 * LCD driver in 4-bit mode, for a 16x4 screen (LM041L)
 *
 * Based on the 7/22/2023 driver by Rizk, used in the NTI training.
 * Changed by Maryem Hany: four rows, pins, clean-up.
 */
#include <util/delay.h>
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "DIO_Interface.h"
#include "LCD_Interface.h"
#include "LCD_Private.h"
#include "LCD_cnf.h"

/* The LCD reads the data pins when E goes from high to low. */
static void Enable_Pulse(void)
{
	SetPinValue(E_PORT, E_PIN, PIN_HIGH);
	_delay_us(1);
	SetPinValue(E_PORT, E_PIN, PIN_LOW);
	_delay_ms(2);
}

static void Send_Nibble(u8 nibble)
{
	SetPinValue(D4_PORT, D4_PIN, GET_BIT(nibble, 0));
	SetPinValue(D5_PORT, D5_PIN, GET_BIT(nibble, 1));
	SetPinValue(D6_PORT, D6_PIN, GET_BIT(nibble, 2));
	SetPinValue(D7_PORT, D7_PIN, GET_BIT(nibble, 3));
	Enable_Pulse();
}

void Lcd_SendCmd(u8 Command)
{
	SetPinValue(RS_PORT, RS_PIN, PIN_LOW);
	Send_Nibble(Command >> 4);
	Send_Nibble(Command & 0x0F);
}

void LCD_voidSenddata(u8 data)
{
	SetPinValue(RS_PORT, RS_PIN, PIN_HIGH);
	Send_Nibble(data >> 4);
	Send_Nibble(data & 0x0F);
}

void LCD_voidInit(void)
{
	SetPinDirection(RS_PORT, RS_PIN, PIN_OUTPUT);
	SetPinDirection(E_PORT, E_PIN, PIN_OUTPUT);
	SetPinDirection(D4_PORT, D4_PIN, PIN_OUTPUT);
	SetPinDirection(D5_PORT, D5_PIN, PIN_OUTPUT);
	SetPinDirection(D6_PORT, D6_PIN, PIN_OUTPUT);
	SetPinDirection(D7_PORT, D7_PIN, PIN_OUTPUT);

	_delay_ms(20);

	/* The LCD starts in 8-bit mode: send 3 three times, then 2 to switch to 4-bit mode. */
	SetPinValue(RS_PORT, RS_PIN, PIN_LOW);
	Send_Nibble(0x03);
	_delay_ms(5);
	Send_Nibble(0x03);
	Send_Nibble(0x03);
	Send_Nibble(0x02);

	Lcd_SendCmd(_LCD_4BIT_MODE_2_LINE);
	Lcd_SendCmd(_LCD_DISPLAY_ON_UNDERLINE_OFF_CURSOR_OFF);
	Lcd_SendCmd(_LCD_ENTRY_MODE_INC_SHIFT_OFF);
	Lcd_Clear();
}

void Lcd_Clear(void)
{
	Lcd_SendCmd(_LCD_CLEAR);
	_delay_ms(2);
}

void Lcd_DisplayStr(u8 *str)
{
	while (*str != '\0')
	{
		LCD_voidSenddata(*str);
		str++;
	}
}

void Lcd_Goto_Row_Column(u8 row, u8 col)
{
	/* Where each row of a 16x4 LCD starts in its memory */
	static const u8 row_start[4] = { 0x00, 0x40, 0x10, 0x50 };

	if (row < 4 && col < 16)
		Lcd_SendCmd(_LCD_DDRAM_START + row_start[row] + col);
}
