#include <AirNginESP8266.h>

AirNginESP8266 device;
const char deviceSerial[] = "";  // Enter the serial registered for your board.
const char producerCode[] = "";  // First four characters of that serial.
const char setupPassword[] = "";  // Set the device-specific AP password before flashing.
int64_t lastSeen = -1;

void setup() {
    Serial.begin(115200);
    if (device.beginManaged(deviceSerial, producerCode, setupPassword))
        device.followTime(AIRNGIN_TIME_SOURCE_TEHRAN);
    else Serial.println(F("Check setup password and registered identity."));
}

void loop() {
    if (Serial.available()) {
        char input = Serial.read();
        if (input == 'p') device.startProvisioning();
        if (input == 'n' && device.ready())
            Serial.println(device.notify(AirNginESP8266::Notification::Center, "demo")
                ? F("Center notification published") : F("Publish failed"));
    }
    device.poll();
    airngin_time_info_t clock;
    if (device.latestTime(clock) && clock.received_at_ms != lastSeen) {
        lastSeen = clock.received_at_ms;
        Serial.printf("%04u/%02u/%02u %02u:%02u:%02u\n", clock.year, clock.month, clock.day,
                      clock.hour, clock.minute, clock.second);
    }
    delay(1);
}
