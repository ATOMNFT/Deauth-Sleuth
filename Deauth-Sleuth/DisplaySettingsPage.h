#pragma once
#include <TFT_eSPI.h>
#include <TFTToggle.h>
#include <stdio.h>
#include "config.h"
#include "DisplayPreferences.h"

#include "DisplayPalette.h"
#include "DeviceInfoPanel.h"

// ============================================================
// Dedicated touch settings page
// ============================================================
// Display-only preferences are edited as a draft. SAVE commits them;
// CANCEL discards them. A separate footer owner preserves notification
// rendering in the original footer strip while the page is open.
class DisplaySettingsPage {
public:
  enum Action { None, Changed, Save, Cancel, OpenInfo, RefreshInfo };
  enum View { Display, System, Info };

private:
  TFT_eSPI& d;
  DisplayPreferences draft;
  ATOMNFT::TFT::AnimatedToggle smoothToggle;
  DeviceInfoPanel deviceInfo;
  View view = Display;
  bool opened = false, toggleTracking = false, footerDirty = true;
  const char* titleOverride = nullptr;

  enum {
    PAGE_HEADER_H = 30, ROW_TOP = 34, ROW_H = 31,
    X = 8, W = 304, VALUE_X = 170, VALUE_W = 142,
    TOGGLE_Y = ROW_TOP + 4 * ROW_H + 3, TOGGLE_H = 24,
    BUTTON_Y = 198, BUTTON_H = 34
  };
  static_assert(TOGGLE_Y + TOGGLE_H <= TOAST_TOP &&
                BUTTON_Y >= TOAST_TOP && BUTTON_Y + BUTTON_H <= SCREEN_H,
                "Settings controls must fit the display and footer");

  static ATOMNFT::TFT::ToggleStyle toggleStyle() {
    ATOMNFT::TFT::ToggleStyle s;
    s.background = COL_BG;
    s.text = COL_TEXT;
    s.on = COL_BTN_ON;
    s.off = 0x4208;
    s.duration = SETTINGS_TOGGLE_ANIMATION_MS;
    return s;
  }
  const DisplayPalette& palette() const { return displayPalette(draft.theme); }
  bool hit(int x,int y,int left,int top,int w,int h) const {
    return x >= left && x < left+w && y >= top && y < top+h;
  }

  void button(int x,int y,int w,int h,const char* label,uint16_t fill) {
    d.fillRoundRect(x,y,w,h,6,fill);
    d.drawRoundRect(x,y,w,h,6,palette().border);
    d.setTextDatum(MC_DATUM);
    d.setTextColor(COL_TEXT,fill);
    d.drawString(label,x+w/2,y+h/2,2);
    d.setTextDatum(TL_DATUM);
  }

  void drawHeader() {
    d.fillRect(0,0,SCREEN_W,PAGE_HEADER_H,palette().header);
    d.drawFastHLine(0,PAGE_HEADER_H-1,SCREEN_W,palette().border);
    button(6,3,72,24,view==Info?"BACK":"CANCEL",palette().panel);
    button(242,3,72,24,view==Info?"REFRESH":"SAVE",palette().panel);
    d.setTextDatum(MC_DATUM);
    d.setTextColor(COL_TEXT,palette().header);
    const char* title = view==Info?"Device information":view==System?"System settings":"Display settings";
    d.drawString(titleOverride ? titleOverride : title,160,14,2);
    d.setTextDatum(TL_DATUM);
  }

  void row(int index,const char* label,const char* value) {
    const int y=ROW_TOP+index*ROW_H;
    d.fillRect(X,y,W,ROW_H,COL_BG);
    d.setTextDatum(ML_DATUM);
    d.setTextColor(COL_TEXT,COL_BG);
    d.drawString(label,X+4,y+ROW_H/2,2);
    button(VALUE_X,y+2,VALUE_W,ROW_H-5,value,palette().panel);
    d.drawFastHLine(X,y+ROW_H-1,W,palette().grid);
  }

