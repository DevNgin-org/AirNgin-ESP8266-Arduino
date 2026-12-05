#include "AirNginESP8266.h"
#include <memory>
extern "C" {
#include "wire/airngin_provision_query.h"
}

namespace {
// A single deadline covers the request line, headers and body, even for a slow peer.
int nextByte(WiFiClient &peer, uint32_t started) {
    while (millis() - started < 4000) {
        int c = peer.read();
        if (c >= 0) return c;
        if (!peer.connected()) break;
        delay(1);
    }
    return -1;
}
bool readLine(WiFiClient &peer, uint32_t started, char *line, size_t capacity) {
    size_t used = 0;
    while (used + 1 < capacity) {
        int c = nextByte(peer, started);
        if (c <= 0 || c == '\n') return false;
        if (c == '\r') {
            line[used] = 0;
            return nextByte(peer, started) == '\n';
        }
        line[used++] = static_cast<char>(c);
    }
    return false;
}
void respond(WiFiClient &peer, const char *status, const char *json) {
    peer.printf("HTTP/1.1 %s\r\nContent-Type: application/json\r\nCache-Control: no-store\r\nConnection: close\r\nContent-Length: %u\r\n\r\n%s",
                status, static_cast<unsigned>(strlen(json)), json);
    peer.flush(250);
}
}

void AirNginESP8266::pollHttp() {
    WiFiClient peer = server.accept();
    if (!peer) return;
    const uint32_t start = millis();
    constexpr size_t cap = AIRNGIN_PROVISION_SET_URI_MAX + 24;
    std::unique_ptr<char[]> buffer(new(std::nothrow) char[cap]);
    if (!buffer) { respond(peer, "503 Service Unavailable", "{}"); return; }
    char *line = buffer.get();
    if (!readLine(peer, start, line, cap)) { respond(peer, "400 Bad Request", "{}"); return; }
    char *version = strrchr(line, ' ');
    if (!version || (strcmp(version, " HTTP/1.0") && strcmp(version, " HTTP/1.1"))) {
        respond(peer, "400 Bad Request", "{}"); return;
    }
    *version = 0;
    if (!strcmp(line, "GET /health")) {
        char json[64];
        snprintf(json, sizeof json, "{\"status\":\"ok\",\"serial\":\"%s\"}", serial);
        respond(peer, "200 OK", json); return;
    }
    bool post = !strcmp(line, "POST /set");
    if (!post && strncmp(line, "GET /set?", 9)) { respond(peer, "404 Not Found", "{}"); return; }
    size_t length = 0;
    if (!post && !airngin_provision_decode_query(line+9, strlen(line+9), line, AIRNGIN_PROVISION_JSON_MAX+1, &length)) {
        respond(peer, "400 Bad Request", "{}"); return;
    }
    char header[512];
    size_t total = 0, bodyLength = 0;
    bool sawLength = false;
    while (true) {
        if (!readLine(peer, start, header, sizeof header) || (total += strlen(header)+2) > 4096) {
            respond(peer, "400 Bad Request", "{}"); return;
        }
        if (!*header) break;
        if (!strncasecmp(header, "Transfer-Encoding:", 18)) { respond(peer, "400 Bad Request", "{}"); return; }
        if (!strncasecmp(header, "Content-Length:", 15)) {
            char *s = header+15;
            while (*s == ' ' || *s == '\t') ++s;
            if (sawLength || !*s || strspn(s, "0123456789") != strlen(s)) {
                respond(peer, "400 Bad Request", "{}"); return;
            }
            sawLength = true;
            bodyLength = strtoul(s, nullptr, 10);
        }
    }
    if (post) {
        if (!bodyLength || bodyLength > AIRNGIN_PROVISION_JSON_MAX) { respond(peer, "400 Bad Request", "{}"); return; }
        while (length < bodyLength) {
            int c = nextByte(peer, start);
            if (c <= 0) { respond(peer, "400 Bad Request", "{}"); return; }
            line[length++] = static_cast<char>(c);
        }
        line[length] = 0;
    }
    if (millis() - opened >= (managed ? 120000u : 180000u)) { respond(peer, "409 Conflict", "{}"); return; }
    airngin_wire::Profile next{};
    if (!airngin_wire::parseProfile(line, length, aes, managed, next)) { respond(peer, "400 Bad Request", "{}"); return; }
    if (!saveProfile(next)) { respond(peer, "500 Internal Server Error", "{}"); return; }
    respond(peer, "200 OK", "{\"status\":\"ok\"}");
    peer.stop();
    activate(next);
    finishProvisioning();
}
