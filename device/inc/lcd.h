/*
 * lcd.h
 *
 *  Created on: Dec 25, 2026
 *      Author: amal1
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "stm32f407xx.h"


#define LCD_GPIO_PORT	GPIOD
#define LCD_GPIO_RS		GPIO_PIN_NO_0
#define LCD_GPIO_RW		GPIO_PIN_NO_1
#define LCD_GPIO_EN		GPIO_PIN_NO_2
#define LCD_GPIO_D4		GPIO_PIN_NO_3
#define LCD_GPIO_D5		GPIO_PIN_NO_4
#define LCD_GPIO_D6		GPIO_PIN_NO_5
#define LCD_GPIO_D7  	GPIO_PIN_NO_6

// instruction codes
#define LCD_CMD_4DL_2N_5X8F		0x28  // function set : 4 - bit, 2 lines , 5x8 font
#define LCD_CMD_DON_CURON		0x0E  // display on, cursor on
#define LCD_CMD_DON_CUROFF		0x0C  // display on, cursor off
#define LCD_CMD_INCADD			0x06  // entry mode : increment cursor right
#define LCD_CMD_DIS_CLEAR		0x01  // clear display (~1.52ms)
#define LCD_CMD_DIS_RETURN_HOME	0x02  // return home (~1.52ms)


// APIs
void lcd_init(void);
void lcd_send_command(uint8_t cmd);
void lcd_print_char(uint8_t data);
void lcd_display_clear(void);
void lcd_display_return_home(void);
void lcd_print_string(char *message);
void lcd_set_cursor(uint8_t row, uint8_t column);


#endif /* INC_LCD_H_ */
