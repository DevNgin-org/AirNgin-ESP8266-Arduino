#include <AirNginESP8266.h>

AirNginESP8266 device;
const char deviceSerial[] = "";  // Enter the serial registered for your board.
const char producerCode[] = "";  // First four characters of that serial.
const char ssid[] = "";
const char password[] = "";
uint32_t lastReport;

void setup() {
    Serial.begin(115200);
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(ssid, password);
    // Once joined, the app discovers this serial via _matterc._udp.
    if (!device.beginDirect(deviceSerial, producerCode)) Serial.println(F("Setup failed"));
}

void loop() {
    if (Serial.available() && Serial.read() == 'p') device.startProvisioning();
    device.poll();
    if (device.ready() && millis() - lastReport >= 30000) {
        lastReport = millis();
        char text[16];
        snprintf(text, sizeof text, "%lu", static_cast<unsigned long>(lastReport / 1000));
        if (!device.publish("uptime_seconds", text)) Serial.println(F("Report failed"));
    }
    delay(1);
}
