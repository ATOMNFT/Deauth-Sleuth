#pragma once
#include <stdint.h>

// ============================================================
// Display preferences model — only UI values, not monitor settings
// ============================================================
struct DisplayPreferences {
  uint8_t rotation = 0;    // 0 = original landscape, 1 = flipped landscape
  uint8_t theme = 0;       // Classic, Ocean, Amber, Forest
  uint8_t brightness = 3;  // 25%, 50%, 75%, 100%
  uint8_t toastTime = 0;   // configured default, 4s, 6s
  bool smoothGraph = true;
  uint8_t idleDim = 0;     // Never, 30s, 60s, 120s
  uint8_t splashTime = 0;  // configured default, 1s, 5s
  uint8_t ledBrightness = 3; // 25%, 50%, 75%, 100%

  uint8_t tftRotation() const { return rotation ? 3 : 1; }
  unsigned brightnessPercent() const { return 25U * (brightness + 1U); }
  uint32_t holdMilliseconds(uint32_t configuredDefault) const {
    return toastTime == 1 ? 4000U : toastTime == 2 ? 6000U : configuredDefault;
  }

  uint32_t idleMilliseconds() const {
    static const uint32_t values[] = {0U, 30000U, 60000U, 120000U};
    return values[idleDim < 4 ? idleDim : 0];
  }
  uint32_t splashMilliseconds(uint32_t configuredDefault) const {
    return splashTime == 1 ? 1000U : splashTime == 2 ? 5000U : configuredDefault;
  }
  unsigned ledPercent() const { return 25U * (ledBrightness + 1U); }

  // Version 2 retains the original eight display bits and adds six system
  // bits. Read both encodings so the tested v1 preferences survive updates.
  uint32_t encode() const {
    return 0x44538000UL | rotation | (uint32_t(theme) << 1) |
           (uint32_t(brightness) << 3) | (uint32_t(toastTime) << 5) |
           (smoothGraph ? 0x80U : 0U) | (uint32_t(idleDim) << 8) |
           (uint32_t(splashTime) << 10) | (uint32_t(ledBrightness) << 12);
  }
  static DisplayPreferences decode(uint32_t code) {
    DisplayPreferences result;
    const bool legacy = (code & 0xFFFFFF00UL) == 0x44530100UL;
    const bool current = (code & 0xFFFFC000UL) == 0x44538000UL;
    if (!(legacy || current) || ((code >> 5) & 3U) == 3U ||
        (current && ((code >> 10) & 3U) == 3U)) return result;
    result.rotation = code & 1U;
    result.theme = (code >> 1) & 3U;
    result.brightness = (code >> 3) & 3U;
    result.toastTime = (code >> 5) & 3U;
    result.smoothGraph = (code & 0x80U) != 0;
    if (current) {
      result.idleDim = (code >> 8) & 3U;
      result.splashTime = (code >> 10) & 3U;
      result.ledBrightness = (code >> 12) & 3U;
    }
    return result;
  }
};

// Both supported rotations are 320 x 240. TFT_eSPI's calibrated raw
// coordinates are in the original orientation; retain the original
// X mirror and reverse both axes for the 180-degree display flip.
inline void mapDisplayTouch(bool flipped, int rawX, int rawY,
                            int width, int height, int& x, int& y) {
  rawX = rawX < 0 ? 0 : (rawX >= width ? width - 1 : rawX);
  rawY = rawY < 0 ? 0 : (rawY >= height ? height - 1 : rawY);
  x = flipped ? rawX : width - 1 - rawX;
  y = flipped ? height - 1 - rawY : rawY;
}
