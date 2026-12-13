#pragma once

#include <stdbool.h>

/* Optional activation source and manual-layer notifications. */
#ifdef CORNE_PLOOPY
bool mouse_layer_external_mac_requested(void);
bool mouse_layer_external_windows_requested(void);
void mouse_layer_external_cancel_mac(void);
void mouse_layer_external_suppress_windows(void);
void mouse_layer_external_windows_base(bool active);
void mouse_layer_manual_state(bool windows_host, bool active);
#else
static inline bool mouse_layer_external_mac_requested(void) { return false; }
static inline bool mouse_layer_external_windows_requested(void) { return false; }
static inline void mouse_layer_external_cancel_mac(void) {}
static inline void mouse_layer_external_suppress_windows(void) {}
static inline void mouse_layer_external_windows_base(bool active) { (void)active; }
static inline void mouse_layer_manual_state(bool windows_host, bool active) { (void)windows_host; (void)active; }
#endif
