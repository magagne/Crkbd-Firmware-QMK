#pragma once

#include "Crkbd-Config/Core/include/keymap_keycodes.h"

#define CORNE_MOUSE_LAYER_TAPPING_TERM 300

bool mouse_layer_process_record(uint16_t keycode, keyrecord_t *record);
void mouse_layer_controller_task(void);
bool behavior_mouse_layer_kp_or_hold_process(uint16_t keycode,
                                             keyrecord_t *record);
void behavior_mouse_layer_kp_or_hold_task(void);
bool behavior_mouse_layer_kp_or_latch_process(uint16_t keycode,
                                              keyrecord_t *record);
void behavior_mouse_layer_kp_or_latch_task(void);
bool behavior_mouse_layer_hold_process(uint16_t keycode, keyrecord_t *record);
bool behavior_mouse_layer_latch_process(uint16_t keycode, keyrecord_t *record);
bool behavior_mouse_layer_unlatch_process(uint16_t keycode,
                                          keyrecord_t *record);
bool mouse_layer_mac_base_active(void);
void behavior_hold_mouse_layer_update(uint8_t layer, bool pressed);
void behavior_latch_mouse_layer_set(uint8_t layer);
void behavior_unlatch_mouse_layer(uint8_t mouse_layer, uint8_t base_layer);
void mouse_layer_refresh(void);
bool mouse_layer_windows_base_active(void);
