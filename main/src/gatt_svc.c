/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
/* Includes */
#include "gatt_svc.h"
#include "common.h"

static const ble_uuid128_t attandance_svc_uuid = BLE_UUID128_INIT(
    0x17, 0x67, 0xaf, 0x42, 0x35, 0x2d, 0x55, 0x83,
    0x26, 0x54, 0xc0, 0x17, 0x78, 0xac, 0x6f, 0x58);

static const ble_uuid128_t attandance_chr_uuid = BLE_UUID128_INIT(
     0x73, 0x97, 0x7e, 0xbd, 0x2d, 0xec, 0x65, 0x94,
    0x41, 0x58, 0x6e, 0x6e, 0xfd, 0xc6, 0xe3, 0x9b);

static const ble_uuid128_t attandance_chr_uuid1 = BLE_UUID128_INIT(
    0x6d, 0xd2, 0xa0, 0xa2, 0xa3, 0x97, 0x85, 0x8e,
    0x2f, 0x55, 0x60, 0xb7, 0xf9, 0x49, 0xae, 0x33);

/* -------- Characteristic storage -------- */
static uint8_t attandance_chr_val[55] = {0};      /* characteristic 1 value */
static uint16_t attandance_chr_val_handle = 0;   /* characteristic 1 value handle */

static uint16_t attandance_chr_conn_handle = BLE_HS_CONN_HANDLE_NONE;
static bool attandance_chr_conn_handle_inited = false;
static bool attandance_notify_enabled = false;

static uint8_t attandance_chr_val1[255] = {0};    /* characteristic 2 buffer (max 32 bytes example) */
static uint16_t attandance_chr_val_handle1 = 0;  /* characteristic 2 value handle */

static uint16_t attandance_chr_conn_handle1 = BLE_HS_CONN_HANDLE_NONE;
static bool attandance_chr_conn_handle_inited1 = false;

/* Forward declarations */
static int attandance_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                                 struct ble_gatt_access_ctxt *ctxt, void *arg);
static int attandance_chr_access1(uint16_t conn_handle, uint16_t attr_handle,
                                  struct ble_gatt_access_ctxt *ctxt, void *arg);

/* -------- GATT service definition -------- */
static const struct ble_gatt_svc_def gatt_svr_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &attandance_svc_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = &attandance_chr_uuid.u,
                .access_cb = attandance_chr_access,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &attandance_chr_val_handle,
            },
            {
                .uuid = &attandance_chr_uuid1.u,
                .access_cb = attandance_chr_access1,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE,
                .val_handle = &attandance_chr_val_handle1,
            },
            { 0 } /* terminator */
        }
    },
    { 0 } /* terminator for services */
};

/* -------- Access callbacks -------- */

/* Characteristic 1: Read (returns attandance_chr_val) */
static int
attandance_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                      struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    int rc;

    switch (ctxt->op) {
    case BLE_GATT_ACCESS_OP_READ_CHR:
        ESP_LOGI(TAG, "Read request on CHR1; conn_handle=%d attr_handle=%d",
                 conn_handle, attr_handle);

        /* Only respond when attribute handle matches this characteristic's value handle */
        if (attr_handle == attandance_chr_val_handle) {
            /* ensure a stable value (example: second byte zero) */
            attandance_chr_val[1] = 0;

            rc = os_mbuf_append(ctxt->om, attandance_chr_val,
                                sizeof(attandance_chr_val));
            return (rc == 0) ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
        }
        break;

    default:
        break;
    }

    ESP_LOGE(TAG, "unexpected access op=%d for CHR1", ctxt->op);
    return BLE_ATT_ERR_UNLIKELY;
}

/* Characteristic 2: Read + Write (no notify) */
static int
attandance_chr_access1(uint16_t conn_handle, uint16_t attr_handle,
                       struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    int rc;
    int len;

    switch (ctxt->op) {
    case BLE_GATT_ACCESS_OP_READ_CHR:
        ESP_LOGI(TAG, "Read request on CHR2; conn_handle=%d attr_handle=%d",
                 conn_handle, attr_handle);

        if (attr_handle == attandance_chr_val_handle1) {
            /* return current attandance_chr_val1 (use length known or fixed) */
            /* Example: we return first N bytes - here using 32 as buffer - adapt as needed */
            len = sizeof(attandance_chr_val1);
            rc = os_mbuf_append(ctxt->om, attandance_chr_val1, len);
            return (rc == 0) ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
        }
        break;

    case BLE_GATT_ACCESS_OP_WRITE_CHR:
        ESP_LOGI(TAG, "Write request on CHR2; conn_handle=%d attr_handle=%d",
                 conn_handle, attr_handle);

        if (attr_handle == attandance_chr_val_handle1) {
            /* Get length of incoming data */
            int incoming_len = OS_MBUF_PKTLEN(ctxt->om);
            if (incoming_len > (int)sizeof(attandance_chr_val1)) {
                /* Too big for our buffer */
                ESP_LOGW(TAG, "incoming write too large: %d", incoming_len);
                return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
            }

            /* Copy data from mbuf into our buffer */
            rc = os_mbuf_copydata(ctxt->om, 0, incoming_len, attandance_chr_val1);
            if (rc != 0) {
                ESP_LOGE(TAG, "os_mbuf_copydata failed: %d", rc);
                return BLE_ATT_ERR_UNLIKELY;
            }

            /* If needed, zero remaining bytes (optional) */
            if (incoming_len < (int)sizeof(attandance_chr_val1)) {
                memset(attandance_chr_val1 + incoming_len, 0,
                       sizeof(attandance_chr_val1) - incoming_len);
            }

            ESP_LOGI(TAG, "CHR2 written, len=%d", incoming_len);
            ESP_LOGI(TAG, "%s", attandance_chr_val1);
            /* Application: process new value here */

            return 0; /* success */
        }
        break;

    default:
        break;
    }

    ESP_LOGE(TAG, "unexpected access op=%d for CHR2", ctxt->op);
    return BLE_ATT_ERR_UNLIKELY;
}

