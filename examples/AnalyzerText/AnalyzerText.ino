#include <AirNginESP8266.h>

AirNginESP8266 device;
const char deviceSerial[] = "";
const char producerCode[] = "";
const char setupPassword[] = "";

bool onCommand(const AirNginESP8266::Command &cmd, AirNginESP8266::Command &) {
    if (strcmp(cmd.key, "command")) return false;
    if (!strcmp(cmd.value, "LIGHT_ON")) digitalWrite(LED_BUILTIN, LOW);
    else if (!strcmp(cmd.value, "LIGHT_OFF")) digitalWrite(LED_BUILTIN, HIGH);
    else return false;
    const char *payload = digitalRead(LED_BUILTIN) == LOW ? R"({"data":"LIGHT_ON"})" : R"({"data":"LIGHT_OFF"})";
    Serial.println(device.publishCustom(payload) ? F("Custom reply PUBACK") : F("Custom reply unconfirmed"));
    return false;  // The handler has already sent the custom reply.
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH);
    if (!device.beginManaged(deviceSerial, producerCode, setupPassword, onCommand))
        Serial.println(F("Check your device identity and setup password"));
}

void loop() {
    if (Serial.available() && Serial.read() == 'p') device.startProvisioning();
    device.poll();
    delay(1);
}
