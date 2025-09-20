#include <stm32f4xx.h>
#include "bsp_I2CSoft.h"
#include "MPU6050_Reg.h"
#include "inv_mpu.h"
#include "Delay.h"
#include "inv_mpu_dmp_motion_driver.h"
#include <math.h>

#define MPU6050_ADDRESS        0xD0             //写地址
#define RAD_TO_DEG  57.295779513f  // 180/π
int16_t gyrox,gyroy,gyroz;
int16_t aacx,aacy,aacz;

//陀螺仪方向设置
static signed char gyro_orientation[9] = { 1,  0,  0,
                                           0,  1,  0,
                                           0,  0,  1};
float q0 = 1.0f, q1 = 0.0f, q2 = 0.0f, q3 = 0.0f;
unsigned long sensor_timestamp;
short gyro[3], accel[3], sensors;
unsigned char more;
long quat[4];

//软件模拟I2C

/**
  * 函    数：MPU6050写寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
  * 参    数：Data 要写入寄存器的数据，范围：0x00~0xFF
  * 返 回 值：无
  */
u8 MPU6050_WriteReg(uint8_t RegAddress, uint8_t Data)
{
	I2CSoft_Start();							//I2C起始
	I2CSoft_SendByte(MPU6050_ADDRESS);			//发送从机地址，读写位为0，表示即将写入
	if(I2CSoft_WaitAck()) //等待从机应答，IIC_Wait_Ack该函数的返回值若为1，则表示没有接收到从机的应答信号，IIC通讯结束
	{
		I2CSoft_Stop();
		return 1;
	}
	I2CSoft_SendByte(RegAddress);				//发送寄存器地址
	I2CSoft_WaitAck();							//接收应答
	I2CSoft_SendByte(Data);						//发送要写入寄存器的数据
	if(I2CSoft_WaitAck()) //等待从机应答，IIC_Wait_Ack该函数的返回值若为1，则表示没有接收到从机的应答信号，IIC通讯结束
	{
		I2CSoft_Stop();
		return 1;
	}
	I2CSoft_Stop();								//I2C终止
	return 0;
}

/**
  * @brief  MPU6050指定地址连续写字节函数
  * @param  Addr 器件地址
  * @param  Reg  寄存器地址
  * @param  Len  要写入的数据长度
  * @param  Buf  写入数据的存储区
  * @retval 返回0表示正常，其他表示失败
  */
uint8_t MPU6050_Write_Len(uint8_t Addr, uint8_t Reg, uint8_t Len, uint8_t *Buf)
{
	I2CSoft_Start();							//I2C起始
	I2CSoft_SendByte((Addr << 1) | 0x00);    //发送器件地址+写命令
	if(I2CSoft_WaitAck())    //等待应答
	{
		I2CSoft_Stop();
		return 1;
	}
    I2CSoft_SendByte(Reg);	  //写寄存器地址
    if(I2CSoft_WaitAck())    //等待应答
	{
		I2CSoft_Stop();
		return 1;
	}
	while(Len--)
	{
		I2CSoft_SendByte(*Buf++);    //发送数据
		if(I2CSoft_WaitAck())     //等待ACK
		{
			I2CSoft_Stop();
			return 1;
		}
	}
    I2CSoft_Stop();
	return 0;
} 


/**
  * 函    数：MPU6050读寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
  * 返 回 值：读取寄存器的数据，范围：0x00~0xFF
  */
uint8_t MPU6050_ReadReg(uint8_t RegAddress)
{
	uint8_t Data;
	
	I2CSoft_Start();							//I2C起始
	I2CSoft_SendByte(MPU6050_ADDRESS);			//发送从机地址，读写位为0，表示即将写入
	I2CSoft_WaitAck();							//接收应答
	I2CSoft_SendByte(RegAddress);				//发送寄存器地址
	I2CSoft_WaitAck();							//接收应答
	
	I2CSoft_Start();							//I2C重复起始
	I2CSoft_SendByte(MPU6050_ADDRESS | 0x01);	//发送从机地址，读写位为1，表示即将读取
	I2CSoft_WaitAck();							//接收应答
	Data = I2CSoft_ReadByte();					//接收指定寄存器的数据
	I2CSoft_NAck();								//发送应答，给从机非应答，终止从机的数据输出
	I2CSoft_Stop();								//I2C终止
	
	return Data;
}

