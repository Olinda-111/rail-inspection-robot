#ifndef __485_H_
#define __485_H_

#include "stm32f10x.h"

#define GPIO_EN_PIN GPIO_Pin_12
#define GPIO_RX_PIN GPIO_Pin_10
#define GPIO_TX_PIN GPIO_Pin_9

#define GPIO_485_PORT GPIOA
#define usart_485_len 8
#define usart_485_rxlen 7
#define USART1_RS485_RX_EN GPIO_ResetBits(GPIO_485_PORT,GPIO_EN_PIN);
#define USART1_RS485_TX_EN GPIO_SetBits(GPIO_485_PORT,GPIO_EN_PIN);

#define READ 0X03
#define WRITE 0X06

#define RADAR_ADDR 0x12

typedef struct{
	uint8_t xbusy;
	uint8_t xerror;
	uint8_t rx_finish;
	uint8_t usart_rx_buf[usart_485_len];
	
}xUSART_Typedef;

extern xUSART_Typedef xUSART;

void USART1_Init(uint32_t BAUDRATE);
void USART1_485_RW_OPR(uint8_t ADDR,uint8_t CMD,uint16_t REG,uint16_t DATA);
void usart_irqhandler(uint8_t res);
uint16_t get_tempture();
uint16_t get_distance();
void Process_data();

#endif
