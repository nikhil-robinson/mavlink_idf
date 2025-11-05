# mavlink_idf

## Overview

`mavlink_idf` is a library component for integrating MAVLink protocol support into ESP-IDF (Espressif IoT Development Framework) projects. MAVLink is a lightweight messaging protocol for communicating with drones and unmanned vehicles. This repository provides MAVLink headers, message definitions, and helpers for use in embedded applications.

## Features
- MAVLink protocol support for ESP-IDF
- Includes message definitions for popular MAVLink dialects (e.g., ardupilotmega, common, minimal, etc.)
- Helper functions for checksum, conversions, and SHA256
- Modular structure for easy integration and maintenance

## Directory Structure
```
├── CMakeLists.txt           # Build configuration for ESP-IDF
├── idf_component.yml        # ESP-IDF component manifest
├── Kconfig                  # ESP-IDF configuration options
├── LICENSE                  # License information
├── README.md                # Project overview
├── mavlink.h                # Main MAVLink header
├── mavlink/                 # MAVLink core headers and dialects
│   ├── checksum.h
│   ├── mavlink_conversions.h
│   ├── mavlink_get_info.h

# mavlink_idf

## Overview

`mavlink_idf` is an ESP-IDF component that brings MAVLink protocol support to ESP32 projects.
It packages generated MAVLink headers (many dialects), helper APIs for message packing/parsing,
and small runtime tweaks to make MAVLink easy to use inside ESP-IDF apps.

This component is intended for on-device MAVLink endpoints (UART, UDP, etc.) and is lightweight
enough to run on resource constrained ESP32 devices.

## Highlights

- Multiple MAVLink dialects supported via `menuconfig` (e.g. `ardupilotmega`, `common`, `minimal`, `all`, ...)
- Drop-in ESP-IDF component (uses `idf_component_register` and `idf_component.yml`)
- Helpers for packing, parsing, checksum and SHA256 (from upstream MAVLink generated sources)
- Example project: `examples/simple_heartbeat` demonstrates parsing and sending MAVLink HEARTBEAT over UDP

## Quickstart (Integrate into an ESP-IDF project)

1. Copy or add this repo as an ESP-IDF component. Common patterns:

   - Add as a local component:

     mkdir -p <your_project>/components
     git clone https://github.com/nikhil-robinson/mavlink_idf.git <your_project>/components/mavlink_idf

   - Or reference via `idf_component.yml` in workspace components.

2. Select the MAVLink dialect you want with `idf.py menuconfig` -> MAVLink Protocol Selection (see `Kconfig`).

3. Include the top-level header in your code:

   #include "mavlink.h"

   The component's CMake registers `mavlink.h` and adds the chosen dialect include directory, so
   including `mavlink.h` is enough — it forwards to the selected dialect's generated headers.

4. Build with the normal ESP-IDF workflow:

   idf.py set-target esp32
   idf.py menuconfig     # choose MAVLink dialect and example config
   idf.py build
   idf.py flash

## Example: `examples/simple_heartbeat`

This example demonstrates a minimal UDP-based MAVLink endpoint that:

- Listens for incoming MAVLink packets on UDP port (default 3333)
- Parses incoming messages and prints received HEARTBEAT details
- Periodically sends a HEARTBEAT back to the sender

Key files:

- `examples/simple_heartbeat/main/main.c` — main application, UDP server, MAVLink parsing and heartbeat handler
- `examples/simple_heartbeat/main/wifi_manager.c/h` — simple WiFi AP manager used by the example
- `examples/simple_heartbeat/CMakeLists.txt` and inner `main/CMakeLists.txt` — build glue

What the example does (short):

- The UDP server binds to CONFIG_EXAMPLE_PORT (default 3333).
- When packets arrive, the example feeds each byte into `mavlink_parse_char()`.
- On receiving a `MAVLINK_MSG_ID_HEARTBEAT`, it decodes and prints the autopilot type.
- Once a client address is known, the example sends a periodic heartbeat using
  `mavlink_msg_heartbeat_pack_chan()` and `mavlink_msg_to_send_buffer()`.

Snippet (from the example) — pack and send a heartbeat:

```c
mavlink_message_t message;
const uint8_t system_id = 42;
const uint8_t base_mode = 0;
const uint8_t custom_mode = 0;

mavlink_msg_heartbeat_pack_chan(system_id, MAV_COMP_ID_PERIPHERAL, MAVLINK_COMM_0, &message,
    MAV_TYPE_GENERIC, MAV_AUTOPILOT_GENERIC, base_mode, custom_mode, MAV_STATE_STANDBY);

uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
int send_len = mavlink_msg_to_send_buffer(buffer, &message);
sendto(sock, buffer, send_len, 0, (struct sockaddr *)&source_addr, sizeof(source_addr));
```

## Try it — build, run and send a heartbeat

The `examples/simple_heartbeat` example is the quickest way to try `mavlink_idf` on hardware.

Prerequisites
- ESP-IDF toolchain set up and `idf.py` available in your shell (follow ESP-IDF docs for installation).
- An ESP32 board or compatible target.

Build & flash

1. Open the example directory and configure the build:

```bash
cd examples/simple_heartbeat
idf.py set-target esp32
idf.py menuconfig
```

2. In `menuconfig`:
   - Select the MAVLink dialect you want in "MAVLink Protocol Selection" (this selects which generated headers are used).
   - Open "Example Configuration" to change `CONFIG_EXAMPLE_PORT`, `CONFIG_EXAMPLE_WIFI_SSID`, `CONFIG_EXAMPLE_WIFI_PASSWORD`, and other WiFi options.

3. Build and flash the firmware:

```bash
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

