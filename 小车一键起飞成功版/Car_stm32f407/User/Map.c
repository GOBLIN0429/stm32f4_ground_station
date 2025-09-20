#include <stm32F4xx.h>
#include <string.h>
#include <math.h>
#include "bsp_LCD_ILI9341.h"
#include "bsp_XPT2046.h"
#include "bsp_UART.h"
#include "Map.h"
#include "global.h"

#define OFF_SET 10
#define AREA_SIDE_LENGTH 44

extern const unsigned char map_220_264[ ];               // 地图; 存放于font.h文件中

PageState page_state = MAIN_PAGE;
static u8 init_state = 0;	// 无人机初始化状态
static u8 usart2_rx_dataPack[100];	// 用于存放接收数据的数组（只包含有效数据）
static u8 usart2_rx_dataPack_length = 0;	// 读取数据包的长度
static u8 usart2_rx_dataPack_valid_length = 0;	// 读取数据包有效数据个数
static u8 g_usart2_my_send_pack[100];	// 发送数据包:含包头/内/尾
static float coordinate[2];	// 存放当前雷达坐标数据

/******************************************************************************
 * 函  数： lidar_data_receive
 * 功  能： turn hex coordinate into float
 * 参  数： coordinate: a float array to store x,y float data
					 receive pack: usart1 orginal data pack
 * 返回值： 无
 ******************************************************************************/
void lidar_data_receive(float *coordinate, u8 *receive_pack)
{
	float x_new, y_new;
	memcpy(&x_new, &receive_pack[0], sizeof(float));
	memcpy(&y_new, &receive_pack[4], sizeof(float));
	
	*(coordinate) = x_new;
	*(coordinate+1) = -y_new;
}

/******************************************************************************
 * 函  数： Map_draw_x_y
 * 功  能： 把无人雷达传回的坐标显示在地图上
 * 参  数： coordinate: a float array to store x,y float data
 * 返回值： 无
 ******************************************************************************/
static u16 last_x = OFF_SET + AREA_SIDE_LENGTH/2;
static u16 last_y = OFF_SET + AREA_SIDE_LENGTH/2;
static float last_x_real =0.0;
static float last_y_real = 0.0;
static float total_distance = 0.0;

void Map_draw_x_y(float *coordinate)
{
	float c_x_real = coordinate[0];
	float c_y_real = coordinate[1];
	
	// turn into map coordinates
	u16 c_x = OFF_SET + AREA_SIDE_LENGTH/2 + (int)round((c_x_real*44)/0.8);
	u16 c_y = OFF_SET + AREA_SIDE_LENGTH/2 + (int)round((c_y_real*44)/0.8);
	
	LCD_Cross(last_x,last_y,5,BLUE);
	if (c_x >=10 && c_x <=220 && c_y >=10 && c_y<= 274)	// map limit
	{
		LCD_Cross(c_x, c_y, 5, RED);
		LCD_Line(last_x, last_y, c_x, c_y, GREEN);	// draw line
		last_x = c_x;
		last_y = c_y;
		total_distance += caculate_distance(c_x_real, c_y_real);
		last_x_real = c_x_real;
		last_y_real = c_y_real;
	}
}

/******************************************************************************
 * 函  数： caculate_distance
 * 功  能： 计算路程
 * 参  数： cx:当前x坐标; cy:当前y坐标 （单位:m）
 * 返回值： distance: 计算的路程
 ******************************************************************************/
float caculate_distance(float cx_r, float cy_r)
{
	float dx = cx_r - last_x_real;
	float dy = cy_r - last_y_real;
	float distance = sqrt(dx * dx + dy * dy);
	if (distance <0.06)
	{
		return 0;
	}
	return distance;
}

/******************************************************************************
 * 函  数： LCD_GUI_SETUP
 * 功  能： LCD主页面
 * 参  数： 无
 * 返回值： 无
 ******************************************************************************/
void LCD_GUI_SETUP(void)
{
	// 全屏背景-黑屏
	LCD_Fill(0, 0,  xLCD.width,  xLCD.height, BLACK);
	LCD_String(12,  0, "无人机小车控制界面", 24, WHITE, BLACK);
	LCD_Fill(10,40,105,65,WHITE);
	LCD_String(10,40,"一键起飞",20,BLACK,WHITE);
	LCD_String(90, 300, "初始化:NO", 16, WHITE, BLACK);
}

/******************************************************************************
 * 函  数： LCD_GUI_MAP
 * 功  能： LCD的MAP页面
 * 参  数： 无
 * 返回值： 无
 ******************************************************************************/
