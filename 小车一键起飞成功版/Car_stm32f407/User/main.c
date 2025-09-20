#include "stm32f4xx.h"
#include "bsp_led.h"
#include "bsp_UART.h"
#include "bsp_LCD_ILI9341.h"
#include "bsp_W25Q128.h"
#include "bsp_key.h"
#include "bsp_XPT2046.h"
#include "Map.h"
#include "global.h"
#include "MPU6050.h"

/******************************************************************************
 * 函  数： delay_ms
 * 功  能： ms 延时函数
 * 备  注： 1、系统时钟168MHz
 *          2、打勾：Options/ c++ / One ELF Section per Function
            3、编译优化级别：Level 3(-O3)
 * 参  数： uint32_t  ms  毫秒值
 * 返回值： 无
 ******************************************************************************/
static volatile uint32_t ulTimesMS;    // 使用volatile声明，防止变量被编译器优化
static void delay_ms(uint16_t ms)
{
    ulTimesMS = ms * 16500;
    while (ulTimesMS)
        ulTimesMS--;                   // 操作外部变量，防止空循环被编译器优化掉
}


static float coordinate[2];

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);                      // 设置系统中断优先级分组2，4级抢断优先级，4级子优先级

    UART3_Init(115200);                                                  // 初始化串口3，TX_PB10  RX_PB11,openmv
		UART2_Init(115200);																									 // 初始化USRT2：TX-PA2、 RX-PA3,  115200-8-N-1，中断发送、接收,zigbee

    Led_Init();                                                          // 初始化LED
		LCD_Init();																													 // 初始化LCD
		LCD_SetDir(0);																											 // 竖屏模式
		W25Q128_Init(); 																										 //	初始化W25Q128
		Key_Init();																													 // 初始化key
		XPT2046_Init(xLCD.width, xLCD.height, xLCD.dir);
		MyMPU6050_Init();
		MPU6050_DMPInit();
		
		if(xLCD.dir == 0)		
		{
			LCD_GUI_SETUP();	// 加载横屏界面
		}
	
		/**用户自定义的数据包**/
		static u8 usart1_rx_dataPack[100];	//用于存放接收数据的数组（只包含有效数据）
		static u8 usart1_rx_dataPack_length = 0;	//读取数据包的长度
		static u8 usart1_rx_dataPack_valid_length = 0;	//读取数据包有效数据个数
		static u8 usart1_tx_dataPack[10];		//用于发送的数据
	
		static u8 usart2_rx_dataPack[100];	//用于存放接收数据的数组（只包含有效数据）
		static u8 usart2_rx_dataPack_length = 0;	//读取数据包的长度
		static u8 usart2_rx_dataPack_valid_length = 0;	//读取数据包有效数据个数
		static u8 usart2_tx_dataPack[10];		//用于发送的数据
		
		static float coordinate[2];	//save lidar current coordinate

    while (1)                                                            // while函数死循环；作用：不能让main函数运行结束，否则会产生硬件错误
    {
        /** 1ms延时 **/
        delay_ms(1);      			// 延时
				
				page_task();
//				char str[30];
//				if (!MPU6050_ReadDMP(&mpu6050_dmp_data.Pitch, &mpu6050_dmp_data.Roll, &mpu6050_dmp_data.Yaw))
//				{
//					//转换为字符格式，显示LCD屏幕
//					sprintf(str, "P:%.2f R:%.2f Y:%.2f", mpu6050_dmp_data.Pitch, mpu6050_dmp_data.Roll, mpu6050_dmp_data.Yaw);
//					LCD_String(10, 50, str, 14, BLACK, WHITE);
//				}

        /** 每500ms闪烁一次蓝色LED **/
        static uint16_t usTimes = 0;                                     // 规律地闪烁蓝灯，以方便外部观察是否正常运行中
        if (usTimes++ >= 500)                                            // 判断是否达到500ms
        {
            usTimes = 0;                                                 // 时间计数清0
            LED_BLUE_TOGGLE;                                             // 闪烁蓝色LED; 本语句是bsp_led.h中的宏定义，采用这样的写法，可减少代码量，提高可读性;
        }
    }
}


// 每个代码文件的末尾，注意要加两个空行

