# Copyright 2023 Ilya Zhuravlev
# SPDX-License-Identifier: GPL-2.0-or-later

QMK_SETTINGS ?= yes
TAP_DANCE_ENABLE ?= yes
ifeq ($(strip $(TAP_DANCE_ENABLE)), yes)
    OPT_DEFS += -DTAPPING_TERM_PER_KEY
endif
COMBO_ENABLE ?= yes
KEY_OVERRIDE_ENABLE ?= yes
SRC += $(QUANTUM_DIR)/vial.c
OPT_DEFS += -DVIAL_ENABLE -DNO_DEBUG -DSERIAL_NUMBER=\"vial:f64c2b3c\"

ifeq ($(strip $(VIAL_INSECURE)), yes)
    OPT_DEFS += -DVIAL_INSECURE
endif

ifeq ($(strip $(VIALRGB_ENABLE)), yes)
    SRC += $(QUANTUM_DIR)/vialrgb.c
    OPT_DEFS += -DVIALRGB_ENABLE
endif

ifeq ($(strip $(QMK_SETTINGS)), yes)
    AUTO_SHIFT_ENABLE := yes
    SRC += $(QUANTUM_DIR)/qmk_settings.c
    OPT_DEFS += -DQMK_SETTINGS \
        -DAUTO_SHIFT_NO_SETUP -DAUTO_SHIFT_REPEAT_PER_KEY -DAUTO_SHIFT_NO_AUTO_REPEAT_PER_KEY \
        -DPERMISSIVE_HOLD_PER_KEY -DHOLD_ON_OTHER_KEY_PRESS_PER_KEY -DTAPPING_FORCE_HOLD_PER_KEY -DRETRO_TAPPING_PER_KEY \
        -DCOMBO_TERM_PER_COMBO
endif

# Generate Vial layout definition header from JSON
VIAL_DEFINITION_HEADER := vial_generated_keyboard_definition.h
ifneq ($(strip $(VIAL_KEYCODE_OVERLAY)),)
    VIAL_DEFINITION_HEADER := vial_generated_profile_definition.h
    OPT_DEFS += -DVIAL_DEFINITION_HEADER=\"$(VIAL_DEFINITION_HEADER)\"
endif

$(QUANTUM_DIR)/vial.c: $(INTERMEDIATE_OUTPUT)/src/$(VIAL_DEFINITION_HEADER)

$(INTERMEDIATE_OUTPUT)/src/$(VIAL_DEFINITION_HEADER): $(KEYMAP_PATH)/vial.json $(VIAL_KEYCODE_OVERLAY) $(VIAL_CUSTOM_KEYCODES_FROM) util/vial_generate_definition.py
	python3 util/vial_generate_definition.py $< $@ $(VIAL_KEYCODE_OVERLAY) $(if $(VIAL_CUSTOM_KEYCODES_FROM),--custom-keycodes-from $(VIAL_CUSTOM_KEYCODES_FROM))
