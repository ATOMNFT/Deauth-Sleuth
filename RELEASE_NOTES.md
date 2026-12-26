# v1.2.0 — UI & System Customization

Deauth Sleuth now uses the ATOMNFT ESP32 UI Kit v0.4.0 with a more customizable interface while retaining the original detective artwork, splash and dashboard identity.

### What's new
- Smooth scrolling activity graph and footer toast notifications.
- Dedicated display settings: rotation, four themes, brightness, toast duration and animated graph toggle.
- System settings: idle dimming, wake-on-touch, configurable splash duration and RGB LED brightness.
- Device Information with uptime, free heap, SD capacity and radial storage gauge.
- Persistent preferences, low-memory rendering fallbacks and support for the existing CYD display configurations.

Maintainer-reported hardware tests for the new features passed. See [CHANGELOG.md](CHANGELOG.md) and [KNOWN_LIMITATIONS.md](KNOWN_LIMITATIONS.md).

**Distribution:** The web flasher includes maintainer-built v1.2.0 merged images for CYD (ILI9341) and CYD2USB (ST7789). Binary integrity has been verified; physical web-flash validation of the merged images is not yet reported. Source builds use the pinned dependencies in the README.
