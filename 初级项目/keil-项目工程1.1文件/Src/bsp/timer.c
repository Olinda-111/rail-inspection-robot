#include "bsp.h"

volatile uint16_t Motor_pulse = 0;
volatile uint16_t Motor_pulse_max = 0;
extern volatile uint8_t state_5s;

void pwm_gpio_config()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA , ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5 ,ENABLE);
	
	GPIO_InitTypeDef gpio_structure;
	gpio_structure.GPIO_Mode = GPIO_Mode_AF_PP;
	gpio_structure.GPIO_Pin = GPIO_Pin_0;
	gpio_structure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &gpio_structure);
	
}

void pwm_init(uint16_t psc ,uint16_t arr)
{
	pwm_gpio_config();
	
	TIM_TimeBaseInitTypeDef TIM_TimebaseInitstrcture;
	TIM_TimebaseInitstrcture.TIM_Prescaler = psc;
	TIM_TimebaseInitstrcture.TIM_Period = arr;
	TIM_TimebaseInitstrcture.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimebaseInitstrcture.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM5,&TIM_TimebaseInitstrcture);
	
	TIM_OCInitTypeDef TIM_OCInitstrcture;
	TIM_OCStructInit(&TIM_OCInitstrcture);
	TIM_OCInitstrcture.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitstrcture.TIM_Pulse = 0;
	TIM_OCInitstrcture.TIM_OCMode = TIM_OCMode_PWM1; 
	TIM_OC1Init(TIM5,&TIM_OCInitstrcture);
	
	TIM_ITConfig(TIM5 ,TIM_IT_Update ,ENABLE);
	
	NVIC_InitTypeDef nvic_initstr;
	nvic_initstr.NVIC_IRQChannel = TIM5_IRQn;
	nvic_initstr.NVIC_IRQChannelCmd = ENABLE ;
	nvic_initstr.NVIC_IRQChannelPreemptionPriority = 1;
	nvic_initstr.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&nvic_initstr);
	

	TIM_OC1PreloadConfig(TIM5, TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(TIM5,ENABLE);
	
	TIM_Cmd(TIM5,DISABLE);

}

void TIM5_IRQHandler()
{
	if(TIM_GetITStatus(TIM5 ,TIM_IT_Update) != RESET)
	{
		Motor_pulse++;
		if(Motor_pulse >= Motor_pulse_max && Motor_pulse_max > 0)
		{
			Motor_Stop();
			Motor_pulse = 0;
		}
		
		TIM_ClearITPendingBit(TIM5,TIM_IT_Update);
	}


}


