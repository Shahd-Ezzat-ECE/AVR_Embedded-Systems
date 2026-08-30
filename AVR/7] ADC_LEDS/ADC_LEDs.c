/*
 * ADC_LEDs_task.c
 *
 * Created: 4/14/2026 2:18:42 AM
 *  Author: Sh
 */ 

#define F_CPU 8000000UL 
#include <avr/io.h>
#include <util/delay.h>
#include "ADC_driver.h"
#include "DIO.h"
#include "LCD.h"
#include "LED.h"
int main(void)
{
	LCD_vInit();
	ADC_vinit();
	 DIO_vsetPINDir('D',0,1);
	  DIO_vsetPINDir('D',1,1);
	   DIO_vsetPINDir('D',2,1);
	  
	    LCD_vSend_string("temp: ");
    while(1)
    {
		 LCD_movecursor(1,6);
		unsigned short  read_val = ADC_u16Read();
		 unsigned short  temp =(read_val * 0.25);
		  
		  LCD_vSend_char((temp/10)+48);
		  LCD_vSend_char((temp%10)+48);
		  LCD_vSend_char(0xDF);
		  LCD_vSend_char(0x43);
		 
 
      if (temp <= 20)  
	  {
		  
	     LED_vTurnOn('D',0);
		 LED_vTurnOff('D',1);
		 LED_vTurnOff('D',2);
	  }		 
	  else if (temp > 20 && temp <= 50)
	     {
		   LED_vTurnOn('D',1);
		   LED_vTurnOff('D',0);
		   LED_vTurnOff('D',2);
	     }
	  
	  else { 
	        LED_vTurnOn('D',2);
			LED_vTurnOff('D',0);
			LED_vTurnOff('D',1);	
    }
	_delay_ms(200);
}}