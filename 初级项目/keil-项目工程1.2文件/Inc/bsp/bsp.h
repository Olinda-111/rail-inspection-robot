#ifndef _BSP_H_
#define _BSP_H

#include "gpio.h"
#include "usart.h" 
#include "delay.h"
#include "timer.h"
#include <stdio.h>
#include "oled.h"
#include "485.h"

/*---------电机-----------*/
#define MOTOR_EN() GPIO_ResetBits(GPIO_EN_PORT,GPIO_EN_PIN); 	//电机使能
#define MOTOR_DIS() GPIO_SetBits(GPIO_EN_PORT,GPIO_EN_PIN); 	//电机失能
#define INIT_SPEED 1000						//初始速度
#define MAX_SPEDD 3500						//最大速度

//电机方向类型
typedef enum
{
	FORWARD = 0,
	BACKWARD,
}Motor_Dir_e;

extern volatile uint8_t trigger;			//限位开关标志位
extern volatile uint8_t STATE;				//电机到达指定点标志位

void Motor_Init();
void Motor_Dir_Change(Motor_Dir_e DIR);
void Motor_Speed_Set(uint16_t speed);
void 	Motor_Start();
void Motor_Stop();
void Motor_StateCheck();

/*--------超声波-----------*/
uint16_t get_distance();
uint16_t get_temperture();
void Process_data();
void Check_dangrous();

#endif _BSP_H
