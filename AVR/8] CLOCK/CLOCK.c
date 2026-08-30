//SH


#define F_CPU 8000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "std_macros.h"
#include "seven segment.h"
#include "DIO.h"
#include "LCD.h"
#include "LCD_config.h"
#include "keypad_driver.h"
#include "timer.h"

unsigned char hours_count=0,min_count=0,sec_count=0;
unsigned char first_num,second_num ,val;
int main(void)
{
	LCD_vInit();
	keypad_vInit();
	seven_seg_vinit('B');
	DDRC = 0xFF;
	SET_BIT(DDRB,0);
	SET_BIT(DDRB,1);
	SET_BIT(DDRB,2);
	SET_BIT(DDRB,3);
	SET_BIT(DDRB,4);
	SET_BIT(DDRB,5);
	LCD_vSend_string(" press 1 to ");
	
	LCD_movecursor(2,1);
	LCD_vSend_string(" set clock ");
	
	timer2_overflow_init_interrupt();
	
    while(1)
    {
        val = keypad_u8check_press();
		
		if (val != NOTPRESSED)
		
		{
			if (val =='1')
			{
				LCD_clearscreen();
			
				LCD_vSend_string("hours=--");
				LCD_movecursor(1,7);
				_delay_ms(500);
				do
				{
					first_num=keypad_u8check_press();
					
				} 
				while (first_num==NOTPRESSED);
				LCD_vSend_char(first_num);
				_delay_ms(300);
				
				do
				{
					second_num=keypad_u8check_press();
					
				} 
				while (second_num==NOTPRESSED);
				LCD_vSend_char(second_num);
				_delay_ms(300);
				
				hours_count=(second_num-48)+10*(first_num-48);
				
					LCD_clearscreen();
					
					LCD_vSend_string(" minutes=--");
					LCD_movecursor(1,10);
					do
					{
						first_num =keypad_u8check_press();
						
					} while (first_num==NOTPRESSED);
					LCD_vSend_char(first_num);
					_delay_ms(300);
					
					do
					{
						second_num=keypad_u8check_press();
						
					} while (second_num==NOTPRESSED);
					LCD_vSend_char(second_num);
					_delay_ms(300);
					
					min_count=(second_num-48)+10*(first_num-48);
					
					LCD_clearscreen();
					
					LCD_vSend_string(" seconds=--");
					LCD_movecursor(1,10);
					
					do
					{
						first_num =keypad_u8check_press();
						
					} while (first_num==NOTPRESSED);
					LCD_vSend_char(first_num);
					_delay_ms(300);
					
					do
					{
						second_num =keypad_u8check_press();
						
					} 
					while (second_num==NOTPRESSED);
					LCD_vSend_char(second_num);
					_delay_ms(300);
					
					sec_count=(second_num-48)+10*(first_num-48);
					
					LCD_clearscreen();
					LCD_vSend_string("press 1 to");
					LCD_movecursor(2,1);
					LCD_vSend_string("set clock");
		} 
		else
		{
			LCD_clearscreen();
			
			LCD_vSend_string("choose 1 only");
			_delay_ms(1000);
			
			LCD_clearscreen();
			LCD_vSend_string("press 1 to");
			LCD_movecursor(2,1);
			LCD_vSend_string("set clock");
		}
    }
	    
		SET_BIT(PORTC,1);
		SET_BIT(PORTC,2);
		SET_BIT(PORTC,3);
		SET_BIT(PORTC,4);
		SET_BIT(PORTC,5);
		CLR_BIT(PORTC,0);
		seven_seg_write('B',hours_count%10);
		_delay_ms(5);
		
		SET_BIT(PORTC,0);
		SET_BIT(PORTC,2);
		SET_BIT(PORTC,3);
		SET_BIT(PORTC,4);
		SET_BIT(PORTC,5);
		CLR_BIT(PORTC,1);
		seven_seg_write('B',hours_count/10);
		_delay_ms(5);
		
		SET_BIT(PORTC,1);
		SET_BIT(PORTC,0);
		SET_BIT(PORTC,3);
		SET_BIT(PORTC,4);
		SET_BIT(PORTC,5);
		CLR_BIT(PORTC,2);
		seven_seg_write('B',min_count%10);
		_delay_ms(5);
		
		SET_BIT(PORTC,1);
		SET_BIT(PORTC,2);
		SET_BIT(PORTC,0);
		SET_BIT(PORTC,4);
		SET_BIT(PORTC,5);
		CLR_BIT(PORTC,3);
		seven_seg_write('B',min_count/10);
		_delay_ms(5);
		
	SET_BIT(PORTC,1);
	SET_BIT(PORTC,2);
	SET_BIT(PORTC,3);
	SET_BIT(PORTC,0);
	SET_BIT(PORTC,5);
	CLR_BIT(PORTC,4);
		seven_seg_write('B',sec_count%10);
		_delay_ms(5);
		
		  	SET_BIT(PORTC,1);
		  	SET_BIT(PORTC,2);
		  	SET_BIT(PORTC,3);
		  	SET_BIT(PORTC,4);
		  	SET_BIT(PORTC,0);
		  	CLR_BIT(PORTC,5);
		  		seven_seg_write('B',sec_count/10);
		  		_delay_ms(5);
				  
				  if (sec_count==60)
				  {
					  sec_count=0;
					  min_count++;
				  }
				  
				  if (min_count==60)
				  {
					  min_count =0;
					  hours_count ++;
				  }
				  
				  if (hours_count ==24)
				  {
					  hours_count=0;
				  }
			  }
}
ISR(TIMER2_OVF_vect)
{
	sec_count++;
	
}

