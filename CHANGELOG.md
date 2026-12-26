# Changelog

## v1.2.0 — UI & System Customization (2026-12-26)

### Added
- Integrated ATOMNFT ESP32 UI Kit v0.4.0: Scrolling Graph, Toast Notifications, Animated Toggle and Radial Gauge.
- Dedicated Display Settings with two landscape orientations, four themes, backlight presets, toast duration and smooth graph preference.
- System Settings with idle backlight dimming, wake-only first touch, splash duration and RGB LED brightness.
- Device Information with firmware/UI Kit versions, uptime, free heap and read-only SD capacity with a radial gauge.
- Versioned persistent display/system preferences, backward-compatible with the earlier development display preferences.
- Arduino compilation checks for CYD (ILI9341) and CYD2USB (ST7789) using pinned library and core versions.

### Changed
- Replaced the experimental development navigation menu with direct, touchscreen settings pages.
- Restored the dashboard cleanly when leaving settings and gave active toasts exclusive ownership of the shared footer.
- Added classic/direct renderer fallbacks and released the gauge band buffer when leaving Device Information.
- Finalized the v1.2.0 source version label and corrected the startup message spelling.
- Original detective and splash artwork, existing monitor behavior, alert color meanings, and CSV formats retained.

### Verification
- Maintainer-reported CYD hardware validation: graph, toast, settings, both landscape orientations, persistence, idle dimming, LED brightness, splash timing and device information passed during development.
- Host regressions exercised preference encodings and migration, touch mapping, idle/wake logic, gauge fallback and UI drawing boundaries.
- Both CYD display configurations passed the development Arduino compilation matrix; final source compilation is checked by GitHub Actions.

### Distribution
- Included maintainer-built v1.2.0 merged firmware images for CYD (ILI9341) and CYD2USB (ST7789), with verified byte integrity.
- Updated the web flasher and manifests to select the matching v1.2.0 image.
- Maintainer-reported physical flash tests passed for both merged firmware images.
- See [known limitations](KNOWN_LIMITATIONS.md).

## v1.1

Previous source and bundled web-flasher baseline, including the original detective artwork, touchscreen dashboard, SD logging and LED feedback.
