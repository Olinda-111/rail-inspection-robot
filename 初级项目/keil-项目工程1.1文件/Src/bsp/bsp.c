#include "bsp.h"

/*------------------------------------------------------------
											电机部分函数集合
-------------------------------------------------------------*/
//电机启动引脚使能
#define Motor_EN()  GPIO_ResetBits(GPIO_EN_PORT,GPIO_EN_PIN)
#define Motor_DIS()  GPIO_SetBits(GPIO_EN_PORT,GPIO_EN_PIN)

uint8_t Move_stop = 1;
uint16_t Speed = 0;
uint16_t psc = 9;
uint16_t arr = 7199;

extern uint8_t trigger;
extern uint8_t STATE;


//电机初始化
void Motor_Init()
{
	pwm_init(psc,arr);
	Motor_Dir_Change(FORWARD);
	Motor_Speed_set(INIT_SPEED);
	Motor_EN();
	
	Motor_Start();
}

//改变方向函数
void Motor_Dir_Change(Motor_Dir_e dir)
{
	GPIO_WriteBit(GPIO_DIR_PORT,GPIO_DIR_PIN,(BitAction)dir);
}

//设定速度函数
void Motor_Speed_set(uint16_t speed)
{
	Speed = speed;
	TIM_SetCompare1(TIM5,(7200000>>1)/Speed);
	TIM_SetAutoreload(TIM5,(7200000/Speed)-1);
}

//电机启动
void Motor_Start()
{
		TIM_Cmd(TIM5,ENABLE);
}

//关闭电机
void Motor_Stop()
{
		TIM_Cmd(TIM5,DISABLE);
}

//打开电机
void Motor_Resume_H()
{
		TIM_Cmd(TIM5,ENABLE);
}

//加速
void Motor_SpeedUp()
{
	Speed += 150;
	if(Speed>=MAX_SPEED)
	{
		Speed = MAX_SPEED;
	}
	
	TIM_SetCompare1(TIM5,(7200000>>1)/Speed);
	TIM_SetAutoreload(TIM5,(7200000/Speed)-1);
}

//减速
void Motor_SpeedDown()
{
	Speed -= 150;
	if(Speed<=0)
	{
		Speed = 100;
	}
	
	TIM_SetCompare1(TIM5,(7200000>>1)/Speed);
	TIM_SetAutoreload(TIM5,(7200000/Speed)-1);
}

void Motor_StateCheck()
{
	if(STATE == 1)
	{
		STATE = 0;
		if(trigger == 1)
		{
			Motor_Dir_Change(FORWARD);
		}
		else if(trigger == 2)
		{
			Motor_Dir_Change(BACKWARD);
		}
		Motor_pulse_max = Motor_pulse;
		Motor_pulse = 0;
		Motor_Start();	                                                                                                    
	}
	

}

/*------------------------------------------------------------
											传感器部分函数集合
-------------------------------------------------------------*/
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
		delay_ms(100);
	}
		
	if(xusart1.rx_finished)
	{
		xusart1.rx_finished =0;
		xusart1.xbusy =0;
	  return DATA;
	}		
	
	return 0;

}

/*------------------------------------------------------------
											OLED部分函数集合
-------------------------------------------------------------*/
extern uint16_t dist;
extern uint16_t temp;


void oled_showdata()
{
	OLED_ShowString(0,2,"dist:",16);
	OLED_ShowString(0,4,"temp:",16);
	OLED_ShowNum(48,2,dist,3,16);
	OLED_ShowNum(48,4,temp,3,16);
}

