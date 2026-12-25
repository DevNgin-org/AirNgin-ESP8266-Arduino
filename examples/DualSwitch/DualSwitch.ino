// Register ch1 and ch2 with on/off values. Turn both on, then turn ch1 off. ch2 stays on. State lives in RAM and resets on reboot.
#include <AirNginESP8266.h>

AirNginESP8266 device;
const char deviceSerial[] = "";  // Enter the serial registered for your board.
const char producerCode[] = "";  // First four characters of that serial.
const char setupPassword[] = "";  // Enter the device-specific AP password (8–63 characters).

bool onCommand(const AirNginESP8266::Command &cmd, AirNginESP8266::Command &reply) {
    if (strcmp(cmd.key,"ch1") && strcmp(cmd.key,"ch2")) return false;
    if (strcmp(cmd.value,"on") && strcmp(cmd.value,"off")) return false;
    static bool states[2] = {};
    bool &state = states[cmd.key[2] - '1'];
    state = !strcmp(cmd.value,"on");
    strcpy(reply.value, state ? "on" : "off");
    Serial.printf("%s=%s\n", cmd.key, reply.value);
    return true;
}

void onReply(const AirNginESP8266::Command &reply, bool acknowledged) {
    Serial.printf("MQTT TX %s=%s %s\n", reply.key, reply.value, acknowledged ? "PUBACK" : "unconfirmed");
}

void readConsole() {
    static char line[1024];
    static size_t used = 0;
    static bool overflow = false;
    while (Serial.available()) {
        const int c = Serial.read();
        if (c == '\r') continue;
        if (c != '\n') {
            if (used < sizeof(line) - 1) line[used++] = static_cast<char>(c);
            else overflow = true;
            continue;
        }
        line[used] = 0;
        if (overflow) Serial.println(F("Input too long"));
        else if (!strcmp(line, "p")) device.startProvisioning();
        else if (!strcmp(line, "status"))
            Serial.printf("wifi=%d profile=%d ready=%d\n", WiFi.status(), device.hasProfile(), device.ready());
        else if (used && line[0] == '{')
            Serial.println(device.configureViaUsb(line, used) ? F("USB profile saved") : F("USB profile rejected"));
        memset(line, 0, used);
        used = 0;
        overflow = false;
    }
}

void setup() {
    Serial.begin(115200);
    device.onReply(onReply);
    if (!device.beginManaged(deviceSerial, producerCode, setupPassword, onCommand))
        Serial.println(F("Set setupPassword and check the serial. Check the registered identity and available memory."));
}

void loop() {
    readConsole();
    device.poll();
    static int previous = -1;
    int state = device.provisioning() ? 0 : device.ready() ? 2 : 1;
    if (state != previous) {
        Serial.println(state == 0 ? F("Setup AP open") : state == 2 ? F("MQTT ready") : F("MQTT offline"));
        previous = state;
    }
    delay(1);
}
