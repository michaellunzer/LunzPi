#pragma once
// Everything LunzPi draws on its 32x16 panel. No Home Assistant or hardware
// code lives here, so preview/preview.yaml can render the same face on a PC.

#include <cmath>
#include <cstdio>
#include <string>

#include "esphome/components/display/display.h"
#include "esphome/components/font/font.h"

namespace lunzpi {

using esphome::Color;
using esphome::display::Display;
using esphome::display::TextAlign;
using esphome::font::Font;

struct Face {
  bool time_valid = false;
  int hour = 0;  // 0-23
  int minute = 0;
  std::string weather;    // Home Assistant weather condition, e.g. "partlycloudy"
  float volume = NAN;     // 0-1, NAN hides the bar
  float progress = NAN;   // 0-1, NAN hides the bar
  bool alarm_set = false;
  bool ringing = false;
  bool snoozing = false;
  bool night = false;
  bool blink = false;     // toggles about once a second
};

// Colors carried over from clock.py
static const Color TIME_COLOR(0, 0, 255);
static const Color AMPM_COLOR(255, 0, 0);
static const Color VOLUME_COLOR(229, 1, 18);
static const Color PROGRESS_COLOR(146, 224, 173);
static const Color NIGHT_TIME_COLOR(147, 8, 18);
static const Color NIGHT_AMPM_COLOR(61, 0, 4);
static const Color ALARM_COLOR(255, 160, 0);
static const Color SUN_COLOR(255, 200, 0);
static const Color MOON_COLOR(190, 200, 255);
static const Color CLOUD_COLOR(130, 130, 130);
static const Color STORM_COLOR(80, 80, 90);
static const Color RAIN_COLOR(0, 80, 255);
static const Color SNOW_COLOR(220, 240, 255);
static const Color WIND_COLOR(0, 221, 237);

inline void draw_cloud(Display &it, Color color) {
  it.horizontal_line(24, 1, 4, color);
  it.horizontal_line(22, 2, 7, color);
  it.filled_rectangle(20, 3, 11, 2, color);
}

inline void draw_drops(Display &it, Color color) {
  for (int x = 21; x <= 29; x += 2)
    it.draw_pixel_at(x, (x % 4 == 1) ? 5 : 6, color);
}

// Icons use columns 16-31 of rows 0-6.
inline void draw_weather(Display &it, const std::string &w) {
  if (w == "sunny") {
    it.filled_rectangle(26, 2, 3, 3, SUN_COLOR);
    it.draw_pixel_at(27, 0, SUN_COLOR);
    it.draw_pixel_at(27, 6, SUN_COLOR);
    it.draw_pixel_at(24, 3, SUN_COLOR);
    it.draw_pixel_at(30, 3, SUN_COLOR);
    for (int x : {25, 29})
      for (int y : {1, 5})
        it.draw_pixel_at(x, y, SUN_COLOR);
  } else if (w == "clear-night") {
    it.filled_circle(27, 3, 3, MOON_COLOR);
    it.filled_circle(29, 2, 2, Color::BLACK);
  } else if (w == "partlycloudy") {
    it.filled_rectangle(27, 0, 4, 4, SUN_COLOR);
    it.horizontal_line(22, 2, 4, CLOUD_COLOR);
    it.horizontal_line(20, 3, 8, CLOUD_COLOR);
    it.filled_rectangle(19, 4, 11, 2, CLOUD_COLOR);
  } else if (w == "cloudy") {
    draw_cloud(it, CLOUD_COLOR);
  } else if (w == "rainy" || w == "pouring") {
    draw_cloud(it, w == "pouring" ? STORM_COLOR : CLOUD_COLOR);
    draw_drops(it, RAIN_COLOR);
  } else if (w == "snowy" || w == "snowy-rainy" || w == "hail") {
    draw_cloud(it, CLOUD_COLOR);
    draw_drops(it, SNOW_COLOR);
  } else if (w == "lightning" || w == "lightning-rainy") {
    draw_cloud(it, STORM_COLOR);
    it.line(26, 4, 24, 6, SUN_COLOR);
    if (w == "lightning-rainy") {
      it.draw_pixel_at(21, 6, RAIN_COLOR);
      it.draw_pixel_at(29, 6, RAIN_COLOR);
    }
  } else if (w == "fog") {
    it.horizontal_line(20, 1, 11, CLOUD_COLOR);
    it.horizontal_line(18, 3, 11, CLOUD_COLOR);
    it.horizontal_line(20, 5, 11, CLOUD_COLOR);
  } else if (w == "windy" || w == "windy-variant") {
    it.horizontal_line(19, 1, 10, WIND_COLOR);
    it.horizontal_line(21, 3, 10, WIND_COLOR);
    it.horizontal_line(18, 5, 9, WIND_COLOR);
  } else if (w == "exceptional") {
    it.vertical_line(27, 0, 4, ALARM_COLOR);
    it.draw_pixel_at(27, 5, ALARM_COLOR);
  }
  // Anything else ("unavailable", "unknown", "") stays blank.
}

inline void draw_face(Display &it, Font *time_font, Font *small_font, const Face &face) {
  const Color time_color = face.ringing ? ALARM_COLOR : (face.night ? NIGHT_TIME_COLOR : TIME_COLOR);
  const Color ampm_color = face.night ? NIGHT_AMPM_COLOR : AMPM_COLOR;

  char text[8] = "--:--";
  if (face.time_valid) {
    int hour = face.hour % 12;
    snprintf(text, sizeof(text), "%d:%02d", hour == 0 ? 12 : hour, face.minute);
    it.print(2, 0, small_font, ampm_color, face.hour < 12 ? "AM" : "PM");
  }
  // The time flashes while the alarm rings.
  if (!face.ringing || face.blink)
    it.print(32, 8, time_font, time_color, TextAlign::TOP_RIGHT, text);

  // Dot beside AM/PM: steady when the alarm is set, blinking while snoozed.
  if (face.snoozing ? face.blink : face.alarm_set)
    it.filled_rectangle(12, 1, 2, 2, face.night ? NIGHT_AMPM_COLOR : ALARM_COLOR);

  if (face.night && !face.ringing)
    return;  // only the time at night

  draw_weather(it, face.weather);

  // Same bars as clock.py: volume up the left edge, song position along the bottom.
  if (!std::isnan(face.progress) && face.progress >= 0) {
    int width = std::lround(std::fmin(face.progress, 1.0f) * 32);
    if (width > 0)
      it.horizontal_line(0, 15, width, PROGRESS_COLOR);
  }
  if (!std::isnan(face.volume) && face.volume > 0) {
    int height = std::lround(std::fmin(face.volume, 1.0f) * 16);
    if (height > 0)
      it.vertical_line(0, 16 - height, height, VOLUME_COLOR);
  }
}

// Seconds since 1970 for a UTC timestamp such as "2026-01-02 03:04:05.678+00:00".
// Returns 0 when the text is not a timestamp.
inline int64_t parse_utc(const std::string &text) {
  int y, mo, d, h, mi, s;
  if (sscanf(text.c_str(), "%d-%d-%d%*c%d:%d:%d", &y, &mo, &d, &h, &mi, &s) != 6)
    return 0;
  y -= mo <= 2;
  const int era = y / 400;
  const int yoe = y - era * 400;
  const int doy = (153 * (mo + (mo > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  const int64_t days = int64_t(era) * 146097 + doe - 719468;
  return days * 86400 + h * 3600 + mi * 60 + s;
}

}  // namespace lunzpi
