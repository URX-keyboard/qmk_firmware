// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "report.h"

typedef struct {
    report_keyboard_t keyboard;
    report_nkro_t     overflow;
} usb_hybrid_nkro_t;

enum {
    USB_HYBRID_KEYBOARD_CHANGED = 1,
    USB_HYBRID_OVERFLOW_CHANGED = 2,
};

uint8_t usb_hybrid_nkro_update(usb_hybrid_nkro_t *state, const report_nkro_t *report);
