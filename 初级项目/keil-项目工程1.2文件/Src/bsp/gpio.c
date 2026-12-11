#include "bsp.h"

volatile uint8_t trigger = 1;
volatile uint8_t STATE = 1;

//RIGHT -- PC13   LEFT -- PC14   ENA --  PB11   DIR -- PE12    LED -- PE3 , PE4
void GPIO_INIT()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOE ,ENABLE );
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstrcture;
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14;
  GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstrcture);
	
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4;
  GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE,&GPIO_Initstrcture);
	
	
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_12;
  GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE,&GPIO_Initstrcture);

	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_11;
  GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_Initstrcture);
	
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource13);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource14);


	EXTI_InitTypeDef EXTI_Initstrcture;
	EXTI_Initstrcture.EXTI_Line = EXTI_Line13 | EXTI_Line14;
	EXTI_Initstrcture.EXTI_LineCmd = ENABLE;
	EXTI_Initstrcture.EXTI_Mode = EXTI_Mode_Interrupt; 
	EXTI_Initstrcture.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init (&EXTI_Initstrcture);
	
	NVIC_InitTypeDef NVIC_Initstrcture;
	NVIC_Initstrcture.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_Initstrcture.NVIC_IRQChannelCmd = ENABLE ;
	NVIC_Initstrcture.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_Initstrcture.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_Initstrcture);
	
	LED1_OFF();
	LED2_OFF();
}

void EXTI15_10_IRQHandler()
{
	if(EXTI_GetITStatus(EXTI_Line13) == SET)
	{
		Motor_Stop();
		trigger = 1;
	  STATE = 1;
		EXTI_ClearITPendingBit(EXTI_Line13);
	}
	if(EXTI_GetITStatus(EXTI_Line14) == SET)
	{
		Motor_Stop();
		trigger = 2;
	  STATE = 1;
		EXTI_ClearITPendingBit(EXTI_Line14);
	}

}
