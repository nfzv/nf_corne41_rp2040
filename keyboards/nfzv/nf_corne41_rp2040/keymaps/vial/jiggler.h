#pragma once

#include "quantum.h"

#ifdef RGB_MATRIX_ENABLE
#include "rgb_matrix.h"
#endif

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

#ifdef RGB_MATRIX_ENABLE
static bool jiggler_rgb_was_enabled = false;
static uint8_t jiggler_saved_mode = 0;
static uint8_t jiggler_saved_hue = 0;
static uint8_t jiggler_saved_sat = 0;
static uint8_t jiggler_saved_val = 0;
#endif

static inline void jiggler_move(void)
{
  // Alternate left/right to avoid drift
  if (jiggler_dir)
  {
    tap_code16(MS_LEFT);
  }
  else
  {
    tap_code16(MS_RGHT);
  }
  jiggler_dir = !jiggler_dir;
}

#ifdef RGB_MATRIX_ENABLE
static inline void jiggler_rgb_save_state(void)
{
  jiggler_rgb_was_enabled = rgb_matrix_is_enabled();
  jiggler_saved_mode = rgb_matrix_get_mode();
  jiggler_saved_hue = rgb_matrix_get_hue();
  jiggler_saved_sat = rgb_matrix_get_sat();
  jiggler_saved_val = rgb_matrix_get_val();
}

static inline void jiggler_rgb_set_red(void)
{
  rgb_matrix_enable();
  rgb_matrix_mode(RGB_MATRIX_SOLID_COLOR);
  rgb_matrix_sethsv(0, 255, rgb_matrix_get_val()); // Red: H=0, S=255, keep current brightness
}

static inline void jiggler_rgb_restore_state(void)
{
  if (jiggler_rgb_was_enabled) {
    rgb_matrix_enable();
    rgb_matrix_mode(jiggler_saved_mode);
    rgb_matrix_sethsv(jiggler_saved_hue, jiggler_saved_sat, jiggler_saved_val);
  } else {
    rgb_matrix_disable();
  }
}
#endif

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
      
#ifdef RGB_MATRIX_ENABLE
      if (jiggler_enabled) {
        jiggler_rgb_save_state();
        jiggler_rgb_set_red();
      } else {
        jiggler_rgb_restore_state();
      }
#endif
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
