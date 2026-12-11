#include "bsp.h"

uint8_t STATE = 0 ;

void GPIO_RCC_Config(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE ,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	
}

void GPIO_Config()
{
	//LED1-PE3  LED2-PE4
	GPIO_InitTypeDef GPIO_Initstrcture;
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE,&GPIO_Initstrcture);
	
	//Left_control-PC13  Right_control-PC14
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstrcture);
	
	//motor_dir
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_DIR_PIN;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIO_DIR_PORT,&GPIO_Initstrcture);
	
	//motor_en
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_EN_PIN;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIO_EN_PORT,&GPIO_Initstrcture);
	
	GPIO_SetBits(GPIOE,GPIO_Pin_3);
	GPIO_SetBits(GPIOE,GPIO_Pin_4);
	
}

void gpio_init()
{
	GPIO_RCC_Config();
	GPIO_Config();
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource13);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource14);
	
	EXTI_InitTypeDef EXTI_Initstrcture;
	EXTI_Initstrcture.EXTI_Line = EXTI_Line13 ;
	EXTI_Initstrcture.EXTI_LineCmd = ENABLE;
	EXTI_Initstrcture.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_Initstrcture.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_Initstrcture);
	
	EXTI_Initstrcture.EXTI_Line = EXTI_Line14 ;
	EXTI_Initstrcture.EXTI_LineCmd = ENABLE;
	EXTI_Initstrcture.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_Initstrcture.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_Initstrcture);
	
	NVIC_InitTypeDef NVIC_Initstrcture;
	NVIC_Initstrcture.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_Initstrcture.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Initstrcture.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_Initstrcture.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_Initstrcture);
}

void EXTI15_10_IRQHandler()
{
	//碰到限位开关立刻停止
	if(EXTI_GetITStatus(EXTI_Line13)==SET ){
		TIM_Cmd(TIM5,DISABLE);
		STATE = 1;
		EXTI_ClearITPendingBit(EXTI_Line13);
	}
	if(EXTI_GetITStatus(EXTI_Line14)==SET){
		TIM_Cmd (TIM5,DISABLE);
		STATE	 = 1;
		EXTI_ClearITPendingBit(EXTI_Line14);
	}
}

//LED灯函数
void LED1_ON()
{
	GPIO_ResetBits(GPIOE,GPIO_Pin_3);
}

void LED2_ON()
{
	GPIO_ResetBits(GPIOE,GPIO_Pin_4);
}

void LED1_OFF()
{
	GPIO_SetBits(GPIOE,GPIO_Pin_3);
}

void LED2_OFF()
{
	GPIO_SetBits(GPIOE,GPIO_Pin_4);
}
