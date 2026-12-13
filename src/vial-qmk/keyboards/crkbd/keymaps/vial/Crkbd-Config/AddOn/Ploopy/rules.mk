SRC += Crkbd-Config/AddOn/Ploopy/behavior_mouse_layer_auto.c
SRC += Crkbd-Config/AddOn/Ploopy/behavior_raw_drag_scroll.c
SRC += Crkbd-Config/AddOn/Ploopy/behavior_raw_temporary_dpi.c

VIAL_KEYCODE_OVERLAY := $(dir $(lastword $(MAKEFILE_LIST)))vial-keycodes.json
