#ifndef _USART_H_
#define _USART_H

#include "stm32f10x.h"
#include "stdio.h"


#define USART3_BUFFER_LEN 128


void USART3_Init(uint32_t baudrate);
int fputc(int ch, FILE *file);

#endif 
