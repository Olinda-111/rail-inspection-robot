#include "bsp.h"

//电机脉冲和最大脉冲数
uint16_t Motor_pulse = 0;
uint16_t Motor_pulse_Max = 2678;

//开启时钟
void TIM_RCC_Config()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
}

//配置PWM_GPIO
void TIM_GPIO_Config()
{
	GPIO_InitTypeDef GPIO_Initstrcture;
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_0;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstrcture);
}

//配置定时器pwm
void TIM_PWM_Init(uint16_t arr,uint16_t psc)
{
	TIM_RCC_Config();
	TIM_GPIO_Config();
	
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
	TIM_OC1PreloadConfig(TIM5,ENABLE);
	TIM_ARRPreloadConfig(TIM5,ENABLE);
	TIM_Cmd(TIM5,DISABLE);

}
