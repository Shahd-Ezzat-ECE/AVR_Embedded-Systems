// SH

#include "LED.h"
#include "button.h"
#include <avr/io.h>
#define F_CPU 8000000UL
#include <util/delay.h>

int main(void)
{
	LED_vInit('A', 0);
	LED_vInit('A', 1);
	LED_vInit('A', 2);

	button_vInit('C', 0);
	button_vInit('C', 1);
	button_vInit('C', 2);

	while (1)
	{
	if (button_u8read('C', 0) ==0)  
	{
		LED_vTurnOn('A', 0);   
	}
	else
	{
		LED_vTurnOff('A', 0);   
	}
	if (button_u8read('C', 1) ==0)  
	{
		LED_vTurnOn('A', 1);   
	}
	else
	{
		LED_vTurnOff('A', 1);  
	}
	if (button_u8read('C',2) == 0) 
	{
		LED_vTurnOn('A', 2);   
	}
	else
	{
		LED_vTurnOff('A',2);   
	} 
 }
}