void LCD_GUI_MAP(void)
{
	/**LCD屏幕初始化操作**/
	LCD_Fill(0,0,240,320,BLACK);																				 // 填充整个背景
	/*地图x=10,y=10,w=220,h=264,一个区域为44x44*/
	LCD_Image(10,10,220,264,map_220_264);
	LCD_Fill(10,284,220,310,WHITE);
	LCD_String(20,290,"ODO(m):",16,BLACK,WHITE);
}

u8 check_drone_state(void)
{
	if(USART2_Get_RxPack_Flag())	// 接收到数据
	{
		USART2_Get_RxPack(usart2_rx_dataPack, &usart2_rx_dataPack_length, &usart2_rx_dataPack_valid_length);//读取数据包
		char str[30];
		//转换为字符格式，显示LCD屏幕
		sprintf(str, "%d", usart2_rx_dataPack[15]);
		LCD_String(10, 50, str, 14, BLACK, WHITE);
		if (usart2_rx_dataPack[15] == 1)		//若初始化完成
		{
			LCD_Fill(80,280,240,320,BLACK);	//刷新屏幕
			LCD_String(90, 300, "初始化:OK", 16, WHITE, BLACK);
			LCD_Fill(0,280,80,320,BLACK);
			LCD_String(10,300,"通讯成功！",16,BLACK,GREEN);
			return 1;
		}
		else if (usart2_rx_dataPack[15] == 2)	// MaixCam超时
		{
			LCD_Fill(80,280,240,320,BLACK);
			LCD_String(90,300,"初始化:相机NO",16,BLACK,RED);
			return 2;
		}
		else if (usart2_rx_dataPack[15] == 3) // 雷达超时
		{
			LCD_Fill(80,280,240,320,BLACK);
			LCD_String(90,300,"初始化:雷达NO",16,BLACK,RED);
			return 3;
		}
	}
	else	// 没收到无人机返回值
	{
		LCD_String(10,300,"无应答",16,BLACK,RED);
		return 0;
	}
}
/******************************************************************************
 * 函  数： page_task
 * 功  能： 屏幕菜单作业函数，在主函数中调用即可
 * 参  数： 无
 * 返回值： 无
 ******************************************************************************/

void page_task(void)
{
	switch (page_state)
	{	// 根据当前状态执行不同的逻辑
		case (MAIN_PAGE):
			init_state = check_drone_state();	// 读取无人机状态并显示
			if (init_state == 1)
			{
				zigbee_data.is_receive = 1;
				UART2_SendMyPack(0,0,0,0,0,0,0,zigbee_data.is_receive);
				page_state = ONE_KEY_TAKE_OFF_PUSH;
			}
			break;
		case (ONE_KEY_TAKE_OFF_PUSH):
			if(XPT2046_IsPressed())
			{
				u16 x_val = XPT2046_GetX();
				u16 y_val = XPT2046_GetY();
				//LCD_DrawPoint(XPT2046_GetX(), XPT2046_GetY(), GREEN);          // 在按下的位置，画点; 用于测试
				static char str[20] = {0};                                     // 新建数组，用于存放坐标字符串
				sprintf(str, "X:%3d  Y:%3d", XPT2046_GetX(), XPT2046_GetY());  // 格式化坐标字符串
				LCD_String(78, 200, str, 16, WHITE, BLACK);                     // 显示坐标字符串
				if (x_val>=10 && x_val<=105 && y_val >= 40 && y_val<=65)	// 点击到一键起飞
				{
					zigbee_data.one_key_take_off = 1;
					page_state = ONE_KEY_TAKE_OFF;
				}
			}
			break;
		case (ONE_KEY_TAKE_OFF):
			UART2_SendMyPack(0,0,0,0,0,0,zigbee_data.one_key_take_off,0); // 发送飞控起飞标志位
			if (USART2_Get_RxPack_Flag())
			{
				USART2_Get_RxPack(usart2_rx_dataPack, &usart2_rx_dataPack_length, &usart2_rx_dataPack_valid_length);//读取数据包
				if(usart2_rx_dataPack[14])	// 无人机返回确认接受标志
				{
					zigbee_data.one_key_take_off = 0;
					page_state = MAP;
					LCD_GUI_MAP(); // 加载地图页面
				}
			}
			break;
		case (MAP):
			if (USART2_Get_RxPack_Flag())
			{
				USART2_Get_RxPack(usart2_rx_dataPack, &usart2_rx_dataPack_length, &usart2_rx_dataPack_valid_length);//读取数据包
				lidar_data_receive(coordinate, usart2_rx_dataPack); // 处理雷达数据
				Map_draw_x_y(coordinate);	// 在地图上画出来
				static char str[20];
				//sprintf(str, "X:%.3f  Y:%.3f", coordinate[0], coordinate[1]); 
				//LCD_String(60,270,str,16,BLACK,WHITE);
				sprintf(str, "%.2f", total_distance);
				LCD_String(80,290,str,16,BLACK,WHITE);
			}
			break;
	}
}
