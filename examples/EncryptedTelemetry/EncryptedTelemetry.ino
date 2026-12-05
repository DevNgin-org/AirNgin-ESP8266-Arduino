#include <AirNginESP8266.h>

AirNginESP8266 device;
const char deviceSerial[] = "";  // Enter the serial registered for your board.
const char producerCode[] = "";  // First four characters of that serial.
const char setupPassword[] = "";  // Enter the device-specific AP password (8–63 characters).
uint32_t lastReport;

void setup() {
    Serial.begin(115200);
    // Enable encrypted payloads for this device in AirNgin before pairing.
    if (!device.beginManaged(deviceSerial, producerCode, setupPassword, nullptr, true))
        Serial.println(F("Set setupPassword and check the serial. Setup failed"));
}

void loop() {
    if (Serial.available() && Serial.read() == 'p') device.startProvisioning();
    device.poll();
    if (device.ready() && millis() - lastReport >= 30000) {
        lastReport = millis();
        char rssi[12];
        snprintf(rssi, sizeof rssi, "%ld", static_cast<long>(WiFi.RSSI()));
        if (!device.publish("wifi_rssi", rssi)) Serial.println(F("Report failed"));
    }
    delay(1);
}
