#include "AirNginWire.h"

extern "C" {
#include "wire/airngin_provision_query.h"
}
#include <cassert>
#include <cstring>
#include <string>

int main() {
    const char *serial = "TEST0000000000";
    const char *profile=R"({"mqttBroker":"mqtt.example.org","mqttUser":"u","mqttPass":"p+%&","clientId":"id","modemSsid":"","modemPass":"","projectCode":"PROJECT","closeConfig":true})";
    const char hex[]="0123456789ABCDEF";
    std::string query="data=";
    for (const unsigned char c:std::string(profile)) { query += '%'; query+=hex[c>>4]; query+=hex[c&15]; }
    char decoded[1024]; size_t bytes;
    assert(airngin_provision_decode_query(query.c_str(),query.size(),decoded,sizeof decoded,&bytes));
    airngin_wire::Profile p{};
    assert(airngin_wire::parseProfile(decoded,bytes,false,false,p) && !strcmp(p.password,"p+%&"));
    assert(!airngin_wire::parseProfile(decoded,bytes,true,false,p));
    assert(!airngin_wire::parseProfile("{}",2,false,false,p) && !strcmp(p.client,"id"));
    std::string broken=std::string(profile).substr(0,strlen(profile)-1)+",\"mqttUser\":\"other\"}";
    assert(!airngin_wire::parseProfile(broken.data(),broken.size(),false,false,p));
    assert(!airngin_wire::parseProfile(decoded,bytes,false,true,p)); // Empty SSID in Direct profile.
    std::string managed(profile);
    const std::string ssidField = R"("modemSsid":")";
    managed.insert(managed.find(ssidField) + ssidField.size(), "FactoryWiFi");
    assert(airngin_wire::parseProfile(managed.data(),managed.size(),false,true,p));
    assert(!strcmp(p.ssid,"FactoryWiFi"));
    const char *message=R"({"deviceSerial":"TEST0000000000","data":"{\"key\":\"ch1\",\"value\":\"on\"}"})";
    airngin_wire::Command cmd{};
    assert(airngin_wire::parseCommand(message,strlen(message),serial,cmd) && !strcmp(cmd.value,"on"));
    assert(!airngin_wire::parseCommand(message,strlen(message),"TEST0000000001",cmd));
    assert(!airngin_wire::parseCommand(message,strlen(message)-1,serial,cmd));
    assert(airngin_wire::report(cmd.key,cmd.value,decoded,sizeof decoded));
    assert(!strcmp(decoded,R"([{"key":"ch1","value":"on"}])"));
    for (const char *sample : {R"({"deviceSerial":"TEST0000000000","data":"LIGHT_ON"})",
                               R"({"deviceSerial":"TEST0000000000","data":"{\"type\":\"command\",\"value\":\"LIGHT_ON\"}"})"}) {
        assert(airngin_wire::parseCommand(sample,strlen(sample),serial,cmd));
        assert(!strcmp(cmd.key,"command") && !strcmp(cmd.value,"LIGHT_ON"));
        assert(!airngin_wire::parseCommand(sample,strlen(sample),"TEST0000000001",cmd));
    }
    const char *bad = R"({"deviceSerial":"TEST0000000000","data":"{invalid"})";
    assert(!airngin_wire::parseCommand(bad,strlen(bad),serial,cmd));
}
