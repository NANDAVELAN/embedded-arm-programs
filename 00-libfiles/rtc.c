#include "rtc.h"
#include "lpc17xx.h"

void RTC_Init(void)
{
    LPC_SC->PCONP |=(1<<9); // Enable the power to RTC module 
	/* Disable RTC clock, reset clock, Enable RTC calibration */
	LPC_RTC->CCR = ((1<<SBIT_CTCRST) | (1<<SBIT_CCALEN));
	LPC_RTC->CALIBRATION = 0x00;
    LPC_RTC->CCR = (1<<SBIT_CLKEN); /* Enable the clock for RTC */
}

void RTC_SetDateTime(rtc_t *rtc)
{

     LPC_RTC->SEC   =  rtc->sec;       // Update sec value
	 LPC_RTC->MIN   =  rtc->min;	   // Update min value
     LPC_RTC->HOUR	=  rtc->hour;	   // Update hour value 
	 LPC_RTC->DOW	=  rtc->weekDay;   // Update day value 
	 LPC_RTC->DOM	=  rtc->date;	   // Update date value 
	 LPC_RTC->MONTH =  rtc->month;	   // Update month value
	 LPC_RTC->YEAR  =  rtc->year;	   // Update year value

}







/***************************************************************************************************
                     void RTC_GetDateTime(rtc_t *rtc)
****************************************************************************************************
 * I/P Arguments: rtc_t *: Pointer to structure of type rtc_t. Structure contains hour,min,sec,day,date,month and year 
 * Return value    : none

 * description  :This function is used to get the Time(hh,mm,ss) And Date from  RTC.

	Note: The time read from  will be of hex or decimal, 
	      like 12,39,26 for 12hr,39min and 26sec.	
***************************************************************************************************/
void RTC_GetDateTime(rtc_t *rtc)
{
     rtc->sec     = LPC_RTC->SEC ;	   // Read sec value
	 rtc->min     = LPC_RTC->MIN ;	   // Read min value
     rtc->hour    = LPC_RTC->HOUR;	   // Read hour value 
	 rtc->weekDay = LPC_RTC->DOW;      // Read day value 
	 rtc->date    = LPC_RTC->DOM;	   // Read date value 
	 rtc->month   = LPC_RTC->MONTH;	   // Read month value
	 rtc->year    = LPC_RTC->YEAR;	   // Read year value

}