/**
  * @brief  MPU6050指定地址连续读字节函数
  * @param  Addr 器件地址
  * @param  Reg  寄存器地址
  * @param  Len  要读取的数据长度
  * @param  Buf  读取数据的存储区
  * @retval 返回0表示正常，其他表示失败
  */
uint8_t MPU6050_Read_Len(uint8_t Addr, uint8_t Reg, uint8_t Len, uint8_t *Buf)
{
	I2CSoft_Start();
	I2CSoft_SendByte((Addr << 1) | 0x00);    //发送器件地址+写命令
	if(I2CSoft_WaitAck())
	{
		I2CSoft_Stop();
		return 1;
	}
	I2CSoft_SendByte(Reg);      //写寄存器地址
	if(I2CSoft_WaitAck())    //等待应答
	{
		I2CSoft_Stop();
		return 1;
	}
	I2CSoft_Start();
	I2CSoft_SendByte((Addr << 1) | 0x01);    //发送器件地址+读命令
	if(I2CSoft_WaitAck())    //等待应答
	{
		I2CSoft_Stop();
		return 1;
	}
	while(Len--)
	{
		*Buf++ = I2CSoft_ReadByte();    //读数据
		if(Len)  {I2CSoft_Ack();}     //发送ACK
		else     {I2CSoft_NAck();}     //发送nACK	
	}
	I2CSoft_Stop();
	return 0;
}

//设置MPU6050的陀螺仪传感器满量程范围
//FS_SEL：0,±250dps;1,±500dps;2,±1000dps;3,±2000dps
//返回值：0，设置成功
//		其他，设置失败
u8 MPU6050_Set_Gyro_Fsr(u8 FS_SEL)
{
	return MPU6050_WriteReg(MPU_GYRO_CFG_REG,FS_SEL<<3); //设置陀螺仪配置寄存器的位3和位4，这里选择量程3,±2000dps，所以配置为3即可
}


//设置MPU6050加速度传感器满量程范围
//AFS_SEL:：0,±2g;1,±4g;2,±8g;3,±16g
//返回值:0,设置成功
//    其他,设置失败 
u8 MPU6050_Set_Accel_Fsr(u8 AFS_SEL)
{
	return MPU6050_WriteReg(MPU_ACCEL_CFG_REG,AFS_SEL<<3); //配置加速度传感器配置寄存器的位3和位4，所以需要左移三位，这里设置0,±2g;
}
//设置MPU6050的数字低通滤波器
//PinLv：数字低通滤波频率
//返回值:0,设置成功
//    其他,设置失败 
u8 MPU6050_Set_LPF(u16 PinLv)
{
	u8 Data=0;
	if(PinLv>=188)  //这里解释一下，为什么分别设置数字低通滤波频率为188 98 42 20 10 并且得到的低通滤波频率为1 2 3 4 5 6
					//首先设置MPU6050的数字低通滤波器其实质是设置配置寄存器的低3位，根据官方MPU6050寄存器手册
		Data=1;     //当设置的数字低通滤波器频率大于188Hz时，配置寄存器的低三位写入001，也就是1
	else if(PinLv>=98)
		Data=2;		//当设置的数字低通滤波器频率大于98Hz时，配置寄存器的低三位写入010，也就是2
	else if(PinLv>=42)
		Data=3;		//当设置的数字低通滤波器频率大于42Hz时，配置寄存器的低三位写入011，也就是3
	else if(PinLv>=20)
		Data=4;		//当设置的数字低通滤波器频率大于20Hz时，配置寄存器的低三位写入100，也就是4
	else if(PinLv>=10)
		Data=5;		//当设置的数字低通滤波器频率大于10Hz时，配置寄存器的低三位写入101，也就是5
	else
		Data=6;		//其他情况下均写入111，表示6
	return MPU6050_WriteReg(MPU_CFG_REG,Data);  //通过写配置寄存器的第三位即可设置数字低通滤波器
    //#define MPU_CFG_REG				0X1A	//配置寄存器
}
//设置MPU6050采样率
//Rate：4~1000Hz
//返回值:0,设置成功
//    其他,设置失败 
u8 MPU6050_Set_Rate(u16 Rate) //这里一定要假设MPU6050的输出频率为1Khz，输出频率可以是1Khz或者8Khz，其值和数字低通滤波器的设置有关，当数字低通滤波器的低三位写入0或者7时，为8Khz，其余均是1Khz
{
	u8 Data;  //定义Data是采样率分频寄存器写入的8位数值
	if(Rate>1000) //设置范围
		Rate=1000;
	if(Rate<4)    //设置范围
		Rate=4;
	Data=1000/Rate-1;  //采样频率 = 陀螺仪输出频率 / (1+SMPLRT_DIV)  其中SMPLRT_DIV就是Data，寄存器中写入的值
	//采样频率 = 陀螺仪输出频率 / (1+Data) 其中输出频率是1Khz
	Data=MPU6050_WriteReg(MPU_SAMPLE_RATE_REG,Data); //设置数字低通滤波器
	return MPU6050_Set_LPF(Rate/2); //自动设置数字低通滤波器为采样频率的一半
}

