#include <LPC17xx.h>
#include "lcd.h"
#include "delay.h"     
#include "gpio.h"
#define SBIT_BURST      16u
#define SBIT_START      24u
#define SBIT_PDN        21u
#define SBIT_EDGE       27u 
#define SBIT_DONE       31u
#define SBIT_RESULT     4u
#define SBIT_CLCKDIV    8u

unsigned char key(void);

int main() 
{
 	uint16_t adc_result,d0,d1,d2,d3,d;
    SystemInit();
	
 	 
	LCD_SetUp(P1_18,P1_19,P1_20,P_NC,P_NC,P_NC,P_NC,P1_21,P1_22,P1_23,P1_24); 
    LCD_Init(2,16);
	LCD_CmdWrite(0x80+1);
	LCD_String("**ADC VALUE**");
	  
    LPC_SC->PCONP |= (1 << 12);                            /* Enable CLOCK for internal ADC controller */

    LPC_ADC->ADCR = ((1<<SBIT_PDN) | (10<<SBIT_CLCKDIV));  /*Set the clock and Power ON ADC module */

    LPC_PINCON->PINSEL1|= 0x01<<14;      	                 /* Select the P0_23 AD0[0] for ADC function */
   	

  
    while (1) 
    {
       LPC_ADC->ADCR  |= 0x01;                                /* Select Channel 0 by setting 0th bit of ADCR */
        DELAY_us(10);                                          /* allow the channel voltage to stabilize*/
         
        util_BitSet(LPC_ADC->ADCR,SBIT_START);                 /*Start ADC conversion*/
        
        while(util_GetBitStatus(LPC_ADC->ADGDR,SBIT_DONE)==0); /* wait till conversion completes */
        
        adc_result = (LPC_ADC->ADGDR >> SBIT_RESULT) & 0xfff;  /*Read the 12bit adc result*/
		
    	d0=adc_result/1000;
		d=adc_result%1000;
		d1=d/100;
		d=d%100;
		d2=d/10;
		d3=d%10;
		LCD_CmdWrite(0xC0+1);
		LCD_CmdWrite(0x06);
      
	     LCD_Data(d0+48);
	     LCD_Data(d1+48);
		 LCD_Data(d2+48);
		 LCD_Data(d3+48);

		 		                                          
                                         
                         
	   
    }    
}

																		     