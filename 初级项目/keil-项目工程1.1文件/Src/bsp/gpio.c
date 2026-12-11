#include "bsp.h"

uint8_t trigger = 0;
uint8_t STATE = 0;

void gpio_rcc()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOE | RCC_APB2Periph_GPIOC,ENABLE);
	//EXTI要用AFIO的复用功能
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO , ENABLE);
	
}


//RIGHT -- PC13   LEFT -- PC14   ENA --  PB11   DIR -- PE12
void gpio_config()
{
		//LED1-PE3  LED2-PE4
	GPIO_InitTypeDef GPIO_Initstrcture;
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE,&GPIO_Initstrcture);
	
	GPIO_InitTypeDef gpio_structure;
	gpio_structure.GPIO_Mode = GPIO_Mode_IPU;
	gpio_structure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14;
	gpio_structure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC , &gpio_structure);
	
	gpio_structure.GPIO_Mode = GPIO_Mode_Out_PP;
	gpio_structure.GPIO_Pin = GPIO_Pin_11;
	gpio_structure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB , &gpio_structure);
	
	gpio_structure.GPIO_Mode = GPIO_Mode_Out_PP;
	gpio_structure.GPIO_Pin = GPIO_Pin_12;
	gpio_structure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE , &gpio_structure);

	GPIO_SetBits(GPIOE,GPIO_Pin_3);			
	GPIO_SetBits(GPIOE,GPIO_Pin_4);

}

void gpio_init()
{
	gpio_rcc();
	gpio_config();
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource13);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource14);

	EXTI_InitTypeDef exti_initstr;
	NVIC_InitTypeDef nvic_initstr;

	exti_initstr.EXTI_Line = EXTI_Line13 | EXTI_Line14;
	exti_initstr.EXTI_LineCmd = ENABLE;
	exti_initstr.EXTI_Mode = EXTI_Mode_Interrupt;
	exti_initstr.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&exti_initstr);
	
	nvic_initstr.NVIC_IRQChannel = EXTI15_10_IRQn;
	nvic_initstr.NVIC_IRQChannelCmd = ENABLE ;
	nvic_initstr.NVIC_IRQChannelPreemptionPriority = 0;
	nvic_initstr.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&nvic_initstr);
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