/**
  * 函    数：MPU6050初始化
  * 参    数：无
  * 返 回 值：无
  */
void MPU6050_Init(void)
{
	u8 res;
	I2CSoft_Init();									//先初始化底层的I2C
	
	/*MPU6050寄存器初始化，需要对照MPU6050手册的寄存器描述配置，此处仅配置了部分重要的寄存器*/
	MPU6050_WriteReg(MPU_PWR_MGMT1_REG,0X80);		//复位MPU6050
	Delay_ms(100);
	MPU6050_WriteReg(MPU_PWR_MGMT1_REG,0X00);	//唤醒MPU6050 
	MPU6050_Set_Gyro_Fsr(3);					//陀螺仪传感器,±2000dps
	MPU6050_Set_Accel_Fsr(0);					//加速度传感器,±2g
	MPU6050_Set_Rate(50);						//设置采样率50Hz
	MPU6050_WriteReg(MPU_INT_EN_REG,0X00);	//关闭所有中断
	MPU6050_WriteReg(MPU_USER_CTRL_REG,0X00);	//I2C主模式关闭
	MPU6050_WriteReg(MPU_FIFO_EN_REG,0X00);	//关闭FIFO
	MPU6050_WriteReg(MPU_INTBP_CFG_REG,0X80);	//INT引脚低电平有效
	res=MPU6050_ReadReg(MPU_DEVICE_ID_REG);   //通过读取WHO_AM_I寄存器获取MPU6050的ID
	if(res==MPU_Address)//器件ID正确   //判断ID是否是0X68
	{
        //配置系统时钟源并使能角速度传感器和加速度传感器
		MPU6050_WriteReg(MPU_PWR_MGMT1_REG,0X01);	//设置CLKSEL,PLL X轴为参考 通过设置电源管理寄存器1的最低位，设置系统时钟为001
		MPU6050_WriteReg(MPU_PWR_MGMT2_REG,0X00);	//加速度与陀螺仪都工作  通过设置电源管理寄存器2的所有位为0来使能加速度计和陀螺仪，设置为1则加速度计和陀螺仪的X,Y,Z轴进入待机模式
		MPU6050_Set_Rate(50);						//设置采样率为50Hz
 	}
}

/**
  * 函    数：MPU6050获取ID号
  * 参    数：无
  * 返 回 值：MPU6050的ID号
  */
uint8_t MPU6050_GetID(void)
{
	return MPU6050_ReadReg(MPU_DEVICE_ID_REG);		//返回WHO_AM_I寄存器的值
}

