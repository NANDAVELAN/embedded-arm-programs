#include "LPC17xx.h"
#include "uart.h"
#include "delay.h"

int main() 
{
    char str[50];  
	int len = 0;  
    UART0_Init(9600);
    SystemInit();
	 UART0_Printf("ZIGBEE COMMUNICATION\n\r");
		
    while(1)
    {
       
		len = UART0_RxString(str);
        UART0_Printf("Received String:%s   size=%2d\n\r",str,len);
		DELAY_ms(50);
		
    }
    
}