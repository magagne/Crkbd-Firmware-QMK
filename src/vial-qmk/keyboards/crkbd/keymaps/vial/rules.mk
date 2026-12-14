VIA_ENABLE          = yes

# Run before QMK reads or compiles the generated keymap header.
CORNE_REPO_ROOT := $(abspath ../..)
CORNE_GENERATED := $(shell cd "$(CORNE_REPO_ROOT)" && ruby ../Crkbd-Firmware-Configurator/scripts/corne-config-qmk-generator.rb >&2 && echo success)
ifneq ($(CORNE_GENERATED),success)
  $(error Corne keymap generation failed; check the sibling Crkbd-Firmware-Configurator checkout and YAML)
endif

VIAL_ENABLE         = yes
RAW_ENABLE          = yes

LTO_ENABLE          = yes
RGBLIGHT_ENABLE     = yes
RGB_MATRIX_ENABLE   = no
MOUSEKEY_ENABLE     = yes
OLED_ENABLE         = no
OLED_DRIVER         = SSD1306
EXTRAKEY_ENABLE     = yes
COMBO_ENABLE        = yes
TAP_DANCE_ENABLE    = yes
QMK_SETTINGS        = no
ENCODER_MAP_ENABLE = yes

SRC += Crkbd-Config/Core/mouse_layer/behavior_mouse_layer_controller.c
SRC += Crkbd-Config/Core/mouse_layer/behavior_mouse_layer_hold.c
SRC += Crkbd-Config/Core/mouse_layer/behavior_mouse_layer_kp_or_hold.c
SRC += Crkbd-Config/Core/mouse_layer/behavior_mouse_layer_kp_or_latch.c
SRC += Crkbd-Config/Core/mouse_layer/behavior_mouse_layer_latch.c
SRC += Crkbd-Config/Core/mouse_layer/behavior_mouse_layer_unlatch.c

# Direct make builds use the same saved profile as BuildFirmware.sh.
ifndef PLOOPY_ENABLE
    CORNE_PLOOPY_PROFILE := $(strip $(shell git config --file "$(CORNE_REPO_ROOT)/Firmware/Parameters.conf" --get-all Ploopy.IsEnabled))
    ifeq ($(CORNE_PLOOPY_PROFILE),ON)
        PLOOPY_ENABLE := yes
    else ifeq ($(CORNE_PLOOPY_PROFILE),OFF)
        PLOOPY_ENABLE := no
    else
        $(error [Ploopy] IsEnabled in Parameters.conf must be ON or OFF)
    endif
endif
ifeq ($(PLOOPY_ENABLE),yes)
    OPT_DEFS += -DCORNE_PLOOPY
    include $(dir $(lastword $(MAKEFILE_LIST)))Crkbd-Config/AddOn/Ploopy/rules.mk
endif

SRC += Crkbd-Config/Core/tap_dance/tap_dance.c
SRC += Crkbd-Config/Core/vial_defaults/vial_defaults.c
