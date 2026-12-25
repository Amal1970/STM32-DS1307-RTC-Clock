/*
 * lcd.c
 *
 *  Created on: Dec 25, 2026
 *      Author: amal1
 */

#include <stdint.h>
#include <string.h>
#include "lcd.h"

static void write_4bits(uint8_t value);
static void lcd_enable(void);
static void mdelay(uint32_t cnt);
static void udelay(uint32_t cnt);


static void lcd_enable(void){
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_SET);
	udelay(40);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_RESET);
	udelay(100);
}

static void write_4bits(uint8_t value){

	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D4, ((value >> 0)& 0x01));
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D5, ((value >> 1)& 0x01));
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D6, ((value >> 2)& 0x01));
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D7, ((value >> 3)& 0x01));

	lcd_enable();
}

static void mdelay(uint32_t cnt){
	for(uint32_t i = 0;i<(cnt*1600U);i++);
}

static void udelay(uint32_t cnt){
	for(uint32_t i = 0;i<(cnt*2);i++);
}

void lcd_send_command(uint8_t cmd){

	// RS = 0
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET);

	// R/W  = 0
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

	write_4bits(cmd >> 4);
	write_4bits(cmd & 0x0F);
}

void lcd_print_char(uint8_t data){

	// RS = 1
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_SET);

	// R/W = 0
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

	write_4bits(data >> 4);
	write_4bits(data & 0x0F);
}

void lcd_init(void){

	GPIO_Handle_t lcd_signal;
	memset(&lcd_signal, 0 , sizeof(lcd_signal));

	lcd_signal.pGPIOx = LCD_GPIO_PORT;
    lcd_signal.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    lcd_signal.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    lcd_signal.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    lcd_signal.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

    lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_RS;
    GPIO_Init(&lcd_signal);

    lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_RW;
    GPIO_Init(&lcd_signal);

    lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_EN;
    GPIO_Init(&lcd_signal);

    lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D4;
    GPIO_Init(&lcd_signal);

    lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D5;
    GPIO_Init(&lcd_signal);

    lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D6;
    GPIO_Init(&lcd_signal);

    lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D7;
    GPIO_Init(&lcd_signal);

    // ensure all pins start low
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D4, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D5, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D6, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D7, GPIO_PIN_RESET);

    mdelay(40);

    // RS = 0, R/W = 0 for all initialization
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

    write_4bits(0x3);
    mdelay(5);

    write_4bits(0x3);
    udelay(150);

    write_4bits(0x3);
    udelay(150);

    write_4bits(0x2); // switch to 4 bit interface

    // configure display settings
    lcd_send_command(LCD_CMD_4DL_2N_5X8F);
    lcd_send_command(LCD_CMD_DON_CUROFF);
    lcd_display_clear(); // clear display
    lcd_send_command(LCD_CMD_INCADD); // entry mode increment cursor

}

void lcd_display_clear(void)
{
    lcd_send_command(LCD_CMD_DIS_CLEAR);
    mdelay(2);
}

void lcd_print_string(char *message)
{
    do
    {
        lcd_print_char((uint8_t)*message++);
    }
    while (*message != '\0');
}


void lcd_display_return_home(void)
{
    lcd_send_command(LCD_CMD_DIS_RETURN_HOME);
    mdelay(2);
}

void lcd_set_cursor(uint8_t row, uint8_t column){
	column--;
	switch(row){

	case 1:
		lcd_send_command(0x80 | column);
		break;
	case 2:
		lcd_send_command(0xC0 | column);
		break;
	default:
		break;
	}

}

