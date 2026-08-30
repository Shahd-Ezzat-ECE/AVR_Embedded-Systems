/*
 * LCD_Task.c
 * Created: 3/10/2026 4:46:41 PM
 /*
 * Author: SHAHD
 */ 

#define F_CPU 8000000UL
#include <util/delay.h>
#include "LCD.h"
int main(void)
{
 unsigned char heart[8] = {
  0b00000,
  0b01010,  
  0b11111,
  0b11111,
  0b11111,
  0b01110,
  0b00100,  
  0b00000
 };
 LCD_vInit();
 LCD_vSend_cmd(0x40); // ??? ?????? ?????? ??????? CGRAM
 for(int i=0; i<8; i++)
 {
  LCD_vSend_char(heart[i]);
 }
 LCD_vSend_cmd(0x80);  
 LCD_vSend_string("IBRAHIM "); 
 LCD_vSend_char(0); 
 while (1)
 {
     
 }
}