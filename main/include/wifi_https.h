#ifndef WIFI_HTTPS_H
#define WIFI_HTTPS_H

#include <esp_http_client.h>
#include <esp_wifi.h>
#include <esp_event.h>

// Function declarations
esp_err_t wifi_init_sta(void);
esp_err_t https_request(const char* url, const char* post_data);
void wifi_disconnect(void);
//void update_wifi_credentials(const char *ssid, const char *pass)

#endif /* WIFI_HTTPS_H */