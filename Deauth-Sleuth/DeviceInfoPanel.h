#pragma once
#include <TFTGauge.h>
#include <stdio.h>
#include "DisplayPalette.h"

// ============================================================
// Read-only SD capacity snapshot and Device Information rendering
// ============================================================
struct StorageSnapshot {
  uint64_t total = 0, used = 0;
  bool valid() const { return total > 0 && used <= total; }
  float percent() const {
    return valid() ? float(100.0 * double(used) / double(total)) : 0.0f;
  }
};

class DeviceInfoPanel {
  TFT_eSPI& d;
  ATOMNFT::TFT::RadialGauge gauge;
  DisplayPalette p = displayPalette(0);
  StorageSnapshot storage;
  bool opened = false, gaugeReady = false, liveDirty = true;
  uint32_t lastLive = 0;

  enum { LEFT_X=8, LEFT_W=130, RIGHT_X=146, RIGHT_W=166,
         TOP=34, HEIGHT=154, GAUGE_X=73, GAUGE_Y=106, GAUGE_R=50 };
  static_assert(TOP+HEIGHT <= TOAST_TOP, "Device info must not overlap the toast strip");

  static uint32_t rgb888(uint16_t c) {
    return (uint32_t((c>>11)&31)*255/31 << 16) |
           (uint32_t((c>>5)&63)*255/63 << 8) |
           (uint32_t(c&31)*255/31);
  }
  void rightText(int y,const char* text,uint8_t font=2) {
    d.fillRect(RIGHT_X+5,y,RIGHT_W-10,18,p.panel);
    d.setTextDatum(TL_DATUM);
    d.setTextColor(COL_TEXT,p.panel);
    d.drawString(text,RIGHT_X+8,y+1,font);
  }
  void formatBytes(char* out,size_t n,uint64_t bytes) {
    const double mib=double(bytes)/1048576.0;
    if (mib >= 1024.0) snprintf(out,n,"%.1f GiB",mib/1024.0);
    else if (mib >= 1.0) snprintf(out,n,"%.1f MiB",mib);
    else snprintf(out,n,"%lu KiB",(unsigned long)(bytes/1024));
  }

  void drawStorageLabels() {
    char line[32], value[20];
    if (storage.valid()) {
      formatBytes(value,sizeof(value),storage.used);
      snprintf(line,sizeof(line),"Used: %s",value);rightText(120,line);
      formatBytes(value,sizeof(value),storage.total);
      snprintf(line,sizeof(line),"Total: %s",value);rightText(140,line);
      formatBytes(value,sizeof(value),storage.total-storage.used);
      snprintf(line,sizeof(line),"Free: %s",value);rightText(160,line);
    } else {
      rightText(120,"Used: N/A");rightText(140,"Total: N/A");rightText(160,"Free: N/A");
    }
    d.fillRect(LEFT_X+4,164,LEFT_W-8,20,p.panel);
    d.setTextDatum(MC_DATUM);
    d.setTextColor(COL_DIM,p.panel);
    d.drawString(gaugeReady ? (gauge.isBuffered() ? "Buffered gauge" : "Direct gauge")
                          : "SD unavailable",GAUGE_X,174,1);
    d.setTextDatum(TL_DATUM);
  }

public:
  explicit DeviceInfoPanel(TFT_eSPI& display) : d(display),gauge(display) {}
  bool isReady() const { return opened; }
  bool hasStorage() const { return storage.valid(); }
  bool usesSprite() const { return gaugeReady && gauge.isBuffered(); }
  uint32_t bufferBytes() const { return gaugeReady ? gauge.bufferBytes() : 0; }

  void begin(const DisplayPalette& palette) {
    end();
    p=palette;
    opened=true;
    liveDirty=true;
    d.fillRect(0,30,SCREEN_W,TOAST_TOP-30,COL_BG);
    d.fillRoundRect(LEFT_X,TOP,LEFT_W,HEIGHT,7,p.panel);
    d.drawRoundRect(LEFT_X,TOP,LEFT_W,HEIGHT,7,p.border);
    d.fillRoundRect(RIGHT_X,TOP,RIGHT_W,HEIGHT,7,p.panel);
    d.drawRoundRect(RIGHT_X,TOP,RIGHT_W,HEIGHT,7,p.border);
    d.setTextColor(COL_TEXT,p.panel);
    d.setTextDatum(MC_DATUM);
    d.drawString("SD storage used",GAUGE_X,44,2);
    d.setTextDatum(TL_DATUM);
    rightText(40,"FW v1.2.0-dev");
    rightText(60,"UI Kit v0.4.0");
  }

  void setStorage(const StorageSnapshot& next) {
    if (!opened) return;
    storage=next;
    if (storage.valid()) {
      if (!gaugeReady) {
        gauge.style.bg=rgb888(p.panel);
        gauge.style.track=rgb888(p.grid);
        gauge.style.normal=rgb888(p.trace);
        gauge.style.text=rgb888(COL_TEXT);
        gauge.setRange(0,100);
        gauge.model.setThresholds(75,90);
        gaugeReady=gauge.begin(GAUGE_X,GAUGE_Y,GAUGE_R,"%");
      }
      if (gaugeReady) gauge.setValue(storage.percent());
    } else if (gaugeReady) {
      gauge.end();
      gaugeReady=false;
    }
    if (!gaugeReady) {
      d.fillRect(GAUGE_X-52,GAUGE_Y-52,104,104,p.panel);
      d.setTextDatum(MC_DATUM);
      d.setTextColor(COL_DIM,p.panel);
      d.drawString(storage.valid() ? "Gauge unavailable" : "No SD data",GAUGE_X,GAUGE_Y,2);
      d.setTextDatum(TL_DATUM);
    }
    drawStorageLabels();
  }

  void update(uint32_t now,uint64_t uptimeSeconds,unsigned freeHeap) {
    if (!opened) return;
    if (gaugeReady) gauge.update();
    if (!liveDirty && uint32_t(now-lastLive)<1000U) return;
    lastLive=now;
    liveDirty=false;
    char line[40];
    const unsigned long days=(unsigned long)(uptimeSeconds/86400ULL);
    const unsigned hours=(unsigned)((uptimeSeconds/3600ULL)%24ULL);
    const unsigned minutes=(unsigned)((uptimeSeconds/60ULL)%60ULL);
    const unsigned seconds=(unsigned)(uptimeSeconds%60ULL);
    snprintf(line,sizeof(line),"Uptime: %lud %02u:%02u:%02u",days,hours,minutes,seconds);
    rightText(80,line,1);
    snprintf(line,sizeof(line),"Heap: %u KiB",freeHeap/1024U);
    rightText(100,line);
  }

  void end() {
    gauge.end();
    opened=gaugeReady=false;
    storage=StorageSnapshot();
  }
};
