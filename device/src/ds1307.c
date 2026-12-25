/*
 * ds1307.c
 *
 *  Created on: Dec 23, 2026
 *      Author: amal1
 */
#include "ds1307.h"


I2C_Handle_t g_ds1307i2cHandle;

static void ds1307_i2c_config(void);
static void ds1307_write(uint8_t value, uint8_t reg_addr);
static uint8_t ds1307_read(uint8_t reg_addr);
static uint8_t binary_to_bcd(uint8_t value);
static uint8_t bcd_to_binary(uint8_t value);
static void ds1307_i2c_pin_config(void);
static void ds1307_i2c_pin_config(void);

static void ds1307_i2c_pin_config(void){

	GPIO_Handle_t i2c_sda, i2c_scl;

	memset(&i2c_sda, 0 , sizeof(i2c_sda));
	memset(&i2c_scl, 0 , sizeof(i2c_scl));

	i2c_sda.pGPIOx = DS1307_I2C_GPIO_PORT;
	i2c_sda.GPIO_PinConfig.GPIO_PinAltFunMode = 4;
	i2c_sda.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	i2c_sda.GPIO_PinConfig.GPIO_PinNumber = DS1307_I2C_SDA_PIN;
	i2c_sda.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	i2c_sda.GPIO_PinConfig.GPIO_PinPuPdControl = DS1307_I2C_PUPD;
	i2c_sda.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

	GPIO_Init(&i2c_sda);

	i2c_scl.pGPIOx = DS1307_I2C_GPIO_PORT;
	i2c_scl.GPIO_PinConfig.GPIO_PinAltFunMode = 4;
	i2c_scl.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	i2c_scl.GPIO_PinConfig.GPIO_PinNumber = DS1307_I2C_SCL_PIN;
	i2c_scl.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	i2c_scl.GPIO_PinConfig.GPIO_PinPuPdControl = DS1307_I2C_PUPD;
	i2c_scl.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

	GPIO_Init(&i2c_scl);
}

static void ds1307_i2c_config(void){

	g_ds1307i2cHandle.pI2Cx = DS1307_I2C;
	g_ds1307i2cHandle.I2C_Config.I2C_AckControl = I2C_ACK_ENABLE;
	g_ds1307i2cHandle.I2C_Config.I2C_SCLSpeed = DS1307_I2C_SPEED;

	I2C_Init(&g_ds1307i2cHandle);
}

static void ds1307_write(uint8_t value, uint8_t reg_addr){

	uint8_t tx[2];
	tx[0] = reg_addr;
	tx[1] = value;

	I2C_MasterSendData(&g_ds1307i2cHandle, tx, 2, DS1307_I2C_ADDR, I2C_DISABLE_SR);
}

static uint8_t ds1307_read(uint8_t reg_addr){

	uint8_t data;

	I2C_MasterSendData(&g_ds1307i2cHandle, &reg_addr, 1, DS1307_I2C_ADDR, I2C_ENABLE_SR);

	I2C_MasterReceiveData(&g_ds1307i2cHandle, &data, 1, DS1307_I2C_ADDR, I2C_DISABLE_SR);

	return data;

}

uint8_t ds1307_init(void){

	ds1307_i2c_pin_config(); // (PB6, PB7)

	ds1307_i2c_config(); // I2C1

	ds1307_write(0x00, DS1307_ADDR_SEC);

	uint8_t clock_state = ds1307_read(DS1307_ADDR_SEC);

	return ((clock_state >> 7)& 0x01);
}

static uint8_t binary_to_bcd(uint8_t value){
	if(value >= 10){
		return (uint8_t)(((value/10)<<4) | (value % 10));
	}
	return value;
}

static uint8_t bcd_to_binary(uint8_t value){
	return (uint8_t)(((value >> 4)*10) + (value & 0x0F));
}

void ds1307_set_current_time(RTC_time_t *rtc_time){

	uint8_t seconds, hrs;

	// 1. seconds (0x00) : keep bit 7 zero
	seconds = binary_to_bcd(rtc_time->seconds);
	seconds &= ~(1 << 7);
	ds1307_write(seconds, DS1307_ADDR_SEC);

	// 2. minutes
	ds1307_write(binary_to_bcd(rtc_time->minutes), DS1307_ADDR_MIN);

	// 3. Hours : set bit 6 (12/24) and bit 5 (pm/am)
	hrs = binary_to_bcd(rtc_time->hours);
	if(rtc_time->time_format == TIME_FORMAT_24HRS){
		hrs &= ~(1 << 6);
	}
	else{
		hrs |= (1<<6);
		if(rtc_time->time_format == TIME_FORMAT_12HRS_PM){
			hrs |= (1<<5);
		}
		else{
			hrs &= ~(1<<5);
		}
	}
	ds1307_write(hrs, DS1307_ADDR_HRS);
}

void ds1307_get_current_time(RTC_time_t *rtc_time){

	uint8_t seconds, hrs;

	seconds = ds1307_read(DS1307_ADDR_SEC);
	seconds &= ~(1 << 7);
	rtc_time->seconds = bcd_to_binary(seconds);

	// minutes
	rtc_time->minutes = bcd_to_binary(ds1307_read(DS1307_ADDR_MIN));

	// hours
	hrs = ds1307_read(DS1307_ADDR_HRS);
	if(hrs & (1 << 6)){

		// 12 hour mode
		rtc_time->time_format  = (hrs & (1 << 5))? TIME_FORMAT_12HRS_PM:TIME_FORMAT_12HRS_AM;
		hrs &= 0x1F;
	}
	else{
		rtc_time->time_format = TIME_FORMAT_24HRS;
		hrs &= 0x3F;
	}

	rtc_time->hours = bcd_to_binary(hrs);
}

void ds1307_set_current_date(RTC_date_t *rtc_date){

	ds1307_write(binary_to_bcd(rtc_date->day), DS1307_ADDR_DAY);
	ds1307_write(binary_to_bcd(rtc_date->date), DS1307_ADDR_DATE);
	ds1307_write(binary_to_bcd(rtc_date->month), DS1307_ADDR_MONTH);
	ds1307_write(binary_to_bcd(rtc_date->year), DS1307_ADDR_YEAR);


}

void ds1307_get_current_date(RTC_date_t *rtc_date)
{
	rtc_date->day   = bcd_to_binary(ds1307_read(DS1307_ADDR_DAY)   & 0x07);
	rtc_date->date  = bcd_to_binary(ds1307_read(DS1307_ADDR_DATE)  & 0x3F);
	rtc_date->month = bcd_to_binary(ds1307_read(DS1307_ADDR_MONTH) & 0x1F);
	rtc_date->year  = bcd_to_binary(ds1307_read(DS1307_ADDR_YEAR));
}
