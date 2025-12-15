#include "Inf_WTN6170.h"




void Inf_WTN6170_Init(void)
{
    //GPIO初始化
    //zero-initialize the config structure.
    gpio_config_t io_conf = {};
    //disable interrupt
    io_conf.intr_type = GPIO_INTR_DISABLE;
    //set as output mode
    io_conf.mode = GPIO_MODE_OUTPUT;
    //bit mask of the pins that you want to set,e.g.GPIO18/19
    io_conf.pin_bit_mask = (1<<WIN6170_Data);
    //disable pull-down mode
    io_conf.pull_down_en = 0;
    //disable pull-up mode
    io_conf.pull_up_en = 0;
    //configure GPIO with the given settings
    gpio_config(&io_conf);

    gpio_set_level(WIN6170_Data,1);
    printf("%d\n",gpio_get_level(WIN6170_Data));

    //Data默认值为1
}
void Inf_WTN6170_Send(uint8_t Data)
{
    //循环发送每一位

    //数据线拉低10ms（开始标志位）
    //官方建议5ms，但是有的语音会出问题
    gpio_set_level(WIN6170_Data,0);
   
    vTaskDelay(10);

    for(uint8_t i=0;i<8;i++)
    {
        if(Data & 0x01)
        {
            //如果等于1 则发送高电平 H:L=3:1
            gpio_set_level(WIN6170_Data,1);
            usleep(600);
            gpio_set_level(WIN6170_Data,0);
            usleep(200);
        }
        else
        {
            //如果等于0 则发送低电平 H:L=1:3
            gpio_set_level(WIN6170_Data,1);
            usleep(200);
            gpio_set_level(WIN6170_Data,0);
            usleep(600);
        }
        //数据右移 一直取最低位
        Data=Data>>1;
    }
    //发送完毕后 给个高电平
    gpio_set_level(WIN6170_Data,1);
    vTaskDelay(5);
}
