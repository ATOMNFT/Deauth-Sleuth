# Known limitations — v1.2.0

## Hardware and builds
- The target is the ESP32-2432S028R family. Both ILI9341 CYD and ST7789 CYD2USB configurations are compiled by CI with Arduino ESP32 core 2.0.10, TFT_eSPI 2.5.43 and ATOMNFT ESP32 UI Kit v0.4.0. Other boards, core/library versions and touch wiring are not validated here.
- Hardware results are maintainer-reported. Successful compilation does not by itself prove hardware behavior on every board variant.
- Rotation is limited to the original and 180-degree landscape orientations. Portrait layouts and other touch calibrations are not supported by these settings.
- The bundled v1.2.0 merged images have passed binary integrity checks. Physical web-flash validation of the merged images is not yet reported. Select the build matching your display controller.

## Display and resources
- The graph shows a normalized activity index, not throughput or channel utilization.
- Low-memory fallback is intentional: the classic graph can replace the scrolling graph, and the storage gauge can render directly instead of using its band sprite. Direct gauge rendering may exhibit minor flicker.
- Nominal sprite pixel storage is 13,728 bytes for the graph and 8,320 bytes for the device information gauge, plus library overhead. Available heap can vary at runtime.
- Toasts share the original footer with SD and settings controls. An active toast temporarily covers those buttons; dismiss it or wait until it finishes. A rotation change requires the footer to be clear before SAVE.
- Toasts are queued with bounded capacity and repeated-alert display cooldowns. A notification is not a complete event history.
- Idle dimming is backlight-only, not deep sleep or a power-off mode. The monitor continues running.

## Preferences and device information
- Preferences survive normal reboot, but erasing NVS or flashing with a full-chip erase may restore defaults. DEFAULTS requires SAVE to persist; CANCEL discards unsaved changes.
- The LED and splash duration choices are display preferences, not changes to alert logic. Splash duration applies at the next boot.
- Device Information shows a storage snapshot on entry or REFRESH. SD filesystem capacity queries can take time, especially on a large card. A failed or unavailable capacity query displays N/A. It does not rescan or remount the card automatically.
- Uptime and heap are informational readings, not a guarantee of future free memory. Prior source photos do not show the new settings screens.

## Monitoring scope
- This project is a passive monitoring aid. Alerts are indicators rather than proof of an attack, and the display does not block or prevent interference.
- Use on networks you are authorized to monitor and handle logged information responsibly.