/* -------- Notification function for characteristic 1 --------
   Call this when you want to notify subscribed client(s).
*/
void attandance_notification(char *data) {
    if (!attandance_notify_enabled || !attandance_chr_conn_handle_inited) {
        ESP_LOGI(TAG, "notify skipped: enabled=%d inited=%d",
                 attandance_notify_enabled, attandance_chr_conn_handle_inited);
        return;
    }

    int len = strlen(data);

    /* Set attribute value first */
    struct os_mbuf *om = ble_hs_mbuf_from_flat(data, len);
    if (!om) {
        ESP_LOGE(TAG, "Failed to allocate mbuf");
        return;
    }

    int rc = ble_gatts_notify_custom(attandance_chr_conn_handle, attandance_chr_val_handle, om);

    if (rc != 0) {
        ESP_LOGE(TAG, "notify failed=%d", rc);
    } else {
        ESP_LOGI(TAG, "notify sent: %s", data);
    }
}
/* -------- GATT registration callback --------
   Capture value handles assigned by the softdevice / NimBLE host.
*/
void gatt_svr_register_cb(struct ble_gatt_register_ctxt *ctxt, void *arg)
{
    char buf[BLE_UUID_STR_LEN];

    switch (ctxt->op) {
    case BLE_GATT_REGISTER_OP_SVC:
        ESP_LOGD(TAG, "registered service %s handle=%d",
                 ble_uuid_to_str(ctxt->svc.svc_def->uuid, buf), ctxt->svc.handle);
        break;

    case BLE_GATT_REGISTER_OP_CHR:
        ESP_LOGD(TAG, "registered chr %s def_handle=%d val_handle=%d",
                 ble_uuid_to_str(ctxt->chr.chr_def->uuid, buf),
                 ctxt->chr.def_handle, ctxt->chr.val_handle);

        /* Assign value handles based on UUID match */
        if (ble_uuid_cmp(ctxt->chr.chr_def->uuid, &attandance_chr_uuid.u) == 0) {
            attandance_chr_val_handle = ctxt->chr.val_handle;
            ESP_LOGI(TAG, "CHR1 val_handle set=%d", attandance_chr_val_handle);
        } else if (ble_uuid_cmp(ctxt->chr.chr_def->uuid, &attandance_chr_uuid1.u) == 0) {
            attandance_chr_val_handle1 = ctxt->chr.val_handle;
            ESP_LOGI(TAG, "CHR2 val_handle set=%d", attandance_chr_val_handle1);
        }
        break;

    case BLE_GATT_REGISTER_OP_DSC:
        ESP_LOGD(TAG, "registered descriptor %s handle=%d",
                 ble_uuid_to_str(ctxt->dsc.dsc_def->uuid, buf), ctxt->dsc.handle);
        break;

    default:
        assert(0);
        break;
    }
}

/* -------- Subscription callback --------
   Update connection handle and notify/indicate status.
*/
void gatt_svr_subscribe_cb(struct ble_gap_event *event)
{
    if (event->subscribe.conn_handle != BLE_HS_CONN_HANDLE_NONE) {
        ESP_LOGI(TAG, "subscribe event; conn_handle=%d attr_handle=%d",
                 event->subscribe.conn_handle, event->subscribe.attr_handle);
    } else {
        ESP_LOGI(TAG, "subscribe by stack; attr_handle=%d", event->subscribe.attr_handle);
    }

    /* If subscription is for characteristic 1 (notify), update state */
    if (event->subscribe.attr_handle == attandance_chr_val_handle) {
        attandance_chr_conn_handle = event->subscribe.conn_handle;
        attandance_chr_conn_handle_inited = (event->subscribe.conn_handle != BLE_HS_CONN_HANDLE_NONE);
        /* For NOTIFY use cur_notify */
        attandance_notify_enabled = event->subscribe.cur_notify;
        ESP_LOGI(TAG, "CHR1 notify=%d conn=%d", attandance_notify_enabled, attandance_chr_conn_handle);
    }

    /* If subscription is for characteristic 2 (we didn't enable notify/indicate for chr2),
       ignore or handle if you later add descriptors. */
}

/* -------- GATT service init -------- */
int gatt_svc_init(void)
{
    int rc;

    ble_svc_gatt_init();

    rc = ble_gatts_count_cfg(gatt_svr_svcs);
    if (rc != 0) {
        ESP_LOGE(TAG, "ble_gatts_count_cfg failed: %d", rc);
        return rc;
    }

    rc = ble_gatts_add_svcs(gatt_svr_svcs);
    if (rc != 0) {
        ESP_LOGE(TAG, "ble_gatts_add_svcs failed: %d", rc);
        return rc;
    }

    return 0;
}