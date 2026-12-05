#include "AirNginESP8266.h"
#include "MqttRoot.h"
#include <EEPROM.h>
#include <ESP8266mDNS.h>
#include <memory>
#include <time.h>
#include "wire/cJSON.h"
#include "wire/airngin_utf8.h"
extern "C" {
#include <osapi.h>
#include "wire/airngin_identity.h"
#include "wire/airngin_topic.h"
}

namespace {
struct Record {
    char magic[4], serial[15];
    uint8_t mode;
    airngin_wire::Profile profile;
    uint32_t crc;
};

uint32_t checksum(const Record &record) {
    auto bytes = reinterpret_cast<const uint8_t *>(&record);
    uint32_t crc = UINT32_MAX;
    for (size_t i = 0; i < offsetof(Record, crc); ++i) {
        crc ^= bytes[i];
        for (unsigned bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((0u - (crc & 1u)) & 0xedb88320u);
    }
    return ~crc;
}
}

bool AirNginESP8266::beginManaged(const char *id, const char *producer, const char *password,
                                  CommandHandler handler, bool useAES, const char *label) {
    if (initialized || !airngin_identity_valid(id, producer) || !label || !label[0] ||
        strlen(label) > 16 || !password || strlen(password) < 8 || strlen(password) > 63) return false;
    snprintf(apName, sizeof apName, "%s_%s", id, label);
    strcpy(apPassword, password);
    managed = true;
    if (!begin(id, producer, handler, useAES)) return false;
    WiFi.persistent(false);
    if (configured) { joinStation(); return true; }
    if (startProvisioning()) return true;
    initialized = false;
    return false;
}

bool AirNginESP8266::configureViaUsb(const char *json, size_t length) {
    if (!initialized || !managed) return false;
    airngin_wire::Profile next{};
    if (!airngin_wire::parseProfile(json, length, aes, managed, next) || !saveProfile(next)) return false;
    stopSession();
    activate(next);
    if (pairing) finishProvisioning();
    else joinStation();
    return true;
}

bool AirNginESP8266::beginDirect(const char *id, const char *producer, CommandHandler handler, bool useAES) {
    if (initialized) return false;
    managed = false;
    return begin(id, producer, handler, useAES);
}

bool AirNginESP8266::begin(const char *id, const char *producer, CommandHandler handler, bool useAES) {
    if (!airngin_identity_valid(id, producer)) return false;
    if (ca.getCount() == 0 && !ca.append(mqttRoot)) return false;
    tls.setTrustAnchors(&ca);
    tls.setBufferSizes(16384, 512);
    strcpy(serial, id);
    aes = useAES;
    handle = handler;
    mqtt.begin(tls);
    mqtt.setOptions(60, true, 5000);
    mqtt.dropOverflow(true);
    mqtt.ref = this;
    mqtt.onMessageAdvanced(+[](MQTTClient *m, char *topic, char *payload, int length) {
        static_cast<AirNginESP8266 *>(m->ref)->receive(topic, payload, length);
    });
    EEPROM.begin(sizeof(Record));
    if (EEPROM.length() < sizeof(Record)) return false;
    loadProfile();
    initialized = true;
    return true;
}

bool AirNginESP8266::loadProfile() {
    Record r{};
    EEPROM.get(0, r);
    if (memcmp(r.magic, "A826", 4) || r.mode != (managed * 2 + aes) ||
        memcmp(r.serial, serial, sizeof serial) || checksum(r) != r.crc) return false;
    activate(r.profile);
    return configured;
}

bool AirNginESP8266::saveProfile(const airngin_wire::Profile &p) {
    Record r{};
    memcpy(r.magic, "A826", 4);
    strcpy(r.serial, serial);
    r.mode = managed * 2 + aes;
    r.profile = p;
    r.crc = checksum(r);
    EEPROM.put(0, r);
    return EEPROM.commit();
}

void AirNginESP8266::activate(const airngin_wire::Profile &p) {
    if (aes && !airngin_aes_key_decode(p.aesKey, key)) return;
    if (!configured || strcmp(p.aesKey, profile.aesKey)) airngin_aes_replay_reset(&replay);
    profile = p;
    hasTime = false;
    if (timeSource >= 0)
        airngin_topic_build(timeSource == AIRNGIN_TIME_SOURCE_UTC ? AIRNGIN_TOPIC_TIME_UTC : AIRNGIN_TOPIC_TIME_TEHRAN,
                            false, p.project, serial, timeTopic, sizeof timeTopic);
    airngin_topic_build(AIRNGIN_TOPIC_SERVER_TO_DEVICE, aes, p.project, serial, incoming, sizeof incoming);
    airngin_topic_build(AIRNGIN_TOPIC_DEVICE_TO_SERVER, aes, p.project, serial, outgoing, sizeof outgoing);
    mqtt.setHost(profile.host, 8883);
    configured = true;
    attempted = millis() - 5000;
}

void AirNginESP8266::joinStation() {
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(profile.ssid, profile.wifiPassword);
}

void AirNginESP8266::stopSession() {
    if (mqtt.connected()) mqtt.disconnect();
    tls.stop();
    subscribed = false;
    count = first = 0;
}

bool AirNginESP8266::startProvisioning() {
    if (!initialized || pairing || (!managed && WiFi.status() != WL_CONNECTED)) return false;
    stopSession();
    if (managed) {
        WiFi.mode(WIFI_AP);
        IPAddress ip(192, 168, 1, 1);
        if (!WiFi.softAPConfig(ip, ip, IPAddress(255, 255, 255, 0)) || !WiFi.softAP(apName, apPassword)) {
            WiFi.softAPdisconnect(true);
            if (configured) joinStation();
            return false;
        }
    }
    server.begin();
    opened = millis();
    pairing = true;
    return true;
}

void AirNginESP8266::finishProvisioning() {
    server.stop();
    pairing = false;
    if (managed) {
        WiFi.softAPdisconnect(true);
        networkIP = IPAddress();
        if (configured) joinStation();
    }
    attempted = millis() - 5000;
}

void AirNginESP8266::poll() {
    if (!initialized) return;
    if (pairing && millis() - opened >= (managed ? 120000u : 180000u)) finishProvisioning();
    if (managed && pairing) { pollHttp(); return; }
    if (WiFi.status() != WL_CONNECTED || !WiFi.localIP().isSet()) {
        if (pairing) finishProvisioning();
        if (advertised) { MDNS.close(); advertised = false; }
        if (networkIP.isSet()) { stopSession(); networkIP = IPAddress(); }
        return;
    }
    if (networkIP != WiFi.localIP()) {
        stopSession();
        if (advertised) { MDNS.close(); advertised = false; }
        networkIP = WiFi.localIP();
        configTime(0, 0, "pool.ntp.org", "time.cloudflare.com");
        lastDiscovery = millis() - 3000;
    }
    if (!managed && !advertised && millis() - lastDiscovery >= 3000) {
        lastDiscovery = millis();
        if (MDNS.begin(serial)) {
            auto service = MDNS.addService(serial, "matterc", "udp", 45454);
            advertised = service && MDNS.addServiceTxt(service, "sn", serial);
            if (!advertised) MDNS.close();
        }
    }
    if (advertised) MDNS.update();
    if (!managed && firstNetwork) {
        firstNetwork = false;
        if (!configured) startProvisioning();
    }
    if (pairing) { pollHttp(); return; }
    if (!configured) return;
    if (!mqtt.connected()) {
        subscribed = false;
        count = first = 0;
        time_t epoch = time(nullptr);
        if (millis() - attempted < 5000 || epoch < AIRNGIN_AES_MIN_EPOCH) return;
        attempted = millis();
        tls.setX509Time(epoch);
        if (!mqtt.connect(profile.client, profile.user, profile.password)) return;
        subscribed = mqtt.subscribe(incoming, 1);
        if (subscribed && timeSource >= 0) subscribed = mqtt.subscribe(timeTopic, 0);
        if (!subscribed) { stopSession(); return; }
    }
    if (!mqtt.loop() || !count) return;
    dispatchNext();
}

// Keep the command/reply objects off the stack during MQTT receive and TLS handshakes.
void AirNginESP8266::dispatchNext() {
    Command cmd = queue[first], reply{};
    first = (first + 1) % 2;
    --count;
    strcpy(reply.key, cmd.key);
    if (handle(cmd, reply) && memchr(reply.key, 0, sizeof reply.key) && memchr(reply.value, 0, sizeof reply.value))
    {
        const bool acknowledged = publish(reply.key, reply.value);
        if (replyHandler) replyHandler(reply, acknowledged);
    }
}

void AirNginESP8266::receive(const char *topic, const char *body, int length) {
    if (timeSource >= 0 && topic && !strcmp(topic,timeTopic)) {
        airngin_time_info_t parsed{};
        if (length > 0 && airngin_time_parse(body,length,(airngin_time_source_t)timeSource,&parsed)==AIRNGIN_TIME_PARSE_OK) {
            parsed.received_at_ms=millis();
            timeValue=parsed;
            hasTime=true;
        }
        return;
    }
    if (!topic || strcmp(topic,incoming) || length <= 0 || length > 4096 || !handle) return;
    if (count == 2) { ++dropped; return; }
    std::unique_ptr<uint8_t[]> clear;
    size_t n = length;
    if (aes) {
        clear.reset(new(std::nothrow) uint8_t[AIRNGIN_AES_PLAIN_IN_MAX+1]);
        if (!clear || airngin_aes_open(key,serial,time(nullptr),&replay,body,length,clear.get(),
            AIRNGIN_AES_PLAIN_IN_MAX+1,&n,nullptr) != AIRNGIN_AES_OK) return;
        body = reinterpret_cast<const char *>(clear.get());
    }
    if (airngin_wire::parseCommand(body,n,serial,queue[(first+count)%2])) ++count;
}

bool AirNginESP8266::publish(const char *name, const char *value) {
    if (!ready() || !name || !value) return false;
    if (strnlen(name,65)>64 || strnlen(value,513)>512) return false;
    size_t capacity = 32 + 6*(strlen(name)+strlen(value));
    std::unique_ptr<char[]> body(new(std::nothrow) char[capacity]);
    if (!body || !airngin_wire::report(name,value,body.get(),capacity)) return false;
    return send(outgoing,body.get());
}

bool AirNginESP8266::publishCustom(const char *payload) {
    if (!ready() || !payload) return false;
    const size_t size = strnlen(payload, 513);
    if (!size || size > 512 || !airngin_utf8_valid(reinterpret_cast<const unsigned char *>(payload), size))
        return false;
    return send(outgoing, payload);
}

bool AirNginESP8266::send(const char *topic,const char *body) {
    if (!aes) return mqtt.publish(topic,body,false,1);
    uint8_t nonce[AIRNGIN_AES_NONCE_LEN];
    if (os_get_random(nonce,sizeof nonce) != 0) return false;
    size_t plain = strlen(body), len = 0, cap = AIRNGIN_AES_ENVELOPE_CAP(plain);
    std::unique_ptr<char[]> envelope(new(std::nothrow) char[cap]);
    return envelope && airngin_aes_seal(key,serial,time(nullptr),nonce,(const uint8_t *)body,plain,
        envelope.get(),cap,&len) == AIRNGIN_AES_OK && mqtt.publish(topic,envelope.get(),len,false,1);
}

bool AirNginESP8266::followTime(airngin_time_source_t source) {
    if (source != AIRNGIN_TIME_SOURCE_UTC && source != AIRNGIN_TIME_SOURCE_TEHRAN) return false;
    if (source == timeSource) return true;
    if (!stopTime()) return false;
    if (configured) {
        airngin_topic_build(source==AIRNGIN_TIME_SOURCE_UTC ? AIRNGIN_TOPIC_TIME_UTC : AIRNGIN_TOPIC_TIME_TEHRAN,
                            false,profile.project,serial,timeTopic,sizeof timeTopic);
        if (ready() && !mqtt.subscribe(timeTopic,0)) return false;
    }
    timeSource = source;
    hasTime = false;
    return true;
}

bool AirNginESP8266::stopTime() {
    if (timeSource >= 0 && ready() && !mqtt.unsubscribe(timeTopic)) return false;
    timeSource = -1;
    return true;
}

bool AirNginESP8266::latestTime(airngin_time_info_t &value) const {
    if (hasTime) value = timeValue;
    return hasTime;
}

bool AirNginESP8266::notify(Notification destination,const char *code) {
    if (!ready() || !code) return false;
    size_t n = strnlen(code,65);
    if (!n || n>64 || !airngin_utf8_valid((const unsigned char *)code,n)) return false;
    for (size_t i=0;i<n;++i) if ((unsigned char)code[i]<32 || code[i]==127) return false;
    const char *suffix;
    switch (destination) {
        case Notification::Center: suffix="}"; break;
        case Notification::Sms: suffix=",\"type\":20}"; break;
        case Notification::Push: suffix=",\"type\":30}"; break;
        default: return false;
    }
    char topic[64], quoted[144], body[176];
    cJSON *item=cJSON_CreateString(code);
    if (!item) return false;
    bool ok=cJSON_PrintPreallocated(item,quoted,sizeof quoted,false);
    cJSON_Delete(item);
    if (!ok) return false;
    snprintf(body,sizeof body,"{\"code\":%s%s",quoted,suffix);
    airngin_topic_build(destination==Notification::Center ? AIRNGIN_TOPIC_NOTIFY_CENTER : AIRNGIN_TOPIC_NOTIFY_USER,
                        aes,profile.project,serial,topic,sizeof topic);
    return send(topic,body);
}
