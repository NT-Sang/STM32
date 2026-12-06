#ifndef RTC_H
#define RTC_H

#include "stm32f1xx.h"
#define ADDRESS_DEVICE 0x68<<1
typedef struct
{
	uint8_t senconds;
	uint8_t minutes;
	uint8_t hours;
	uint8_t day;
	uint8_t date;
	uint8_t month;
	uint8_t year;
}DataTime;
void RTC_WriteTime(DataTime *date_time);
void RTC_ReadTime(DataTime *date_time);
#endif
