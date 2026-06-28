# HyperUI Framework

A lightweight UI component framework for embedded Linux displays.

## Overview
HyperUI provides hardware-accelerated rendering for small-form-factor touch displays used in IoT, automotive HMI, and industrial control panels.

## Components
- **hrender** — Hardware-accelerated frame buffer compositor
- **hinput** — Multi-touch input driver abstraction
- **hwidget** — Widget toolkit (buttons, sliders, gauges, charts)
- **hnet** — Network telemetry and OTA update client

## Building
```bash
./build.sh --target=armv7l
```

## Dependencies
- libdrm >= 2.4
- libinput >= 1.19
- libjson-c >= 0.15

## License
Proprietary — HyperView Technologies Inc.
