#include "bsp.h"

uint8_t usart3_buffer[USART3_BUFFER_LEN];
uint8_t usart_rx_finish = 0;
uint8_t usart3_count = 0;

//TX -- PC10   RX -- PC11
void usart_gpio_config()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO ,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3 , ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1 , ENABLE);

	GPIO_PinRemapConfig(GPIO_PartialRemap_USART3 , ENABLE);

	GPIO_InitTypeDef gpio_structure;
	gpio_structure.GPIO_Mode = GPIO_Mode_AF_PP;
	gpio_structure.GPIO_Pin = GPIO_Pin_10;
	gpio_structure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC , &gpio_structure);
	
	gpio_structure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	gpio_structure.GPIO_Pin = GPIO_Pin_11;
	GPIO_Init(GPIOC , &gpio_structure);
}
	

void USART3_Init(uint32_t baudrate)
{
	usart_gpio_config();
	
	USART_InitTypeDef usart_structure;
	usart_structure.USART_BaudRate = baudrate ;
	usart_structure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	usart_structure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	usart_structure.USART_Parity = 0;
	usart_structure.USART_StopBits = USART_StopBits_1;
	usart_structure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART3,&usart_structure);
	
	USART_ITConfig(USART3,USART_IT_IDLE,ENABLE);
	USART_ClearFlag(USART3,USART_FLAG_TC);
	
	NVIC_InitTypeDef nvic_initstr;
	nvic_initstr.NVIC_IRQChannel = USART3_IRQn;
	nvic_initstr.NVIC_IRQChannelCmd = ENABLE ;
	nvic_initstr.NVIC_IRQChannelPreemptionPriority = 2;
	nvic_initstr.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&nvic_initstr);
	
	DMA_DeInit(DMA1_Channel3);
	
	DMA_InitTypeDef dma_structure;
	dma_structure.DMA_BufferSize = USART3_BUFFER_LEN;
	dma_structure.DMA_DIR = DMA_DIR_PeripheralSRC ;
	dma_structure.DMA_M2M = DMA_M2M_Disable;
	dma_structure.DMA_MemoryBaseAddr = (uint32_t)&usart3_buffer;
	dma_structure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
	dma_structure .DMA_MemoryInc = DMA_MemoryInc_Enable;
	dma_structure.DMA_Mode = DMA_Mode_Normal;
	dma_structure.DMA_PeripheralBaseAddr =(uint32_t)&USART3->DR;
	dma_structure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	dma_structure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	dma_structure.DMA_Priority = DMA_Priority_Medium;
	DMA_Init(DMA1_Channel3,&dma_structure);
	
	DMA_Cmd(DMA1_Channel3,ENABLE);
	
	USART_Cmd(USART3,ENABLE);
	USART_DMACmd(USART3,USART_DMAReq_Rx,ENABLE);
}

void USART3_IRQHandler()
{
	if(USART_GetITStatus(USART3,USART_IT_IDLE) == SET)
	{
		volatile uint16_t temp = USART3->SR;
		temp = USART3->DR;
		(void)temp;
		DMA_Cmd (DMA1_Channel3,DISABLE);
		usart3_count = USART3_BUFFER_LEN - DMA_GetCurrDataCounter(DMA1_Channel3);
		usart_rx_finish = 1;
	}
	
}


int fputc(int ch, FILE *file)
{
	USART_SendData(USART3,ch);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TC) == RESET);
	
	return ch;
}
