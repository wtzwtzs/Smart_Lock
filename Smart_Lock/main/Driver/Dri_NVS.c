#include "Dri_NVS.h"

static nvs_handle_t my_handle;
void NVS_Init()
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        // NVS partition was truncated and needs to be erased
        // Retry nvs_flash_init
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    //开辟一块空间
    err = nvs_open("storage", NVS_READWRITE, &my_handle);
}

esp_err_t NVS_WriteStr(char *Key,char *value)
{
    return nvs_set_str(my_handle,Key,value);
}

esp_err_t NVS_readStr(char *Key,char *value,size_t *Len)
{
    return nvs_get_str(my_handle,Key,value,Len);
}

esp_err_t NVS_DelKey(char *Key)
{
    return nvs_erase_key(my_handle,Key);
}

esp_err_t NVS_DelAll(void)
{
    return nvs_erase_all(my_handle);
}

esp_err_t NVS_CheckKey(char *Key)
{
    return nvs_find_key(my_handle,Key,NULL);
}