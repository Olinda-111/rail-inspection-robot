#ifndef _485_H_
#define _485_H

#include "stm32f10x.h"

#define READ 0X03
#define WRITE 0X06
#define RADAR_ADDR 0x12

#define usart_buffer_rx_len 7
#define USART_485_EN_PORT GPIOA
#define USART_485_EN_PIN GPIO_Pin_12

#define USART_485_TX_EN GPIO_SetBits(USART_485_EN_PORT,USART_485_EN_PIN);
#define USART_485_RX_EN GPIO_ResetBits(USART_485_EN_PORT,USART_485_EN_PIN);

typedef struct{
	uint8_t xbusy;
	uint8_t xerror;
	uint8_t rx_finished;
	uint8_t usart1_rx_buffer[8];
}xUSART_InitTypedef;

void usart_485_rw_opr(uint8_t addr,uint8_t cmd,uint16_t reg,uint16_t data);
void USART1_Init(uint32_t baudrate);

#endif _485_H
