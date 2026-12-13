#include "../../Core/mouse_layer/mouse_layer_extension.h"
#include "ploopy.h"

#include <stdbool.h>
#include <stdint.h>

#include "raw_hid.h"

#define PLOOPY_HID_AUTO_MOUSE_LAYER 0x41
#define PLOOPY_HID_AUTO_MOUSE_LAYER_VERSION 0x01

static bool mac_requested;

bool mouse_layer_external_mac_requested(void) {
    return mac_requested;
}

static bool set_mac_request(bool active) {
    if (active && !mouse_layer_mac_base_active()) {
        return false;
    }
    mac_requested = active;
    mouse_layer_refresh();
    return true;
}

static uint16_t auto_mouse_layer_last_activity;
static bool auto_mouse_layer_timeout_active;

void mouse_layer_external_cancel_mac(void) {
    mac_requested = false;
    auto_mouse_layer_timeout_active = false;
}

void raw_hid_receive_kb(uint8_t *data, uint8_t length) {
    if (length < 2 ||
        data[0] != PLOOPY_HID_AUTO_MOUSE_LAYER ||
        data[1] != PLOOPY_HID_AUTO_MOUSE_LAYER_VERSION) {
        return;
    }

    if (set_mac_request(true)) {
        auto_mouse_layer_last_activity = timer_read();
        auto_mouse_layer_timeout_active = true;
    }
}

void auto_mouse_layer_task(void) {
    if (auto_mouse_layer_timeout_active &&
        timer_elapsed(auto_mouse_layer_last_activity) >=
            PLOOPY_AUTO_MOUSE_LAYER_TIMEOUT) {
        auto_mouse_layer_timeout_active = false;
        (void)set_mac_request(false);
    }
}

static bool caps_known;
static bool caps_on;
static bool caps_suppressed;

bool mouse_layer_external_windows_requested(void) {
    return caps_known && caps_on && !caps_suppressed;
}

void mouse_layer_external_suppress_windows(void) {
    caps_suppressed = true;
}

void mouse_layer_external_windows_base(bool active) {
    caps_known = active;
    caps_on = active && (host_keyboard_leds() & (1 << 1)) != 0;
    caps_suppressed = false;
}

static void caps_changed(bool on) {
    if (mouse_layer_windows_base_active()) {
        if (!caps_known || on != caps_on) {
            caps_suppressed = false;
        }
        caps_known = true;
        caps_on = on;
        mouse_layer_refresh();
    }
}

bool led_update_user(led_t leds) {
    caps_changed(leds.caps_lock);
    return true;
}