  void redrawBody() {
    d.fillRect(0,0,SCREEN_W,TOAST_TOP,COL_BG);
    drawHeader();
    char value[24];
    if (view==System) {
      if (draft.idleDim==0) snprintf(value,sizeof(value),"Never");
      else snprintf(value,sizeof(value),"%lu sec",(unsigned long)(draft.idleMilliseconds()/1000U));
      row(0,"Idle dim timeout",value);
      snprintf(value,sizeof(value),"%lu ms",(unsigned long)draft.splashMilliseconds(SPLASH_TIME_MS));
      row(1,"Splash duration",value);
      snprintf(value,sizeof(value),"%u%%",draft.ledPercent());
      row(2,"RGB LED brightness",value);
      button(X,ROW_TOP+3*ROW_H+8,W,38,"Device information",palette().panel);
    } else {
      row(0,"Rotation",draft.rotation ? "180 deg" : "0 deg");
      row(1,"Theme",palette().name);
      snprintf(value,sizeof(value),"%u%%",draft.brightnessPercent());
      row(2,"Brightness",value);
      snprintf(value,sizeof(value),"%lu ms",(unsigned long)draft.holdMilliseconds(TOAST_HOLD_MS));
      row(3,"Toast duration",value);
      smoothToggle.begin();
    }
    footerDirty = true;
  }

public:
  explicit DisplaySettingsPage(TFT_eSPI& display)
    : d(display),smoothToggle(display,X,TOGGLE_Y,W,TOGGLE_H,
                              "Smooth graph",true,toggleStyle()),deviceInfo(display) {}

  bool active() const { return opened; }
  bool infoActive() const { return opened && view==Info; }
  uint32_t gaugeBufferBytes() const { return deviceInfo.bufferBytes(); }
  bool gaugeBuffered() const { return deviceInfo.usesSprite(); }

  void beginInfo(const StorageSnapshot& storage,uint32_t now,uint64_t uptime,unsigned freeHeap) {
    if (!opened) return;
    view=Info;
    titleOverride=nullptr;
    drawHeader();
    deviceInfo.begin(palette());
    deviceInfo.setStorage(storage);
    deviceInfo.update(now,uptime,freeHeap);
    footerDirty=true;
  }

  void refreshInfo(const StorageSnapshot& storage) {
    if (!infoActive()) return;
    deviceInfo.setStorage(storage);
    footerDirty=true;
  }

  void updateInfo(uint32_t now,uint64_t uptime,unsigned freeHeap) {
    if (infoActive()) deviceInfo.update(now,uptime,freeHeap);
  }
  const DisplayPreferences& values() const { return draft; }

  void begin(const DisplayPreferences& current,uint32_t now) {
    draft = current;
    deviceInfo.end();
    view=Display;
    opened = true;
    toggleTracking = false;
    titleOverride = nullptr;
    smoothToggle.input(false,0,0,now);
    smoothToggle.setValue(draft.smoothGraph,now);
    redrawBody();
  }

  void end(uint32_t now) {
    // Cancel any partial touch before leaving the view.
    if (toggleTracking) {
      smoothToggle.input(true,-1,-1,now);
      smoothToggle.input(false,-1,-1,now);
    }
    toggleTracking = false;
    deviceInfo.end();
    view=Display;
    opened = false;
  }

  void setStatus(const char* status) {
    titleOverride = status;
    drawHeader();
  }

