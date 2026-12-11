#ifndef __TIMER_H_
#define __TIMER_H_

#include "stm32f10x.h"

void TIM_RCC_Config(void);
void TIM_GPIO_Config(void);
void TIM_PWM_Init(uint16_t arr,uint16_t psc);

#endif
