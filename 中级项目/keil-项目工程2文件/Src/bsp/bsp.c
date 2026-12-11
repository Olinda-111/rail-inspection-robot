#include "bsp.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

//优先级
#define Task_OLED_PRIORITY 2
#define Task_Motor_PRIORITY 4
#define Task_485_PRIORITY 3
#define Task_Usart_PRIORITY 2

//任务大小
#define Task_OLED_Size 128
#define Task_Motor_Size 128
#define Task_485_Size 128
#define Task_Usart_Size 128

//句柄
TaskHandle_t Task_OLED_Handle;
TaskHandle_t Task_Motor_Handle;
TaskHandle_t Task_485_Handle;
TaskHandle_t Task_Usart_Handle;
QueueHandle_t queue1;

//函数声明
void Task_OLED(void *pvProgram);
void Task_Motor(void *pvProgram);
void Task_485(void *pvProgram);
void Task_Usart(void *pvProgram);

DATA data1;//消息队列数组


void TaskStart(void)
{
	//创建队列
	queue1 = xQueueCreate(10,sizeof(data1));
	
	//创建任务
	xTaskCreate(Task_OLED, "Task_OLED", Task_OLED_Size, NULL,Task_OLED_PRIORITY, &Task_OLED_Handle);
	xTaskCreate(Task_Motor,"Task_Motor",Task_Motor_Size,NULL,Task_Motor_PRIORITY,&Task_Motor_Handle);
	xTaskCreate(Task_Usart,"Task_Usart",Task_Usart_Size,NULL,Task_Usart_PRIORITY,&Task_Usart_Handle);
	xTaskCreate(Task_485,  "Task_485",	Task_485_Size,	NULL,Task_485_PRIORITY,  &Task_485_Handle);
	
	vTaskStartScheduler();
}


/*----------------------------------------------------------
			OLED显示任务描述： 显示传感器数据
-----------------------------------------------------------*/
void Task_OLED(void *pvProgram)
{
	while(1)
	{
		//接收数据
		xQueueReceive(queue1 ,&data1, portMAX_DELAY);
		oled_showdata();
		vTaskDelay(150);
	}
}


/*----------------------------------------------------------	
		电机任务描述： 检测限位开关
-----------------------------------------------------------*/
void Task_Motor(void *pvProgram)
{
	while(1)
	{
		//电机状态检测
		Motor_StateCheck();		
		vTaskDelay(50);
	}
}


/*----------------------------------------------------------
			串口任务描述： 接收上位机发送的指令
-----------------------------------------------------------*/
extern uint8_t Move_stop;

void Task_Usart(void *pvProgram)
{
	while(1){
		if(USART3_Finished == 1)
		{
			USART3_Finished =0;
		
			if(strcmp("STOP",USART_RXBUFFER) == 0)		
			{
				Motor_Stop();
				Move_stop = 1;
			}
			if(strcmp("RESUME",USART_RXBUFFER) == 0)
			{
				Motor_Start();
				Move_stop = 0;
			}
			if(strcmp("FORWARD",USART_RXBUFFER) == 0)
			{
				Motor_Dir_Change(FORWARD);
			}
			if(strcmp("BACKWARD",USART_RXBUFFER) == 0)
			{
				Motor_Dir_Change(BACKWARD);
			}
			if(strcmp("SPEEDDOWN",USART_RXBUFFER) == 0)
			{
				Motor_SpeedDown();
			}
			if(strcmp("SPEEDUP",USART_RXBUFFER) == 0)
			{
				Motor_SpeedUp();
			}
		
			//重置缓冲区和相关参数
			memset(USART_RXBUFFER,0,USART_RX_LEN);
			DMA_SetCurrDataCounter(DMA1_Channel3,USART_RX_LEN);
			USART3_Count = 0;
			DMA_Cmd(DMA1_Channel3,ENABLE);
		}
		vTaskDelay(100);
	}
}


/*----------------------------------------------------------
				485任务描述： 获取超声波数据
-----------------------------------------------------------*/
uint16_t last_dist = 0;
uint16_t last_temp = 0;

void Task_485(void *pvProgram)
{
	while(1){

		//用结构体接收数据
		data1.DIST = get_distance();
		data1.TEMP = get_tempture();			
		
		//急停处理+灯光警告
		if(data1.DIST<=50 || data1.TEMP>= 400)
		{
			Motor_Stop();
			LED1_ON();
			LED2_ON();
		}else if(data1.DIST>50 && Move_stop == 0)
		{
			Motor_Start();
			LED1_OFF();
			LED2_OFF();
		}
		
		//数据处理
		Process_data();
		
		xQueueSend(queue1 ,&data1 , portMAX_DELAY);
		
		//保存本次的数据
		last_dist = data1.DIST;
		last_temp = data1.TEMP;	
		vTaskDelay(50);
	}
}
