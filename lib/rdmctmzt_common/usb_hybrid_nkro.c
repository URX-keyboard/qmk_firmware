// SPDX-License-Identifier: GPL-2.0-or-later
#include "usb_hybrid_nkro.h"

#include <stdbool.h>
#include <string.h>

static bool key_in_bitmap(const report_nkro_t *report, uint16_t key) {
    return key != 0 && (key >> 3) < NKRO_REPORT_BITS && (report->bits[key >> 3] & (1u << (key & 7)));
}

uint8_t usb_hybrid_nkro_update(usb_hybrid_nkro_t *state, const report_nkro_t *report) {
    report_keyboard_t keyboard = {0};
    report_nkro_t     overflow = *report;
    uint8_t           count    = 0;

#ifdef KEYBOARD_SHARED_EP
    keyboard.report_id = REPORT_ID_KEYBOARD;
#endif
    keyboard.mods      = report->mods;
    overflow.report_id = REPORT_ID_NKRO;
    overflow.mods      = 0;

    for (uint8_t i = 0; i < KEYBOARD_REPORT_KEYS; ++i) {
        uint8_t key = state->keyboard.keys[i];
        if (key_in_bitmap(report, key)) {
            keyboard.keys[count++] = (uint8_t)key;
            overflow.bits[key >> 3] &= ~(1u << (key & 7));
        }
    }

    for (uint16_t key = 1; key < NKRO_REPORT_BITS * 8 && key <= UINT8_MAX && count < KEYBOARD_REPORT_KEYS; ++key) {
        if (key_in_bitmap(&overflow, key) && !key_in_bitmap(&state->overflow, key)) {
            keyboard.keys[count++] = (uint8_t)key;
            overflow.bits[key >> 3] &= ~(1u << (key & 7));
        }
    }

    uint8_t changed = 0;
    if (memcmp(&keyboard, &state->keyboard, sizeof(keyboard)) != 0) {
        changed |= USB_HYBRID_KEYBOARD_CHANGED;
    }
    if (memcmp(overflow.bits, state->overflow.bits, sizeof(overflow.bits)) != 0 || state->overflow.mods != 0) {
        changed |= USB_HYBRID_OVERFLOW_CHANGED;
    }
    state->keyboard = keyboard;
    state->overflow = overflow;
    return changed;
}
