#pragma once
#include <TFTMenu.h>
#include <stdio.h>
#include "config.h"

// ============================================================
// UI Kit navigation panel (presentation only)
// ============================================================
// Replaces only the graph/stats rectangle while open. The header,
// detective, status panel and toast/SD footer retain their owners.
class MonitorMenu {
public:
  enum Action { None, Open, Back };

private:
  TFT_eSPI& display;
  ATOMNFT::MenuItem items[4] = {
    {"M", "Live monitor"},
    {"I", "Device info"},
    {"T", "Toast preview"},
    {"A", "Animation: ON"}
  };
  ATOMNFT::TFT::NavigationMenu menu;
  bool opened = false;
  bool information = false;
  bool rowPressed = false;
  bool animate = true;

  void clearPanel() {
    display.fillRect(NAV_X, NAV_Y, NAV_W, NAV_BOTTOM - NAV_Y, COL_BG);
  }

  void drawButton(int x, int w, const char* label, uint16_t fill) {
    display.fillRoundRect(x, NAV_ACTION_Y, w, NAV_ACTION_H, 6, fill);
    display.drawRoundRect(x, NAV_ACTION_Y, w, NAV_ACTION_H, 6, COL_BORDER);
    display.setTextDatum(MC_DATUM);
    display.setTextColor(COL_TEXT, fill);
    display.drawString(label, x + w / 2, NAV_ACTION_Y + NAV_ACTION_H / 2, 1);
    display.setTextDatum(TL_DATUM);
  }

  void drawActions() {
    const int half = (NAV_W - 4) / 2;
    drawButton(NAV_X, half, information ? "MENU" : "OPEN", COL_PANEL2);
    drawButton(NAV_X + half + 4, half, "MONITOR", COL_PANEL2);
  }

public:
  explicit MonitorMenu(TFT_eSPI& d) : display(d), menu(d, items, 4, 4) {}

  bool active() const { return opened; }
  bool showingInfo() const { return opened && information; }
  bool usesSprite() const { return menu.usesSprite(); }
  uint32_t bufferBytes() const { return menu.bufferBytes(); }
  bool animationsEnabled() const { return animate; }

  bool begin(void (*onActivate)(int)) {
    if (opened) return true;
    menu.style.background = COL_BG;
    menu.style.row = COL_PANEL2;
    menu.style.selected = 0x440D; // Muted violet, matching the original borders.
    menu.style.text = COL_TEXT;
    menu.style.font = 2;
    menu.style.duration = animate ? NAV_ANIMATION_MS : 0;
    menu.onActivate(onActivate);

    clearPanel();
    if (!menu.begin(NAV_X, NAV_Y, NAV_W, NAV_ROW_H)) return false;
    opened = true;
    information = rowPressed = false;
    drawActions();
    return true;
  }

  void end() {
    menu.end();
    opened = information = rowPressed = false;
  }

  void drawHeaderButton() {
    if (!NAV_ENABLED) return;
    const uint16_t fill = opened ? COL_PANEL : COL_PANEL2;
    display.fillRoundRect(NAV_HEADER_X, 2, NAV_HEADER_W, HEADER_H - 4, 4, fill);
    display.drawRoundRect(NAV_HEADER_X, 2, NAV_HEADER_W, HEADER_H - 4, 4, COL_BORDER);
    display.setTextDatum(MC_DATUM);
    display.setTextColor(COL_TEXT, fill);
    display.drawString(opened ? "LIVE" : "MENU", NAV_HEADER_X + NAV_HEADER_W / 2,
                       HEADER_H / 2, 1);
    display.setTextDatum(TL_DATUM);
  }

  // Row selection is release-driven, exactly as in the tested UI Kit.
  // A gesture that starts outside the list can never select a row.
  bool startRowTouch(int x, int y) {
    if (!opened || information || x < NAV_X || x >= NAV_X + NAV_W ||
        y < NAV_Y || y >= NAV_Y + 4 * NAV_ROW_H) return false;
    rowPressed = true;
    menu.input(true, x, y);
    return true;
  }

  void continueTouch(bool down, int x, int y) {
    if (!rowPressed) return;
    menu.input(down, x, y);
    if (!down) rowPressed = false;
  }

  Action actionAt(int x, int y) const {
    if (!opened || y < NAV_ACTION_Y || y >= NAV_ACTION_Y + NAV_ACTION_H ||
        x < NAV_X || x >= NAV_X + NAV_W) return None;
    const int half = (NAV_W - 4) / 2;
    if (x < NAV_X + half) return Open;
    if (x >= NAV_X + half + 4) return Back;
    return None;
  }

  void activate() {
    if (opened && !information) menu.activate();
  }

  void showInfo(bool graphReady, bool toastReady, unsigned freeHeap) {
    if (!opened) return;
    information = true;
    clearPanel();
    display.fillRoundRect(NAV_X, NAV_Y, NAV_W, NAV_ACTION_Y - NAV_Y - 4,
                          6, COL_PANEL);
    display.drawRoundRect(NAV_X, NAV_Y, NAV_W, NAV_ACTION_Y - NAV_Y - 4,
                          6, COL_BORDER);
    display.setTextDatum(TL_DATUM);
    display.setTextColor(COL_TEXT, COL_PANEL);
    const int x = NAV_X + 8;
    display.drawString("Device information", x, NAV_Y + 4, 2);
    display.setTextColor(COL_DIM, COL_PANEL);
    display.drawString("UI Kit v0.4.0", x, NAV_Y + 24, 2);
    display.drawString(graphReady ? "Graph: scrolling" : "Graph: classic", x, NAV_Y + 43, 2);
    display.drawString(menu.usesSprite() ? "Menu: buffered" : "Menu: direct", x, NAV_Y + 62, 2);
    display.drawString(toastReady ? "Toasts: ready" : "Toasts: off", x, NAV_Y + 81, 2);
    char heap[32];
    snprintf(heap, sizeof(heap), "Heap: %u B (snapshot)", freeHeap);
    display.drawString(heap, x, NAV_Y + 100, 1);
    drawActions();
  }

  void returnToMenu() {
    if (!opened || !information) return;
    information = false;
    clearPanel();
    menu.invalidate();
    menu.update();
    drawActions();
  }

  void toggleAnimation() {
    animate = !animate;
    items[3].label = animate ? "Animation: ON" : "Animation: OFF";
    menu.style.duration = animate ? NAV_ANIMATION_MS : 0;
    menu.invalidate();
  }

  void update() {
    if (opened && !information) menu.update();
  }
};
