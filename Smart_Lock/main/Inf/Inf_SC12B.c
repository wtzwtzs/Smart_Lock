#include "Inf_SC12B.h"

void SC128_write(uint8_t addrs,uint8_t Data);
uint8_t SC128_read(uint8_t Addr);

//定义一个按键被按下的标记位
uint8_t Int_Ack=0;

//中断回调函数 args是引脚号
void SC_INT_isr_Handler(void *args)
{
    Int_Ack=1;
}

void Inf_SC12B_Init(void)
{
    //初始化配置
    i2c_config_t I2C_conf={0};
    I2C_conf.mode=I2C_MODE_MASTER;
    I2C_conf.sda_io_num=SC_SDA;
    I2C_conf.scl_io_num=SC_SCL;
    I2C_conf.scl_pullup_en=GPIO_PULLUP_ENABLE;
    I2C_conf.sda_pullup_en=GPIO_PULLUP_ENABLE;
    I2C_conf.master.clk_speed=100000;
    //生效
    i2c_param_config(I2C_NUM_0,&I2C_conf);
   
    //使能i2c
    i2c_driver_install(I2C_NUM_0,I2C_MODE_MASTER,0,0,0);
    //调整 灵敏度
    SC128_write(0x00,0x04);
    SC128_write(0x01,0x04);
    //gpio引脚中断配置
    gpio_config_t io_config;
    io_config.intr_type=GPIO_INTR_POSEDGE;
    io_config.mode=GPIO_MODE_INPUT;
    io_config.pull_down_en = 1;
    io_config.pull_up_en = 0;
    io_config.pin_bit_mask=(1<<SC_INT);

    gpio_config(&io_config);

   
    
    //注册回调函数
    gpio_isr_handler_add(SC_INT, SC_INT_isr_Handler, (void*) SC_INT);
 
}


void SC128_write(uint8_t addrs,uint8_t Data)
{
    uint8_t Write_Buff[]={addrs,Data};
    i2c_master_write_to_device(I2C_NUM_0,0x42,Write_Buff,sizeof(Write_Buff),2000);
}

uint8_t SC128_read(uint8_t Addr)
{
    uint8_t Data;
    i2c_master_write_read_device(I2C_NUM_0,0x42,&Addr,1,&Data,1,2000);
    return Data;
}

Touch_Key SC128_Read_Key(void)
{
    //读取08H和09H寄存器的值，判断是哪个按键响应了
    uint16_t Read_Key;
    Touch_Key Ket_Num=KEY_NO;
    Read_Key=(SC128_read(0x08)<<8)|(SC128_read(0x09));
    switch(Read_Key)
    {
        case 0x8000:
        {
            Ket_Num=KEY_0;
            break;
        }
        case 0x4000:
        {
           Ket_Num=KEY_1;
            break; 
        }
            
        case 0x2000:
        {
            Ket_Num=KEY_2;
            break;
        }
            
        case 0x1000:
        {
            Ket_Num=KEY_3;
            break;
        }
            
        case 0x0800:
        {
            Ket_Num=KEY_7;
            break;
        }
            
        case 0x0400:
        {
           Ket_Num=KEY_5;
            break; 
        }
            
        case 0x0200:
        {
            Ket_Num=KEY_6;
            break;
        }
            
        case 0x0100:
        {
            Ket_Num=KEY_4;
            break;
        }
            
        case 0x0080:
        {
           Ket_Num=KEY_M;
            break; 
        }
            
        case 0x0040:
        {
            Ket_Num=KEY_8;
            break;
        }
            
        case 0x0020:
        {
            Ket_Num=KEY_9;
            break;
        }
            
        case 0x0010:
        {
            Ket_Num=KEY_SHARP;
            break; 
        }
           
        default:
            break;
            
    }
    return Ket_Num;
}

//获取按键值
Touch_Key SC128_GetKey_Num(void)
{
    Touch_Key Key=KEY_NO;
    
    if(Int_Ack==1)
    {
        Key=SC128_Read_Key();
        printf("%d\r\n",Key);
        Int_Ack=0;
    }
     return Key;
}

