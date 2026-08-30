//SH

#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "seven_seg_bcd.h"
#include "DIO.h"

int main(void)
{
	// 1. ????? ????????
	seven_seg_init('C');
	seven_seg_init('D');
	
	// 2. ????? ??????? (PA0 ?????? ?????? ? PA1 ?????? ???????)
	DIO_vsetPINDir('A', 0, 0);
	DIO_vsetPINDir('A', 1, 0);

	unsigned char count1 = 0;  
	unsigned char count2 = 0;  
	while (1)
	{
		seven_seg_write('C', count1);
		seven_seg_write('D', count2);

		 
		if (DIO_u8read('A', 0) == 0)
		{
			_delay_ms(50); 
			if (DIO_u8read('A', 0) == 0) 
			{
				count1++;
				if (count1 > 9) count1 = 0;
				
			 
				while(DIO_u8read('A', 0) == 0);
			}
		}

		 
		if (DIO_u8read('A', 1) == 0)
		{
			_delay_ms(50);
			if (DIO_u8read('A', 1) == 0)
			{
				count2++;
				if (count2 > 9) count2 = 0;
				
				while(DIO_u8read('A', 1) == 0);
			}
		}
	}