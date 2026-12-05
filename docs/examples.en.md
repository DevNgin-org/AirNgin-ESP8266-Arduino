# Sketches, line by line

[Quick start](../README.md)

## ManagedLED

[Open sketch](../examples/ManagedLED/ManagedLED.ino)

| Lines | What happens |
|---|---|
| [1](../examples/ManagedLED/ManagedLED.ino#L1) | Import the ESP8266 client and its command and Wi-Fi types. |
| [3](../examples/ManagedLED/ManagedLED.ino#L3) | Keep one client alive across calls to setup and loop. |
| [4](../examples/ManagedLED/ManagedLED.ino#L4) | Enter the board’s registered 14-character serial in your local copy. |
| [5](../examples/ManagedLED/ManagedLED.ino#L5) | Enter the first four characters of that serial as the producer code. |
| [6](../examples/ManagedLED/ManagedLED.ino#L6) | Set the setup network password expected by your product’s pairing flow (8–63 characters). |
| [8](../examples/ManagedLED/ManagedLED.ino#L8) | Receive a decoded command and a reply object whose key initially matches the command. |
| [9](../examples/ManagedLED/ManagedLED.ino#L9) | Accept only ch1 with the exact values on or off. Returning false suppresses the automatic reply. |
| [10](../examples/ManagedLED/ManagedLED.ino#L10) | Drive LOW for on and HIGH for off on the active-low LED. |
| [11](../examples/ManagedLED/ManagedLED.ino#L11) | Read the GPIO back and copy its logical state into the reply. |
| [12](../examples/ManagedLED/ManagedLED.ino#L12) | Log the received value and the GPIO result to USB. |
| [13–14](../examples/ManagedLED/ManagedLED.ino#L13) | Return true so the SDK publishes the reply after the callback. |
| [16–18](../examples/ManagedLED/ManagedLED.ino#L16) | Print PUBACK when the QoS 1 acknowledgement arrives from the broker, or unconfirmed on failure. |
| [20–23](../examples/ManagedLED/ManagedLED.ino#L20) | Keep a 1024-byte line buffer, its current length and a flag for oversized input. |
| [24–26](../examples/ManagedLED/ManagedLED.ino#L24) | Read available bytes without waiting and ignore CR so CRLF terminals work. |
| [27–31](../examples/ManagedLED/ManagedLED.ino#L27) | Accumulate bytes until LF. Reserve one byte for the terminator and flag an overlong line. |
| [32–34](../examples/ManagedLED/ManagedLED.ino#L32) | Terminate the string. Reject an oversized line or open the pairing window for the command p. |
| [35–36](../examples/ManagedLED/ManagedLED.ino#L35) | For status, print Wi-Fi state, presence of a stored profile and readiness to receive commands. |
| [37–38](../examples/ManagedLED/ManagedLED.ino#L37) | Pass a JSON line to the managed USB profile API. Report whether the board saved it. |
| [39–43](../examples/ManagedLED/ManagedLED.ino#L39) | Clear used bytes and reset both counters for the next line. |
| [45–46](../examples/ManagedLED/ManagedLED.ino#L45) | At boot, open the serial console at 115200 baud. |
| [47–48](../examples/ManagedLED/ManagedLED.ino#L47) | Make the LED pin an output and start with the LED off. |
| [49](../examples/ManagedLED/ManagedLED.ino#L49) | Register the observer that logs the result of each automatic reply. |
| [50–52](../examples/ManagedLED/ManagedLED.ino#L50) | Start managed Wi-Fi with the device identity and command handler. Print a setup error if initialization fails. |
| [54–56](../examples/ManagedLED/ManagedLED.ino#L54) | Repeatedly process USB input, network events, incoming commands and replies. |
| [57–58](../examples/ManagedLED/ManagedLED.ino#L57) | Remember the last reported state and determine the current AP or MQTT state. |
| [59–62](../examples/ManagedLED/ManagedLED.ino#L59) | Print only state transitions, so each command remains easy to see in the console. |
| [63–64](../examples/ManagedLED/ManagedLED.ino#L63) | Yield to the ESP8266 Wi-Fi and system tasks between iterations. |

## DirectNetwork

[Open sketch](../examples/DirectNetwork/DirectNetwork.ino)

| Lines | What happens |
|---|---|
| [1](../examples/DirectNetwork/DirectNetwork.ino#L1) | Import the ESP8266 client and its command and Wi-Fi types. |
| [3](../examples/DirectNetwork/DirectNetwork.ino#L3) | Keep one client alive across calls to setup and loop. |
| [4](../examples/DirectNetwork/DirectNetwork.ino#L4) | Enter the board’s registered 14-character serial in your local copy. |
| [5](../examples/DirectNetwork/DirectNetwork.ino#L5) | Enter the first four characters of that serial as the producer code. |
| [6–7](../examples/DirectNetwork/DirectNetwork.ino#L6) | Set the station SSID and Wi-Fi password locally before upload. |
| [8](../examples/DirectNetwork/DirectNetwork.ino#L8) | Keep the last reporting time in milliseconds. |
| [10–12](../examples/DirectNetwork/DirectNetwork.ino#L10) | Open serial and turn off automatic saving of sketch Wi-Fi credentials by the Arduino Wi-Fi stack. |
| [13–15](../examples/DirectNetwork/DirectNetwork.ino#L13) | Select station mode, allow reconnection and start joining the configured network. |
| [16–18](../examples/DirectNetwork/DirectNetwork.ino#L16) | Initialize the Direct client. Once the network is available, the SDK advertises the device with mDNS. |
| [20–22](../examples/DirectNetwork/DirectNetwork.ino#L20) | Accept p to reopen provisioning and poll the SDK on every loop. |
| [23–24](../examples/DirectNetwork/DirectNetwork.ino#L23) | When ready, schedule one report per 30 seconds using elapsed uptime. |
| [25–26](../examples/DirectNetwork/DirectNetwork.ino#L25) | Convert the uptime in seconds to a decimal string in a bounded buffer. |
| [27–28](../examples/DirectNetwork/DirectNetwork.ino#L27) | Publish uptime_seconds and print a failure if it was not acknowledged. |
| [29–30](../examples/DirectNetwork/DirectNetwork.ino#L29) | Yield to background network processing. |

## EncryptedTelemetry

[Open sketch](../examples/EncryptedTelemetry/EncryptedTelemetry.ino)

| Lines | What happens |
|---|---|
| [1](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L1) | Import the ESP8266 client and its command and Wi-Fi types. |
| [3](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L3) | Keep one client alive across calls to setup and loop. |
| [4](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L4) | Enter the board’s registered 14-character serial in your local copy. |
| [5](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L5) | Enter the first four characters of that serial as the producer code. |
| [6](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L6) | Set the setup network password expected by your product’s pairing flow (8–63 characters). |
| [7](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L7) | Keep the timestamp of the previous RSSI sample. |
| [9–11](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L9) | Open serial. Enable device layer 2 in the project before pairing. |
| [12–14](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L12) | Start managed mode with encryption enabled and no command callback. Indicate initialization failure. |
| [16–18](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L16) | Process the p command and service the network and encrypted session. |
| [19–20](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L19) | Take the next measurement after 30 seconds while the session is ready. |
| [21–22](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L21) | Read Wi-Fi signal strength in dBm and format the signed number as a string. |
| [23–24](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L23) | Publish wifi_rssi using the encrypted device topic and report a send failure. |
| [25–26](../examples/EncryptedTelemetry/EncryptedTelemetry.ino#L25) | Let the platform service its background tasks. |

## TimeAndNotification

[Open sketch](../examples/TimeAndNotification/TimeAndNotification.ino)

| Lines | What happens |
|---|---|
| [1](../examples/TimeAndNotification/TimeAndNotification.ino#L1) | Import the ESP8266 client and its command and Wi-Fi types. |
| [3](../examples/TimeAndNotification/TimeAndNotification.ino#L3) | Keep one client alive across calls to setup and loop. |
| [4](../examples/TimeAndNotification/TimeAndNotification.ino#L4) | Enter the board’s registered 14-character serial in your local copy. |
| [5](../examples/TimeAndNotification/TimeAndNotification.ino#L5) | Enter the first four characters of that serial as the producer code. |
| [6](../examples/TimeAndNotification/TimeAndNotification.ino#L6) | Set the setup network password expected by your product’s pairing flow (8–63 characters). |
| [7](../examples/TimeAndNotification/TimeAndNotification.ino#L7) | Start with no previously printed time packet. |
| [9–11](../examples/TimeAndNotification/TimeAndNotification.ino#L9) | Open serial and initialize managed Wi-Fi. |
| [12–14](../examples/TimeAndNotification/TimeAndNotification.ino#L12) | Request the Tehran time feed after initialization, or display the setup error. |
| [16–19](../examples/TimeAndNotification/TimeAndNotification.ino#L16) | Read one serial character; p reopens provisioning. |
| [20–23](../examples/TimeAndNotification/TimeAndNotification.ino#L20) | When ready, n publishes the demo notification code to the project center and prints the result. |
| [24–25](../examples/TimeAndNotification/TimeAndNotification.ino#L24) | Service subscriptions and allocate the output structure for the latest time. |
| [26–27](../examples/TimeAndNotification/TimeAndNotification.ino#L26) | Compare local receipt times so a packet is displayed only once. |
| [28–30](../examples/TimeAndNotification/TimeAndNotification.ino#L28) | Print date and time fields as supplied by the feed. |
| [31–32](../examples/TimeAndNotification/TimeAndNotification.ino#L31) | Yield to the Wi-Fi stack. |

## AnalyzerText

[Open sketch](../examples/AnalyzerText/AnalyzerText.ino)

| Lines | What happens |
|---|---|
| [1](../examples/AnalyzerText/AnalyzerText.ino#L1) | Import the ESP8266 client and its command and Wi-Fi types. |
| [3](../examples/AnalyzerText/AnalyzerText.ino#L3) | Keep one client alive across calls to setup and loop. |
| [4](../examples/AnalyzerText/AnalyzerText.ino#L4) | Enter the board’s registered 14-character serial in your local copy. |
| [5](../examples/AnalyzerText/AnalyzerText.ino#L5) | Enter the first four characters of that serial as the producer code. |
| [6](../examples/AnalyzerText/AnalyzerText.ino#L6) | Set the setup network password expected by your product’s pairing flow (8–63 characters). |
| [8–9](../examples/AnalyzerText/AnalyzerText.ino#L8) | Handle only messages mapped to the command key by the decoder. |
| [10–12](../examples/AnalyzerText/AnalyzerText.ino#L10) | Map the two example literals LIGHT_ON and LIGHT_OFF to physical LED levels. Ignore all other values. |
| [13](../examples/AnalyzerText/AnalyzerText.ino#L13) | Build the Analyzer reply from the GPIO value read back from the board. |
| [14](../examples/AnalyzerText/AnalyzerText.ino#L14) | Publish the complete custom payload and display its QoS 1 result. |
| [15–16](../examples/AnalyzerText/AnalyzerText.ino#L15) | Suppress a second automatic key/value reply because the custom reply has already been attempted. |
| [18–21](../examples/AnalyzerText/AnalyzerText.ino#L18) | Open serial, set the LED pin to output and turn it off at startup. |
| [22–24](../examples/AnalyzerText/AnalyzerText.ino#L22) | Start managed Wi-Fi with the custom command handler and check initialization. |
| [26–30](../examples/AnalyzerText/AnalyzerText.ino#L26) | Accept p, service the network and yield once each loop. |
