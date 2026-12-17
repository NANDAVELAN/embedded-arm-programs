#include<LPC17xx.h>
#include "uart.h"
#include "lcd.h"
#include "gpio.h"
#include "eeprom.h"
#include "delay.h"
#define SWITCH1 P1_26
#define SWITCH2 P1_27
#define SWITCH3 P1_28


/* start the main program */
int main() 
{
    uint8_t eeprom_address = 0x00, write_str[] = "EEPROM Memory";
    uint8_t read_str[50];
	LCD_SetUp(P1_18,P1_19,P1_20,P_NC,P_NC,P_NC,P_NC,P1_21,P1_22,P1_23,P1_24); 
    LCD_Init(2,16);
	EEPROM_Init(AT24C08,P0_0,P0_1);
   	
	 LCD_CmdWrite(0x80);
   	 LCD_String("EEPROM DEMO");
	

    while (1)
	{
	  if(!GPIO_PinRead(SWITCH1))
	   {
	   	  LCD_CmdWrite(0x01);
		  LCD_CmdWrite(0x80);
		  LCD_String("DATA SEND");
		  LCD_CmdWrite(0xC0);
		 LCD_String(write_str);
		 EEPROM_WriteString(eeprom_address, write_str);          // Write the string at memoryLocation   0x00
		 
	   }
	   else if(!GPIO_PinRead(SWITCH2))
	   {
	   	 LCD_CmdWrite(0x01);
		 LCD_CmdWrite(0x80);
		 LCD_String("DATA RECEIVE");
		 EEPROM_ReadString(eeprom_address, read_str);
		 LCD_CmdWrite(0xC0);            // Read the string from memoryLocation 0x00
         LCD_String(read_str);   //Print the message on UART
		 

	   }
	   else if(!GPIO_PinRead(SWITCH3))
	   {
	   	main();
	    break;
	   }

	}
}