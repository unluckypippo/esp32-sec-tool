# esp32-sec-tool

An **ESP32**-based Wi-Fi security sensor that monitors 2.4 GHz 802.11 traffic, detects *deauthentication* attacks, and demonstrates their effectiveness against networks with and without Protected Management Frames (802.11w).
It closes the **vulnerability → exploit → mitigation** loop on a historic 802.11 flaw (legacy management frames are not
authenticated), using hardware ESP32

---

## ⚠️ Ethical and legal notice

The **active** part of this project transmits deauthentication frames, which constitute a denial-of-service attack.
- Use **only** on networks and devices you own or are explicitly authorized to test, in a controlled (ideally shielded) environment.
- The test module is constrained by a **BSSID allowlist** in the code: it transmits only toward explicitly authorized access points.
- Passive capture analyzes headers and metadata only; MAC addresses are anonymized and communication contents are never recorded.
Sending deauth frames against third-party networks may constitute a criminal offense. 
---

## Architecture

A single shared radio and three application modules coordinated by a state machine (`scan → monitor → test`): capture (RX) and test (TX) never happen at the same
instant.

| Component     | Role                                                               |
|---------------|--------------------------------------------------------------------|
| `common`      | Shared types, macros and constants (e.g. `pkt_t`, Frame Control macros) |
| `sniffer`     | Passive capture in promiscuous mode, 802.11 parsing, PCAP export   |
| `detector`    | Defensive detection of deauth bursts + PMF status (802.11w)        |
| `test`        | Controlled active deauth test (allowlist, duration/burst limits)   |
| `webService`  | Optional web UI for the demo (AP list, alarms, controls)           |

---

## Requirements

- **ESP-IDF v5.x** with the `xtensa-esp32-elf` toolchain
- An **ESP32** board (WROOM-32 or -S3)
---

## Build and flash

```bash
# 1. Set up the ESP-IDF environment (once per shell session)
. $HOME/esp/esp-idf/export.sh        # adjust the path to your installation

# 2. Set the target (once per project)
idf.py set-target esp32

# 3. Build
idf.py build

# 4. Flash and open the serial monitor (replace with the port)
idf.py -p /dev/ttyPORT flash monitor   # Linux
```
---

## Project structure

```
esp32-sec-tool/
├── CMakeLists.txt          # project CMakeLists
├── sdkconfig.defaults      # reproducible build settings
├── main/
│   ├── CMakeLists.txt
│   └── main.c              # app_main(): starts the modules
└── components/
    ├── common/             # shared types/macros (base, no dependencies)
    ├── sniffer/            # passive capture
    ├── detector/           # deauth detection + PMF
    ├── test/               # active test (with safety interlock)
    └── webService/         # web UI
```

---