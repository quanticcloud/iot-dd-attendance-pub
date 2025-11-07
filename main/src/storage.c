
#include "storage.h"
#include "nvs.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "common.h"

fixData deviceData;

void save_auth_key(const char *auth)
{
    nvs_handle_t nvs;
    nvs_open("storage", NVS_READWRITE, &nvs);
    nvs_set_str(nvs, "authKey", auth);
    nvs_commit(nvs);
    nvs_close(nvs);
}
