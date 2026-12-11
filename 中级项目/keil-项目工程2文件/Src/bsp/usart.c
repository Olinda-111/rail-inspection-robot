#include "bsp.h" 

uint8_t USART3_Count =0;
uint8_t USART3_Finished = 0;
uint8_t  USART_RXBUFFER[USART_RX_LEN];

void USART_RCC_Config()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
}

void USART_GPIO_Config()
{
	GPIO_PinRemapConfig(GPIO_PartialRemap_USART3,ENABLE);
	
	//usart3  rx-pc11 tx-pc10
	GPIO_InitTypeDef GPIO_Initstrcture;
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_10;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstrcture); 
	
	GPIO_Initstrcture.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Initstrcture.GPIO_Pin = GPIO_Pin_11;
	GPIO_Initstrcture.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstrcture); 
	
}
//USART3初始化
void usart_init(uint32_t BAUDRATE)
{
	USART_RCC_Config();
	USART_GPIO_Config();
	
	USART_DeInit (USART3);
	USART_InitTypeDef USART_Initstrcture;
	USART_Initstrcture.USART_BaudRate = BAUDRATE;
	USART_Initstrcture.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_Initstrcture.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Initstrcture.USART_Parity = USART_Parity_No;
	USART_Initstrcture.USART_StopBits = USART_StopBits_1;
	USART_Initstrcture.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART3,&USART_Initstrcture);

	//开启DMA
	DMA_DeInit(DMA1_Channel3);
	DMA_InitTypeDef DMA_Initstrcture;
	DMA_Initstrcture.DMA_BufferSize = USART_RX_LEN;
	DMA_Initstrcture.DMA_DIR = DMA_DIR_PeripheralSRC ;
	DMA_Initstrcture.DMA_M2M = DMA_M2M_Disable;
	DMA_Initstrcture.DMA_MemoryBaseAddr = (uint32_t )&USART_RXBUFFER;
	DMA_Initstrcture.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
	DMA_Initstrcture.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_Initstrcture.DMA_Mode = DMA_Mode_Normal;
	DMA_Initstrcture.DMA_PeripheralBaseAddr = (uint32_t)&USART3->DR;
	DMA_Initstrcture.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	DMA_Initstrcture.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	DMA_Initstrcture.DMA_Priority = DMA_Priority_Medium;
	DMA_Init(DMA1_Channel3,&DMA_Initstrcture);

	NVIC_InitTypeDef NVIC_Initstrcture;
	NVIC_Initstrcture.NVIC_IRQChannel = USART3_IRQn;
	NVIC_Initstrcture.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Initstrcture.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_Initstrcture.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_Initstrcture);
	
	USART_ITConfig (USART3,USART_IT_IDLE,ENABLE);
	USART_Cmd(USART3 ,ENABLE);
	USART_ClearFlag(USART3,USART_FLAG_TC);
	
	DMA_Cmd(DMA1_Channel3,ENABLE);
	USART_DMACmd(USART3,USART_DMAReq_Rx,ENABLE);
	
}

void USART3_IRQHandler(void)
{
	if(USART_GetITStatus(USART3,USART_IT_IDLE) == SET)
	{
		volatile uint16_t temp = USART3->SR;
		temp = USART3->DR;
		(void)temp;
		DMA_Cmd (DMA1_Channel3,DISABLE);
		USART3_Count =USART_RX_LEN - DMA_GetCurrDataCounter(DMA1_Channel3);//记录输入数据大小
		USART3_Finished = 1;//接收完成标志位
	}
}

//重定向fputc
int fputc(int ch,FILE *f)
{
	USART_SendData(USART3,ch);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TXE) == RESET);
	
	return ch;
}
