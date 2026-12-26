#pragma once
#include <TFTToast.h>

// ============================================================
// App-specific footer ownership adapter for UI Kit v0.4.0
// ============================================================
// The library's TFT toast renderer owns a flat drawing strip. Temporarily
// give it Deauth Sleuth's SD-button strip, then let the existing UI repaint
// that button when the final toast is fully hidden. All methods run on the
// UI thread; the library retains ownership of its FIFO and animation.
class FooterToast {
  TFT_eSPI& display;
  ATOMNFT::TFT::ToastStyle style;
  ATOMNFT::TFT::ToastQueue queue;
  bool ready = false;
  bool active = false;
  bool wasHolding = false;
  bool exiting = false;
  uint32_t exitStarted = 0;

  uint32_t animationMs() const {
    return style.animation ? style.animation : 1;
  }

public:
  FooterToast(TFT_eSPI& d, const ATOMNFT::TFT::ToastStyle& s)
    : display(d), style(s), queue(d, s) {}

  bool begin() {
    active = wasHolding = exiting = false;
    ready = queue.begin();
    return ready;
  }

  bool isReady() const { return ready; }

  bool push(ATOMNFT::ToastKind kind, const char* message, uint32_t holdMs) {
    return ready && queue.push(kind, message, holdMs);
  }

  bool ownsFooter() const {
    return ready && (active || queue.pending() != 0);
  }

  // The SDK exposes pending count and hit() (true only during Hold).
  // Observe those signals to synchronize strip ownership with the renderer.
  void update(uint32_t now) {
    if (!ownsFooter()) return;

    const uint8_t before = queue.pending();
    queue.update(now);

    if (queue.pending() < before) {
      active = true;
      wasHolding = exiting = false;
    }
    if (!active) return;

    const bool holding = queue.hit(display.width() / 2,
                                   style.top + style.height / 2);
    if (holding) {
      wasHolding = true;
      return;
    }

    if (wasHolding && !exiting) {
      // The widget just started its normal exit animation.
      wasHolding = false;
      exiting = true;
      exitStarted = now;
    }

    if (exiting && uint32_t(now - exitStarted) >= animationMs()) {
      // queue.update() has already cleared its reserved strip. If another
      // toast is pending, keep ownership until that toast also finishes.
      active = exiting = false;
    }
  }

  // Consume taps in the strip during both animations and the hold.
  // Only a fully visible toast can be dismissed by the library.
  bool consumeTouch(int x, int y, uint32_t now) {
    if (!ownsFooter()) return false;
    const int left = (display.width() - style.width) / 2;
    if (x < left || x >= left + style.width ||
        y < style.top || y >= style.top + style.height) return false;

    if (queue.hit(x, y)) {
      queue.dismiss(now);
      wasHolding = false;
      exiting = true;
      exitStarted = now;
    }
    return true;
  }
};
