# LPC1768 Lab Programs

Embedded C programs for the NXP LPC1768 (ARM Cortex-M3) from my embedded systems lab, built with Keil µVision. Each folder is one experiment and opens as its own Keil project.

The step-by-step write-ups for these experiments are in [Embeded_lab_experiments](https://github.com/NANDAVELAN/Embeded_lab_experiments).

## Experiments

| Folder | What it does |
|---|---|
| [1.1 Interfacing ADC](1.Interfacing%20ADC%20and%20DAC/1.1.Interfacing%20ADC) | Reads the 12-bit ADC on P0.23 by programming its registers directly, and shows the value on a 16×2 LCD |
| [1.2 Interfacing DAC](1.Interfacing%20ADC%20and%20DAC/1.2.Interfacing%20DAC) | Generates a cosine wave on the DAC from a lookup table, stepped by the SysTick interrupt |
| [2 LED and PWM](2.Interfacing%20led%20and%20pwm) | Fades LEDs up and down on four PWM channels |
| [3 RTC and serial port](3.Interfacing%20RTC%20and%20serial%20port) | Sets and reads the real-time clock and prints the time over UART |
| [4 Keypad and LCD](4.Interfacing%20Keypad%20and%20lcd) | Shows which of four keys is pressed on the LCD |
| [6 EEPROM and interrupt](6.Interfacing%20EPROM%20and%20Interrupt) | Writes a string to an AT24C08 I²C EEPROM and reads it back, controlled by switches |
| [7.1 Interrupts on ARM](7.Interrupt%20performance%20characteristics%20of%20ARM%20and%20FPGA/7.1.Interrupt%20performance%20characteristics%20of%20ARM) | Toggles two LEDs from the EINT0 and EINT1 external interrupts |
| [7.2 FPGA](7.Interrupt%20performance%20characteristics%20of%20ARM%20and%20FPGA/7.2.FPGA) | Pin constraints for the FPGA half of the interrupt comparison (switch to LED) |
| [8 Flashing LED](8.Flashing%20led) | Blinks an LED on P1.29 |
| [9.1 Stepper motor](9.Interfacing%20steppermotor%20and%20temperature%20sensor/9.1.Interfacing%20stepper%20motor) | Drives a stepper motor in full steps, with switches for direction |
| [9.2 Temperature sensor](9.Interfacing%20steppermotor%20and%20temperature%20sensor/9.2.Interfacing%20Temperatuer%20sensor) | Reads an analog temperature sensor through the ADC and shows it on the LCD |
| [10 Zigbee](10.Interfacing%20Zigbee) | Receives strings from a Zigbee module over UART and echoes them back |

## Build and flash

1. Open the `.uvproj` file in an experiment's folder with Keil µVision.
2. Build the project (F7).
3. Flash the board with Flash Magic, or with Keil if your board has a debugger.

Keep the folder layout as it is: every project finds the drivers in [`00-libfiles`](00-libfiles) through a relative path.

## Credits

`00-libfiles` holds the driver library that came with the lab kit (GPIO, LCD, UART, ADC, PWM, I²C EEPROM, RTC, USB and more). The `startup_LPC17xx.s` and `system_LPC17xx.c` files are Keil's (© 2009 Keil, an ARM company). Some USB files carry their own GPL notices. Most `main.c` files started from the kit's examples. I wrote or changed the ADC, DAC, PWM and stepper motor programs.
