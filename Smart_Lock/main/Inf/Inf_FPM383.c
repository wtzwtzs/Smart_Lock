#include "Inf_FPM383.h"


uint8_t Inf_FPM383_Ack=0;
uint8_t ReceiveData[100]={1};//为什么初始值设置为1 因为手册中的应答为0的时候代表成功
void Inf_FPM383_Inte_Handler(void)
{
    Inf_FPM383_Ack=1;
}

Com_Status Uart_Write(uint8_t Data[],uint8_t Len)
{
    int Write=uart_write_bytes(UART_NUM_1,Data,Len);
    if(Write==Len)
        return Com_OK;
    else
        return Com_ERROR;
}

Com_Status Uart_Read(uint8_t Len)
{
    //清空缓存
    memset(ReceiveData,1,sizeof(ReceiveData));
    int Read=uart_read_bytes(UART_NUM_1,ReceiveData,Len,2000);
    if(Read==Len)
        return Com_OK;
    else
        return Com_ERROR;
}

//进入睡眠模式
void Inf_FPM383_Sleep(void)
{
    //准备指令集合
    uint8_t cmd[12]={ 0xEF,0x01,              //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x03,              //包长度
                    0x33,                   //指令码
                    0x00,0x37               //校验和
                };
    do
    {
        printf("正在准备进入休眠模式\r\n");
        //发送指令进入睡眠
        Uart_Write(cmd,12);
        //接收应答包
        Uart_Read(12);
    } while (ReceiveData[9]!=0x00);        
    printf("休眠成功！\r\n");

    //开启中断
    gpio_intr_enable(Inf_FPM383_Intr);
}

//测试设备是否正常，读取设备的ID
void Read_ID(void)
{

     uint8_t cmd[]={ 0xEF,0x01,              //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x04,              //包长度
                    0x34,                   //指令码
                    0x00,                   //参数
                    0x00,0x39               //校验和
                };
        //发送指令进入睡眠
        Uart_Write(cmd,13);

        //接收应答包
        Uart_Read(13);

        if(ReceiveData[9]==0x00)
        {
            printf("设备号：%.32s\r\n",&ReceiveData[10]);
        }
        else
        {
            printf("设备号读取失败\r\n");
        }
}

