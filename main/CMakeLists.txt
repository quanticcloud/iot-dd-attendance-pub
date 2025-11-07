# main/CMakeLists.txt

file(GLOB_RECURSE srcs "main.c" "src/*.c")

idf_component_register(
    SRCS ${srcs}
    INCLUDE_DIRS "include"
    PRIV_REQUIRES
        nvs_flash
        esp_wifi
        esp_event
        esp_netif
        esp_https_ota
        esp_http_client
        bt
        spiffs
        json
)
