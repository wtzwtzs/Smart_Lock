#include "Inf_BDR6120.h"



void BDR6120_Init(void)
{
    //zero-initialize the config structure.
    gpio_config_t io_conf = {};
    //disable interrupt
    io_conf.intr_type = GPIO_INTR_DISABLE;
    //set as output mode
    io_conf.mode = GPIO_MODE_OUTPUT;
    //bit mask of the pins that you want to set,e.g.GPIO18/19
    io_conf.pin_bit_mask = (1<<BDR_A)|(1<<BDR_B);
    //disable pull-down mode
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    //disable pull-up mode
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    //configure GPIO with the given settings
    // gpio_config(&io_conf);
    gpio_config(&io_conf);
    
     

    //电机初始位处于待命状态（设置引脚电平）
    gpio_set_level(BDR_A,0);
    gpio_set_level(BDR_B,0);

    //读取引脚电平
    //gpio_get_level(GPIO_NUM_5);
}

//INA=H，INB=L位前进
void BDR6120_Forword(void)
{
    gpio_set_level(BDR_A,1);
    gpio_set_level(BDR_B,0);
}

//INA=L，INB=H位后退
void BDR6120_Back(void)
{
    gpio_set_level(BDR_A,0);
    gpio_set_level(BDR_B,1);
}

//INA=H，INB=H位刹车
void BDR6120_Stop(void)
{
    gpio_set_level(BDR_A,1);
    gpio_set_level(BDR_B,1);
}

/*电机开锁流程：
*   1、电机前进1s
*   2、电机停止1s
*   3、电机反转1s
*   4、电机停止
*/
void BDR6120_Open_Lock(void)
{
    BDR6120_Forword();  //前进
    vTaskDelay(1000);   //停1s

    BDR6120_Stop();     //停止
    vTaskDelay(1000);   //停1s

    BDR6120_Back();     //后退
    vTaskDelay(1000);   //停1s

    BDR6120_Stop();     //停止
}





