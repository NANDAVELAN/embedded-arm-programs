#include "lpc17xx.h"
#include "pwm.h"
#include "gpio.h"
#include "stdutils.h"


static uint32_t pwmInitDoneFlag_u32 = 0;

/***************************************************************************************************
                        void PWM_Init(uint32_t cycleTime)
 ****************************************************************************************************
 * I/P Arguments   : uint32_t- PWM cycle time(Ton+Toff).
 * Return value    : none

 * description :This function initializes the internal PWM1 module of lpc1768.
                By default the pwm  cycle(Ton+Toff) is set 255 to match the arduino style.
 ***************************************************************************************************/
void PWM_Init(uint32_t cycleTime)
{

    LPC_PWM1->TCR = TCR_RESET;    /* Counter Reset */ 
    LPC_PWM1->PR = 0x0;        /* count frequency:Fpclk */
    LPC_PWM1->MCR = 3;    /* interrupt on PWMMR0, reset on PWMMR0, reset TC if PWM matches */                
    LPC_PWM1->MR0 = cycleTime;        /* set PWM cycle(Ton+Toff) */
    LPC_PWM1->LER = LER0_EN; 
    LPC_PWM1->TCR = TCR_CNT_EN | TCR_PWM_EN;    /* counter enable, PWM enable */
}




/***************************************************************************************************
                         void PWM_SetDutyCycle( uint32_t pin, uint32_t dutyCycle )
 ****************************************************************************************************
 * I/P Arguments: uint32_t: Pin number at which PWM needs to be generated.(PWM_1 - PWM_5).
                  uint32_t : required dutyCycle at the pwm pin.
 * Return value    : none

 * description :This function initializes the internal PWM1 module of lpc1768.
                By default the pwm  cycle(Ton+Toff) is set 255 to match the arduino style.
 ***************************************************************************************************/
void PWM_SetDutyCycle( uint32_t pin, uint32_t dutyCycle )
{  
    uint32_t pinSelect=0;

    if(pwmInitDoneFlag_u32 == 0)
    {
        PWM_Init(PWM_CYCLE);   // Set the PWM_CYCLE to 255 if user has not called the PWM_Init function.
        pwmInitDoneFlag_u32 = 1;
    }  

    pin = pin & PWM_CHANNEL_MASK; /* Ensure only supported channel bits are set */


    while(pin)
    {
        pinSelect = ((~pin)+1) & pin; /* Extract the first bit  from left side */
        pin = pin & (~pinSelect);     /* Clear the Bit after extracting, as it is being processed now*/

        switch(pinSelect)
        {
        case PWM_1:
            GPIO_PinFunction(P2_0,PINSEL_FUNC_1);
            LPC_PWM1->MR1 = dutyCycle;
            LPC_PWM1->LER|= LER1_EN; 

            break;

        case PWM_2:
            GPIO_PinFunction(P2_1,PINSEL_FUNC_1);
            LPC_PWM1->MR2 = dutyCycle;
            LPC_PWM1->LER|= LER2_EN;

            break;

        case PWM_3:
            GPIO_PinFunction(P2_2,PINSEL_FUNC_1);
            LPC_PWM1->MR3 = dutyCycle;
            LPC_PWM1->LER|= LER3_EN; 

            break;

        case PWM_4:
            GPIO_PinFunction(P2_3,PINSEL_FUNC_1);
            LPC_PWM1->MR4 = dutyCycle;
            LPC_PWM1->LER|= LER4_EN; 
            break;

        case PWM_5:
            GPIO_PinFunction(P2_4,PINSEL_FUNC_1);
            LPC_PWM1->MR5 = dutyCycle;
            LPC_PWM1->LER|= LER5_EN; 
            break;

        case PWM_6:
            GPIO_PinFunction(P2_5,PINSEL_FUNC_1);
            LPC_PWM1->MR6 = dutyCycle;
            LPC_PWM1->LER|= LER6_EN; 
            break;

        default :
            break;            
        }
    }
}        




/***************************************************************************************************
                         void PWM_Start(uint32_t pin)
 ****************************************************************************************************
 * I/P Arguments: none.
 * Return value    : none

 * description :This function is used to start the pwm generation..
 ***************************************************************************************************/
void PWM_Start(uint32_t pin)
{
    uint32_t pinSelect=0;   


    if(pwmInitDoneFlag_u32 == 0)
    {
        PWM_Init(PWM_CYCLE);   // Set the PWM_CYCLE to 255 if user has not called the PWM_Init function.
        pwmInitDoneFlag_u32 = 1;
    }  

    pin = pin & PWM_CHANNEL_MASK; /* Ensure only supported channel bits are set */

    while(pin)
    {
        pinSelect = ((~pin)+1) & pin; /* Extract the first bit  from left side */
        pin = pin & (~pinSelect);     /* Clear the Bit after extracting, as it is being processed now*/

        switch(pinSelect)
        {
        case PWM_1:
            LPC_PWM1->PCR |= PWMENA1; 
            break;

        case PWM_2:
            LPC_PWM1->PCR |= PWMENA2;             
            break;

        case PWM_3:
            LPC_PWM1->PCR |= PWMENA3;
            break;

        case PWM_4:
            LPC_PWM1->PCR |= PWMENA4;
            break;

        case PWM_5:
            LPC_PWM1->PCR |= PWMENA5;
            break;

        case PWM_6:
            LPC_PWM1->PCR |= PWMENA6;
            break;

        default :
            break;            
        }
    }   
}




/***************************************************************************************************
                        void PWM_Stop(uint32_t pin)
 ****************************************************************************************************
 * I/P Arguments: none.
 * Return value    : none

 * description :This function is used to stop the pwm generation..
 ***************************************************************************************************/
void PWM_Stop(uint32_t pin)
{
    uint32_t pinSelect=0;   

    pin = pin & PWM_CHANNEL_MASK; /* Ensure only supported channel bits are set */

    while(pin)
    {
        pinSelect = ((~pin)+1) & pin; /* Extract the first bit  from left side */
        pin = pin & (~pinSelect);     /* Clear the Bit after extracting, as it is being processed now*/

        switch(pin)
        {
        case PWM_1:
            LPC_PWM1->PCR &=~PWMENA1;
            break;

        case PWM_2:
            LPC_PWM1->PCR &=~PWMENA2;              
            break;

        case PWM_3:
            LPC_PWM1->PCR &=~PWMENA3;
            break;

        case PWM_4:
            LPC_PWM1->PCR &=~PWMENA4;
            break;

        case PWM_5:
            LPC_PWM1->PCR &=~PWMENA5;
            break;

        case PWM_6:
            LPC_PWM1->PCR &=~PWMENA6;
            break;

        default :
            break;            
        }
    }   
}
