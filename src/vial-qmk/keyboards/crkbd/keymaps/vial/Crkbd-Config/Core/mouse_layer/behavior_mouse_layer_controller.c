#include "behavior_mouse_layer.h"

#include <stdbool.h>
#include <stdint.h>

#include "mouse_layer_extension.h"

#include "host.h"
#include "report.h"

static bool mac_hold_requested;
static bool mac_latch_requested;
static bool windows_hold_requested;
static bool windows_latch_requested;
static bool mac_layer_owned;
static bool windows_layer_owned;
static uint8_t controller_layer_change_depth;

static uint8_t current_base_layer(void) {
    return get_highest_layer(default_layer_state);
}

static void reconcile_layer(uint8_t layer, bool requested, bool *owned) {
    bool active = layer_state_is(layer);

    if (requested) {
        if (!active) {
            controller_layer_change_depth++;
            layer_on(layer);
            controller_layer_change_depth--;
            *owned = true;
        }
        return;
    }

    if (*owned && active) {
        controller_layer_change_depth++;
        layer_off(layer);
        controller_layer_change_depth--;
    }
    *owned = false;
}

bool mouse_layer_mac_base_active(void) {
    return current_base_layer() == CORNE_MAC_BASE_LAYER;
}

bool mouse_layer_windows_base_active(void) {
    return current_base_layer() == CORNE_WINDOWS_BASE_LAYER;
}

void mouse_layer_refresh(void) {
    uint8_t base_layer = current_base_layer();
    bool mac_base = base_layer == CORNE_MAC_BASE_LAYER;
    bool windows_base = base_layer == CORNE_WINDOWS_BASE_LAYER;
    bool mac_requested = mac_base &&
        (mouse_layer_external_mac_requested() || mac_hold_requested || mac_latch_requested);
    bool windows_requested = windows_base &&
        (mouse_layer_external_windows_requested() || windows_hold_requested ||
         windows_latch_requested);

    mouse_layer_manual_state(false, mac_base && (mac_hold_requested || mac_latch_requested));
    mouse_layer_manual_state(true, windows_base && (windows_hold_requested || windows_latch_requested));

    reconcile_layer(CORNE_MAC_MOUSE_LAYER, mac_requested, &mac_layer_owned);
    reconcile_layer(
        CORNE_WINDOWS_MOUSE_LAYER, windows_requested, &windows_layer_owned);
}

void behavior_hold_mouse_layer_update(uint8_t layer, bool pressed) {
    if (layer == CORNE_MAC_MOUSE_LAYER) {
        if (pressed) {
            mac_latch_requested = false;
            mac_hold_requested = true;
            mouse_layer_external_cancel_mac();
        } else {
            mac_hold_requested = false;
        }
    } else if (layer == CORNE_WINDOWS_MOUSE_LAYER) {
        if (pressed) {
            mouse_layer_external_suppress_windows();
            windows_latch_requested = false;
            windows_hold_requested = true;
        } else {
            windows_hold_requested = false;
        }
    }
    mouse_layer_refresh();
}

void behavior_latch_mouse_layer_set(uint8_t layer) {
    if (layer == CORNE_MAC_MOUSE_LAYER) {
        mac_latch_requested = true;
        mouse_layer_external_cancel_mac();
    } else if (layer == CORNE_WINDOWS_MOUSE_LAYER) {
        windows_latch_requested = true;
    }

    mouse_layer_refresh();
}

void behavior_unlatch_mouse_layer(uint8_t mouse_layer, uint8_t base_layer) {
    if (mouse_layer == CORNE_MAC_MOUSE_LAYER) {
        mac_hold_requested = false;
        mac_latch_requested = false;
        mouse_layer_external_cancel_mac();
    } else if (mouse_layer == CORNE_WINDOWS_MOUSE_LAYER) {
        windows_hold_requested = false;
        windows_latch_requested = false;
        if (current_base_layer() == CORNE_WINDOWS_BASE_LAYER) {
            mouse_layer_external_suppress_windows();
        }
    }

    if (current_base_layer() != base_layer) {
        default_layer_set((layer_state_t)1 << base_layer);
    }
    mouse_layer_refresh();
}

static void clear_external_layer_request(uint8_t layer, bool active) {
    if (layer == CORNE_MAC_MOUSE_LAYER) {
        if (active) {
            mac_hold_requested = true;
            mac_latch_requested = false;
            mac_layer_owned = true;
            mouse_layer_external_cancel_mac();
        } else {
            mac_hold_requested = false;
            mac_latch_requested = false;
            mouse_layer_external_cancel_mac();
        }
    } else if (layer == CORNE_WINDOWS_MOUSE_LAYER) {
        if (active) {
            mouse_layer_external_suppress_windows();
            windows_hold_requested = true;
            windows_latch_requested = false;
            windows_layer_owned = true;
        } else {
            if (current_base_layer() == CORNE_WINDOWS_BASE_LAYER) {
                mouse_layer_external_suppress_windows();
            }
            windows_hold_requested = false;
            windows_latch_requested = false;
        }
    }
}

layer_state_t layer_state_set_user(layer_state_t state) {
    if (controller_layer_change_depth == 0) {
        bool mac_before = layer_state_is(CORNE_MAC_MOUSE_LAYER);
        bool mac_after = layer_state_cmp(state, CORNE_MAC_MOUSE_LAYER);
        bool windows_before = layer_state_is(CORNE_WINDOWS_MOUSE_LAYER);
        bool windows_after = layer_state_cmp(state, CORNE_WINDOWS_MOUSE_LAYER);

        if (mac_before != mac_after) {
            clear_external_layer_request(CORNE_MAC_MOUSE_LAYER, mac_after);
        }
        if (windows_before != windows_after) {
            clear_external_layer_request(
                CORNE_WINDOWS_MOUSE_LAYER, windows_after);
        }
    }

    return state;
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    uint8_t base_layer = get_highest_layer(state);

    if (base_layer == CORNE_WINDOWS_BASE_LAYER) {
        mac_hold_requested = false;
        mac_latch_requested = false;
        mouse_layer_external_cancel_mac();
        mouse_layer_external_windows_base(true);
    } else {
        windows_hold_requested = false;
        windows_latch_requested = false;
        mouse_layer_external_windows_base(false);
    }

    if (base_layer != CORNE_MAC_BASE_LAYER) {
        mac_hold_requested = false;
        mac_latch_requested = false;
        mouse_layer_external_cancel_mac();
    }

    return state;
}

void mouse_layer_controller_task(void) {
    behavior_mouse_layer_kp_or_hold_task();
    behavior_mouse_layer_kp_or_latch_task();
    mouse_layer_refresh();
}

bool mouse_layer_process_record(uint16_t keycode, keyrecord_t *record) {
    if (behavior_mouse_layer_kp_or_hold_process(keycode, record) ||
        behavior_mouse_layer_kp_or_latch_process(keycode, record) ||
        behavior_mouse_layer_hold_process(keycode, record) ||
        behavior_mouse_layer_latch_process(keycode, record) ||
        behavior_mouse_layer_unlatch_process(keycode, record)) {
        return false;
    }

    switch (keycode) {
        case AppleGlobe:
            host_consumer_send(record->event.pressed
                                   ? AC_NEXT_KEYBOARD_LAYOUT_SELECT
                                   : 0);
            return false;
        default:
            return true;
    }
}
