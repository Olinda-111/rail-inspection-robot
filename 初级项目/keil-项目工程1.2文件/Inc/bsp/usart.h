#ifndef _USART_H_
#define _USART_H

#include "stm32f10x.h"
#include "stdio.h"

void USART3_init(uint32_t baudate);
int fputc(int ch,FILE *file);

#endif _USART_H
