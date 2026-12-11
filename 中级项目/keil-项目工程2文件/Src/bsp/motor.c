#include "bsp.h"

uint8_t  Move_stop = 0;
uint16_t Speed = 0;

//电机初始化
void Motor_Init()
{
	TIM_PWM_Init((TIM_AFTER_PRESCALER_FRENQ/MIN_Speed)-1,PSC);
	Motor_Dir_Change(FORWARD);
	Motor_Speed_Change(INIT_Speed);
	MOTOR_EN();
	Motor_Start();
}

//电机启动
void Motor_Start()
{
	TIM_Cmd(TIM5,ENABLE);
}

//电机方向改变
void Motor_Dir_Change(Motor_Dir_e dir)
{
	GPIO_WriteBit(GPIO_DIR_PORT,GPIO_DIR_PIN,(BitAction)dir);
}

//设置速度
void Motor_Speed_Change(uint16_t speed)
{
	Speed = speed;
	TIM_SetCompare1(TIM5,(TIM_AFTER_PRESCALER_FRENQ >> 1) / Speed);
	TIM_SetAutoreload (TIM5, (TIM_AFTER_PRESCALER_FRENQ/Speed)-1);
}

//电机加速
void Motor_SpeedUp()
{
	Speed += 100;
	if(Speed>=3000){
		Speed = MAX_Speed;
	}
	TIM_SetCompare1(TIM5,(TIM_AFTER_PRESCALER_FRENQ >> 1) / Speed);
	TIM_SetAutoreload (TIM5, (TIM_AFTER_PRESCALER_FRENQ/Speed)-1);
}

//电机减速
void Motor_SpeedDown()
{
	Speed -= 100;
	if(Speed<=100){
		Speed = MIN_Speed;
	}
	TIM_SetCompare1(TIM5,(TIM_AFTER_PRESCALER_FRENQ >> 1) / Speed);
	TIM_SetAutoreload (TIM5, (TIM_AFTER_PRESCALER_FRENQ/Speed)-1);
}

//电机停止
void Motor_Stop()
{
	TIM_Cmd (TIM5,DISABLE);
}

//电机状态检测：是否碰到限位开关
void Motor_StateCheck()
{
	if(STATE == 1)
	{
		Move_stop = 0;
		//消抖处理
		vTaskDelay(20);
		STATE = 0;
		//电机反向处理
		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_13) == 0 ) 
		{
				Motor_Dir_Change(FORWARD);
		}
		if(	GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_14) == 0 )
		{
				Motor_Dir_Change(BACKWARD);
		}
	
		Motor_Start();
	}
	
}
