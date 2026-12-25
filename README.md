# AirNginESP8266

**AirNgin libraries · کتابخانه‌های ایر انجین**

[ESP32 CoAP](https://github.com/DevNgin-org/AirNgin-CoAP) · [STM32 CoAP LAN](https://github.com/DevNgin-org/AirNgin-CoAP-STM32-LAN) · [ESP32 MQTT](https://github.com/DevNgin-org/AirNgin-Arduino) · [STM32 MQTT LAN](https://github.com/DevNgin-org/AirNginSTM32LAN) · [ESP-IDF MQTT](https://github.com/DevNgin-org/airngin-esp-idf-sdk) · [Simulator](https://github.com/DevNgin-org/AirNgin-Hardware-Simulator)

An Arduino library for ESP8266 Wi-Fi devices using the AirNgin 1.6 MQTT wire protocol. [راهنمای نصب و تست فارسی](README.fa.md)

[Line-by-line guide to all five examples](docs/examples.en.md) · [USB setup and troubleshooting](#usb-setup-and-testing)

## Quick start

1. Add `https://arduino.esp8266.com/stable/package_esp8266com_index.json` to **Additional Boards Manager URLs** in Preferences. Install **esp8266 by ESP8266 Community 3.1.2** in Boards Manager. This board package supplies Wi-Fi, mDNS, EEPROM and BearSSL.
2. In **Library Manager**, search for **AirNginESP8266**, click **Install**, and choose **Install all** if prompted. Arduino installs **MQTT by Joel Gaehwiler** (2.6.0 or later) as a dependency. With Arduino CLI, run `arduino-cli lib install AirNginESP8266`.
3. If your index does not show the library yet, download [the release ZIP](https://github.com/DevNgin-org/AirNgin-ESP8266-Arduino/releases/tag/v0.1.2), select **Sketch → Include Library → Add .ZIP Library**, and install **MQTT by Joel Gaehwiler** (2.6.0 or later) in Library Manager.
4. Select **File → Examples → AirNginESP8266 → ManagedLED**. Set the registered serial, matching four-character producer code and the product's 8–63 character setup AP password. Select NodeMCU 1.0 (ESP-12E Module) or LOLIN(WEMOS) D1 R2 & mini. Upload and open Serial Monitor at 115200.

Add the device to your project from the AirNgin mobile app. With a fresh managed profile, connect to the device's temporary `<serial>_Device` network during the first 120 seconds. Once the serial monitor reports `MQTT ready`, send `ch1=on` and `ch1=off` from the app and check both the built-in active-low LED and the channel report. Configure the corresponding operations in your AirNgin product. Fill in the empty identity fields locally. The producer is four ASCII letters or digits; the remaining ten serial characters are digits or uppercase ASCII letters.

| Example | What it exercises |
|---|---|
| AnalyzerText | Apply a custom Analyzer command, then publish the exact text expected by the receive script |
| ManagedLED | SoftAP pairing; addressed commands for ch1; actual on/off response after writing the LED |
| DirectNetwork | The sketch joins an existing Wi-Fi network. The app discovers the serial via mDNS, provisions over HTTP, and receives uptime every 30 seconds |
| EncryptedTelemetry | Managed pairing with layer 2 enabled. Sends Wi-Fi RSSI in the AirNgin AES-256-GCM envelope |
| TimeAndNotification | Subscribe to the Tehran time feed; press n in Serial Monitor to publish a center notification using your configured code |

In direct mode, the phone and device must be on the same multicast-capable LAN. The ESP advertises `_matterc._udp` on port 45454 with TXT `sn=<serial>`. The app sends its setup JSON by HTTP to port 80 on the discovered IP. A new direct-mode board accepts setup for 180 seconds. Managed mode uses port 80 at 192.168.1.1 and the app supplies the router SSID and password. Both support GET /health, percent-encoded GET /set?data=... and JSON POST /set during commissioning. Press p in any example to reopen the window locally. In ManagedLED, select Newline and send the whole line.

## USB setup and testing

1. Fill in the three local constants in ManagedLED (registered serial, producer, setup AP password) and upload it. Use a 2.4 GHz station network. Close Serial Monitor before running the USB tool.
2. Install pyserial in your Python environment with `python3 -m pip install pyserial`. List ports with `python3 -m serial.tools.list_ports`. From the source directory run `python3 tools/configure_usb.py <port>`; on Windows use `py` and a port such as `COM3`. The tool prompts for the Wi-Fi and MQTT settings. Obtain the broker hostname, device login, exact client ID and project code for the same registered device. The tool reads both passwords with hidden input.
3. Open Serial Monitor at 115200, select Newline, and send `status`. After `USB profile saved`, wait for `MQTT ready` and `profile=1 ready=1`. Reset the board to verify that it reconnects using the saved profile.
4. In that project’s mobile app, turn ch1 on, then off. For on, expect `MQTT RX ch1=on LED=on` followed by `MQTT TX ch1=on PUBACK`. For off the same lines show `off`. The first line reports the GPIO readback. The second confirms receipt at the MQTT broker. Verify the final state on a subscribed app screen if you are testing the entire UI.
5. If ready stays at zero, check the 2.4 GHz network, DNS, NTP and broker TLS connectivity on port 8883. After a hard reset the broker can briefly retain the old client ID; allow it to expire and stop any simulator using the same ID. If ready is one but RX stays silent, compare the app project and serial with the board profile. The addressed subscription is `<project>/ServerToDevice/<serial>`.

### Custom Analyzer data

AnalyzerText uses two invented literals, `LIGHT_ON` and `LIGHT_OFF`. Configure the send Analyzer to produce one of them, either as the addressed data string or as a command object with type or key set to `command`. The receive Analyzer must understand the sketch’s reply, for example `{"data":"LIGHT_ON"}`. Adapt both sides to your product’s actual format. For a text-encoded Modbus frame, implement and check the address, function, length and CRC in the product handler. Use the direct ManagedLED example when the project sends ordinary ch1 key/value commands.

## Device API

Call `beginManaged(serial, producer, apPassword, callback, useAES, label)` or `beginDirect(serial, producer, callback, useAES)` once. The callback, AES flag and AP label are optional. In direct mode start Wi-Fi in the sketch. Call `poll()` frequently from loop(). Methods run synchronously; pairing requests and TLS/MQTT handshakes can take seconds. Use `provisioning()`, `hasProfile()` and `ready()` to distinguish setup, stored configuration and an active command subscription.

- `publish(key, value)` sends a JSON array with string key/value fields at QoS 1. A true return indicates successful MQTT publication. An offline publish returns false; the caller chooses whether to retry.
- `configureViaUsb(json, length)` validates and saves a managed profile using the same fields as mobile commissioning. ManagedLED accepts one JSON line up to 1023 bytes. Anyone with physical access to this example’s serial console can replace that profile. The USB helper targets the default plain-payload sketch.
- `onReply(callback)` reports the broker acknowledgement for automatic command replies. `publishCustom(payload)` sends up to 512 UTF-8 bytes as supplied and returns the QoS 1 result. A handler that publishes its own reply should return false to suppress the automatic reply.
- The command callback receives the parsed key and value for this serial. The reply key initially matches the command. Fill the reply value and return true to report the applied result. Commands are queued outside the MQTT callback. `droppedCommands()` counts command queue overflow.
- `followTime(AIRNGIN_TIME_SOURCE_UTC)` or `AIRNGIN_TIME_SOURCE_TEHRAN`, `latestTime(info)`, and `stopTime()` manage the optional public time feed. The NTP clock used for TLS is independent of this feed.
- `notify(destination, code)` supports Center, Sms and Push. Use the configured notification code for your product.
- The broker hostname and client credentials come from provisioning. Both modes require hostname-verified TLS on port 8883 with the SDK's Certum root and a synchronized clock. Use `useAES=true` for projects configured for layer 2. Telemetry then uses the /AES topic suffix and the device-specific provisioned key. Time feeds stay public. Plain payload mode still uses TLS.

The library owns the ESP8266 Arduino emulated EEPROM sector. Reserve this sector for AirNgin and use one AirNgin instance per board. The saved profile includes credentials; the format uses a CRC for integrity and is not encrypted at rest. Power loss during an EEPROM write may require pairing again. Keep the same board flash layout across updates. The managed implementation controls Wi-Fi mode. Direct mode relies on the sketch to keep its Wi-Fi connection available. This release covers Wi-Fi commissioning and MQTT; the ESP32 SDK's separate HTTPS Cloud Database client is outside its scope.

## Build and validate

Open this source directory in PlatformIO. Run `pio run -e nodemcuv2 -e d1_mini`. By default this builds ManagedLED. On macOS/Linux prepend `PLATFORMIO_BUILD_SRC_FLAGS=-DAIRNGIN_EXAMPLE=2` for DirectNetwork, 3 for EncryptedTelemetry, 4 for TimeAndNotification, or 5 for AnalyzerText. The configuration pins Espressif 8266 platform 4.2.1 and MQTT 2.6.0. Run `tests/run.sh` for the host fixtures, or pass the path to the ESP8266 Arduino framework's tools/sdk/ssl/bearssl directory.

The protocol fixtures cover the AES known-answer vector and rejection cases, topic names, serial checks, setup query decoding, managed/direct profile fields, time parsing and addressed commands. Compilation covers NodeMCU 1.0 and D1 mini. A ManagedLED test build on a physical ESP8266EX with 4 MB flash joined Wi-Fi, connected to the TLS broker, restored its saved USB profile after reset, received both ch1 commands and received a QoS 1 acknowledgement for each applied state. Other examples and the D1 mini target have compile and protocol coverage; mobile SoftAP provisioning, mDNS and layer 2 were not independently verified on this hardware.

The wire implementation is adapted from AirNgin's ESP and STM32 libraries. License notices for that code and cJSON are included. [AirNgin ESP32 SDK](https://github.com/DevNgin-org/AirNgin-Arduino) · [ESP8266 BearSSL documentation](https://arduino-esp8266.readthedocs.io/en/3.1.2/esp8266wifi/bearssl-client-secure-class.html) · [MQTT dependency](https://github.com/256dpi/arduino-mqtt)

## [Try it yourself](examples/DualSwitch)

Register ch1 and ch2 with on/off values. Turn both on, then turn ch1 off. ch2 stays on. State lives in RAM and resets on reboot.
