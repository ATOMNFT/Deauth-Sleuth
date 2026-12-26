#pragma once
#include <TFT_eSPI.h>
#include "config.h"

// ============================================================
// Display themes (decorative UI only; alert colors stay unchanged)
// ============================================================
struct DisplayPalette {
  const char* name;
  uint16_t panel, header, border, graph, grid, trace;
};

inline const DisplayPalette& displayPalette(uint8_t theme) {
  static const DisplayPalette palettes[] = {
    {"Classic", COL_PANEL, COL_PANEL2, COL_BORDER, COL_GRAPH_BG, COL_GRID, COL_ACCENT},
    {"Ocean",   0x10C4, 0x18E7, 0x5DFF, 0x0843, 0x2128, 0x47FF},
    {"Amber",   0x2101, 0x2942, 0xFD85, 0x1081, 0x3182, 0xFDA0},
    {"Forest",  0x10A2, 0x1943, 0x5D6A, 0x0841, 0x2184, 0x5FEA}
  };
  return palettes[theme < 4 ? theme : 0];
}

