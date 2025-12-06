#ifndef DEVICECONTROLLER_H
#define DEVICECONTROLLER_H

#include "LedRGB.h"
#include "CoreIoTMQTT.h"
#include "XiaoZhiMCP.h"

class DeviceController {
public:
    LedRGB led;

    // FIXED: MQTT host + token cho app.coreiot.io
    CoreIoTMQTT mqtt;
    XiaoZhiMCP mcp;

    DeviceController()
        : led(8, 1),
          mqtt("app.coreiot.io", 1883, "Rr4D9ogf1qQWBM9JKLHd"),
          mcp("wss://api.xiaozhi.me/mcp/?token=eyJhbGciOiJFUzI1NiIsInR5cCI6IkpXVCJ9.eyJ1c2VySWQiOjY0NjU4OSwiYWdlbnRJZCI6MTA0NjEyMSwiZW5kcG9pbnRJZCI6ImFnZW50XzEwNDYxMjEiLCJwdXJwb3NlIjoibWNwLWVuZHBvaW50IiwiaWF0IjoxNzY1MDQwNzYyLCJleHAiOjE3OTY1OTgzNjJ9.SxSNp_gItUT9p30D3oDNzxYa_VvTUjMEyqgrI4rYq2if83-qrm-b199AAbcrV43Et9YvoOn_wVUgQJb5fuW3iw")    // TODO: thay token MCP
    {}

    void begin() {
        Serial.println("=== Device Controller Started ===");

        led.begin();
        mqtt.begin();
        mcp.begin();

        // ================= MQTT RPC Callback =================
        mqtt.onRpcReceived = [this](JsonDocument& doc) {

            // Kiểm tra xem RPC có đúng method không
            if (!doc.containsKey("method")) return;

            String method = doc["method"].as<String>();

            if (method == "setColor") {
                int r = doc["params"]["r"] | 0;
                int g = doc["params"]["g"] | 0;
                int b = doc["params"]["b"] | 0;

                led.setColor(r, g, b);
                sendTelemetry();
            }

            // TODO: Thêm RPC mới (effect, blink…)
        };


        // ================= MCP Tool Callback =================
        mcp.onColorCommand = [this](int r, int g, int b) {
            led.setColor(r, g, b);
            sendTelemetry();
        };
    }


    void loop() {
        mqtt.loop();
        mcp.loop();
    }

private:

    void sendTelemetry() {
        DynamicJsonDocument doc(128);
        doc["r"] = led.r;
        doc["g"] = led.g;
        doc["b"] = led.b;
        mqtt.sendTelemetry(doc);
    }

    // TODO: Thêm chống spam telemetry bằng state caching
};

#endif
