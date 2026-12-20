# ESP32-CAM Wi-Fi Recon Scanner

**Project Type:** Wireless Networking / Cybersecurity Lab  
**Hardware:** AI Thinker ESP32-CAM  
**Course:** CSN 150 — Bronx Community College  
**Result:** Successfully detected and classified nearby Wi-Fi networks (December 19, 2026)

## Overview

I built this project as an extension of my earlier [ESP32-CAM Wi-Fi Scanner](https://github.com/Yonyodev/ESP32CAM-WiFi-Scanner) lab. The original scanner displayed basic information about nearby Wi-Fi networks. For this final project, I wanted to go a step further by classifying the security protocols, rating the signal strength, and putting the scan results into a summary.

The ESP32-CAM prints the results in Arduino Serial Monitor and starts another scan after a 30-second wait. It does not need to connect to any of the detected networks.

<img src="evidence/photos/ESP32CAM_Hardware.jpg" alt="AI Thinker ESP32-CAM hardware connected through USB" width="420">

*Figure 1. The same ESP32-CAM hardware used in my previous labs.*

## Objectives

- Detect nearby Wi-Fi access points and display their SSID, BSSID, RSSI, channel and security mode.
- Categorize the detected security protocols.
- Classify the signal strength as Strong, Medium or Weak.
- Count the access points detected on each channel and identify the most common channel.
- Generate a summary after every scan and repeat the process automatically.

## Hardware and tools

| Component | Configuration |
|---|---|
| Development board | AI Thinker ESP32-CAM |
| Wi-Fi band | 2.4 GHz |
| Programming interface | USB-to-serial adapter |
| Development environment | Arduino IDE with Espressif ESP32 board support |
| Language / framework | Arduino-style C++ |
| Wi-Fi library | `WiFi.h` |
| Serial Monitor | 115200 baud |

## Setup

1. Connect the ESP32-CAM to the computer through its USB-to-serial interface.
2. In Arduino IDE, select **AI Thinker ESP32-CAM** and the appropriate serial port. Install the Espressif ESP32 board package if it is not already installed.
3. Open [WiFiScan_CyberSecurityType.ino](sketches/WiFiScan_CyberSecurityType/WiFiScan_CyberSecurityType.ino).
4. Compile and upload the sketch. No Wi-Fi credentials are needed.
5. Open Serial Monitor at **115200 baud**. If the startup messages were missed, reset the board with Serial Monitor open.
6. The scanner displays the detected networks, prints a security summary, waits 30 seconds and starts another scan.

![Arduino IDE displaying Wi-Fi scanner code](evidence/screenshots/Arduino_IDE_Sketch.png)

*Figure 2. The sketch calls the Wi-Fi scan function and initializes the counters for the summary.*

## How the scanner works

### Wi-Fi discovery

The sketch puts the ESP32 into station mode using `WiFi.mode(WIFI_STA)`. It disconnects from any current network and uses `WiFi.scanNetworks()` to discover nearby access points. With the default parameters, this is an active scan.

The scan collects the following information:

| Field | Description |
|---|---|
| SSID | Advertised Wi-Fi network name |
| BSSID | MAC address identifying the detected access point/BSS |
| RSSI | Received signal strength in dBm |
| Channel | Wireless channel reported by the access point |
| Encryption | Advertised Wi-Fi security/authentication mode |
| Signal | Signal rating based on the RSSI value |

### Security classification

The sketch uses `WiFi.encryptionType(i)` and a switch statement to label the security mode of each entry. It also uses counters to create the summary.

| Summary category | Modes counted |
|---|---|
| Open | Open (no Wi-Fi encryption) |
| WEP | WEP |
| WPA | WPA-PSK |
| WPA2 | WPA2-PSK, mixed WPA/WPA2 and WPA2-Enterprise |
| WPA3 capable | WPA3-PSK and mixed WPA2/WPA3 |
| Unknown / Other | WAPI and any unhandled security modes |

Mixed WPA2/WPA3 is counted under WPA3-capable because the access point advertises support for both modes. The scanner does not verify which mode a client would actually use.

### Signal strength and channel counts

I used RSSI to make the scan results easier to read:

| Signal rating | RSSI range |
|---|---|
| Strong | -60 dBm or higher |
| Medium | -75 to below -60 dBm |
| Weak | Below -75 dBm |

These are the thresholds defined in the sketch. RSSI closer to zero generally indicates a stronger received signal.

An array stores how many detected access points use each channel. The sketch compares the counts and reports the channel with the highest number of scan entries. This is a count, not a measurement of channel utilization or interference.

### Scan summary

At the end of the scan, the sketch prints the security counts, signal strength counts and most common channel. It calls `WiFi.scanDelete()` to release the saved scan results, then waits 30 seconds before scanning again.

## Testing and results

I uploaded the sketch to the physical ESP32-CAM and checked the results through Serial Monitor.

[View successful firmware upload](evidence/screenshots/Upload_Success.png)

The captured scan detected **35 access point entries**. Some access points can share an SSID, so the number should not be treated as a count of unique Wi-Fi network names.

<img src="evidence/screenshots/WiFi_Scan_Results.png" alt="Serial Monitor showing 35 Wi-Fi scan entries with SSIDs and BSSIDs redacted" width="900">

*Figure 3. Scan output showing the RSSI, channel, security mode and signal rating for each entry. SSIDs and BSSIDs are redacted for privacy.*

### Security summary

| Security category | Detected |
|---|---:|
| Open | 0 |
| WEP | 0 |
| WPA | 0 |
| WPA2 category | 31 |
| WPA3 capable | 4 |
| Unknown / Other | 0 |
| **Total** | **35** |

| Signal rating | Detected |
|---|---:|
| Strong | 0 |
| Medium | 5 |
| Weak | 30 |

Channel 1 was the most common channel in this scan, with 15 detected access points.

<img src="evidence/screenshots/Security_Summary.png" alt="Serial Monitor showing the security summary and next scan message" width="650">

*Figure 4. The recorded security and signal summary. The output also shows the 30-second wait before the next scan.*

## Limitations

- The ESP32-CAM used here scans 2.4 GHz Wi-Fi, not 5 or 6 GHz.
- The results are estimates from a particular location and time. The number of detected entries and the RSSI readings can change between scans.
- The scanner reports advertised security modes. It does not test passwords, security configurations, or whether a network is vulnerable.
- The channel count only shows how many access points were detected on a channel. It does not tell us how much wireless traffic is using that channel.
- The sketch handles an empty scan, but does not separately handle a Wi-Fi scan failure.

## Lessons Learned

- I learned how SSID and BSSID differ, and why RSSI is useful when comparing wireless signals.
- The security mode advertised by an access point gives some context about its configuration, but does not prove that the network is secure.
- Using arrays, counters and a switch statement made it easier to turn individual scan results into a useful summary.
- Repeating the scan after a delay made it easier to observe changes without restarting the ESP32-CAM.

## Repository Structure

```text
ESP32CAM-WiFi-Recon-Scanner/
├── README.md
├── sketches/
│   └── WiFiScan_CyberSecurityType/
│       └── WiFiScan_CyberSecurityType.ino
└── evidence/
    ├── photos/
    │   └── ESP32CAM_Hardware.jpg
    └── screenshots/
        ├── Arduino_IDE_Sketch.png
        ├── Security_Summary.png
        ├── Upload_Success.png
        └── WiFi_Scan_Results.png
```

## References

- [Espressif — Arduino-ESP32 Wi-Fi API](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/wifi.html)
- [Espressif — WiFiScan example](https://github.com/espressif/arduino-esp32/tree/master/libraries/WiFi/examples/WiFiScan)
- [My original ESP32-CAM Wi-Fi Scanner lab](https://github.com/Yonyodev/ESP32CAM-WiFi-Scanner)

---

The screenshots were cropped or redacted where needed, and image metadata was removed before publication.
