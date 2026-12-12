#pragma once
// Shared helpers for fossibot-esp32s3.yaml lambdas.
#include <cmath>
#include "esp_attr.h"
#include "esp_bt.h"
#include "esp_sleep.h"

// Counters kept in RTC slow memory: survive deep sleep, reset on power loss.
static RTC_DATA_ATTR uint32_t rtc_wake_count = 0;
static RTC_DATA_ATTR uint8_t rtc_ble_fail_count = 0;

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