  // Dashboard gear icon, within the old header menu hit area.
  void drawGear(const DisplayPalette& p) {
    if (!SETTINGS_ENABLED) return;
    const int cx=SETTINGS_HEADER_X+SETTINGS_HEADER_W/2,cy=HEADER_H/2;
    d.fillRoundRect(SETTINGS_HEADER_X,2,SETTINGS_HEADER_W,HEADER_H-4,4,p.header);
    d.drawRoundRect(SETTINGS_HEADER_X,2,SETTINGS_HEADER_W,HEADER_H-4,4,p.border);
    d.drawCircle(cx,cy,6,COL_TEXT);
    d.drawCircle(cx,cy,2,COL_TEXT);
    for(int i=0;i<8;++i) {
      static const int dx[]={0,4,6,4,0,-4,-6,-4};
      static const int dy[]={-6,-4,0,4,6,4,0,-4};
      const int ex=cx+dx[i]+(dx[i]>0?2:dx[i]<0?-2:0);
      const int ey=cy+dy[i]+(dy[i]>0?2:dy[i]<0?-2:0);
      d.drawLine(cx+dx[i],cy+dy[i],ex,ey,COL_TEXT);
    }
  }

  // All values are direct touch controls, no select-then-open interaction.
  Action press(int x,int y,uint32_t now) {
    if (!opened) return None;
    if (view==Info) {
      if (hit(x,y,6,3,72,24)) {
        deviceInfo.end();
        view=System;
        redrawBody();
      } else if (hit(x,y,242,3,72,24)) return RefreshInfo;
      return None;
    }
    if (hit(x,y,6,3,72,24)) return Cancel;
    if (hit(x,y,242,3,72,24)) return Save;
    if (hit(x,y,152,BUTTON_Y,160,BUTTON_H)) {
      view=view==Display?System:Display;
      titleOverride=nullptr;
      redrawBody();
      return None;
    }
    if (view==System && hit(x,y,X,ROW_TOP+3*ROW_H+8,W,38)) return OpenInfo;
    if (view==Display && hit(x,y,X,TOGGLE_Y,W,TOGGLE_H)) {
      toggleTracking=true;
      smoothToggle.input(true,x,y,now);
      return None;
    }

    if (hit(x,y,X,ROW_TOP,W,(view==System?3:4)*ROW_H)) {
      if (view==System) {
        switch ((y-ROW_TOP)/ROW_H) {
          case 0: draft.idleDim=(draft.idleDim+1)%4; break;
          case 1: draft.splashTime=(draft.splashTime+1)%3; break;
          case 2: draft.ledBrightness=(draft.ledBrightness+1)%4; break;
        }
      } else {
        switch ((y-ROW_TOP)/ROW_H) {
          case 0: draft.rotation ^= 1; break;
          case 1: draft.theme = (draft.theme+1)%4; break;
          case 2: draft.brightness = (draft.brightness+1)%4; break;
          case 3: draft.toastTime = (draft.toastTime+1)%3; break;
        }
      }
      titleOverride=nullptr;
      redrawBody();
      return Changed;
    }
    if (hit(x,y,X,BUTTON_Y,116,BUTTON_H)) {
      draft = DisplayPreferences();
      smoothToggle.setValue(draft.smoothGraph,now);
      titleOverride=nullptr;
      redrawBody();
      return Changed;
    }
    return None;
  }

  void continueTouch(bool down,int x,int y,uint32_t now) {
    if (!toggleTracking) return;
    smoothToggle.input(down,x,y,now);
    if (!down) {
      toggleTracking=false;
      draft.smoothGraph=smoothToggle.value();
    }
  }

  void update(uint32_t now) {
    if (opened && view==Display) smoothToggle.update(now);
  }

  void invalidateFooter() { footerDirty = true; }
  void drawFooter() {
    if (!opened || !footerDirty) return;
    d.fillRect(0,TOAST_TOP,SCREEN_W,SCREEN_H-TOAST_TOP,COL_BG);
    if (view==Info) {
      d.setTextDatum(MC_DATUM);
      d.setTextColor(COL_DIM,COL_BG);
      d.drawString("SD capacity snapshot - tap REFRESH",160,215,1);
      d.setTextDatum(TL_DATUM);
    } else {
      button(X,BUTTON_Y,116,BUTTON_H,"DEFAULTS",palette().panel);
      button(152,BUTTON_Y,160,BUTTON_H,view==Display?"SYSTEM SETTINGS":"DISPLAY SETTINGS",palette().panel);
    }
    footerDirty=false;
  }
};
