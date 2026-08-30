/*
 * safe.c  
 * Author: SH
 */ 
#define F_CPU 8000000UL 
#include <avr/io.h>
#include <util/delay.h>
#include "DIO.h"
#include "LCD.h"
#include "keypad_driver.h"
#include "EEPROM_driver.h"
#include "safe.h"
 
unsigned char user_pass[4];
	
	
int main(void)
{
	unsigned char key = 0xFF;//???? ??? ????
	unsigned char password_count = 0;// ?? ???? ???? ????
	unsigned char flag;
	unsigned char trials =0 ;		
	LCD_vInit();
	keypad_vInit();
	 EEPROM_write(0x00, '2');
	 EEPROM_write(0x01, '0');
	 EEPROM_write(0x02, '2');
	 EEPROM_write(0x03, '6');
	LCD_vSend_string("Enter password:");//??? ???? ????? ? ??????
	LCD_movecursor(2,1);//?????? ???? ????? ??? ????????
	DIO_vsetPINDir(LED_PORT, GREEN_PIN, 1); // ????? ???????
	DIO_vsetPINDir(LED_PORT, RED_PIN, 1);   // ????? ??????? 
	  
	  while(trials < 3){
		  password_count =0 ;
	 	  
    while(1)
    {
		key = keypad_u8check_press();//????? ?? ?? ???? ?????
		
		if (key!=0xFF){
			LCD_vSend_char('*');//????? ???? ???????
			user_pass[password_count]=key;
			password_count++;
			_delay_ms(300);
		}
		//???? ??? ???? ??? ???????? ???? ????????
		if (password_count==4){
		    _delay_ms(500);
			LCD_clearscreen();
			LCD_vSend_string(" checking..");
			break;
    }
}
       unsigned char i ;
	   unsigned char flag = 0;
	   
	   for (i=0 ;i<4 ;i ++)
	   {
	   if (user_pass[i] !=EEPROM_read(0x00 + i))
	   {
		   flag = 1;
		   break;
	   }
	   }       
		if (flag == 0){
			
			LCD_clearscreen();
			LCD_vSend_string("safe opened");
			DIO_write('C', 0, 1); 
			DIO_write('C', 1, 0);
			break; 
			} 

				else {
					LCD_clearscreen();
					LCD_vSend_string("Wrong! try again");
					DIO_write('C', 1, 1);
					_delay_ms(1000);
					DIO_write('C', 1, 0); 
					
					trials++; 
					
					if(trials < 3) {
						LCD_clearscreen();
						LCD_vSend_string("Enter password:"); 
						LCD_movecursor(2,1);
					}
				}
			}

			if (trials == 3) {
				LCD_clearscreen();
				LCD_vSend_string("System Locked");
			}

			while(1); 
			return 0;
		}	
		