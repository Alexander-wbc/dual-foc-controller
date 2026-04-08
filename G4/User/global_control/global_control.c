#include "global_control.h"
#include "uart_print.h"
#include "motor_control_t.h"
#include "motor_system.h"
#include "pid_control.h"
void Global_Init(void)
{
	printf("initial done\n");
	//A
	HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);  //启动编码器接口 
	HAL_TIM_Base_Start(&htim1);
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,0);   //设置初始占空比
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,0);   //设置初始占空比
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,0);	 //设置初始占空比
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);        //开启对应通道PWM输出
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);        //开启对应通道PWM输出
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);        //开启对应通道PWM输出
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);        //开启对应通道PWM输出
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);        //开启对应通道PWM输出
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);        //开启对应通道PWM输出
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);        //开启对应通道PWM输出
	HAL_ADCEx_InjectedStart_IT(&hadc1);
	//B
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);  //启动编码器接口 
	HAL_TIM_Base_Start(&htim8);
	__HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_1,0);   //设置初始占空比
	__HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_2,0);   //设置初始占空比
	__HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_3,0);	 //设置初始占空比
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);        //开启对应通道PWM输出
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_2);        //开启对应通道PWM输出
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_3);        //开启对应通道PWM输出
	HAL_TIMEx_PWMN_Start(&htim8, TIM_CHANNEL_1);        //开启对应通道PWM输出
	HAL_TIMEx_PWMN_Start(&htim8, TIM_CHANNEL_2);        //开启对应通道PWM输出
	HAL_TIMEx_PWMN_Start(&htim8, TIM_CHANNEL_3);        //开启对应通道PWM输出
	HAL_ADCEx_InjectedStart_IT(&hadc2);
	
	Motor_Init(&MC_A);
	Motor_Init(&MC_B);
}

void Global_Loop(void)
{
	print_task(&MC_A);
}


void UART_IdleCallback(UART_HandleTypeDef *huart)
{
	if(huart == &huart1)
	{
		uint16_t len = RX_BUF_LEN - __HAL_DMA_GET_COUNTER(huart->hdmarx);
		rx_packet(&MC_A.task.uart, len);
		PID_Param_Update(&MC_A);
		HAL_UART_Receive_DMA(huart, MC_A.task.uart.rx_buf, RX_BUF_LEN);
	}
}

/**
  * 函数功能: ADC注入中断回调函数
  * 输入参数:
  * 返回参数:
  * 说    明: 20KHZ频率即50US执行一次
  */
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef *hadc)
{		
	//A
	if(hadc == &hadc1)
	{
		MC_A.task.uart.uart_cnt++;
		MC_A.sample.i_u = ADC1->JDR1;          	   //获取相电流
		MC_A.sample.i_w = ADC1->JDR2;              //获取相电流
		MC_A.sample.u_bus = ADC1->JDR3;          	 //获取母线电压
		MC_A.encoder.encoder_val = TIM2->CNT;         //获取编码器值		

		Motor_System_Run(&MC_A);                        //电机系统运行
							
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,MC_A.foc.duty_cycle_A);     //更新PWM比较值             
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,MC_A.foc.duty_cycle_B);     //更新PWM比较值
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,MC_A.foc.duty_cycle_C); 		 //更新PWM比较值
	}
	//B
	else if(hadc == &hadc2)
	{
//		MC_B.task.uart.uart_cnt++;
		MC_B.sample.i_u = ADC2->JDR1;          	   //获取相电流
		MC_B.sample.i_w = ADC2->JDR2;              //获取相电流
		MC_B.encoder.encoder_val = TIM3->CNT;         //获取编码器值		

		Motor_System_Run(&MC_B);                        //电机系统运行
							
		__HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_1,MC_B.foc.duty_cycle_A);     //更新PWM比较值             
		__HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_2,MC_B.foc.duty_cycle_B);     //更新PWM比较值
		__HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_3,MC_B.foc.duty_cycle_C); 		 //更新PWM比较值
	}
}