/**
  * 函    数：MPU6050获取数据
  * 参    数：AccX AccY AccZ 加速度计X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 参    数：GyroX GyroY GyroZ 陀螺仪X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 返 回 值：无
  */
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
						int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
	uint8_t DataH, DataL;								//定义数据高8位和低8位的变量
	
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_H);		//读取加速度计X轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_L);		//读取加速度计X轴的低8位数据
	*AccX = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
			
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_YOUT_H);		//读取加速度计Y轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_YOUT_L);		//读取加速度计Y轴的低8位数据
	*AccY = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
			
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_ZOUT_H);		//读取加速度计Z轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_ZOUT_L);		//读取加速度计Z轴的低8位数据
	*AccZ = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
			
	DataH = MPU6050_ReadReg(MPU6050_GYRO_XOUT_H);		//读取陀螺仪X轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_GYRO_XOUT_L);		//读取陀螺仪X轴的低8位数据
	*GyroX =(DataH << 8) | DataL;						//数据拼接，通过输出参数返回
			
	DataH = MPU6050_ReadReg(MPU6050_GYRO_YOUT_H);		//读取陀螺仪Y轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_GYRO_YOUT_L);		//读取陀螺仪Y轴的低8位数据
	*GyroY =(DataH << 8) | DataL;						//数据拼接，通过输出参数返回
			
	DataH = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_H);		//读取陀螺仪Z轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_L);		//读取陀螺仪Z轴的低8位数据
	*GyroZ = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
}

#define q30  1073741824.0f //用于归一化四元数

#define DEFAULT_MPU_HZ  (200) //DMP采样频率200Hz

short gyro[3], accel[3], sensors; //用于读取DMP_FIFO

static  unsigned short inv_row_2_scale(const signed char *row) //用于初始化DMP
{
    unsigned short b;

    if (row[0] > 0)
        b = 0;
    else if (row[0] < 0)
        b = 4;
    else if (row[1] > 0)
        b = 1;
    else if (row[1] < 0)
        b = 5;
    else if (row[2] > 0)
        b = 2;
    else if (row[2] < 0)
        b = 6;
    else
        b = 7;      // error
    return b;

}

static  unsigned short inv_orientation_matrix_to_scalar(
    const signed char *mtx) //用于初始化DMP
{
    unsigned short scalar;
    scalar = inv_row_2_scale(mtx);
    scalar |= inv_row_2_scale(mtx + 3) << 3;
    scalar |= inv_row_2_scale(mtx + 6) << 6;

    return scalar;

}

static void run_self_test(void) //用于初始化DMP
{
    int result;
    long gyro[3], accel[3];

    result = mpu_run_self_test(gyro, accel);
    if (result == 0x5) {
        /* Test passed. We can trust the gyro data here, so let's push it down
         * to the DMP.
         */
        float sens;
        unsigned short accel_sens;
        mpu_get_gyro_sens(&sens);
        gyro[0] = (long)(gyro[0] * sens);
        gyro[1] = (long)(gyro[1] * sens);
        gyro[2] = (long)(gyro[2] * sens);
        dmp_set_gyro_bias(gyro);
        mpu_get_accel_sens(&accel_sens);
        accel[0] *= accel_sens;
        accel[1] *= accel_sens;
        accel[2] *= accel_sens;
        dmp_set_accel_bias(accel);
    }

}

// DMP（数字运动处理器）初始化函数
void DMP_Init(void)
{ 
    u8 temp[1]={0};
    temp[0] = MPU6050_GetID();          // 读取MPU6050设备ID
    if(temp[0]!=0x68) NVIC_SystemReset(); // 校验设备ID是否为0x68（正常值），错误则系统复位

    // 主初始化流程
    if(!mpu_init()) // 成功返回0，初始化MPU6050底层,与步骤7相呼应
    {
        // 配置传感器使能状态
        if(!mpu_set_sensors(INV_XYZ_GYRO | INV_XYZ_ACCEL)) {} // 启用陀螺仪和加速度计的三轴数据
        
        // FIFO配置
        if(!mpu_configure_fifo(INV_XYZ_GYRO | INV_XYZ_ACCEL)) {} // 配置FIFO存储陀螺仪和加速度计数据
        
        // 采样率设置
        if(!mpu_set_sample_rate(DEFAULT_MPU_HZ)) {} // 设置采样率为默认值（典型值如100Hz）
        
        // DMP固件加载
        if(!dmp_load_motion_driver_firmware()) {} // 加载DMP运动驱动固件
        
        // 方向矩阵配置
        if(!dmp_set_orientation(inv_orientation_matrix_to_scalar(gyro_orientation))) {} // 设置传感器方向校准矩阵
        
        // 启用DMP特性
        if(!dmp_enable_feature(DMP_FEATURE_6X_LP_QUAT | DMP_FEATURE_TAP |  // 启用6轴低功耗四元数 | 敲击检测
                DMP_FEATURE_ANDROID_ORIENT | DMP_FEATURE_SEND_RAW_ACCEL |   // Android方向识别 | 原始加速度数据
                DMP_FEATURE_SEND_CAL_GYRO | DMP_FEATURE_GYRO_CAL)) {}       // 校准后的陀螺仪数据 | 陀螺仪校准
        
        // FIFO速率设置
        if(!dmp_set_fifo_rate(DEFAULT_MPU_HZ)) {} // 设置DMP输出速率与采样率同步
        
        run_self_test(); // 运行自检程序（校准传感器）
        
        // 启用DMP
        if(!mpu_set_dmp_state(1)) {} // 激活DMP功能（1=启用，0=关闭）
    }

}

