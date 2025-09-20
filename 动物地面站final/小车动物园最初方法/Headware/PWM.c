#include "stm32f4xx.h"                  // Device header
#include "GPIO.h"  

// TIM 配置
void PWM_Init(void)
{   	
		/** 使能相关时钟 **/
		RCC_AHB1PeriphClockCmd (RCC_AHB1Periph_GPIOB, ENABLE);         // 开启相关的GPIO外设时钟
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);           // 使能定时器时钟 
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);           // 使能定时器时钟
	
		/** 时基单元 **/                                      
		TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;                
		TIM_TimeBaseStructure.TIM_Prescaler = 8399;	                   // 分频; 把接口时钟分频后给计数器使用, 即多少个接口脉冲，才产生一次计数器脉冲; 简单理解：计算每一计数器脉冲的时长;
		TIM_TimeBaseStructure.TIM_Period = 99;                      // ARR, 自动重载值; 多少个计数器脉冲作为一周期; 注意：TIM2和5是32位的，其它TIM是16位的;
		TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;          // 不分频//分频系数为1
		TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;      
		TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);                // 初始化定时器，把配置写入寄存器	  
		TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);		
	
		/** 对应GPIO **/                                      
		GPIO_InitTypeDef GPIO_InitStructure;                              
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_8 | GPIO_Pin_9;	                      // PA0————TIM2通道1
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;                   // 工作模式：复用模式
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;                 // 输出类型：推挽模式
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;               // 上下拉选择：浮空
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;             // 端口速率：100MHz
		GPIO_Init(GPIOB, &GPIO_InitStructure);                         // 初始化，把结构体数据写入到芯片寄存器    
		
		/** 配置引脚的复用功能 **/                            
		GPIO_PinAFConfig(GPIOB,  GPIO_PinSource10,  GPIO_AF_TIM2);      // 定时器通道引脚复用 	
		GPIO_PinAFConfig(GPIOB,  GPIO_PinSource11,  GPIO_AF_TIM2);      // 定时器通道引脚复用 
		GPIO_PinAFConfig(GPIOB,  GPIO_PinSource8,  GPIO_AF_TIM4);      // 定时器通道引脚复用 
		GPIO_PinAFConfig(GPIOB,  GPIO_PinSource9,  GPIO_AF_TIM4);      // 定时器通道引脚复用 
		
	  /** 输出比较单元 **/                                    
		TIM_OCInitTypeDef  TIM_OCInitStructure;                        // 定义通道模式配置结构体
		TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;	           // 比较输出方式; 简单理解: PWM1_CNT<CCR时产生有效电平、PWM2_CNT>CCR时产生有效电平;
		TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;  // 通道输出开关;
		TIM_OCInitStructure.TIM_Pulse = 0;                             // CCR
		TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;  	   // 输出极性; 可配置为：高、低电平; 简单理解:有效电平，需配合上面的TIM_OCMode选项来理解;
		TIM_OC3Init(TIM2, &TIM_OCInitStructure);	                   // 初始化，把上面参数写到寄存器  	
	  TIM_OC3Init(TIM4, &TIM_OCInitStructure);
    TIM_OC4Init(TIM2, &TIM_OCInitStructure);	  
    TIM_OC4Init(TIM4, &TIM_OCInitStructure);	  	
		
  	/** 配置通道1预装载 **/                                        
		TIM_OC4PreloadConfig(TIM2, TIM_OCPreload_Enable);              // 配置通道预装载; 理解：Enable_修改CCR值(占空比)后等下个周期再生效、Disable_修改CCR值(占空比)后立即生效; 
		TIM_OC3PreloadConfig(TIM2, TIM_OCPreload_Enable);   
		TIM_OC3PreloadConfig(TIM4, TIM_OCPreload_Enable);   
		TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);   
		
    /** 使能定时器 **/
		TIM_Cmd(TIM2, ENABLE);	                                       // 使能定时器    
		TIM_Cmd(TIM4, ENABLE);	                                       // 使能定时器    
}

void PWMA_SetCompare(int compare)
{
	  if(compare>30)
    {
		   compare=30;
		}
  	else if(compare<-30)
    {
		   compare=-30;
		}
	if(compare>=0){Z1_rotating();TIM_SetCompare3(TIM2,compare);}
    if(compare<0){F1_rotating();TIM_SetCompare3(TIM2,-compare);};
}

void PWMB_SetCompare(int compare)
{
		if(compare>30)
    {
		   compare=30;
		}
  	else if(compare<-30)
    {
		   compare=-30;
		}
	if(compare>=0){Z2_rotating();TIM_SetCompare4(TIM2,compare);}
    if(compare<0){F2_rotating();TIM_SetCompare4(TIM2,-compare);}
}


void PWMC_SetCompare(int compare)
{
	 if(compare>30)
    {
		   compare=30;
		}
  	else if(compare<-30)
    {
		   compare=-30;
		}
	if(compare>=0){Z3_rotating();TIM_SetCompare3(TIM4,compare);}
    if(compare<0){F3_rotating();TIM_SetCompare3(TIM4,-compare);}
}

void PWMD_SetCompare(int compare)
{
	  if(compare>30)
    {
		   compare=30;
		}
  	else if(compare<-30)
    {
		   compare=-30;
		}
	if(compare>=0){Z4_rotating();TIM_SetCompare4(TIM4,compare);}
    if(compare<0){F4_rotating();TIM_SetCompare4(TIM4,-compare);}
}

void Set_PWM(int compareA,int compareB,int compareC,int compareD)
{
	PWMA_SetCompare(compareA);
	PWMB_SetCompare(compareB);
	PWMC_SetCompare(compareC);
	PWMD_SetCompare(compareD);
}