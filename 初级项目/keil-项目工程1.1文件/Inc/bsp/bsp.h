#ifndef _BSP_H_
#define _BSP_H

#include "gpio.h"
#include "usart.h" 
#include "delay.h"
#include "oled.h"
#include "timer.h"
#include <stdio.h>
#include "485.h"


typedef enum
{	
	FORWARD = 0,
	BACKWARD
}Motor_Dir_e;


#define INIT_SPEED 1000
#define MAX_SPEED 3500

extern volatile  uint16_t Motor_pulse;
extern volatile  uint16_t Motor_pulse_max;



void Motor_Init(void);
void Motor_Dir_Change(Motor_Dir_e dir);
void Motor_Speed_set(uint16_t speed);
void Motor_Start(void);
void Motor_Resume_H(void);
void Motor_SpeedDown(void);
void Motor_SpeedUp(void);
void Motor_Stop(void);
void Motor_StateCheck(void);
void oled_showdata(void);
uint16_t get_distance(void);
uint16_t get_temperture(void);

#endif
