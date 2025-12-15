#ifndef __BDR6120_H
#define __BDR6120_H
#include "driver/gpio.h"
#include "../Common/Com_Debug.h"
#include "esp_task.h"

#define  BDR_A GPIO_NUM_4
#define  BDR_B GPIO_NUM_5

void BDR6120_Init(void);
void BDR6120_Open_Lock(void);

#endif



