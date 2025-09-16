#pragma once

#include "quantum.h"

enum custom_keycodes
{
  JIG_TOG = QK_KB_0,
};

// Tunables
#ifndef JIGGLER_INTERVAL_MS
#define JIGGLER_INTERVAL_MS 30000 // move every 30s by default
#endif
#ifndef JIGGLER_STEP
#define JIGGLER_STEP 1 // one unit per jiggle
#endif

static bool jiggler_enabled = false;
static uint16_t jiggler_timer = 0;
static bool jiggler_dir = false; // false: right, true: left

static inline void jiggler_move(void)
{
  // Alternate left/right to avoid drift
  if (jiggler_dir)
  {
    tap_code16(KC_MS_LEFT);
  }
  else
  {
    tap_code16(KC_MS_RIGHT);
  }
  jiggler_dir = !jiggler_dir;
}

// Call from process_record_user
static inline bool jiggler_process_record(uint16_t keycode, keyrecord_t *record)
{
  switch (keycode)
  {
  case JIG_TOG:
    if (record->event.pressed)
    {
      jiggler_enabled = !jiggler_enabled;
      jiggler_timer = timer_read();
    }
    return false; // handled
  }
  return true; // not handled
}

// Call from matrix_scan_user
static inline void jiggler_task(void)
{
  if (!jiggler_enabled)
    return;
  if (timer_elapsed(jiggler_timer) >= JIGGLER_INTERVAL_MS)
  {
    jiggler_move();
    jiggler_timer = timer_read();
  }
}
