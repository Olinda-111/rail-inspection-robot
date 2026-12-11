#ifndef __MOTOR_H_
#define __MOTOR_H_

#include "stm32f10x.h"
#define MAX_Speed  3000
#define MIN_Speed  100
#define INIT_Speed  1000
#define PSC 9
#define TIM_AFTER_PRESCALER_FRENQ 7200000
#define MOTOR_EN() GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)ENA)

typedef enum {
	FORWARD =0,
	BACKWARD
}Motor_Dir_e;

typedef enum {
	ENA = 0,
	DIS
}Motor_ENA_e;

typedef struct 
{
	Motor_Dir_e Dir;
	Motor_ENA_e EN;
}Motor;

void Motor_Init(void);
void Motor_Dir_Change(Motor_Dir_e dir);
void Motor_Speed_Change(uint16_t speed);
void Motor_Stop(void);
void Motor_StateCheck(void);
void Motor_Start(void);
void Motor_SpeedUp(void);
void Motor_SpeedDown(void);

#endif
