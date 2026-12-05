#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecureBearSSL.h>
#include <MQTT.h>
#include "AirNginWire.h"
extern "C" {
#include "wire/airngin_crypto.h"
#include "wire/airngin_time.h"
}

class AirNginESP8266 {
public:
    using Command = airngin_wire::Command;
    using CommandHandler = bool (*)(const Command &, Command &reply);
    using ReplyHandler = void (*)(const Command &reply, bool acknowledged);
    enum class Notification { Center, Sms, Push };

    // Managed owns Wi-Fi. Direct uses the station connection established by the sketch.
    bool beginManaged(const char *serial, const char *producer, const char *apPassword,
                      CommandHandler handler = nullptr, bool useAES = false, const char *label = "Device");
    bool beginDirect(const char *serial, const char *producer, CommandHandler handler = nullptr, bool useAES = false);
    // For a sketch that explicitly accepts a profile over its physical serial port.
    bool configureViaUsb(const char *json, size_t length);
    void onReply(ReplyHandler callback) { replyHandler = callback; }
    bool startProvisioning();
    bool provisioning() const { return pairing; }
    bool hasProfile() const { return configured; }
    bool ready() { return subscribed && mqtt.connected(); }
    void poll();
    bool publish(const char *key, const char *value);
    bool publishCustom(const char *payload);
    bool notify(Notification destination, const char *code);
    bool followTime(airngin_time_source_t source);
    bool stopTime();
    bool latestTime(airngin_time_info_t &value) const;
    unsigned long droppedCommands() const { return dropped; }

private:
    bool begin(const char *id, const char *producer, CommandHandler handler, bool useAES);
    void joinStation();
    void stopSession();
    void finishProvisioning();
    void pollHttp();
    bool loadProfile();
    bool saveProfile(const airngin_wire::Profile &p);
    void activate(const airngin_wire::Profile &p);
    void dispatchNext();
    void receive(const char *topic, const char *payload, int length);
    bool send(const char *topic, const char *payload);
    BearSSL::X509List ca;
    BearSSL::WiFiClientSecure tls;
    MQTTClient mqtt{4352,512};
    WiFiServer server{80};
    ReplyHandler replyHandler = nullptr;
    CommandHandler handle = nullptr;
    airngin_wire::Profile profile{};
    airngin_aes_replay_t replay{};
    uint8_t key[32]{};
    char serial[15]{}, apName[33]{}, apPassword[64]{}, incoming[64]{}, outgoing[64]{};
    IPAddress networkIP;
    uint32_t opened = 0, attempted = 0, lastDiscovery = 0;
    bool managed = false, aes = false, initialized = false, configured = false;
    bool pairing = false, firstNetwork = true, advertised = false, subscribed = false;
    Command queue[2]{};
    unsigned first = 0, count = 0;
    unsigned long dropped = 0;
    int timeSource = -1;
    char timeTopic[48]{};
    bool hasTime = false;
    airngin_time_info_t timeValue{};
};
