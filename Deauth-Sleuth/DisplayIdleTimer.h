#pragma once
#include <stdint.h>

// UI-only idle dimming, independent of the monitor and logging loop.
class DisplayIdleTimer {
  uint32_t lastActivity = 0;
  bool dimmed = false;
public:
  void reset(uint32_t now) { lastActivity = now; dimmed = false; }
  bool isDimmed() const { return dimmed; }

  // A wake touch is consumed by the caller. A held touch counts as activity.
  bool touch(uint32_t now) {
    const bool wasDimmed = dimmed;
    reset(now);
    return wasDimmed;
  }

  // Return true only when the requested brightness state changes.
  // Settings and visible/pending toasts keep the display awake.
  bool update(uint32_t now, uint32_t timeout, bool keepAwake) {
    const bool previous = dimmed;
    if (!timeout || keepAwake) reset(now);
    else if (uint32_t(now - lastActivity) >= timeout) dimmed = true;
    return previous != dimmed;
  }
};
