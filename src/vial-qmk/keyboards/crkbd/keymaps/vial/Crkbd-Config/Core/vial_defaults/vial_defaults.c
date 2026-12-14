#include "vial_defaults.h"

#include <string.h>
#include "dynamic_keymap.h"
#include "eeconfig.h"
#include "eeprom.h"
#include "print.h"
#include "process_combo.h"
#include "vial.h"

#include "Crkbd-Config/Core/include/keymap_keycodes.h"
#include "Crkbd-Config/AddOn/Ploopy-Enable-Disable.h"
#include "Crkbd-Firmware-Configurator/combo_layers.generated.h"
#include "Crkbd-Firmware-Configurator/macro_defaults.generated.h"

#define LEGACY_COMBO_DEFAULTS_MAGIC 0x5A4D4B43UL
#define VIAL_COMBO_AND_MACRO_DEFAULTS_MAGIC 0x5A4D4B44UL

_Static_assert(sizeof(corne_vial_macro_defaults) == CORNE_VIAL_DEFAULTS_SIZE,
               "Generated macro size does not match its contents");

_Static_assert(VIAL_COMBO_COUNT == VIAL_COMBO_ENTRIES,
               "combos.generated.def entry count must match VIAL_COMBO_ENTRIES");

static const vial_combo_entry_t vial_combo_defaults[VIAL_COMBO_COUNT] = {
#define VIAL_COMBO(name, input_0, input_1, keycode) \
    [name] = {.input = {input_0, input_1}, .output = keycode},
#include "Crkbd-Firmware-Configurator/combos.generated.def"
#undef VIAL_COMBO
};

extern combo_t key_combos[VIAL_COMBO_ENTRIES];
extern uint16_t key_combos_keys[VIAL_COMBO_ENTRIES][5];

static uint8_t current_keymap_layer(void) {
    return get_highest_layer(layer_state | default_layer_state);
}

static bool vial_combo_entries_are_empty(void) {
    for (uint8_t combo_index = 0; combo_index < VIAL_COMBO_ENTRIES;
         combo_index++) {
        vial_combo_entry_t entry;
        if (dynamic_keymap_get_combo(combo_index, &entry) != 0) {
            uprintf("Failed to read Vial combo %u\n", combo_index);
            return false;
        }

        if (entry.output != KC_NO) {
            return false;
        }
        for (uint8_t input_index = 0; input_index < 4; input_index++) {
            if (entry.input[input_index] != KC_NO) {
                return false;
            }
        }
    }

    return true;
}

static bool install_vial_macro_defaults(void) {
    // Vial packs all slots as consecutive NUL-terminated byte sequences.
    static uint8_t saved[TOTAL_EEPROM_BYTE_COUNT];
    const uint16_t capacity = dynamic_keymap_macro_get_buffer_size();
    const uint8_t count = dynamic_keymap_macro_get_count();
    if (count < CORNE_VIAL_MACRO_SLOT_COUNT || !capacity || capacity > sizeof(saved)) {
        return false;
    }
    dynamic_keymap_macro_get_buffer(0, capacity, saved);
    if (saved[capacity - 1] != 0) {
        return false; // QMK reserves this byte to mark an incomplete buffer write.
    }

    size_t used = 0;
    size_t extra = 0;
    size_t defaults_offset = 0;
    for (uint8_t slot = 0; slot < count; ++slot) {
        uint8_t *end = memchr(saved + used, 0, capacity - used);
        if (!end) {
            return false;
        }
        if (slot < CORNE_VIAL_MACRO_SLOT_COUNT) {
            size_t length = strlen((const char *)corne_vial_macro_defaults + defaults_offset);
            if (end == saved + used) {
                extra += length;
            }
            defaults_offset += length + 1;
        }
        used = (size_t)(end - saved) + 1;
    }
    if (!extra) {
        return true;
    }
    if (used + extra > capacity) {
        uprintf("Insufficient EEPROM space to restore empty macro slots\n");
        return false;
    }

    size_t offset = 0;
    defaults_offset = 0;
    for (uint8_t slot = 0; slot < CORNE_VIAL_MACRO_SLOT_COUNT; ++slot) {
        const uint8_t *value = corne_vial_macro_defaults + defaults_offset;
        size_t length = strlen((const char *)value);
        if (!saved[offset] && length) {
            memmove(saved + offset + length, saved + offset, used - offset);
            memcpy(saved + offset, value, length);
            used += length;
        }
        offset += strlen((const char *)saved + offset) + 1;
        defaults_offset += length + 1;
    }

    uint8_t busy = 1;
    dynamic_keymap_macro_set_buffer(capacity - 1, 1, &busy);
    dynamic_keymap_macro_set_buffer(0, used, saved);
    busy = 0;
    dynamic_keymap_macro_set_buffer(capacity - 1, 1, &busy);
    return true;
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo,
                          uint16_t keycode, keyrecord_t *record) {
    uint8_t layer = current_keymap_layer();

    (void)combo;
    (void)keycode;
    (void)record;

    return corne_combo_allowed(combo_index, layer);
}

void install_vial_defaults(void) {
    uint32_t user_magic = eeconfig_read_user();
    bool known_magic = user_magic == LEGACY_COMBO_DEFAULTS_MAGIC ||
                       user_magic == VIAL_COMBO_AND_MACRO_DEFAULTS_MAGIC;

    if (!known_magic || vial_combo_entries_are_empty()) {
        for (uint8_t combo_index = 0; combo_index < VIAL_COMBO_ENTRIES;
             combo_index++) {
            if (dynamic_keymap_set_combo(combo_index,
                                         &vial_combo_defaults[combo_index]) != 0) {
                uprintf("Failed to initialize Vial combo %u\n", combo_index);
                return;
            }

            for (uint8_t input_index = 0; input_index < 4; input_index++) {
                key_combos_keys[combo_index][input_index] =
                    vial_combo_defaults[combo_index].input[input_index];
            }
            key_combos_keys[combo_index][4] = COMBO_END;
            key_combos[combo_index].keys = key_combos_keys[combo_index];
            key_combos[combo_index].keycode =
                vial_combo_defaults[combo_index].output;
        }
    }

    if (!install_vial_macro_defaults()) {
        return;
    }

    eeconfig_update_user(VIAL_COMBO_AND_MACRO_DEFAULTS_MAGIC);
}
