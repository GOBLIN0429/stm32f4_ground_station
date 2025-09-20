#include "stm32f4xx.h"                  // Device header
#include "PWM.h" 
#include "Speed.h" 
#include "Encoder.h"
#include "Delay.h"

void XINx_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE); 
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE); 	   
	 
	  GPIO_InitTypeDef GPIO_InitStructure;                   
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;          
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;         // 输出模式
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;         // 推挽输出 高低电平都有驱动能力
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;      //不启用内部上拉或下拉电阻    
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;       // 引脚速率：2MHz
	  GPIO_Init(GPIOB, &GPIO_InitStructure);
	  
	  GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_3 | GPIO_Pin_4 ;          
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;         // 输出模式
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;         // 推挽输出 高低电平都有驱动能力
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;      //不启用内部上拉或下拉电阻    
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;       // 引脚速率：2MHz
	  GPIO_Init(GPIOC, &GPIO_InitStructure);

}

void Z1_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOB, GPIO_Pin_0);
	   GPIO_ResetBits(GPIOB, GPIO_Pin_1);

}

void F1_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOB, GPIO_Pin_1);
	   GPIO_ResetBits(GPIOB, GPIO_Pin_0);

}

void Z2_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOB, GPIO_Pin_12);
	   GPIO_ResetBits(GPIOB, GPIO_Pin_13);

}

void F2_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOB, GPIO_Pin_13);
	   GPIO_ResetBits(GPIOB, GPIO_Pin_12);

}

void Z3_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOB, GPIO_Pin_14);
	   GPIO_ResetBits(GPIOB, GPIO_Pin_15);

}

void F3_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOB, GPIO_Pin_15);
	   GPIO_ResetBits(GPIOB, GPIO_Pin_14);

}

void Z4_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOC, GPIO_Pin_3);
	   GPIO_ResetBits(GPIOC, GPIO_Pin_4);

}

void F4_rotating(void)
{
     //正 in1=1，in2=0
     GPIO_SetBits(GPIOC, GPIO_Pin_4);
	   GPIO_ResetBits(GPIOC, GPIO_Pin_3);

}

void car_forward(float target_distance)
{
	Set_PWM(16,20,20,15);
	Delay_ms(target_distance/0.026);
	Set_PWM(0,0,0,0);
}

void car_turn(int16_t angle)
{
	if(angle>=0)
	{
		Set_PWM(-30,30,30,-30);
		Delay_ms(angle/0.132);
		Set_PWM(0,0,0,0);
	}
	if(angle<0)
	{
		Set_PWM(30,-30,-30,30);
		Delay_ms(-angle/0.13);
		Set_PWM(0,0,0,0);
	}
}
