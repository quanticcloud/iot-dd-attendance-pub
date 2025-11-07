#include "esp_https_ota.h"

// void ota_update_from_url(const char *url)
// {
//     esp_http_client_config_t ota_client = {
//         .url = url,
//         .cert_pem = server_cert_pem_start,
//     };

//     esp_err_t ret = esp_https_ota(&ota_client);
//     if (ret == ESP_OK) {
//         ESP_LOGI(TAG, "OTA successful, restarting...");
//         esp_restart();
//     } else {
//         ESP_LOGE(TAG, "OTA failed: %s", esp_err_to_name(ret));
//     }
// }
