#ifndef DEVICESWITCH_H
#define DEVICESWITCH_H

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

class DeviceSwitch {
public:
    String devKey;
    String token;
    String server;
    int port;

    WiFiClient espClient;  
    PubSubClient mqtt = PubSubClient(espClient);

    String state = "OFF";

    std::function<void(String, String)> onRpcReceived;

    DeviceSwitch(const char* devKey, const char* token,
                 const char* server="app.coreiot.io", int port=1883)
        : devKey(devKey), token(token), server(server), port(port) {}

    void begin() {
        mqtt.setServer(server.c_str(), port);
        mqtt.setCallback([this](char* topic, byte* payload, unsigned int len) {
            this->callback(topic, payload, len);
        });
    }

    void loop() {
        if (!mqtt.connected()) connect();
        mqtt.loop();
    }

    void connect() {
        String clientId = devKey + String("_") + String(random(10000,99999));

        while (!mqtt.connected()) {
            Serial.printf("[MQTT-%s] Connecting...\n", devKey.c_str());

            if (mqtt.connect(clientId.c_str(), token.c_str(), "")) {
                Serial.printf("[MQTT-%s] Connected!\n", devKey.c_str());
                mqtt.subscribe("v1/devices/me/rpc/request/+");
            } else {
                Serial.printf("[MQTT-%s] FAIL (%d)\n", devKey.c_str(), mqtt.state());
                delay(1200);
            }
        }
    }

    void publishState() {
        DynamicJsonDocument doc(64);
        doc[devKey] = state;

        String out;
        serializeJson(doc, out);

        Serial.printf("[MQTT-%s] SEND: %s\n", devKey.c_str(), out.c_str());
        mqtt.publish("v1/devices/me/telemetry", out.c_str());
    }

private:
    void callback(char* topic, byte* payload, unsigned int len) {
        String msg;
        for (int i = 0; i < len; i++) msg += (char)payload[i];

        Serial.printf("[MQTT-%s] RPC: %s\n", devKey.c_str(), msg.c_str());

        DynamicJsonDocument doc(256);
        deserializeJson(doc, msg);

        String method = doc["method"] | "";
        String st     = doc["params"]["state"] | "";

        if (method == "setPower" && onRpcReceived)
            onRpcReceived(devKey, st);

        int rpcId = doc["id"] | 0;

        DynamicJsonDocument resp(64);
        resp["success"] = true;

        String out;
        serializeJson(resp, out);
        mqtt.publish(("v1/devices/me/rpc/response/" + String(rpcId)).c_str(), out.c_str());
    }
};

#endif
