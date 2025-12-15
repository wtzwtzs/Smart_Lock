#ifndef __App_Connect_H
#define __App_Connect_H

#include "../Driver/Dri_BLE.h"
#include "../Driver/Dri_NVS.h"
#include "../Inf/Inf_WTN6170.h"
#include "../Inf/Inf_BDR6120.h"
#include "../driver/Dri_wifi.h"

#include "esp_system.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_http_client.h"
#include "esp_https_ota.h"
#include "string.h"
#include "esp_crt_bundle.h"
#include "nvs.h"
#include "nvs_flash.h"
#include <sys/socket.h>
#include "esp_wifi.h"

#define HASH_LEN 32

void App_Connect_Init(void);
void App_Connect_AddPassword(uint8_t pwd[]);
//通过蓝牙删除密码
void App_Connect_DelPassword(uint8_t pwd[]);
//通过蓝牙验证密码
void App_Connect_CheckPassword(uint8_t pwd[]);

//OTA 函数
void App_Connect_OTA(void);

#endif
