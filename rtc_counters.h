#pragma once
// Shared helpers for fossibot-esp32s3.yaml lambdas.
#include <cmath>
#include "esp_attr.h"
#include "esp_bt.h"
#include "esp_sleep.h"

// Counters kept in RTC slow memory: survive deep sleep, reset on power loss.
static RTC_DATA_ATTR uint32_t rtc_wake_count = 0;
static RTC_DATA_ATTR uint8_t rtc_ble_fail_count = 0;

// Deep-sleep length, backing off while the power station can't be reached
static const uint8_t FB_SLEEP_MINUTES[] = {10, 20, 40, 60};

// Backoff step for the coming sleep: back to 10 min after a wake with data,
// otherwise one step longer (up to 60 min)
inline uint8_t fb_next_fail_count(bool got_data) {
  if (got_data)
    return 0;
  return rtc_ble_fail_count < 3 ? rtc_ble_fail_count + 1 : 3;
}
inline uint32_t fb_next_sleep_minutes(bool got_data) { return FB_SLEEP_MINUTES[fb_next_fail_count(got_data)]; }

// Header status text. final_frame: the frame left on screen during deep sleep.
inline const char *fb_link_label(bool connected, bool live, bool final_frame) {
  if (final_frame)
    return live ? "UPDATED" : "NOT FOUND";
  if (connected)
    return "CONNECTED";
  return live ? "RECONNECTING" : "SEARCHING...";
}

// Value for display lambdas, or `def` when there is no reading. Checks for NAN
// too: publishing NAN ("unknown") also sets has_state(), and NAN prints as "nan".
inline float fb_val(esphome::sensor::Sensor *s, float def = 0.0f) {
  return (s->has_state() && !std::isnan(s->state)) ? s->state : def;
}
#ifdef USE_NUMBER
inline float fb_val(esphome::number::Number *n, float def = 0.0f) {
  return (n->has_state() && !std::isnan(n->state)) ? n->state : def;
}
#endif
