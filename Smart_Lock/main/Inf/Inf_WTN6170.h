#ifndef __Inf_WTN6170_H
#define __Inf_WTN6170_H
#include "driver/gpio.h"
#include "sys/unistd.h" //里面有us延迟函数
#include "ESP_task.h"   //包含ms延迟函数
#include <stdint.h>
#define WIN6170_Data GPIO_NUM_9

void Inf_WTN6170_Init(void);
void Inf_WTN6170_Send(uint8_t Data);
#endif
