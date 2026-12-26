![Platform](https://img.shields.io/badge/Platform-ESP32-228B22?style=for-the-badge)
![Board](https://img.shields.io/badge/Board-ESP32--2432S028R-2E8B57?style=for-the-badge)
![Framework](https://img.shields.io/badge/Framework-Arduino-3CB371?style=for-the-badge)
![Detection](https://img.shields.io/badge/Detection-Deauth%20%2F%20Disassoc-B22222?style=for-the-badge)
![Display](https://img.shields.io/badge/Display-TFT_eSPI-32CD32?style=for-the-badge)
![Touch](https://img.shields.io/badge/Touch-Enabled-16A34A?style=for-the-badge)
![Logging](https://img.shields.io/badge/Logging-SD%20CSV-15803D?style=for-the-badge)
![Evil Twin](https://img.shields.io/badge/Evil%20Twin-Detection-B22222?style=for-the-badge)
![Version](https://img.shields.io/badge/Version-1.1-228B22?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Working-22C55E?style=for-the-badge)

# 🔎 Deauth Sleuth v1.1

> **Development branch (v1.2.0-dev):** The UI Kit integrations add the smooth Scrolling Graph, footer Toast Notifications, an Animated Toggle in the Display Settings page, and a Radial Gauge in Device Information while preserving the original detective artwork, LED states, scan controls, detector behavior, and CSV formats. The stable v1.1 web flasher binaries have not changed.
>
> Install [ATOMNFT ESP32 UI Kit v0.4.0](https://github.com/ATOMNFT/ESP32-UI-Kit/releases/tag/v0.4.0) via Arduino IDE **Sketch → Include Library → Add .ZIP Library** before compiling this branch. Keep the existing ESP32 core 2.0.10, LOLIN D32 board, and the matching CYD TFT_eSPI setup. The graph and toast integrations passed maintainer-reported CYD hardware testing on December 26, 2026. The previous navigation menu also passed hardware tests but was replaced by the maintainer's preferred dedicated display settings screen; the updated Display Settings screen passed maintainer-reported hardware testing. System settings and Device Information hardware validation are pending.
>
> The graph uses the original normalized activity index (0–100, not channel utilization), existing 180 ms sampling cadence, and up to 120 visible samples. The 176 × 78 RGB332 sprite uses approximately 13,728 pixel bytes plus allocation overhead. It automatically falls back to the original bar graph if allocation fails; set `GRAPH_USE_UI_KIT = false` in `config.h` to select the classic graph manually. Serial Monitor at 115200 reports the selected renderer, free heap, and largest allocation block.
>
> **Footer toasts:** The original SD button is temporarily replaced by a sliding notification; tap a fully visible toast to dismiss it. The header SD icon is also a logging toggle, including while a toast occupies the footer. On the live monitor, the artwork, graph, and counters remain visible. Scan-mode/channel/hop changes, SD status and logging confirmations, and existing monitoring alerts can display color-coded toasts. Repeated alert toasts are limited independently without changing detection or logging. No toast is queued for every packet or SD write. Set `TOAST_ENABLED = false` in `config.h` to keep the classic footer; `TOAST_HOLD_MS` and `TOAST_ANIMATION_MS` set timing.
>
> **Toast hardware test:** Confirm slide-in, automatic exit, tap-to-dismiss, footer restoration, queued messages, header SD icon and original SD button, normal artwork/graph/counter rendering, and SD-not-ready status. Confirm that dismissing a toast never toggles logging and that repeated alerts do not flood the display. Test with toasts disabled as well.
>
> **Display settings:** Tap the gear in the original dashboard header. The dedicated touchscreen page uses direct value buttons and the UI Kit's Animated Toggle; the former navigation menu has been removed. Choose the original or 180° landscape orientation, Classic/Ocean/Amber/Forest theme, 25/50/75/100% backlight, default/4s/6s toast duration, and smooth graph scrolling on/off. Theme colors change decorative panels, borders and graph trace; semantic alert colors, detective artwork, splash art and SD feedback remain unchanged. Brightness previews immediately and theme previews on the settings page. Rotation and other preferences apply to the dashboard on SAVE; CANCEL discards them (including brightness). DEFAULTS restores the original display settings as an unsaved draft. Preferences are stored as one validated value in ESP32 Preferences/NVS only on SAVE, not per tap. If saving a rotation change while a toast is active, dismiss the toast and tap SAVE again to preserve the notification. The original monitor keeps running and graph samples continue accumulating while settings are open; toast notifications remain available in the shared footer and temporarily cover DEFAULTS. The settings page is display-only, with no changes to monitoring or logging.
>
> **System settings and Device Information:** From the gear's Display Settings page, tap SYSTEM SETTINGS below the controls. Choose idle dim timeout (Never/30/60/120 seconds), boot splash duration (configured default/1s/5s), and RGB LED intensity (25/50/75/100%, existing alert colors and timing retained). Default behavior is unchanged. SAVE persists both display and system choices in the same versioned Preferences key; older display settings are decoded and preserved, CANCEL discards drafts, DEFAULTS resets both pages as an unsaved draft. Idle dim changes only the backlight (10% by default, configurable via `SYSTEM_DIM_PERCENT`), keeps the monitor running, and the first touch wakes without activating a control. Settings and visible/queued toasts keep the screen awake. Splash duration applies on next boot; LED intensity applies on SAVE.
>
> Tap DEVICE INFORMATION for firmware and UI Kit versions, uptime, available heap, and SD filesystem used/free/total capacity with the UI Kit radial gauge. Storage is queried on entry or REFRESH only (no file enumeration, modification, or remount); unavailable capacity shows N/A. Uptime and heap refresh once per second. Gauge thresholds indicate 75% and 90% storage usage. Its 104 × 40 RGB565 band uses 8,320 pixel bytes plus allocation overhead, is allocated only on the information page, and is released on BACK, with direct-render fallback if allocation fails. All previous display controls, artwork and monitoring behavior remain unchanged.
>
> **System hardware test:** Verify both settings pages retain drafts across page switches and BACK from information. Verify old display preferences survive uploading this build. Test idle dim and wake-only touch, notification wake, splash duration after reboot, and RGB intensity without changing colors. Check INFO with and without a mounted card, compare used/free/total to the card's filesystem capacity, try REFRESH, and confirm gauge animation and return without stale pixels. Verify settings SAVE/CANCEL/DEFAULTS and power-cycle persistence.
>
> **Settings hardware test:** Test each rotation and all touchscreen controls after rotation; verify that the splash, original artwork, graph and footer are correctly oriented. Test each theme, brightness, smooth scrolling, toast timing, SAVE persistence after power cycling, CANCEL and DEFAULTS. Confirm that opening settings does not trigger the dashboard controls and that returning restores the graph and counters without stale pixels. Test toast dismissal while settings are open and saving a flip while a toast is pending. If necessary, set `SETTINGS_ENABLED = false` in `config.h` to boot the original display defaults without the settings gear.
>
> **Graph hardware test:** Confirm the splash and detective artwork, touch controls, RGB LED and SD behavior are unchanged; watch the scrolling graph for several minutes; verify the counters remain responsive; confirm that the classic graph still works with the option disabled, then restore the option. Check both CYD display variants if available.

![Deauth Sleuth header](Images/header-image.png)

Deauth Sleuth is a touchscreen ESP32 Wi-Fi monitoring project for the **ESP32-2432S028R**. It watches nearby 802.11 traffic in promiscuous mode, highlights **deauthentication / disassociation activity**, monitors for possible **Evil Twin** behavior, and shows live status on the built-in TFT with custom graphics and touch controls. <br>
Flashing instructions & web flasher tool below.

# 🏗️ Project Images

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
- **Display library:** TFT_eSPI
- **Touch input:** `TFT_eSPI getTouch()`

## 🎨🖌️ UI controls

- **State box:** toggle **Auto Scan / Manual Scan**
- **CH area:** step channel in **Manual Scan**
- **Hop area:** cycle hop presets in **Auto Scan**
- **Bottom SD button:** toggle SD logging on or off

Touch on this setup uses a mirrored X correction:
- `tx = (SCREEN_W - 1) - rawTx;`
- Y stays normal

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

This project also relies on **TFT_eSPI**, so your display configuration must match the CYD hardware. A compatible **User_Setup** file has been included in the repo if needed. User-adjustable hardware, UI, scanner, logging, and sensitivity settings are stored in `config.h`.

Once the board and port are selected, compile and upload normally.

## Flashing with the Web Tool

To flash with the online tool, just visit the link below. <br>
<a href="https://atomnft.github.io/Deauth-Sleuth/flash0.html" target="_blank" rel="noopener noreferrer">
  <img src="Images/flash-button.png" alt="Flash Now" width="420" height="140">
</a>