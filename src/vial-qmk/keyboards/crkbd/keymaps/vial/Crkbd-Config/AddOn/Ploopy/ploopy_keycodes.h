#pragma once

#include QMK_KEYBOARD_H

/* Shared layouts and saved Vial assignments use these IDs in both builds. */
enum ploopy_keycodes {
    HID_DragScroll = QK_KB_0,
    LED_DragScroll = QK_KB_1,
    HID_TempDPI    = QK_KB_15,
    LED_TempDPI    = QK_KB_16,
};
