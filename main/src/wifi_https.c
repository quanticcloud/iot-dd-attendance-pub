
#include <stdlib.h>                       // for malloc, free
#include <string.h>
#include "esp_log.h"
#include "esp_err.h"
#include "esp_http_client.h"              // ✅ for esp_http_client_config_t, esp_http_client_handle_t
#include "wifi_https.h"
#include "storage.h"  
#include "common.h"


// void get_token_https()
// {
//     esp_http_client_config_t config = {
//         .url = "https://api.dd.zone/in/api/public-iot/v1/device/auth-token",
//         .cert_pem = server_cert_pem_start,
//         .timeout_ms = 5000,
//     };

//     esp_http_client_handle_t client = esp_http_client_init(&config);
//     esp_http_client_set_header(client, "x-iot-device-id", deviceData.deviceId);
//     esp_http_client_set_header(client, "x-iot-device-token", deviceData.deviceToken);

//     esp_err_t err = esp_http_client_perform(client);
//     if (err == ESP_OK) {
//         int len = esp_http_client_get_content_length(client);
//         char *buf = malloc(len + 1);
//         esp_http_client_read(client, buf, len);
//         buf[len] = '\0';
//         ESP_LOGI(TAG, "Response: %s", buf);
//         // parse JSON
//         free(buf);
//     }
//     esp_http_client_cleanup(client);
// }

// void update_wifi_credentials(const char *ssid, const char *pass)
// {
//     if (ssid && pass) {
//         ESP_LOGI(TAG, "Updating Wi-Fi credentials: SSID=%s", ssid);

//         // Save in global struct
//         strcpy(deviceData.ssid, ssid);
//         strcpy(deviceData.pass, pass);

//         // Save to NVS
//         nvs_handle_t nvs;
//         nvs_open("storage", NVS_READWRITE, &nvs);
//         nvs_set_str(nvs, "ssid", ssid);
//         nvs_set_str(nvs, "pass", pass);
//         nvs_commit(nvs);
//         nvs_close(nvs);

//         // Reconnect Wi-Fi
//         esp_wifi_disconnect();
//         esp_wifi_stop();

//         wifi_config_t wifi_config = {0};
//         strcpy((char *)wifi_config.sta.ssid, ssid);
//         strcpy((char *)wifi_config.sta.password, pass);

//         esp_wifi_set_mode(WIFI_MODE_STA);
//         esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
//         esp_wifi_start();
//         esp_wifi_connect();
//     } else {
//         ESP_LOGE(TAG, "Invalid SSID or password");
//     }
// }
