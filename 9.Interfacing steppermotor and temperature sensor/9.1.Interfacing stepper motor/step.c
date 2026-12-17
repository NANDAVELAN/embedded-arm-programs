#include<lpc17xx.h>
#include "gpio.h"
#define SWITCH1 P1_26
#define SWITCH2 P1_27
#define pin1 20
#define pin2 21
#define pin3 22
#define pin4 23
#define control LPC_GPIO1->FIOPIN 

void cmotor1()
{
	control |=(1<<pin1);
	control |=(1<<pin2);
	control &=~(1<<pin3);
	control &=~(1<<pin4);

}
void cmotor2()
{
	control &=~(1<<pin1);
	control |=(1<<pin2);
	control |=(1<<pin3);
	control &=~(1<<pin4);

}
void cmotor3()
{
	control &=~(1<<pin1);
	control &=~(1<<pin2);
	control |=(1<<pin3);
	control |=(1<<pin4);

}

void cmotor4()
{
	control |=(1<<pin1);
	control &=~(1<<pin2);
	control &=~(1<<pin3);
	control |=(1<<pin4);

}



void delay_ms(unsigned int ms)
{
    unsigned int i,j;

    for(i=0;i<ms;i++)
        for(j=0;j<20000;j++);
} 
int main() 
{
    SystemInit();                   //Clock and PLL configuration 
	
    LPC_PINCON->PINSEL3 = 0x000000;  //Configure the PORT2 Pins as GPIO;
    LPC_GPIO1->FIODIR =(1<<pin1)|(1<<pin2)|(1<<pin3) | (1<<pin4);  //Configure the PORT1 pins as OUTPUT;
	GPIO_PinDirection(SWITCH1,INPUT);   
	GPIO_PinDirection(SWITCH2,INPUT);
	
    while(1)
    {
	
        while(1)
		{
		 if(!GPIO_PinRead(SWITCH1))
	    {
	       break;
     	}
		cmotor1();	
		delay_ms(50);
		cmotor2();
		   	delay_ms(50);
		cmotor3();
			delay_ms(50);
		cmotor4();
			delay_ms(50);
        }
		while(1)
		{
		    if(!GPIO_PinRead(SWITCH2))
	    {
	      break;
     	}

			cmotor4();
			delay_ms(50);
			cmotor3();
			delay_ms(50);
			cmotor2();
		   	delay_ms(50);
			cmotor1();	
		    delay_ms(50);
		}
    }
}
