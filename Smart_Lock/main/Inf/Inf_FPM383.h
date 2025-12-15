#ifndef __Inf_FPM383_H
#define __Inf_FPM383_H

#define Inf_FPM383_Rx GPIO_NUM_20
#define Inf_FPM383_Tx GPIO_NUM_21
#define Inf_FPM383_Intr GPIO_NUM_10

#include "driver/gpio.h"
#include "driver/uart.h"
#include "../Common/Com_Debug.h"
#include "../Common/Com_Config.h"
void Inf_FPM383_Inte_Handler(void);

Com_Status Uart_Write(uint8_t Data[],uint8_t Len);

Com_Status Uart_Read(uint8_t Len);

//进入睡眠模式
void Inf_FPM383_Sleep(void);

//测试设备是否正常，读取设备的ID
void Read_ID(void);

//初始化
void Inf_FPM383_Init(void);

void Inf_FPM383_CheckSum(uint8_t cmd[],uint8_t cmd_len);

//读取索引表，获取最小的可用ID号
uint16_t Inf_FPM383_GetMinId();

//取消指令函数，play的一环
void Inf_FPM383_Cancel_Command(void);

//添加指纹
Com_Status Inf_FPM383_AddFinger(uint16_t Id);

//验证指纹
Com_Status Inf_FPM383_CheckFinger(void);
//获取该指纹的ID号
uint16_t Inf_FPM383_GetFingerPri_ID(void);

 //删除某一个指纹
Com_Status Inf_FPM383_DelFinger(uint16_t id);

//删除所有指纹
Com_Status Inf_FPM383_DelAll_Finger(void);
#endif
