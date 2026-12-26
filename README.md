![Platform](https://img.shields.io/badge/Platform-ESP32-228B22?style=for-the-badge)
![Board](https://img.shields.io/badge/Board-ESP32--2432S028R-2E8B57?style=for-the-badge)
![Framework](https://img.shields.io/badge/Framework-Arduino-3CB371?style=for-the-badge)
![Detection](https://img.shields.io/badge/Detection-Deauth%20%2F%20Disassoc-B22222?style=for-the-badge)
![Display](https://img.shields.io/badge/Display-TFT_eSPI-32CD32?style=for-the-badge)
![Touch](https://img.shields.io/badge/Touch-Enabled-16A34A?style=for-the-badge)
![Logging](https://img.shields.io/badge/Logging-SD%20CSV-15803D?style=for-the-badge)
![Evil Twin](https://img.shields.io/badge/Evil%20Twin-Detection-B22222?style=for-the-badge)
![Version](https://img.shields.io/badge/Version-1.21--dev-228B22?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Working-22C55E?style=for-the-badge)

# 🔎 Deauth Sleuth v1.21 Development

> **Development branch:** v1.21 Home Assistant / USB Serial integration, synchronized with the v1.2.0 UI & System Customization release. Original detective artwork and dashboard are preserved. The [web flasher](https://atomnft.github.io/Deauth-Sleuth/flash0.html) installs the stable v1.2.0 builds, not this experimental serial/headless firmware. See the [changelog](CHANGELOG.md) and [known limitations](KNOWN_LIMITATIONS.md).

![Deauth Sleuth header](Images/header-image.png)

Deauth Sleuth is a touchscreen ESP32 Wi-Fi monitoring project for the **ESP32-2432S028R**. It watches nearby 802.11 traffic in promiscuous mode, highlights **deauthentication / disassociation activity**, monitors for possible **Evil Twin** behavior, and shows live status on the built-in TFT with custom graphics and touch controls. <br>
Source-build instructions and the web flasher are linked below.

# 🏗️ Project Images

These photos show the earlier dashboard and artwork; the v1.2.0 settings and information screens are not pictured.

<h3>UI Overview</h3>
<p align="center">
  <img src="Images/ui-overview.jpg" alt="UI overview" width="34%" />
  <img src="Images/boot.png" alt="LED Status" width="32%" />
</p>

<p align="center">
  <img src="Images/auto.jpg" alt="Auto State" width="30%" />
  <img src="Images/manu.jpg" alt="Manual State" width="30%" />
  <img src="Images/led.jpg" alt="LED Status" width="30%" />
</p>

# What it does

- Scans Wi-Fi traffic in **Auto Scan** or **Manual Scan**
- Detects **deauth** and **disassoc** management frames
- Shows live packet activity, channel, counters, and alert visuals
- Supports **touch control** for scan mode, channel, hop speed, and SD logging
- Logs detected deauth/disassoc events to **CSV on SD card**
- Passively monitors duplicate SSIDs for possible **Evil Twin** behavior
- Uses risk scoring based on security, BSSID/OUI, channel, RSSI, and when the duplicate first appeared
- Logs Evil Twin alerts to a separate **evil_twin_log.csv** file
- Uses custom image headers for normal scan, deauth alert, Evil Twin alert, capture, SD status, and splash screens
- Includes **RGB LED status feedback** for scan, alert, and SD write states (Green for scanning, Red for alerts, and Blue when logging.)
- Outputs structured **USB Serial JSON** for Home Assistant, Node-RED, and scripts
- Supports optional **watched SSID/BSSID matching** to distinguish protected-network activity from nearby Wi-Fi noise
- Sends periodic JSON **status/heartbeat** messages for availability monitoring
- Supports **Headless Mode** for display-free ESP32 monitoring nodes

## What's new in v1.2.0

Powered by [ATOMNFT ESP32 UI Kit v0.4.0](https://github.com/ATOMNFT/ESP32-UI-Kit/releases/tag/v0.4.0):

| Component | Integration |
| --- | --- |
| Scrolling Graph | Smooth activity index graph, with the classic renderer as fallback |
| Toast Notifications | Color-coded, queued alerts and status confirmations in the footer; tap to dismiss |
| Animated Toggle | Smooth graph preference in Display Settings |
| Radial Gauge | Read-only SD filesystem usage in Device Information |

### Display settings

Tap the gear icon in the dashboard header. Tap a value to cycle through its options.

- **Rotation:** Original or 180° landscape.
- **Theme:** Classic, Ocean, Amber, Forest. Decorative panel, border and graph colors change; the original art and alert color meanings do not.
- **Brightness:** 25%, 50%, 75%, 100%, with immediate preview.
- **Toast duration:** Configured default (2 seconds), 4 seconds or 6 seconds.
- **Smooth graph:** ON/OFF using the UI Kit's animated toggle.

### System settings

Tap **SYSTEM SETTINGS** at the bottom of Display Settings.

- **Idle dim timeout:** Never, 30, 60 or 120 seconds. Dims the backlight to 10% by default; the first touch wakes the display without activating a control. Monitoring continues, and settings and visible/queued toasts keep the display awake.
- **Splash duration:** Configured default (2.8 seconds), 1 or 5 seconds; takes effect at next boot.
- **RGB LED brightness:** 25%, 50%, 75% or 100%; existing LED colors and timing remain unchanged.

**SAVE** applies both pages and stores preferences in ESP32 Preferences/NVS. **CANCEL** discards drafts, including brightness preview. **DEFAULTS** restores the original display and system settings as an unsaved draft. Earlier development display preferences are preserved when upgrading. Theme previews in the settings page; rotation applies on SAVE. If a toast is active when saving a flip, dismiss the toast and tap SAVE again.

### Device information

Tap **DEVICE INFORMATION** in System Settings to view firmware and UI Kit versions, uptime, available heap and SD filesystem used/free/total capacity. The storage gauge changes color at 75% and 90% usage. Capacity is read on entry or **REFRESH** only; the page does not enumerate or modify files or remount the card. Unavailable capacity is shown as N/A. Uptime and heap update once per second.

The monitor continues running while these pages are open, and the original graph and counters are restored when returning to the dashboard. Notifications share their original footer strip and may temporarily cover the settings footer buttons.

### Configuration and verification

- The graph uses the original normalized activity index (0–100, not channel utilization), the existing sampling cadence and up to 120 visible samples. Set `GRAPH_USE_UI_KIT = false` for the classic graph.
- Set `TOAST_ENABLED = false` for the classic SD footer, and adjust `TOAST_HOLD_MS` or `TOAST_ANIMATION_MS` in `config.h`.
- Set `SETTINGS_ENABLED = false` to boot original display defaults without the settings gear. `SYSTEM_DIM_PERCENT` configures the dimmed backlight level.
- The graph and gauge include low-memory fallback renderers. The gauge's 8,320-byte nominal pixel buffer is allocated only on Device Information and released on BACK.
- The maintainer reported successful hardware tests for the graph, toasts, display and system settings, preference persistence and Device Information on December 26, 2026. The Arduino CI matrix builds both CYD display configurations using pinned dependencies. See [known limitations](KNOWN_LIMITATIONS.md) for the scope of verification.

## 👥 Evil Twin detection

The Evil Twin detector passively learns nearby access points, then watches for duplicate SSIDs with suspicious differences. A duplicate SSID by itself is not treated as an attack because mesh systems, extenders, and multi-AP networks commonly share one network name.

Possible warning factors include:

- Different security type
- Different BSSID vendor/OUI
- Different channel
- Large RSSI difference
- A new duplicate appearing after the learning period
- Multiple BSSIDs suddenly using the same SSID

The on-screen status cycles between **Learn**, **Clear**, **Sus**, and **HIGH**. Alert sensitivity can be set to **Low**, **Balanced**, or **High** in `config.h`.

## 🎛️ Hardware / software

- **Board:** ESP32-2432S028R
- **Framework:** Arduino
- **ESP32 core:** 2.0.10
- **Display library:** TFT_eSPI 2.5.43
- **UI library:** ATOMNFT ESP32 UI Kit v0.4.0
- **Board selection in Arduino IDE:** LOLIN D32
- **Touch input:** `TFT_eSPI getTouch()`

## 🖥️ Headless mode

v1.21 adds a **Headless Mode** for using Deauth Sleuth as an always-on ESP32 Wi-Fi security sensor without a display attached.

In `Deauth-Sleuth/config.h`, set:

```cpp
#define HEADLESS_MODE 1
```

When enabled, Deauth Sleuth skips initialization of the CYD TFT, touch interface, RGB LED, splash screen, and CYD SD-card hardware. Deauth/disassoc detection, Evil Twin detection, channel hopping, watched-network matching, and USB Serial JSON continue automatically after boot.

Headless SD support is disabled by default for generic ESP32 boards:

```cpp
#define HEADLESS_SD_ENABLED 0
```

Only enable `HEADLESS_SD_ENABLED` if an SD card is intentionally wired to the configured SD pins.

The normal CYD touchscreen build remains the default with `HEADLESS_MODE 0`.

> **Development note:** v1.21 headless mode is intended for ESP32 boards with compatible Wi-Fi/promiscuous-mode support, but generic-board compatibility still needs hardware testing before being considered fully supported.

## 🏠 USB Serial / Home Assistant integration

The v1.21 development branch adds a machine-readable USB Serial interface while keeping the TFT interface and SD logging intact.

Deauth Sleuth emits **one JSON object per line** at `115200` baud. Supported event types are:

- `boot`
- `status`
- `deauth`
- `disassoc`
- `evil_twin`

The JSON schema includes a `protocol` field so future integrations can detect breaking protocol changes.

See [Home Assistant Serial Integration](docs/HOME_ASSISTANT_SERIAL.md) for configuration, event examples, and Node-RED guidance.

## 🎨🖌️ UI controls

- **State box:** toggle **Auto Scan / Manual Scan**
- **CH area:** step channel in **Manual Scan**
- **Hop area:** cycle hop presets in **Auto Scan**
- **Bottom SD button / header SD icon:** toggle SD logging on or off
- **Header gear:** open Display Settings
- **Footer toast:** tap a fully visible toast to dismiss it without changing logging

Touch coordinates are corrected for both supported landscape orientations.

## 🗄️ SD logging

When SD logging is enabled, detected deauth and disassoc events are written to `deauth_log.csv`. Evil Twin alerts are written separately to `evil_twin_log.csv`.

Current CSV fields:

- `millis`
- `channel`
- `type`
- `frame_subtype_hex`
- `rssi`
- `reason_code`
- `source_mac`
- `dest_mac`
- `bssid`

Example header:

```csv
millis,channel,type,frame_subtype_hex,rssi,reason_code,source_mac,dest_mac,bssid
```

This makes it easier to review captured events later in a spreadsheet or log viewer.

Evil Twin CSV fields include:

- `millis`
- `ssid`
- `risk_score`
- `state`
- `reasons`
- `known_bssid`
- `suspect_bssid`
- `known_channel`
- `suspect_channel`
- `known_rssi`
- `suspect_rssi`
- `known_security`
- `suspect_security`

Example Evil Twin header:

```csv
millis,ssid,risk_score,state,reasons,known_bssid,suspect_bssid,known_channel,suspect_channel,known_rssi,suspect_rssi,known_security,suspect_security
```

## ⚡️ Flashing in Arduino IDE

To flash this project in Arduino IDE, open the sketch and select **LOLIN D32** as the board.
Although the hardware target is the **ESP32-2432S028R (Cheap Yellow Display / CYD)**, this board option is used for compiling and uploading in Arduino IDE.

Use ESP32 Arduino core **2.0.10**, **TFT_eSPI 2.5.43**, and [**ATOMNFT ESP32 UI Kit v0.4.0**](https://github.com/ATOMNFT/ESP32-UI-Kit/releases/tag/v0.4.0). Install the UI Kit ZIP using **Sketch → Include Library → Add .ZIP Library**. Use the matching supplied TFT_eSPI setup: `User_Setup_CYD.h` for ILI9341 or `User_Setup_CYD2USB.h` for ST7789. User-adjustable hardware and default UI settings remain in `config.h`. v1.21 also adds USB Serial controls, heartbeat timing, auto-start monitoring, and watched-network lists.

Once the board and port are selected, compile and upload normally.

## Web Flasher (v1.2.0)

Choose **CYD Micro-USB (ILI9341)** or **CYD2USB (ST7789)** to install the matching v1.2.0 build. Both merged images passed binary integrity checks and maintainer-reported physical flash tests. <br>
<a href="https://atomnft.github.io/Deauth-Sleuth/flash0.html" target="_blank" rel="noopener noreferrer">
  <img src="Images/flash-button.png" alt="Flash Now" width="420" height="140">
</a>