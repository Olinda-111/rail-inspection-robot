#include "bsp.h"

//TX--PC10  RX--PC11
void USART3_GPIO_INIT()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO ,ENABLE );
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	
	GPIO_PinRemapConfig(GPIO_PartialRemap_USART3,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstrcture;
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_11;
  GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstrcture);
	
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_10;
  GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstrcture);
}

void USART3_init(uint32_t baudate)
{
	USART3_GPIO_INIT();
	
	USART_InitTypeDef USART3_Initstrcture;
  USART3_Initstrcture.USART_BaudRate = baudate ;
	USART3_Initstrcture.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART3_Initstrcture.USART_Mode = USART_Mode_Rx |USART_Mode_Tx;
	USART3_Initstrcture.USART_Parity = USART_Parity_No;
	USART3_Initstrcture.USART_StopBits = USART_StopBits_1;
	USART3_Initstrcture.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART3,&USART3_Initstrcture);
	
	USART_ClearFlag(USART3,USART_FLAG_TC);

	USART_Cmd (USART3,ENABLE);
}


int fputc(int ch,FILE *file)
{
	USART_SendData(USART3,ch);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TC) == RESET);
	
	return ch;
}


