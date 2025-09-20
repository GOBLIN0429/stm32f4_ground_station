#include "stm32f4xx.h"                  // Device header
#include "Delay_ms.h"

// 延时函数
volatile uint32_t ulTimesMS;    // 使用volatile声明，防止变量被编译器优化
static void delay_ms(uint16_t ms)
{
    ulTimesMS = ms * 16500;  // 根据实际时钟调整
    while (ulTimesMS)
        ulTimesMS--;                   // 操作外部变量，防止空循环被编译器优化掉
}
