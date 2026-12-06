#include"RTC.h"
extern I2C_HandleTypeDef hi2c1;
#define ADDRESS_RES 0x00
uint8_t Decimal2BCD(uint8_t num)
{
	return (num/10)<<4|(num%10);
}
uint8_t BCD2Decimal(uint8_t num)
{
	return (num>>4)*10+(num&0x0F);
}
void RTC_WriteTime(DataTime *date_time)
{
	uint8_t buff[8];
	buff[0]=ADDRESS_RES;
	buff[1]=Decimal2BCD(date_time->senconds);
	buff[2]=Decimal2BCD(date_time->minutes);
	buff[3]=Decimal2BCD(date_time->hours);
	buff[4]=Decimal2BCD(date_time->day);
	buff[5]=Decimal2BCD(date_time->date);
	buff[6]=Decimal2BCD(date_time->month);
	buff[7]=Decimal2BCD(date_time->year);
	HAL_I2C_Master_Transmit(&hi2c1,ADDRESS_DEVICE, buff, 8,100);
}
void RTC_ReadTime(DataTime *date_time)
{
	uint8_t buff[8];
	uint8_t addr_reg =0;
	HAL_I2C_Master_Transmit(&hi2c1, ADDRESS_DEVICE,&addr_reg,1,100);
	HAL_I2C_Master_Receive(&hi2c1, ADDRESS_DEVICE, buff, 7,100);
	date_time->senconds =BCD2Decimal( buff[0]);
	date_time->minutes =BCD2Decimal( buff[1]);
	date_time->hours =BCD2Decimal( buff[2]);
	date_time->day =BCD2Decimal( buff[3]);
	date_time->date =BCD2Decimal( buff[4]);
	date_time->month =BCD2Decimal( buff[5]);
	date_time->year =BCD2Decimal( buff[6]);
	
}
