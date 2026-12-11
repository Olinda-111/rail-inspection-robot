#include "bsp.h"                // Device header  			


uint16_t dist = 0;
uint16_t temp = 0;
volatile uint8_t count = 0;//计数变量
extern uint8_t usart_rx_finish;
extern uint8_t usart3_count;
extern uint8_t usart3_buffer[USART3_BUFFER_LEN];

int main()
{
	SystemInit();
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	gpio_init(); 			 	  //gpio初始化
	USART3_Init(115200);  //串口初始化
	USART1_Init(9600);	  //485初始化
	OLED_Init();					//oled初始化
	OLED_Clear();

	Motor_Init();					//电机初始化启动

	
	
	while(1)
	{
		Motor_StateCheck();	//电机状态检测
		
		if(count == 0)			//每五秒接收数据并打印
		{
			dist = get_distance();
			temp = get_temperture();
			printf("dist = %d \r\n",dist);
			printf("temp = %d \r\n",temp);
			
		}
			

		if(usart_rx_finish == 1)			//串口接收指令
		{
			usart_rx_finish = 0;
			if(strcmp("STOP",usart3_buffer) == 0)
			{
				Motor_Stop();
			}
			if(strcmp("SPEEDUP",usart3_buffer) == 0)
			{
				Motor_SpeedUp();
			}
			if(strcmp("SPEEDDOWN",usart3_buffer) == 0)
			{
				Motor_SpeedDown();
			}
			if(strcmp("FORWARD",usart3_buffer) == 0)
			{
				Motor_pulse = 0;
				Motor_pulse_max = 0;
				Motor_Dir_Change(FORWARD);
				Motor_Resume_H();
			}
			if(strcmp("BACKWARD",usart3_buffer) == 0)
			{
				Motor_pulse = 0;
				Motor_pulse_max = 0;
				Motor_Dir_Change(BACKWARD);
				Motor_Resume_H();
			}
			
			//清空缓冲区
			memset(usart3_buffer,0,USART3_BUFFER_LEN);
			DMA_SetCurrDataCounter(DMA1_Channel3,USART3_BUFFER_LEN);
			usart3_count = 0;
			DMA_Cmd(DMA1_Channel3,ENABLE);
		
		}
		delay_ms (800);
		
		count++;
		if(count >= 5)
		{
			count %= 5; 
		}
	}
}