#define alpha 0.98  // 滤波系数，0.98 对应于加速度计和陀螺仪各占 98% 和 2% 的权重

float roll, pitch, yaw;  // 欧拉角

void updateQuaternion(float ax, float ay, float az, float gx, float gy, float gz, float dt)
{
    float norm;
    float wx, wy, wz;  // 陀螺仪角速度
    float q0_temp, q1_temp, q2_temp, q3_temp;

    // 1. 计算加速度计的姿态
    norm = sqrt(ax * ax + ay * ay + az * az);
    if (norm == 0) return;  // 防止除零
    ax /= norm;
    ay /= norm;
    az /= norm;

    // 计算加速度计的欧拉角（roll, pitch）
    pitch = asin(-ax);
    roll = atan2(ay, az);
    
    // 2. 计算陀螺仪角速度
    gx = gx * RAD_TO_DEG;  // 转换到弧度
    gy = gy * RAD_TO_DEG;
    gz = gz * RAD_TO_DEG;

    // 3. 使用互补滤波更新四元数
    wx = gx + q1 * gz - q2 * gy;
    wy = gy - q0 * gz + q3 * gx;
    wz = gz + q0 * gy - q1 * gx;

    q0_temp = q0 + (-q1 * gx - q2 * gy - q3 * gz) * dt;
    q1_temp = q1 + (q0 * gx + q2 * gz - q3 * gy) * dt;
    q2_temp = q2 + (q0 * gy - q1 * gz + q3 * gx) * dt;
    q3_temp = q3 + (q0 * gz + q1 * gy - q2 * gx) * dt;

    // 4. 归一化四元数
    norm = sqrt(q0_temp * q0_temp + q1_temp * q1_temp + q2_temp * q2_temp + q3_temp * q3_temp);
    q0 = q0_temp / norm;
    q1 = q1_temp / norm;
    q2 = q2_temp / norm;
    q3 = q3_temp / norm;

    // 5. 将四元数转换为欧拉角
    roll  = atan2(2 * (q0 * q1 + q2 * q3), 1 - 2 * (q1 * q1 + q2 * q2));
    pitch = asin(2 * (q0 * q2 - q3 * q1));
    yaw   = atan2(2 * (q0 * q3 + q1 * q2), 1 - 2 * (q2 * q2 + q3 * q3));
}

u8 MPU6050_DMP_Get_Data(float *pitch, float *roll, float *yaw)
{
	
    MPU6050_GetData(&aacx,&aacy,&aacz,&gyrox,&gyroy,&gyroz);
	updateQuaternion(aacx,aacy,aacz,gyrox,gyroy,gyroz,0.02);
	*roll  = atan2(2 * (q0 * q1 + q2 * q3), 1 - 2 * (q1 * q1 + q2 * q2));
    *pitch = asin(2 * (q0 * q2 - q3 * q1));
    *yaw   = atan2(2 * (q0 * q3 + q1 * q2), 1 - 2 * (q2 * q2 + q3 * q3));
    return 0;
}