//初始化
void Inf_FPM383_Init(void)
{
    const uart_config_t uart_config = {
        .baud_rate = 57600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    //安装UART驱动
    uart_driver_install(UART_NUM_1, 1024 * 2, 0, 0, NULL, 0);
    //初始化UART
    uart_param_config(UART_NUM_1, &uart_config);
    
    //设置引脚
    uart_set_pin(UART_NUM_1, Inf_FPM383_Tx, Inf_FPM383_Rx, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    //配置中断
    gpio_config_t io_config={0};
    io_config.intr_type=GPIO_INTR_POSEDGE;//上升沿中断
    io_config.mode=GPIO_MODE_INPUT;
    io_config.pin_bit_mask=(1<<Inf_FPM383_Intr);
    io_config.pull_down_en=GPIO_PULLDOWN_ENABLE;
    io_config.pull_up_en=GPIO_PULLUP_DISABLE;

    gpio_config(&io_config);
    //注册回调函数
    gpio_isr_handler_add(Inf_FPM383_Intr,Inf_FPM383_Inte_Handler,(void *)Inf_FPM383_Intr);
    //关闭中断
    gpio_intr_disable(Inf_FPM383_Intr);
    //进入休眠模式
    Inf_FPM383_Sleep();
  
}

void Inf_FPM383_CheckSum(uint8_t cmd[],uint8_t cmd_len)
{
    uint16_t sum=0;
    
    for(uint8_t i=6;i<cmd_len-2;i++)
    {
        sum=sum+cmd[i];
    }
    cmd[cmd_len-2]=(sum>>8);
    cmd[cmd_len-1]=(sum);
}

//读取索引表，获取最小的可用ID号
uint16_t Inf_FPM383_GetMinId()     
{
    
    

    //依次遍历索引，找到最小为0的位置
    for(uint8_t i=10;i<42;i++)       //页码遍历(字节)
    {
        uint8_t byte = ReceiveData[i];
        for(uint8_t j=0;j<8;j++)    //遍历字节内的位数
        {
            if(byte&0x01)
            {
                byte=byte>>1;
            }
            else
            {
                return i*8+j;
            }
        }
        
    }
    //如果全部为1
    return 0;

}

//取消指令函数，play的一环
void Inf_FPM383_Cancel_Command(void)
{
    uint8_t cmd[]={ 0xEF,0x01,              //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x03,              //包长度
                    0x30,                   //指令码
                    '\0','\0'               //校验和
                };
    Inf_FPM383_CheckSum(cmd,12);            //计算校验和
    do
    {
        Uart_Write(cmd,12);                     //发送数据
        Uart_Read(12);                          //获取应答包
    }
    while(ReceiveData[9]!=0x00);
    //取消指令成功
    printf("取消指令成功\r\n");
}

//添加指纹
Com_Status Inf_FPM383_AddFinger(uint16_t Id)      
{

//发送指令集
    uint8_t cmd[]={ 0xEF,0x01,             //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x08,              //包长度
                    0x31,                   //指令码
                    '\0','\0',              //ID号
                    0x01,                   //录入次数
                    0x00,0x17,                   //参数
                    '\0','\0'               //校验和
                    };
    
    cmd[10]=Id>>8;
    cmd[11]=Id;
    Inf_FPM383_CheckSum(cmd,17); 
    //取消指令
    Inf_FPM383_Cancel_Command();                
    Inf_FPM383_Cancel_Command();                     
    Inf_FPM383_Cancel_Command(); 
    Inf_FPM383_Cancel_Command(); 

    Uart_Write(cmd,17);                     //发送指令集    
    while(1)
    {
        Uart_Read(14);                          //接收指令集
        if(ReceiveData[9]==0x01)
        {
            printf("指纹录入失败！\r\n");
            return Com_ERROR;
        }
        else if(ReceiveData[10]==0x06)
        {
            printf("指纹录入成功！\r\n");
            return Com_OK;
        }
    }
}

//验证指纹
Com_Status Inf_FPM383_CheckFinger(void)    
{
    uint8_t cmd[]={ 0xEF,0x01,              //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x08,              //包长度
                    0x32,                   //指令码
                    0x03,              //分数等级
                    0xFF,0xFF,              //ID号
                    0x00,0x06,              //参数
                    '\0','\0'               //校验和
                    };
    Inf_FPM383_CheckSum(cmd,17);
    Uart_Write(cmd,17);
    Uart_Read(17);
    if(ReceiveData[9]==0x00)
    {
        printf("%d号指纹校验成功！\r\n",ReceiveData[12]);
        return Com_OK;
    }
    else
    {
        printf("指纹校验失败\r\n");
        return Com_ERROR;
    }  
}

//获取该指纹的ID号
uint16_t Inf_FPM383_GetFingerPri_ID(void)
{
    uint8_t cmd[]={ 0xEF,0x01,              //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x08,              //包长度
                    0x32,                   //指令码
                    0x03,              //分数等级
                    0xFF,0xFF,              //ID号
                    0x00,0x06,              //参数
                    '\0','\0'               //校验和
                    };
    Inf_FPM383_CheckSum(cmd,17);
    Uart_Write(cmd,17);
    Uart_Read(17);
    if(ReceiveData[9]==0x00)
    {
        return ReceiveData[12];
    }
    else
    {
        return -1;
    }               
}

 //删除某一个指纹
Com_Status Inf_FPM383_DelFinger(uint16_t id)     
{
    uint8_t cmd[]={ 0xEF,0x01,              //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x07,              //包长度
                    0x0c,                   //指令码
                    '\0','\0',              //页码
                    0x00,0x01,              //删除个数
                    '\0','\0'               //校验和
                    };
   //补充校验和
   Inf_FPM383_CheckSum(cmd,16);
    Uart_Write(cmd,16);
    Uart_Read(12);
    if(ReceiveData[9]==0x00)
    {
        printf("删除成功\r\n");
        return Com_OK;
    }
    else
    {
        printf("指纹删除失败\r\n");
        return Com_ERROR;
    }
}

//删除所有指纹
Com_Status Inf_FPM383_DelAll_Finger(void)      
{
    uint8_t cmd[]={ 0xEF,0x01,              //包头
                    0xFF,0xFF,0xFF,0xFF,    //设备地址
                    0x01,                   //包标识
                    0x00,0x03,              //包长度
                    0x0d,                   //指令码
                    0x00,0x01               //校验和
                    };
    Uart_Write(cmd,12);
    Uart_Read(12);
    if(ReceiveData[9]==0x00)
    {        
        return Com_OK;
    }
    else
    {
        return Com_ERROR;
    }

}