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
│   ├── mavlink_helpers.h
│   ├── mavlink_sha256.h
│   ├── mavlink_types.h
│   ├── protocol.h
│   ├── all/                 # All messages dialect
│   ├── ardupilotmega/       # ArduPilotMega dialect
│   ├── common/              # Common dialect
│   ├── minimal/             # Minimal dialect
│   └── ...                  # Other dialects and message sets
```

## Getting Started

### Prerequisites
- ESP-IDF (v4.x or later recommended)
- CMake

### Integration Steps
1. Clone this repository into your ESP-IDF project's `components` directory:
   ```sh
   git clone https://github.com/nikhil-robinson/mavlink_idf.git components/mavlink_idf
   ```
2. Add `mavlink_idf` as a dependency in your project's CMakeLists.txt:
   ```cmake
   set(EXTRA_COMPONENT_DIRS components/mavlink_idf)
   ```
3. Include MAVLink headers in your source files:
   ```c
   #include "mavlink_idf/mavlink.h"
   #include "mavlink_idf/mavlink/mavlink_helpers.h"
   ```
4. Configure your project using `menuconfig` if needed (see `Kconfig`).
5. Build your project:
   ```sh
   idf.py build
   ```

## Usage Example

```c
#include "mavlink_idf/mavlink.h"

void send_heartbeat(mavlink_channel_t chan) {
    mavlink_message_t msg;
    mavlink_msg_heartbeat_pack(
        system_id, component_id, &msg,
        MAV_TYPE_QUADROTOR, MAV_AUTOPILOT_ARDUPILOTMEGA,
        MAV_MODE_MANUAL_ARMED, 0, MAV_STATE_ACTIVE
    );
    uint8_t buf[MAVLINK_MAX_PACKET_LEN];
    uint16_t len = mavlink_msg_to_send_buffer(buf, &msg);
    // send buf over UART/SPI/etc.
}
```

## MAVLink Dialects Supported
- `ardupilotmega` - ArduPilot Mega
- `common` - Common MAVLink messages
- `minimal` - Minimal set
- `all` - All messages
- Additional dialects: ASLUAV, AVSSUAS, cubepilot, paparazzi, storm32, etc.

## Key Files
- `mavlink.h`: Main entry point for MAVLink protocol
- `mavlink_helpers.h`: Utility functions for encoding/decoding
- `protocol.h`: MAVLink protocol definitions
- `checksum.h`: Checksum calculation helpers
- `mavlink_types.h`: Type definitions

## Configuration
- `Kconfig`: ESP-IDF configuration options for enabling/disabling features
- `idf_component.yml`: Component manifest for ESP-IDF integration

## License
See `LICENSE` for details.

## Contributing
Pull requests and issues are welcome! Please follow standard C style and ESP-IDF component guidelines.

## References
- [MAVLink Protocol Documentation](https://mavlink.io/en/)
- [ESP-IDF Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/)
