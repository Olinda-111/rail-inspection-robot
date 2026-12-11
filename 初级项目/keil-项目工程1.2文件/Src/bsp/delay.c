#include "bsp.h" 


void delay_ms(uint16_t time)
{
		uint16_t i;
	while(time--)
	{
		i=12000;
		while(i--);
	}

}
