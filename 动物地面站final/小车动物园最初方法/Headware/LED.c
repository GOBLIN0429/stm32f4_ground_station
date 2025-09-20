#include "stm32f4xx.h"                  // Device header

void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;                   // 定义一个GPIO_InitTypeDef类型的结构体
    
    // 使能端口时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);  // 使能LED_RED所用引脚端口时钟    
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);  // 使能LED_BLUE所用引脚端口时钟

    // 配置LED_RED引脚工作模式
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_5;            // 选择要控制的GPIO引脚
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;         // 引脚模式：输出模式
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;         // 输出类型：推挽输出
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;          // 上下拉：  上拉模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;       // 引脚速率：2MHz
    GPIO_Init(GPIOC, &GPIO_InitStructure);                 // 调用函数，使用上面的配置初始化红色LED所用的GPIO引脚
    // 配置LED_BLUE引脚工作模式                            
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;              // 选择要控制的GPIO引脚
    GPIO_Init(GPIOB, &GPIO_InitStructure);                 // 使用刚才LED_RED相同的其它参数，配置蓝色LED所用的GPIO引脚
}