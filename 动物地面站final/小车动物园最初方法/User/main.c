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
#include "bsp_XPT2046.h"
#include "stm32f4xx_tim.h"
#include "GPIO.h"
#include "math.h"
#include "Timer.h"
#include "inv_mpu.h"
#include "navigation.h"
#include "Delay.h"
/**==================================================================================================================
** 2025电赛地面站
====================================================================================================================*/
static u8 usart2_rx_dataPack[100];	//用于存放接收数据的数组（只包含有效数据）
static u8 usart2_rx_dataPack_length = 0;	//读取数据包的长度
static u8 usart2_rx_dataPack_valid_length = 0;	//读取数据包有效数据个数
static u8 usart3_rx_dataPack[100];	//用于存放接收数据的数组（只包含有效数据）
static u8 usart3_rx_dataPack_length = 0;	//读取数据包的长度
static u8 usart3_rx_dataPack_valid_length = 0;	//读取数据包有效数据个数
u8 num1 = 0;
u8 num2 = 0;
u8 num3 = 0;
u8 num4 = 0;
u8 num5 = 0;
char buf[64];
// 目标点，初始化为100
static u8 mission_step = 0;
u8 obstacles[3][2];

void USART_SendString(const char *str) {
    while (*str) {
        USART_SendData(USART1, *str++);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    }
}

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);                // 设置系统中断优先级分组2; 全局只需设置一次; 如果在不同地方设置了多次，以最后一次设置为准;
		Led_Init();       
		UART1_Init(115200);		
		UART2_Init(115200);	
		UART3_Init(115200);																						 // 初始化USRT2：TX-PA2、 RX-PA3,  115200-8-N-1，中断发送、接收,与无人机
