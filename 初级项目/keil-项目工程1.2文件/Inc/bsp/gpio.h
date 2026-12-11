#ifndef _GPIO_H_
#define _GPIO_H

#include "stm32f10x.h"

//led灯
#define GPIO_LED_PORT GPIOE
#define GPIO_LED1_PIN GPIO_Pin_3
#define GPIO_LED2_PIN GPIO_Pin_4

//电机使能引脚
#define GPIO_EN_PORT GPIOB
#define GPIO_EN_PIN GPIO_Pin_11

//方向引脚
#define GPIO_DIR_PORT GPIOE
#define GPIO_DIR_PIN GPIO_Pin_12

#define LED1_ON()		GPIO_ResetBits(GPIO_LED_PORT,GPIO_LED1_PIN)
#define LED2_ON()		GPIO_ResetBits(GPIO_LED_PORT,GPIO_LED2_PIN)
#define LED1_OFF()	GPIO_SetBits(GPIO_LED_PORT,GPIO_LED1_PIN)
#define LED2_OFF()	GPIO_SetBits(GPIO_LED_PORT,GPIO_LED2_PIN)

void GPIO_INIT(void);

#endif _GPIO_H
