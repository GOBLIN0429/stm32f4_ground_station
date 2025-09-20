#include "stm32f4xx.h"                  // Device header

void Encoder_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE); 
	  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE); 
	  RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE); 
	  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE);
	  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); 
	  RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8, ENABLE);
	
	  //编码器接口GPIO
	  GPIO_InitTypeDef GPIO_InitStructure;   	    
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_8 | GPIO_Pin_9;           //TIM3，通道1
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;         // 复用模式//对于外设
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;        //【编码器】且【复用模式】下GPIO_OType的设置是无效的，任意赋值不影响实际功能
    GPIO_InitStructure.GPIO_PuPd  =   GPIO_PuPd_UP;       //按用户手册修改尝试  //上拉【编码器】只能输出低电平->需要默认高电平    
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;       
	  GPIO_Init(GPIOA, &GPIO_InitStructure);                       
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_4 | GPIO_Pin_5 ;    
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;         // 复用模式//对于外设
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;        //【编码器】且【复用模式】下GPIO_OType的设置是无效的，任意赋值不影响实际功能
    GPIO_InitStructure.GPIO_PuPd  =   GPIO_PuPd_UP;       //按用户手册修改尝试  //上拉【编码器】只能输出低电平->需要默认高电平    
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;       
	  GPIO_Init(GPIOB, &GPIO_InitStructure);      
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7 ;    
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;         // 复用模式//对于外设
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;        //【编码器】且【复用模式】下GPIO_OType的设置是无效的，任意赋值不影响实际功能
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;       //按用户手册修改尝试  //上拉【编码器】只能输出低电平->需要默认高电平    
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;       
	  GPIO_Init(GPIOC, &GPIO_InitStructure);   
		
		//时基单元
	  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;  
		TIM_TimeBaseStructure.TIM_Prescaler = 0;	                   // 分频; 把接口时钟分频后给计数器使用, 即多少个接口脉冲，才产生一次计数器脉冲; 简单理解：计算每一计数器脉冲的时长;
		TIM_TimeBaseStructure.TIM_Period = 0xFFFF;                        // ARR, 自动重载值; 多少个计数器脉冲作为一周期; 注意：TIM2和5是32位的，其它TIM是16位的;
		TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;          // 不分频//分频系数为1
		TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;      
		TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);                // 初始化定时器，把配置写入寄存器	  
    TIM_TimeBaseInit(TIM5, &TIM_TimeBaseStructure);  
		TIM_TimeBaseInit(TIM8, &TIM_TimeBaseStructure);  
		TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);  
		
			/** 配置引脚的复用功能 **/                            
		GPIO_PinAFConfig(GPIOA,  GPIO_PinSource0,  GPIO_AF_TIM5);      // 定时器通道引脚复用                           
		GPIO_PinAFConfig(GPIOA,  GPIO_PinSource1,  GPIO_AF_TIM5);      // 定时器通道引脚复用
		GPIO_PinAFConfig(GPIOA,  GPIO_PinSource8,  GPIO_AF_TIM1);      // 定时器通道引脚复用                           
  	GPIO_PinAFConfig(GPIOA,  GPIO_PinSource9,  GPIO_AF_TIM1);      // 定时器通道引脚复用
		GPIO_PinAFConfig(GPIOC,  GPIO_PinSource6,  GPIO_AF_TIM8);      // 定时器通道引脚复用                           
		GPIO_PinAFConfig(GPIOC,  GPIO_PinSource7,  GPIO_AF_TIM8);      // 定时器通道引脚复用
		GPIO_PinAFConfig(GPIOB,  GPIO_PinSource4,  GPIO_AF_TIM3);      // 定时器通道引脚复用                           
  	GPIO_PinAFConfig(GPIOB,  GPIO_PinSource5,  GPIO_AF_TIM3);      // 定时器通道引脚复用	
		
			/*输入捕获初始化*/
		TIM_ICInitTypeDef TIM_ICInitStructure;							//定义结构体变量
		TIM_ICStructInit(&TIM_ICInitStructure);							//结构体初始化
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;				//选择配置定时器通道1
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM3, &TIM_ICInitStructure);							//将结构体变量交给TIM_ICInit，配置TIM3的输入捕获通道
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;				//选择配置定时器通道2
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM3, &TIM_ICInitStructure);							//将结构体变量交给TIM_ICInit，配置TIM3的输入捕获通道
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;				//选择配置定时器通道1
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM5, &TIM_ICInitStructure);							//将结构体变量交给TIM_ICInit，配置TIM3的输入捕获通道
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;				//选择配置定时器通道2
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM5, &TIM_ICInitStructure);		
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;				//选择配置定时器通道1
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM8, &TIM_ICInitStructure);							//将结构体变量交给TIM_ICInit，配置TIM3的输入捕获通道
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;				//选择配置定时器通道2
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM8, &TIM_ICInitStructure);		
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;				//选择配置定时器通道1
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM1, &TIM_ICInitStructure);							//将结构体变量交给TIM_ICInit，配置TIM3的输入捕获通道
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;				//选择配置定时器通道2
		TIM_ICInitStructure.TIM_ICFilter = 0xF;							//输入滤波器参数，可以过滤信号抖动
		TIM_ICInit(TIM1, &TIM_ICInitStructure);		

		/*编码器接口配置*/
		TIM_EncoderInterfaceConfig(TIM3, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
		TIM_EncoderInterfaceConfig(TIM5, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
		TIM_EncoderInterfaceConfig(TIM8, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
		TIM_EncoderInterfaceConfig(TIM1, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
																		//配置编码器模式以及两个输入通道是否反相
																		//注意此时参数的Rising和Falling代表是否反相
																		//此函数必须在输入捕获初始化之后进行，否则输入捕获的配置会覆盖此函数的部分配置
		/*TIM使能*/
		TIM_Cmd(TIM3, ENABLE);			//使能TIM3，定时器开始运行
		TIM_Cmd(TIM1, ENABLE);
		TIM_Cmd(TIM5, ENABLE);
		TIM_Cmd(TIM8, ENABLE);
		
		
		/* 主输出使能 */
		TIM_CtrlPWMOutputs(TIM1, ENABLE);  
    TIM_CtrlPWMOutputs(TIM8, ENABLE); 		// 主输出使能; 注意：高级定时器相比通用定时器，程序上，需要增加这一行，否则不工作;    
}


int Encoder1_Get(void)
{

	  return (int16_t)TIM_GetCounter(TIM5);   // 返回当前计数值（有符号）
}

int Encoder2_Get(void)
{
	  return (int16_t)TIM_GetCounter(TIM3);   // 返回当前计数值（有符号）
}

int Encoder3_Get(void)
{
	  return (int16_t)TIM_GetCounter(TIM1);   // 返回当前计数值（有符号）
}

int Encoder4_Get(void)
{
	  return (int16_t)TIM_GetCounter(TIM8);   // 返回当前计数值（有符号）
}

//增量式PID
extern float Velocity_KpA,  Velocity_KiA;

int CCR_FeedbackControlA(int TargetCCR, int CurrentCCR)
{
		int error1;  //定义相关变量
		static int ControlCCR, error2; //静态变量，函数调用结束后其值依然存在
		
		error1=TargetCCR-CurrentCCR; //求速度偏差
		
		ControlCCR+=Velocity_KpA*(error1-error2)+Velocity_KiA*error1;  //增量式PI控制器
                                                                   //Velcity_Kp*(Bias-Last_bias) 作用为限制加速度
	                                                                 //Velcity_Ki*Bias             速度控制值由Bias不断积分得到 偏差越大加速度越大
		error2=error1;	
		return ControlCCR; //返回速度控制值
}

extern float Velocity_KpB,  Velocity_KiB;

int CCR_FeedbackControlB(int TargetCCR, int CurrentCCR)
{
		int error1;  //定义相关变量
		static int ControlCCR, error2; //静态变量，函数调用结束后其值依然存在
		
		error1=TargetCCR-CurrentCCR; //求速度偏差
		
		ControlCCR+=Velocity_KpB*(error1-error2)+Velocity_KiB*error1;  //增量式PI控制器
                                                                   //Velcity_Kp*(Bias-Last_bias) 作用为限制加速度
	                                                                 //Velcity_Ki*Bias             速度控制值由Bias不断积分得到 偏差越大加速度越大
		error2=error1;	
		return ControlCCR; //返回速度控制值
}

extern float Velocity_KpC,  Velocity_KiC;

int CCR_FeedbackControlC(int TargetCCR, int CurrentCCR)
{
		int error1;  //定义相关变量
		static int ControlCCR, error2; //静态变量，函数调用结束后其值依然存在
		
		error1=TargetCCR-CurrentCCR; //求速度偏差
		
		ControlCCR+=Velocity_KpC*(error1-error2)+Velocity_KiC*error1;  //增量式PI控制器
                                                                   //Velcity_Kp*(Bias-Last_bias) 作用为限制加速度
	                                                                 //Velcity_Ki*Bias             速度控制值由Bias不断积分得到 偏差越大加速度越大
		error2=error1;	
		return ControlCCR; //返回速度控制值
}

extern float Velocity_KpD,  Velocity_KiD;

int CCR_FeedbackControlD(int TargetCCR, int CurrentCCR)
{
		int error1;  //定义相关变量
		static int ControlCCR, error2; //静态变量，函数调用结束后其值依然存在
		
		error1=TargetCCR-CurrentCCR; //求速度偏差
		
		ControlCCR+=Velocity_KpD*(error1-error2)+Velocity_KiD*error1;  //增量式PI控制器
                                                                   //Velcity_Kp*(Bias-Last_bias) 作用为限制加速度
	                                                                 //Velcity_Ki*Bias             速度控制值由Bias不断积分得到 偏差越大加速度越大
		error2=error1;	
		return ControlCCR; //返回速度控制值
}

/**
  * 函    数：PID得出角度环控制量占空比
  * 参    数：Angle:实际测量角度，Gyroy：角速度，Mechanical_Angle：期望角度值
  * 返    回 :balance_up:PID角度占空比
  */
int angle(float Angle,float Gyroy,float Mechanical_Angle)
{
	float Kp = 10; //	
	float Kd = 0;//      
	float Bias; //角度误差值
	int balance_up; //直立环控制PWM
	Bias=Mechanical_Angle - Angle; //角度误差值==测量的俯仰角-理想角度（机械平衡角度）
	balance_up= Kp*Bias + Kd*Gyroy; //计算平衡控制的电机PWM  PD控制   Up_balance_KP是P系数,Up_balance_KD是D系数
	return balance_up;
} 
