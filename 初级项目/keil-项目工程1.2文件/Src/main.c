#include "bsp.h"                // Device header  			

uint16_t dist = 0;
uint16_t temp = 0;

int main()
{
	SystemInit();
	GPIO_INIT();
	USART3_init(115200);
	USART1_Init(9600);
	OLED_Init();
	OLED_Clear();
	Motor_Init();
	
	while(1)
	{
		//Çå¿ÕÏÔÊ¾µÆ×´Ì¬
		LED1_OFF();
		LED2_OFF();
		
	 	Motor_StateCheck();
		Check_dangrous();
		
	}
}
