/*
 * calculator.c
 *  Author: Sh
 */ 

#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "std_macros.h"
#include "keypad_driver.h"
#include "LCD.h"
int main(void)
{
	LCD_vInit();
	keypad_vInit();
	  unsigned char num1=0 , num2=0;
	   int result=0;
	    unsigned char state=0;
	    unsigned char op=0;
while (1)
{
	unsigned char key;
	key = keypad_u8check_press(); 

	if (key != 0xFF) 
	{
		if (key >= '0' && key <= '9')
		{
			LCD_vSend_char(key); 
			if (state == 0)
			{
				num1 = (num1 * 10) + (key - '0');
			}
			else
			{
				num2 = (num2 * 10) + (key - '0');
			}
		}

		else if (key == '+'||key == '-'|| key == '*' || key == '/')
		{
			LCD_vSend_char(key);
			op = key;   
			state = 1; 
		}

		else if (key == '=')
		{
			LCD_vSend_char('=');
			if (op == '+')      result = num1 + num2;
			else if (op == '-') result = num1 - num2;
			else if (op == '*') result = num1 * num2;
			else if (op == '/') result = (num2 != 0) ? (num1 / num2) : 0;
			if (result < 0)
			{
				LCD_vSend_char('-');  
				result = result * -1;  
			}
			// --------------------------------------
 
			if (result == 0)
			{
				LCD_vSend_char('0');
			}
			else
			{
				unsigned char hundreds = result / 100;         
				unsigned char tens     = (result / 10) % 10;  
				unsigned char units    = result % 10;        

				if (hundreds > 0)
				{
					LCD_vSend_char(hundreds + '0');
				}
				if (hundreds > 0 || tens > 0)
				{
					LCD_vSend_char(tens + '0');
				}
				LCD_vSend_char(units + '0');
			}
			num1 = 0; num2 = 0; state = 0;
		}

		else if (key == 'A')
		{
			LCD_vInit(); 
			num1 = 0; num2 = 0; state = 0; result = 0;
		}

		_delay_ms(300);
	}
}}