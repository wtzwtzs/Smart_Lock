#include <stdio.h>
#include "Inf_BDR6120.h"
#include "esp_task.h"
#include "Inf_WTN6170.h"
#include "Inf_SC12B.h"
#include "Dri_NVS.h"
#include "esp_system.h"
#include "App_IO.h"
#include "Inf_FPM383.h"
#include "App_Connect.h"
#include "Dri_wifi.h"
uint8_t ReData[20];
uint8_t recelen=20;

TaskHandle_t Key_Scan_key_Handle;
void Key_Scan(void * );

void Finger_Scan(void *);
TaskHandle_t Finger_Scan_Handle;
void app_main(void)
{
    
    // 模块初始化
    App_IO_Init();
    //蓝牙初始化
    App_Connect_Init();


    //创建按键相关的任务
    xTaskCreate(
        Key_Scan,
        "Key_Scan",
        8192,
        NULL,
        5,
        &Key_Scan_key_Handle);
    //创建指纹相关的任务
    xTaskCreate(
        Finger_Scan,
        "Finger_Scan",
        2048,
        NULL,
        5,
        &Finger_Scan_Handle);   
        
}


//处理按键相关的任务逻辑
void Key_Scan(void * )
{
    uint8_t pwd[100]={0};//存储输入的编码的数组
    while(1)
    {
        
        Com_Status Comstatus=App_IO_ReadDatas(pwd);
        
        switch (Comstatus)
        {
        case Com_OK:            //#号按键结束
            /* code */
            App_IO_Handler(pwd);
            break;
        case Com_ERROR:         //M按键结束
            /* code */
            break;
        case Com_TIMEOUT:       //超时，超出时候清除前面的数据
            /* code */
            break;
        default:
            break;
        }

        //清除上一次的数据
        memset(pwd,0,sizeof(pwd));

        vTaskDelay(10);
    }
}


//处理指纹相关的任务逻辑
void Finger_Scan(void *)
{
    while(1)
    {
        App_IO_Finger();

        vTaskDelay(50);
    }
}