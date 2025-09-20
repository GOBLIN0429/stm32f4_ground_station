#include "stm32f4xx.h"                  // Device header
#include "PWM.h" 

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

void left1( short output) 
{
    if(output>90)output=90;
	  else  if(output<-90)output=-90;							//占空比限制在900以内
    if(output>0){Z1_rotating();PWMA_SetCompare(output);}				//改变占空比
    else if(output<0){F1_rotating();PWMA_SetCompare(-output);}
    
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

void left2( short output) 
{
    if(output>90)output=90;
	  else  if(output<-90)output=-90;							//占空比限制在900以内
    if(output>0){Z2_rotating();PWMD_SetCompare(output);}				//改变占空比
    else if(output<0){F2_rotating();PWMD_SetCompare(-output);}
    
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

void Right1( short output) 
{
    if(output>90)output=90;
	  else  if(output<-90)output=-90;							//占空比限制在900以内
    if(output>0){Z3_rotating();PWMC_SetCompare(output);}				//改变占空比
    else if(output<0){F3_rotating();PWMC_SetCompare(-output);}
    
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

void Right2( short output) 
{
    if(output>90)output=90;
	  else  if(output<-90)output=-90;							//占空比限制在900以内
    if(output>0){Z4_rotating();PWMB_SetCompare(output);}				//改变占空比
    else if(output<0){F4_rotating();PWMB_SetCompare(-output);}
    
}
