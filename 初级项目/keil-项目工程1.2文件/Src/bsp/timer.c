#include "bsp.h"

//电机脉冲和最大脉冲数
uint16_t Motor_pulse = 0;
uint16_t Motor_pulse_Max = 2678;

void pwm_gpio_init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA ,ENABLE );
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5,ENABLE );
	
	GPIO_InitTypeDef GPIO_Initstrcture;
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_0;
  GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstrcture);

}

void TIM5_Init(uint16_t arr,uint16_t psc)
{
	pwm_gpio_init();
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstrcture;
	TIM_TimeBaseInitstrcture.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitstrcture.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitstrcture.TIM_Period = arr;
	TIM_TimeBaseInitstrcture.TIM_Prescaler = psc;
	TIM_TimeBaseInit(TIM5,&TIM_TimeBaseInitstrcture);
	
	NVIC_InitTypeDef NVIC_Initstrcture;
	NVIC_Initstrcture.NVIC_IRQChannel = TIM5_IRQn;
	NVIC_Initstrcture.NVIC_IRQChannelCmd = ENABLE ;
	NVIC_Initstrcture.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_Initstrcture.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_Initstrcture);

	TIM_OCInitTypeDef TIM_OCInitstrcture;
	TIM_OCStructInit(&TIM_OCInitstrcture);
	TIM_OCInitstrcture.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitstrcture.TIM_Pulse = 0;
	TIM_OCInitstrcture.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OC1Init(TIM5,&TIM_OCInitstrcture);
	
	TIM_ITConfig(TIM5,TIM_IT_Update,ENABLE);

	TIM_ARRPreloadConfig(TIM5,ENABLE);
	TIM_OC1PreloadConfig(TIM5,TIM_OCPreload_Enable);
	
	TIM_Cmd(TIM5 ,DISABLE);

}

void TIM5_IRQHandler()
{
	if(TIM_GetITStatus(TIM5,TIM_IT_Update) != RESET){
			Motor_pulse ++;
		if(Motor_pulse >= Motor_pulse_Max)
		{
			trigger = 3;
			STATE = 1;
		}
	}
	
	TIM_ClearITPendingBit(TIM5,TIM_IT_Update);
}

