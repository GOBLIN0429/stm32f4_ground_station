#include "stm32f4xx.h"                  // Device header

void Encoder_Init(void)
{
    // 1. 使能GPIO和定时器时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1 | RCC_APB2Periph_TIM8, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3 | RCC_APB1Periph_TIM5, ENABLE);

    // 2. 配置编码器GPIO引脚
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    // TIM5 (PA0, PA1)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // TIM1 (PA8, PA9)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // TIM3 (PB4, PB5)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // TIM8 (PC6, PC7)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    // 3. 设置引脚复用功能
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource0, GPIO_AF_TIM5);
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource1, GPIO_AF_TIM5);
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource8, GPIO_AF_TIM1);
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_TIM1);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource4, GPIO_AF_TIM3);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource5, GPIO_AF_TIM3);
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, GPIO_AF_TIM8);
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource7, GPIO_AF_TIM8);

    // 4. 定时器基础配置
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Prescaler = 0;
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;

    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
    TIM_TimeBaseInit(TIM5, &TIM_TimeBaseStructure);
    TIM_TimeBaseInit(TIM8, &TIM_TimeBaseStructure);

    // 5. 配置编码器接口
    // --- TIM1 ---
    TIM1->SMCR = TIM_SMCR_SMS_0 | TIM_SMCR_SMS_1;  // 编码器模式3
    TIM1->CCMR1 = (10 << 4) | (1 << 0) | (10 << 12) | (1 << 8); // 无滤波
    TIM1->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;              // 启用捕获
    TIM_CtrlPWMOutputs(TIM1, ENABLE);                         // 高级定时器使能主输出

    // --- TIM3 ---
    TIM3->SMCR = TIM_SMCR_SMS_0 | TIM_SMCR_SMS_1;
    TIM3->CCMR1 = (10 << 4) | (1 << 0) | (10 << 12) | (1 << 8);
    TIM3->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;

    // --- TIM5 ---
    TIM5->SMCR = TIM_SMCR_SMS_0 | TIM_SMCR_SMS_1;
    TIM5->CCMR1 = (10 << 4) | (1 << 0) | (10 << 12) | (1 << 8);
    TIM5->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;

    // --- TIM8 ---
    TIM8->SMCR = TIM_SMCR_SMS_0 | TIM_SMCR_SMS_1;
    TIM8->CCMR1 = (10 << 4) | (1 << 0) | (10 << 12) | (1 << 8);
    TIM8->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;
    TIM_CtrlPWMOutputs(TIM8, ENABLE);

    // 6. 清零计数器
    TIM1->CNT = 0;
    TIM3->CNT = 0;
    TIM5->CNT = 0;
    TIM8->CNT = 0;

    // 7. 启动定时器
    TIM_Cmd(TIM1, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
    TIM_Cmd(TIM5, ENABLE);
    TIM_Cmd(TIM8, ENABLE);
}

int32_t Encoder1_Get(void)
{
    static int16_t last = 0;
    static int32_t total = 0;
    int16_t now = (int16_t)TIM_GetCounter(TIM5);
    int16_t diff = now - last;
    total += diff;
    last = now;
    return total;
}

int32_t Encoder2_Get(void)
{
    static int16_t last = 0;
    static int32_t total = 0;
    int16_t now = (int16_t)TIM_GetCounter(TIM3);
    int16_t diff = now - last;
    total += diff;
    last = now;
    return total;
}

int32_t Encoder3_Get(void)
{
    static int16_t last = 0;
    static int32_t total = 0;
    int16_t now = (int16_t)TIM_GetCounter(TIM1);
    int16_t diff = now - last;
    total += diff;
    last = now;
    return total;
}

int32_t Encoder4_Get(void)
{
    static int16_t last = 0;
    static int32_t total = 0;
    int16_t now = (int16_t)TIM_GetCounter(TIM8);
    int16_t diff = now - last;
    total += diff;
    last = now;
    return total;
}



//int Encoder1_Get(void)
//{
//	int16_t Temp;
//    Temp=TIM_GetCounter(TIM5);
//	TIM_SetCounter(TIM5,0);
//	return Temp;   // 返回当前计数值（有符号）
//}

//int Encoder2_Get(void)
//{
//	int16_t Temp;
//    Temp=TIM_GetCounter(TIM3);
//	TIM_SetCounter(TIM3,0);
//	return Temp;   // 返回当前计数值（有符号）
//}

//int Encoder3_Get(void)
//{
//	  int16_t Temp;
//    Temp=TIM_GetCounter(TIM1);
//	TIM_SetCounter(TIM1,0);
//	return Temp;   // 返回当前计数值（有符号）
//}

//int Encoder4_Get(void)
//{
//	int16_t Temp;
//    Temp=TIM_GetCounter(TIM8);
//	TIM_SetCounter(TIM8,0);
//	return Temp;   // 返回当前计数值（有符号）
//}

//增量式PID
extern float Velocity_KpA,  Velocity_KiA;

int CCR_FeedbackControlA(int TargetCCR, int CurrentCCR)
{
		float error1;
    static float ControlCCR = 0, error2 = 0;

    error1 = TargetCCR - CurrentCCR;

    ControlCCR += Velocity_KpA * (error1 - error2) + Velocity_KiA * error1;

    error2 = error1;

    return ControlCCR;
}

extern float Velocity_KpB,  Velocity_KiB;

int CCR_FeedbackControlB(int TargetCCR, int CurrentCCR)
{
		float error1;
    static float ControlCCR = 0, error2 = 0;

    error1 = TargetCCR - CurrentCCR;

    ControlCCR += Velocity_KpB * (error1 - error2) + Velocity_KiB * error1;

    error2 = error1;

    return ControlCCR;
}

extern float Velocity_KpC,  Velocity_KiC;

int CCR_FeedbackControlC(int TargetCCR, int CurrentCCR)
{
		float error1;
    static float ControlCCR = 0, error2 = 0;

    error1 = TargetCCR - CurrentCCR;

    ControlCCR += Velocity_KpC * (error1 - error2) + Velocity_KiC * error1;

    error2 = error1;

    return ControlCCR;
}

extern float Velocity_KpD,  Velocity_KiD;

int CCR_FeedbackControlD(int TargetCCR, int CurrentCCR)
{
		float error1;
    static float ControlCCR = 0, error2 = 0;

    error1 = TargetCCR - CurrentCCR;

    ControlCCR += Velocity_KpD * (error1 - error2) + Velocity_KiD * error1;

    error2 = error1;

    return ControlCCR;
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
