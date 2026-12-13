#pragma once

#include QMK_KEYBOARD_H

#define CORNE_MAC_BASE_LAYER 0
#define CORNE_MAC_MOUSE_LAYER 3
#define CORNE_WINDOWS_BASE_LAYER 4
#define CORNE_WINDOWS_MOUSE_LAYER 7

#define KP_OR_MOUSE_LAYER_TAP_KEY_MAX 0x5F
#define KpOrHoldMouseLayerMac(kc) (QK_USER + (kc))
#define KpOrHoldMouseLayerWin(kc) (QK_USER + 0x60 + (kc))
#define KpOrLatchMouseLayerMac(kc) (QK_USER + 0xC0 + (kc))
#define KpOrLatchMouseLayerWin(kc) (QK_USER + 0x120 + (kc))

enum custom_keycodes {
    Macro_LCLKx2 = QK_KB_2,
    ExitMouseLayer_mac,
    ExitMouseLayer_win,
    HoldMouseLayer_mac,
    HoldMouseLayer_win,
    LatchMouseLayer_mac,
    LatchMouseLayer_win,
    UnlatchMouseLayer_mac,
    UnlatchMouseLayer_win,
    KpOrHoldMouseLayer_mac_N,
    KpOrHoldMouseLayer_win_N,
    KpOrLatchMouseLayer_mac_N,
    KpOrLatchMouseLayer_win_N,
    AppleGlobe = QK_KB_17,

    /* Vial stores these keycode IDs in saved keymaps. */
    Macro_M00 = QK_KB_18,
    Macro_M01 = QK_KB_19,
    Macro_M02 = QK_KB_20,
    Macro_M03 = QK_KB_21,
    Macro_M04 = QK_KB_22,
    Macro_M05 = QK_KB_23,
    Macro_M06 = QK_KB_24,
    Macro_M07 = QK_KB_25,
    Macro_M08 = QK_KB_26,
    Macro_M09 = QK_KB_31,
    Macro_M10 = QK_KB_27,
    Macro_M11 = QK_KB_28,
    Macro_M12 = QK_KB_29,
    Macro_M13 = QK_KB_30,
};

/* QMK's wired target can select base layers but cannot select ZMK Bluetooth slots. */
#define Macro_SetMac DF(CORNE_MAC_BASE_LAYER)
#define Macro_SetWin DF(CORNE_WINDOWS_BASE_LAYER)
#define Macro_SetiPad DF(CORNE_MAC_BASE_LAYER)
#define Macro_SetiPhone DF(CORNE_MAC_BASE_LAYER)

enum combo_internal_keycodes {
    ACTION_BRIGHTNESS_UP = QK_USER + 0x182,
    ACTION_BRIGHTNESS_DOWN,
};
