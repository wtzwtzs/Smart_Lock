#ifndef __Dri_NVS_H
#define __Dri_NVS_H
#include <stdio.h>
#include <inttypes.h>
#include "nvs_flash.h"
#include "nvs.h"

void NVS_Init();

esp_err_t NVS_WriteStr(char *Key,char *value);

esp_err_t NVS_readStr(char *Key,char *value,size_t *Len);

esp_err_t NVS_DelKey(char *Key);

esp_err_t NVS_DelAll(void);

esp_err_t NVS_CheckKey(char *Key);


#endif
