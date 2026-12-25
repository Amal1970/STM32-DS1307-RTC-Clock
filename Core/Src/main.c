
#include "stm32f407xx.h"
#include "ds1307.h"
#include "lcd.h"
#include <stdio.h>

#define SYST_CSR    (*(volatile uint32_t *)0xE000E010U)
#define SYST_RVR    (*(volatile uint32_t *)0xE000E014U)
#define SYST_CVR    (*(volatile uint32_t *)0xE000E018U)

volatile uint8_t g_one_sec_flag = 0;

static void init_systick_timer(uint32_t tick_hz);
static char* get_day_of_week(uint8_t day);
static char* time_to_string(RTC_time_t *rtc_time);
static char* date_to_string(RTC_date_t *rtc_date);

int main(){

	RTC_time_t current_time;
	RTC_date_t current_date;

	// 1. initialize LCD
	lcd_init();
	lcd_set_cursor(1, 1);
	lcd_print_string("RTC_Clock Init.");

	if(ds1307_init() != 0){
		while(1);
	}

	lcd_display_clear();

	// set date
	current_date.day  = FRIDAY;
	current_date.date = 25;
	current_date.month = 12;
	current_date.year = 26;

	// set time
	current_time.hours = 8;
	current_time.minutes = 41;
	current_time.seconds = 0;
	current_time.time_format = TIME_FORMAT_12HRS_PM;

	ds1307_set_current_date(&current_date);
	ds1307_set_current_time(&current_time);

	init_systick_timer(1);

	while(1){
		if(g_one_sec_flag){

			g_one_sec_flag = 0;

			// read latest time
			ds1307_get_current_time(&current_time);
			ds1307_get_current_date(&current_date);

			lcd_set_cursor(1,1);
			lcd_print_string(time_to_string(&current_time));
			// print time
			if(current_time.time_format != TIME_FORMAT_24HRS){
				char *am_pm = (current_time.time_format == TIME_FORMAT_12HRS_PM)?"PM":"AM";
				lcd_print_char(' ');
				lcd_print_string(am_pm);
			}

			// print date
			lcd_set_cursor(2, 1);
			lcd_print_string(date_to_string(&current_date));
			lcd_print_char(' ');
			lcd_print_string(get_day_of_week(current_date.day));


		}
	}
	return 0;
}


static void init_systick_timer(uint32_t tick_hz)
{
    uint32_t count_value = (16000000U / tick_hz) - 1U;

    SYST_RVR = count_value;
    SYST_CVR = 0U;
    SYST_CSR = (1U << 2) | (1U << 1) | (1U << 0);
}

void SysTick_Handler(void)
{
    g_one_sec_flag = 1;
}

static char* get_day_of_week(uint8_t day){

	char *days[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
	if(day >= 1 && day <= 7){
		return days[day-1];
	}

	return "invalid";
}
static char* time_to_string(RTC_time_t *rtc_time){

	static char buf[9];

	buf[0] = (rtc_time->hours/10) + '0';
	buf[1] = (rtc_time->hours%10) + '0';
	buf[2] = ':';
	buf[3] = (rtc_time->minutes/10) + '0';
	buf[4] = (rtc_time->minutes%10) + '0';
	buf[5] = ':';
	buf[6] = (rtc_time->seconds/10) + '0';
	buf[7] = (rtc_time->seconds%10) + '0';
	buf[8] =  '\0';

	return buf;
}
static char* date_to_string(RTC_date_t *rtc_date){

    static char buf[9];

    buf[0] = (rtc_date->date / 10) + '0';
    buf[1] = (rtc_date->date % 10) + '0';
    buf[2] = '/';
    buf[3] = (rtc_date->month / 10) + '0';
    buf[4] = (rtc_date->month % 10) + '0';
    buf[5] = '/';
    buf[6] = (rtc_date->year / 10) + '0';
    buf[7] = (rtc_date->year % 10) + '0';
    buf[8] = '\0';

    return buf;
}
