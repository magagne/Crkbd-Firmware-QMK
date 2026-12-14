/* QMK keyboard definitions */
#include QMK_KEYBOARD_H

/* Optional Ploopy integration */
#include "Crkbd-Config/AddOn/Ploopy-Enable-Disable.h"

/* QMK APIs and Corne keymap modules */
#include "dynamic_keymap.h"
#include "Crkbd-Config/Core/include/keymap_keycodes.h"
#include "Crkbd-Config/Core/mouse_layer/behavior_mouse_layer.h"
#include "Crkbd-Config/Core/tap_dance/tap_dance.h"
#include "Crkbd-Config/Core/vial_defaults/vial_defaults.h"

/* Generated encoder defaults, layers, macros, and media actions */
#include "Crkbd-Firmware-Configurator/encoder_map.generated.h"
#include "Crkbd-Firmware-Configurator/keymap_layers.generated.h"
#include "Crkbd-Firmware-Configurator/macros.generated.h"
#include "Crkbd-Firmware-Configurator/media_actions.generated.h"

/* ---------------------------------------------------------------------------
 * Mac and Windows brightness controls
 * ------------------------------------------------------------------------- */

static void run_mac_brightness_hotkey(uint16_t keycode) {
    uint8_t mods = QK_MODS_GET_MODS(keycode);
    if (mods & 0x10) {
        mods = (mods & 0x0F) << 4;
    }
    register_mods(mods);
    tap_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
    unregister_mods(mods);
}

static bool process_brightness_key(uint16_t keycode, bool pressed) {
    uint16_t mac_hotkey;
    uint16_t windows_key;

    switch (keycode) {
        case ACTION_BRIGHTNESS_UP:
            mac_hotkey = CORNE_QMK_MAC_BRIGHT_UP;
            windows_key = CORNE_QMK_WIN_BRIGHT_UP;
            break;
        case ACTION_BRIGHTNESS_DOWN:
            mac_hotkey = CORNE_QMK_MAC_BRIGHT_DOWN;
            windows_key = CORNE_QMK_WIN_BRIGHT_DOWN;
            break;
        default:
            return false;
    }

    if (pressed) {
        if (get_highest_layer(default_layer_state) == CORNE_MAC_BASE_LAYER) {
            run_mac_brightness_hotkey(mac_hotkey);
        } else {
            tap_code16(windows_key);
        }
    }
    return true;
}

/* ---------------------------------------------------------------------------
 * Route key events to behavior handlers
 * ------------------------------------------------------------------------- */

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!mouse_layer_process_record(keycode, record)) {
        return false;
    }

#ifdef CORNE_PLOOPY
    if (behavior_raw_drag_scroll_process_record(keycode, record) ||
        behavior_raw_temporary_dpi_process_record(keycode, record)) {
        return false;
    }
#endif

    if (process_defined_macro(keycode, record->event.pressed) ||
        process_brightness_key(keycode, record->event.pressed)) {
        return false;
    }

    return true;
}

/* ---------------------------------------------------------------------------
 * Keyboard initialization and periodic tasks
 * ------------------------------------------------------------------------- */

void keyboard_post_init_user(void) {
    td_accent_init();
    if (is_keyboard_master()) {
        install_vial_defaults();
    }
}

void housekeeping_task_user(void) {
#ifdef CORNE_PLOOPY
    auto_mouse_layer_task();
#endif
    mouse_layer_controller_task();
}
