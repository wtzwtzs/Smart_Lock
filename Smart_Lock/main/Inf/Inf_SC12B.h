#ifndef __Inf_SC12B_H
#define __Inf_SC12B_H
#include "driver/i2c.h"
#include "driver/gpio.h"
#include "../Common/Com_Debug.h"
#define SC_INT      GPIO_NUM_0
#define SC_SDA      GPIO_NUM_2
#define SC_SCL      GPIO_NUM_1
#define Addr_SC28   0x42

typedef enum
{
    KEY_0,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_SHARP,
    KEY_M,
    KEY_NO
} Touch_Key;

void Inf_SC12B_Init(void);

void SC128_write(uint8_t addrs,uint8_t Data);

uint8_t SC128_read(uint8_t Addr);

Touch_Key SC128_Read_Key(void);

Touch_Key SC128_GetKey_Num(void);
#endif
