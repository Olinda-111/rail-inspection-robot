#include "bsp.h"

/*------------------------------------------------------------
											电机部分函数集合
-------------------------------------------------------------*/
uint16_t ARR = 7199;
uint16_t PSC = 9;
uint16_t Speed = 0;

void Motor_Init()		//初始化电机
{
	TIM5_Init(ARR,PSC);
	Motor_Dir_Change(FORWARD);
	Motor_Speed_Set(INIT_SPEED);
	MOTOR_EN();
	
	Motor_Start();
}

void Motor_Dir_Change(Motor_Dir_e DIR)  	//改变电机方向
{
	GPIO_WriteBit(GPIO_DIR_PORT,GPIO_DIR_PIN,(BitAction)DIR);
}

void Motor_Speed_Set(uint16_t speed) 	 	//设置电机速度
{
	Speed = speed;
	TIM_SetAutoreload(TIM5 ,(7200000/Speed)-1);
	TIM_SetCompare1(TIM5,(7200000>>2)/Speed);
}
void 	Motor_Start()				//电机启动
{
	TIM_Cmd(TIM5,ENABLE);
}

void Motor_Stop()				//电机停止
{
	TIM_Cmd(TIM5,DISABLE);
}

void Motor_StateCheck()		//检查电机状态
{
	if(STATE == 1)//电机状态标志位 到达巡检点：state=1 
	{		
		Motor_Stop();
		STATE  = 0;
		delay_ms(20);
		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_13) ==0 || GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_14) == 0)
		{
			if(trigger == 1)
			{
				Motor_Dir_Change(FORWARD);
			}
			if(trigger == 2)
			{
				Motor_Dir_Change(BACKWARD);
			}
		}
		Motor_pulse = 0;
		Process_data();
		
		Motor_Start();

	}
	
}


/*------------------------------------------------------------
											传感器部分函数集合
-------------------------------------------------------------*/
uint16_t  dist_avg = 0;
uint16_t  temp_avg = 0;
uint8_t count1 = 0;
uint8_t count2 = 0;
uint8_t count3 = 0;
uint16_t dist1_val[5];
uint16_t dist2_val[5];
uint16_t dist3_val[5];
uint16_t temp1_val[5];
uint16_t temp2_val[5];
uint16_t temp3_val[5];
uint8_t cnt = 0;

extern uint16_t dist;
extern uint16_t temp;
extern xUSART_InitTypedef xusart1;
extern uint16_t DATA;

uint16_t get_distance(void)
{
	uint16_t DIST;
	if(!xusart1.xbusy)
	{
		usart_485_rw_opr(RADAR_ADDR,READ,0x101,0x01);
	}
	//收发数据间要延时
		delay_ms(100);
	if(xusart1.rx_finished)
	{
		xusart1.rx_finished =0;
		xusart1.xbusy = 0;
		return DATA ;
	}		
	
	return 0;
}
uint16_t get_temperture(void)
{
	uint16_t TEMP;
	if(!xusart1.xbusy)
	{
		usart_485_rw_opr(RADAR_ADDR,READ,0x102,0x01);
	}
		delay_ms(100);
	if(xusart1.rx_finished)
	{
		xusart1.rx_finished =0;
		xusart1.xbusy =0;
	  return DATA;
	}		
	
	return 0;

}


void Process_data()
{
		dist = get_distance();
		temp = get_temperture();

		//数组储存数据求平均值（分三大组）
		if(trigger == 1)
		{
			uint8_t index = count1 % 5;
			count1 ++;
			//存入数据
			dist1_val[index] = dist;
			temp1_val[index] = temp;
			
			//计算平均值
			dist = 0;
			temp = 0;
			for(int i=0;i<5;i++)
			{
				dist += dist1_val[i];
				temp += temp1_val[i];
			}
			
			if(count1 <= 5)
			{
				dist_avg = dist / count1;
				temp_avg = temp / count1;
			}else 
			{
				dist_avg = dist / 5 ;
				temp_avg = temp / 5 ;
			}
	
		}
		
		else if(trigger == 2)
		{
			uint8_t index = count2 % 5;
			count2 ++;
			//存入数据
			dist2_val[index] = dist;
			temp2_val[index] = temp;
			
			//计算平均值
			dist = 0;
			temp = 0;
			for(int i=0;i<5;i++)
			{
				dist += dist2_val[i];
				temp += temp2_val[i];
			}
			
			if(count2 <= 5)
			{
				dist_avg = dist / count2;
				temp_avg = temp / count2;
			}else 
			{
				dist_avg = dist / 5 ;
				temp_avg = temp / 5 ;
			}
			
		}
		
		else if(trigger == 3)
		{
			uint8_t index = count3 % 5;
			count3 ++;
			//存入数据
			dist3_val[index] = dist;
			temp3_val[index] = temp;
			
			//计算平均值
			dist = 0;
			temp = 0;
			for(int i=0;i<5;i++)
			{
				dist += dist3_val[i];
				temp += temp3_val[i];
			}
			
			if(count3 <= 5)
			{
				dist_avg = dist / count3;
				temp_avg = temp / count3;
			}else 
			{
				dist_avg = dist / 5 ;
				temp_avg = temp / 5 ;
			}
			
		}
		else return ;
		
	delay_ms (1000);
		printf("dist = %d\r\n",dist_avg);
		printf("temp = %d\r\n",temp_avg);
		trigger = 0;

		
}

void Check_dangrous()//检测距离或温度
{
	dist = get_distance();
	temp = get_temperture();
	
	if((dist < 100 && dist >=50) || (temp >=350 && temp< 420))
	{
			for(int i=0;i<3;i++)
		{
			LED1_ON();
			LED2_ON();
			delay_ms(150);
			LED1_OFF();
			LED2_OFF();
		}
	}else if((dist < 50) || (temp >=420))
	{
		Motor_Stop();
		LED1_ON();
		LED2_ON();
		delay_ms(100);
		
	}
	
	//重新启动条件
	if(dist > 30 && temp< 350)
	{
		cnt++;
		LED1_OFF();
		LED2_OFF();
	}else cnt =0;
	
	if(cnt >= 3)
	{		
		Motor_Start();
		cnt = 0;
	}

}

