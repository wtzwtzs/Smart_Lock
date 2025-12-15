#include "App_Connect.h"

void App_Connect_Init(void)
{
    Dri_BLE_Init();
}
//通过蓝牙添加密码
void App_Connect_AddPassword(uint8_t pwd[])
{
    esp_err_t err=NVS_WriteStr((char *)pwd,"");
    if(err==ESP_OK)
    {
        printf("密码添加成功\r\n");
    }
    else
    {
        printf("密码添加失败\r\n");
    }

}
//通过蓝牙删除密码
void App_Connect_DelPassword(uint8_t pwd[])
{
    esp_err_t err=NVS_DelKey((char *)pwd);
    if(err==ESP_OK)
    {
        printf("密码删除成功\r\n");
    }
    else
    {
        printf("密码不存在\r\n");
    }
}
//通过蓝牙验证密码
void App_Connect_CheckPassword(uint8_t pwd[])
{
    esp_err_t err=NVS_CheckKey((char *)pwd);
    if(err==ESP_OK)
    {
        printf("验证成功\r\n");
        printf("门已开\r\n");
    }
    else
    {
        printf("验证失败\r\n");
    }
}
/* 定义esp32收到手机数据时的回调弱函数函数 */

/* 设备号+操作类型+密码  如：xxx+0(添加)/1(删除)/2(验证)+密码
 *添加密码
 *删除密码
 *验证密码开锁
*/
void __attribute__((weak)) App_Communication_RecvDataCb(uint8_t *data, uint16_t dataLen)
{
    printf("Value=%s,Len=%d\r\n",data,dataLen);
    uint8_t pwd[100]={0};
    //提取传输过来的密码
    memcpy(pwd,&data[2],dataLen-2);
    switch(data[0])
    {
        case '0'://添加密码
            App_Connect_AddPassword(pwd);
            break;

        case '1'://删除密码
            App_Connect_DelPassword(pwd);
            break;

        case '2'://验证密码
            App_Connect_CheckPassword(pwd);
            break;

        default:
        break;
    }
}


/*---------------------OTA相关函数----------------------*/



static void get_sha256_of_partitions(void)
{
    uint8_t         sha_256[HASH_LEN] = {0};
    esp_partition_t partition;

    // get sha256 digest for bootloader
    partition.address = ESP_BOOTLOADER_OFFSET;
    partition.size    = ESP_PARTITION_TABLE_OFFSET;
    partition.type    = ESP_PARTITION_TYPE_APP;
    esp_partition_get_sha256(&partition, sha_256);

    // get sha256 digest for running partition
    esp_partition_get_sha256(esp_ota_get_running_partition(), sha_256);
}

#define TAG "ota"
/// 处理一系列的HTTP事件
esp_err_t _http_event_handler(esp_http_client_event_t *evt)
{
    switch(evt->event_id)
    {
        case HTTP_EVENT_ERROR:
            ESP_LOGD(TAG, "HTTP_EVENT_ERROR");
            break;
        case HTTP_EVENT_ON_CONNECTED:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_CONNECTED");
            break;
        case HTTP_EVENT_HEADER_SENT:
            ESP_LOGD(TAG, "HTTP_EVENT_HEADER_SENT");
            break;
        case HTTP_EVENT_ON_HEADER:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_HEADER, key=%s, value=%s", evt->header_key, evt->header_value);
            break;
        case HTTP_EVENT_ON_DATA:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
            break;
        case HTTP_EVENT_ON_FINISH:
            ESP_LOGD(TAG, "HTTP_EVENT_ON_FINISH");
            break;
        case HTTP_EVENT_DISCONNECTED:
            ESP_LOGD(TAG, "HTTP_EVENT_DISCONNECTED");
            break;
        case HTTP_EVENT_REDIRECT:
            ESP_LOGD(TAG, "HTTP_EVENT_REDIRECT");
            break;
    }
    return ESP_OK;
}


static void App_Communication_OTADownloadBin(void)
{
    esp_err_t err = nvs_flash_init();
    if(err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        nvs_flash_erase();
        err = nvs_flash_init();
    }

    /* 1. 获取分区信息 */
    get_sha256_of_partitions();

    /* 2. 初始化网络 */
    esp_netif_init();

    /* 3. 创建和初始化默认事件循环 */
    esp_event_loop_create_default();

    esp_http_client_config_t config = {
        .url               = "http://192.168.238.91:8080//project_ota.bin",
        .crt_bundle_attach = esp_crt_bundle_attach,
        .event_handler     = NULL,
        .keep_alive_enable = true,
    };

    esp_https_ota_config_t ota_config = {
        .http_config = &config,
    };

    esp_https_ota(&ota_config);
}


void App_Connect_OTA(void)
{
     /* 1. 连接wifi */
    Dri_Wifi_Init();

    /* 2. ota升级   使用python启动个本地http-server 命令
          C:\esp\tools\idf-python\3.11.2\python -m http.server 8080
    */
    printf("ota开始升级\r\n");
    App_Communication_OTADownloadBin();
    printf("ota完成升级\r\n");


    /* 3. 重启esp32 */
    esp_restart();


}