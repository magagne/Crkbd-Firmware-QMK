#pragma once

#ifdef CORNE_PLOOPY
#    include "Ploopy/ploopy.h"
#else
/* Stock bindings for optional trackball actions in the shared layout. */
#define HID_DragScroll KC_NO
#define LED_DragScroll KC_NO
#define HID_TempDPI KC_NO
#define LED_TempDPI KC_NO
#endif