//	UART3_SendString("n0.val=100\xff\xff\xff");
	while (1)
	{
		switch(mission_step)
		{
			case 0:
				//USART3_Get_RxPack(usart3_rx_dataPack, &usart3_rx_dataPack_length, &usart3_rx_dataPack_valid_length);
				if (USART3_Get_RxPack_Flag())
				{
					USART3_Get_RxPack(usart3_rx_dataPack, &usart3_rx_dataPack_length, &usart3_rx_dataPack_valid_length);//读取数据包
					// 读禁飞区数据，顺序为串口屏x，串口屏y，向右n格，向下n格
					if(usart3_rx_dataPack[2]==1)
					{
						u8 i;
						for(i=0;i<3;i++)
						{
						obstacles[i][0]=usart3_rx_dataPack[0];
						obstacles[i][1]=usart3_rx_dataPack[1]+i;
						}
					}
					if(usart3_rx_dataPack[3]==1)
					{
						u8 i;
						for(i=0;i<3;i++)
						{
						obstacles[i][0]=usart3_rx_dataPack[0]+i;
						obstacles[i][1]=usart3_rx_dataPack[1];
						}
					}
//					sprintf(buf, "(%d,%d,%d,%d,%d,%d)\r\n",obstacles[0][0],obstacles[0][1],obstacles[1][0],obstacles[1][1],obstacles[2][0],obstacles[2][1]);
//					//sprintf(buf, "(%d,%d,%d,%d,%d,%d)\r\n",usart3_rx_dataPack[0],usart3_rx_dataPack[1],usart3_rx_dataPack[2],usart3_rx_dataPack[3],usart3_rx_dataPack[4],usart3_rx_dataPack[5]);
//					USART_SendString(buf);
					mission_step++;
				}
					//点击屏幕设置障碍区域，传入
					//串口屏幕传来obstacle，给obstacles赋值，lz交给你了
				//dsdsdsd
				//mission_step++;
				break;
			case 1:
					//计算两侧障碍的坐标
					cal_target(&zigbee_data_send.obstacle_x1,&zigbee_data_send.obstacle_y1,&zigbee_data_send.obstacle_x2,&zigbee_data_send.obstacle_y2,obstacles);
//					sprintf(buf, "11(%d,%d,%d,%d)\r\n", zigbee_data_send.obstacle_x1, zigbee_data_send.obstacle_y1,zigbee_data_send.obstacle_x2,zigbee_data_send.obstacle_y2);
//					USART_SendString(buf);
					mission_step++;
				break;
			case 2:
					//障碍区域坐标转换并发送给无人机
//					sprintf(buf, "send\r\n");
//					USART_SendString(buf);
					// 一直发送障碍坐标，直到无人机接收
//					if (USART2_Get_RxPack_Flag())
//					{
//						USART2_Get_RxPack(usart2_rx_dataPack, &usart2_rx_dataPack_length, &usart2_rx_dataPack_valid_length);//读取数据包
//						// 无人机确认接受标志位置1时
//						if(usart2_rx_dataPack[15])
//						{
//							mission_step++;
//						}
//					}
					for (int i =0; i<10; i++)
					{
						UART2_SendMyPack(zigbee_data_send.obstacle_x1,zigbee_data_send.obstacle_y1,zigbee_data_send.obstacle_x2,zigbee_data_send.obstacle_y2,0,0,0,0);
						Delay_ms(200);
					}
					mission_step++;
					
					//sxdsdsdsdsd
					//mission_step++;
				break;
			case 3:
					mission_step++;
				break;
			case 4:
					sprintf(buf, "t\r\n");
					USART_SendString(buf);
					//发送路径给串口屏，lz交给你了
					mission_step++;//画路径在串口屏设置时就已画好，无需通信
				break;
			case 5:
					// 接收无人机传来的数据，直到无人机发来结束标志位
					if (USART2_Get_RxPack_Flag())
					{
//							for(int i=0;i<5;i++)
//							{
//								UART2_SendMyPack(0,0,0,0,0,0,0,1);
//							}
							USART2_Get_RxPack(usart2_rx_dataPack, &usart2_rx_dataPack_length, &usart2_rx_dataPack_valid_length);//读取数据包
//							sprintf(buf, "(%d,%d,%d,%d,%d)\r\n",usart2_rx_dataPack[8],usart2_rx_dataPack[9],usart2_rx_dataPack[10],usart2_rx_dataPack[11],usart2_rx_dataPack[12]);
//							USART_SendString(buf);
							// 读动物数据，例如monkey代表类别，monkey中的数字代表个数
							if(usart2_rx_dataPack[8]!=0)
							{
								zigbee_data_receive.monkey += usart2_rx_dataPack[8];
								UART3_SendString("page0.monkey.val=%d\xff\xff\xff",zigbee_data_receive.monkey);
								UART3_SendString("page1.monkey.val=%d\xff\xff\xff",zigbee_data_receive.monkey);
							}
							if(usart2_rx_dataPack[9]!=0)
							{
								zigbee_data_receive.wolf += usart2_rx_dataPack[9];
								UART3_SendString("page0.wolf.val=%d\xff\xff\xff",zigbee_data_receive.wolf);
								UART3_SendString("page1.wolf.val=%d\xff\xff\xff",zigbee_data_receive.wolf);
								UART3_SendString("page1.wolf%d.txt=\"(A%d,B%d)\"\xff\xff\xff",num2,zigbee_data_receive.target_x,zigbee_data_receive.target_y);//num:第几个坐标
								num2++;
							}
							if(usart2_rx_dataPack[10]!=0)
							{
								zigbee_data_receive.elephant += usart2_rx_dataPack[10];
								UART3_SendString("page0.elephant.val=%d\xff\xff\xff",zigbee_data_receive.elephant);
								UART3_SendString("page1.elephant.val=%d\xff\xff\xff",zigbee_data_receive.elephant);
								UART3_SendString("page1.elephant%d.txt=\"(A%d,B%d)\"\xff\xff\xff",num1,zigbee_data_receive.target_x,zigbee_data_receive.target_y);//num:第几个坐标
								num1++;
							}
							if(usart2_rx_dataPack[11]!=0)
							{
								zigbee_data_receive.tiger += usart2_rx_dataPack[11];
								UART3_SendString("page0.tiger.val=%d\xff\xff\xff",zigbee_data_receive.tiger);
								UART3_SendString("page1.tiger.val=%d\xff\xff\xff",zigbee_data_receive.tiger);
							}
							if(usart2_rx_dataPack[12]!=0)
							{
								zigbee_data_receive.peacock += usart2_rx_dataPack[12];
								UART3_SendString("page0.peacock.val=%d\xff\xff\xff",zigbee_data_receive.peacock);
								UART3_SendString("page1.peacock.val=%d\xff\xff\xff",zigbee_data_receive.peacock);
							}
							if(usart2_rx_dataPack[0])
							{
								zigbee_data_receive.target_x = usart2_rx_dataPack[0];
							}
							if(usart2_rx_dataPack[1])
							{
								zigbee_data_receive.target_y = usart2_rx_dataPack[1];
							}
							//////////////////////////////
							//!!此处应发送动物数据到串口屏!!//
							//调用上面的zigbee_data_receive即可
							//发送完后要清零zigbee_data.receive
							//用这句reset_animal();

//							UART3_SendString("page0.peacock.val=%d\xff\xff\xff",zigbee_data_receive.peacock);
//							UART3_SendString("page0.tiger.val=%d\xff\xff\xff",zigbee_data_receive.tiger);
//							UART3_SendString("page0.monkey.val=%d\xff\xff\xff",zigbee_data_receive.monkey);
//							UART3_SendString("page0.wolf.val=%d\xff\xff\xff",zigbee_data_receive.wolf);
//							UART3_SendString("page0.elephant.val=%d\xff\xff\xff",zigbee_data_receive.elephant);
							
//							UART3_SendString("page1.peacock.val=%d\xff\xff\xff",zigbee_data_receive.peacock);
//							UART3_SendString("page1.tiger.val=%d\xff\xff\xff",zigbee_data_receive.tiger);
//							UART3_SendString("page1.monkey.val=%d\xff\xff\xff",zigbee_data_receive.monkey);
//							UART3_SendString("page1.wolf.val=%d\xff\xff\xff",zigbee_data_receive.wolf);
//							UART3_SendString("page1.elephant.val=%d\xff\xff\xff",zigbee_data_receive.elephant);
							
							zigbee_data_receive.target_x = 10-zigbee_data_receive.target_x ;
							
							if(usart2_rx_dataPack[10])
							{
								UART3_SendString("page1.elephant%d.txt=\"(A%d,B%d)\"\xff\xff\xff",num1,zigbee_data_receive.target_x,zigbee_data_receive.target_y);//num:第几个坐标
								num1++;
							}
							if(usart2_rx_dataPack[9])
							{
								UART3_SendString("page1.wolf%d.txt=\"(A%d,B%d)\"\xff\xff\xff",num2,zigbee_data_receive.target_x,zigbee_data_receive.target_y);//num:第几个坐标
								num2++;
							}
							if(usart2_rx_dataPack[12])
							{
								UART3_SendString("page1.peacock%d.txt=\"(A%d,B%d)\"\xff\xff\xff",num3,zigbee_data_receive.target_x,zigbee_data_receive.target_y);//num:第几个坐标
								num3++;
							}
							if(usart2_rx_dataPack[11])
							{
								UART3_SendString("page1.tiger%d.txt=\"(A%d,B%d)\"\xff\xff\xff",num4,zigbee_data_receive.target_x,zigbee_data_receive.target_y);//num:第几个坐标
								num4++;
							}
							if(usart2_rx_dataPack[8])
							{
								UART3_SendString("page1.monkey%d.txt=\"(A%d,B%d)\"\xff\xff\xff",num5,zigbee_data_receive.target_x,zigbee_data_receive.target_y);//num:第几个坐标
								num5++;
							}
							
							//确认接受
						}
						// 若发来结束标志位
						if(usart2_rx_dataPack[14])
						{
							mission_step++;
						}
				break;
			case 6:
			//写入坐标
			
				break;
			default:
					break;
		}
	}
}


