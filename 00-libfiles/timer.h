#ifndef _TIMERS_H_
#define _TIMERS_H_


#include "LPC17xx.h"

/*************************************************************************************************
                         SFR Bits of timers registers							   
**************************************************************************************************/
#define SBIT_PCTIM0  1
#define SBIT_PCTIM1  2
#define SBIT_PCTIM2  22
#define SBIT_PCTIM3  23

#define PCLK_TIMER0  2
#define PCLK_TIMER1  4   
#define PCLK_TIMER3  12 
#define PCLK_TIMER4  14

#define SBIT_MR0I    0
#define SBIT_MR0R    1

#define SBIT_CNTEN   0

/*************************************************************************************************/




/*************************************************************************************************
                         Costants, Structures and Typedefs for timers 							   
**************************************************************************************************/
#define TIMER_0     0
#define TIMER_1     1
#define TIMER_2     2
#define TIMER_3     3
#define TIMER_MAX   4

typedef void (*timerFunPtr)(void);

typedef struct
{
    timerFunPtr userFunction;
    LPC_TIM_TypeDef *TIMx;
    IRQn_Type IrqNumber;
    uint8_t pconBits;
    uint8_t pclkBits;  
}timerConfig_t;

/*************************************************************************************************/




/*************************************************************************************************
                                Function Prototypes 							   
*************************************************************************************************/
void TIMER_Init(uint8_t timerNumber_u8, uint32_t timerIntervalInUs_u32);
void TIMER_Start(uint8_t timerNumber_u8);
void TIMER_Stop(uint8_t timerNumber_u8);
void TIMER_AttachInterrupt(uint8_t timerNumber_u8,timerFunPtr funPtr);
uint32_t TIMER_GetTime(uint8_t timerNumber_u8);
void TIMER_SetTime(uint8_t timerNumber_u8, uint32_t timerIntervalInUs_u32);      
/*************************************************************************************************/


#endif
