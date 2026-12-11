#ifndef _TIMER_H_
#define _TIMER_H

#include "stm32f10x.h"

extern uint16_t Motor_pulse;
extern uint16_t Motor_pulse_Max;

void TIM5_Init(uint16_t arr,uint16_t psc);

#endif _TIMER_H
