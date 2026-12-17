#ifndef _SYSTICK_TIMERS_H_
#define _SYSTICK_TIMERS_H_


#include "LPC17xx.h"
#include "stdutils.h"

/*************************************************************************************************
                             SysTick SFR's and its bits                               
**************************************************************************************************/
#define SBIT_ENABLE     0
#define SBIT_TICKINT    1
#define SBIT_CLKSOURCE  2

      /* Systick Register address, refer datasheet for more info */
#define STCTRL      (*( ( volatile unsigned long *) 0xE000E010 ))
#define STRELOAD    (*( ( volatile unsigned long *) 0xE000E014 ))
#define STCURR      (*( ( volatile unsigned long *) 0xE000E018 ))

/* 100000000Mhz * 1us = 100 */
#define COUNT_PER_US  100

/* 100000000Mhz * 1ms = 1000000 - 1 */
#define COUNT_PER_MS  99999

typedef void (*sysTickCallBackFunPtr)(void);
/*************************************************************************************************/





/*************************************************************************************************
                                Function Prototypes                                
*************************************************************************************************/
void SysTick_Init(void);
void SysTick_Start(void);
void SysTick_Stop(void);
void SysTick_AttachInterrupt(sysTickCallBackFunPtr funPtr);
uint32_t SysTick_GetMsTime(void);
uint32_t SysTick_GetUsTime(void);     
/*************************************************************************************************/


#endif
