#pragma once

#include "../../Core/mouse_layer/behavior_mouse_layer.h"
#include "ploopy_keycodes.h"

#ifndef PLOOPY_AUTO_MOUSE_LAYER_TIMEOUT
#    define PLOOPY_AUTO_MOUSE_LAYER_TIMEOUT 400
#endif

void auto_mouse_layer_task(void);
bool behavior_raw_drag_scroll_process_record(uint16_t keycode,
                                             keyrecord_t *record);
void drag_scroll_set(bool enabled);
bool behavior_raw_temporary_dpi_process_record(uint16_t keycode,
                                               keyrecord_t *record);
void behavior_temporary_dpi_set(bool windows_host, bool active);
