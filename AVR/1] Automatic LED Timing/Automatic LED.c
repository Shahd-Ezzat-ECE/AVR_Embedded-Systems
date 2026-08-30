//SH

#include "MCL/DIO/DIO.h"  
#include "MCL/DIO/std_macros.h"         
#define F_CPU 8000000UL    
#include <util/delay.h>   

int main(void)
{
	 DIO_vsetPINDir('A', 0, 1);
	 DIO_vsetPINDir('A', 1, 1); 
	 DIO_vsetPINDir('A', 2, 1); 

	while (1)
	{
		 
		
		 DIO_write('A', 0, 1);  
		 DIO_write('A', 1, 1);  
		 DIO_write('A', 2, 1);  
		 
		_delay_ms(200);
		
		 DIO_write('A', 0, 0); 
		 DIO_write('A', 1, 0); 
		 DIO_write('A', 2, 0);
		 
		 _delay_ms(200);
	}
}