Replace `/dev/ttyUSB0` with your serial device. `idf.py monitor` will show the example logs.

What the example does when running
- Starts a WiFi Access Point using `CONFIG_EXAMPLE_WIFI_SSID` (default "MAVLINK"). The AP IP on ESP-IDF default network stack is usually 192.168.4.1.
- Listens for UDP packets on `CONFIG_EXAMPLE_PORT` (default 3333).
- Parses incoming bytes using `mavlink_parse_char()` and logs any HEARTBEAT messages.
- When a sender address is known, the example sends a periodic HEARTBEAT back to that sender.

Send a test HEARTBEAT from a computer (recommended: PyMAVLink)

Install PyMAVLink (on your PC):

```bash
python3 -m pip install pymavlink
```

Use this minimal Python script to send a heartbeat to the device (replace the IP and port if you changed them):

```python
#!/usr/bin/env python3
from pymavlink import mavutil

# device_ip: the ESP32 AP IP or the device IP on the local network
device_ip = '192.168.4.1'
device_port = 3333

# Create an outbound UDP connection to the device
m = mavutil.mavlink_connection(f'udpout:{device_ip}:{device_port}')

# Give the socket a short moment to establish
import time
time.sleep(0.1)

# Send a heartbeat: type, autopilot, base_mode, custom_mode, system_status
m.mav.heartbeat_send(mavutil.mavlink.MAV_TYPE_GENERIC,
                     mavutil.mavlink.MAV_AUTOPILOT_GENERIC,
                     0, 0, mavutil.mavlink.MAV_STATE_ACTIVE)

print('Heartbeat sent')

```

Run the script while `idf.py monitor` is running — you should see the example log that it received a heartbeat and the example will respond periodically.

Quick sanity checks
- If you don't see the device in logs: ensure the board is flashed and the serial monitor is connected.
- If the example never logs incoming packets, verify your PC can reach the device IP (when connected to the device WiFi AP the device IP is typically 192.168.4.1). You can test network reachability with ping or netcat.

CI/automated builds
- The example includes `sdkconfig.ci` which configures a minimal set of options suitable for CI builds. Use it with ESP-IDF's `--config` options or copy its content into your `sdkconfig` when running headless builds.

Further experimentation
- Replace the UDP transport with a UART-based transport: feed bytes from the serial port into `mavlink_parse_char()` and write `mavlink_msg_to_send_buffer()` output to the serial UART.
- Add more MAVLink message handlers (the example currently handles `HEARTBEAT`) to test other message types.

## Configuration

- `Kconfig` provides a choice menu named "MAVLink Protocol Selection". Pick one dialect.

- Example-specific configuration is in `examples/simple_heartbeat/main/Kconfig.projbuild`:
  - `CONFIG_EXAMPLE_PORT` (default 3333)
  - `CONFIG_EXAMPLE_WIFI_SSID` / `CONFIG_EXAMPLE_WIFI_PASSWORD`
  - `CONFIG_EXAMPLE_WIFI_CHANNEL`, `CONFIG_EXAMPLE_MAX_CLIENTS`

## Component behavior and build details

- The top-level `CMakeLists.txt` contains logic that maps each `CONFIG_MAVLINK_*` option to the
  corresponding generated MAVLink include directory (for example `mavlink/ardupilotmega`). The chosen
  directory is appended to `INCLUDE_DIRS` in `idf_component_register`, while the component itself
  exposes `mavlink.h` as the public header.

- The component reduces RAM usage by setting `MAVLINK_COMM_NUM_BUFFERS` to 1 in `mavlink.h`.

## Supported MAVLink dialects

This component includes many dialects. Select one at build time via `menuconfig`.
Examples include: `ardupilotmega`, `common`, `minimal`, `all`, `ASLUAV`, `AVSSUAS`, `cubepilot`, `paparazzi`, `storm32`, and more.

## Best practices and notes

- Choose the smallest dialect that contains the messages you need to save flash/RAM.
- If you only need parsing and packing convenience functions, include `mavlink.h` and call `mavlink_parse_char()` and `mavlink_msg_to_send_buffer()`.
- For transport layer integration (UART/UDP/TCP), feed bytes into `mavlink_parse_char()` and use `mavlink_msg_to_send_buffer()` to format outgoing packets.
- If you need to extend or customize helper functions, the project supports `MAVLINK_SEPARATE_HELPERS` to provide alternate implementations.

## Contributing

PRs and issues are welcome. Small improvements that help on-device usage are especially useful:

- Add examples (UART, serial bridge, telemetry logging)
- Tests for sample messages or parsing edge cases
- CI to validate example builds

Before submitting a PR:

1. Follow the repository coding style (C-style consistent with ESP-IDF)
2. Run `idf.py build` for any example you change

## License

See the `LICENSE` file in this repository for licensing details.

## References

- MAVLink: https://mavlink.io/en/
- ESP-IDF: https://docs.espressif.com/projects/esp-idf/en/latest/
