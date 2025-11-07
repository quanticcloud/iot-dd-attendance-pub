#include "cJSON.h"
#include "ble_op.h" 
#include "common.h"
#include "wifi_https.h"
#include "storage.h"   

extern fixData deviceData;

void parse_received_data(const char *rxbuf) {
    cJSON *root = cJSON_Parse(rxbuf);
    if (!root) {
        ESP_LOGE(TAG, "JSON parse failed");
        return;
    }

    const char *auth = cJSON_GetStringValue(cJSON_GetObjectItem(root, "auth"));
    const char *obj = cJSON_GetStringValue(cJSON_GetObjectItem(root, "obj"));
    if (!auth || !obj) {
        cJSON_Delete(root);
        return;
    }

    if (strcmp(auth, deviceData.authKey) == 0) {
        ESP_LOGI(TAG, "Auth success: %s", obj);

        if (strcmp(obj, "wifiSta") == 0) {
            const char *ssid = cJSON_GetStringValue(cJSON_GetObjectItem(root, "ssid"));
            const char *pass = cJSON_GetStringValue(cJSON_GetObjectItem(root, "pass"));
          //  update_wifi_credentials(ssid, pass);
          //  send_ble_json("{\"obj\":\"wifiSta\",\"status\":\"SUCCESS\"}");
        }
        else if (strcmp(obj, "authUpdate") == 0) {
            const char *newAuth = cJSON_GetStringValue(cJSON_GetObjectItem(root, "authNew"));
            if (newAuth) {
            //    save_auth_key(newAuth);
            //    send_ble_json("{\"obj\":\"authUpdate\",\"status\":\"SUCCESS\"}");
            }
        }
        else if (strcmp(obj, "rtcUpdate") == 0) {
            const char *timeStr = cJSON_GetStringValue(cJSON_GetObjectItem(root, "time"));
          //  if (timeStr) update_rtc_time(timeStr);
         //   send_ble_json("{\"obj\":\"rtcUpdate\",\"status\":\"SUCCESS\"}");
        }
        // ... (add others similarly)
    } else {
        ESP_LOGW(TAG, "Auth failed");
      //  send_ble_json("{\"obj\":\"auth\",\"status\":\"FAILED\"}");
    }

    cJSON_Delete(root);
}
