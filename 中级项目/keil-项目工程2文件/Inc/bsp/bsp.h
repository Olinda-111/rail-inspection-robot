#ifndef __BSP_H_
#define __BSP_H_

#include "motor.h"
#include "timer.h"
#include "gpio.h"
#include "delay.h"
#include "usart.h"
#include "oled.h"
#include "485.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

typedef struct 
{
	uint16_t DIST;
	uint16_t TEMP;
}DATA;

#define USART_RX_LEN 256
extern uint8_t USART3_Count ;
extern uint8_t USART3_Finished ;
extern uint8_t  USART_RXBUFFER[USART_RX_LEN];
extern DATA data1;
extern uint16_t last_dist;
extern uint16_t last_temp;
extern uint8_t STATE;

void TaskStart(void);

#endif
