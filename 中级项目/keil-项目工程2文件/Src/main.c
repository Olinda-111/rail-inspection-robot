#include "bsp.h"                // Device header


int main(void)
{
	SystemInit();
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);     //初始化中断优先级分组
	gpio_init();            //GPIO初始化
	usart_init(115200);     //USART初始化  
	USART1_Init(9600);      //485串口初始化
	OLED_Init();            
	OLED_Clear();	
	Motor_Init();           //电机初始化
	
	TaskStart();

	while(1){ }
}
