#ifndef __App_IO_H
#define __App_IO_H
#include "../App/App_IO.h"
#include "../Common/Com_Debug.h"
#include "../Common/Com_Config.h"
#include "../Inf/Inf_BDR6120.h"
#include "../Inf/Inf_SC12B.h"
#include "../Inf/Inf_WTN6170.h"
#include "../Driver/Dri_NVS.h"
#include "../Inf/Inf_FPM383.h"
#include "../App/App_Connect.h"
//各个模块的初始化
void App_IO_Init(void);

//按键读取
Com_Status App_IO_ReadDatas(uint8_t pwd[]);

//处理按键组合情况
void App_IO_Handler(uint8_t pwd[]);

void App_IO_Finger(void);
#endif
