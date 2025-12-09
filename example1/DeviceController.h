#ifndef DEVICECONTROLLER_H
#define DEVICECONTROLLER_H

#include "SwitchController.h"
#include "DeviceSwitch.h"
#include "XiaoZhiMCP.h"

class DeviceController {
public:
    SwitchController sw;

    DeviceSwitch d1;
    DeviceSwitch d2;
    DeviceSwitch d3;

    XiaoZhiMCP mcp;

    DeviceController()
        : sw(5, 6, 7),
          d1("POWER1", "V8szB3dh4rrO5xaNS8f3"),
          d2("POWER2", "t0KnsilIa0g4z4A2bwex"),
          d3("POWER3", "LnQUedl4KnmFZWxxPFIo"),
          mcp("wss://api.xiaozhi.me/mcp/?token=eyJhbGciOiJFUzI1NiIsInR5cCI6IkpXVCJ9.eyJ1c2VySWQiOjY0NjU4OSwiYWdlbnRJZCI6MTA0NjEyMSwiZW5kcG9pbnRJZCI6ImFnZW50XzEwNDYxMjEiLCJwdXJwb3NlIjoibWNwLWVuZHBvaW50IiwiaWF0IjoxNzY1MDc0ODA5LCJleHAiOjE3OTY2MzI0MDl9.UjJWyJvtIJyR7yFsNxu7YEm6KsHunyX9mTHzb8EvDRHU6JYsBguhVT8k9VkHuqQ1gJXFuzz5g4lIy75Bh20Y9g")
    {}

    void begin() {
        sw.begin();

        d1.begin();
        d2.begin();
        d3.begin();

        // RPC từ CoreIoT
        d1.onRpcReceived = [this](String dev, String st) { handleCmd(dev, st); };
        d2.onRpcReceived = [this](String dev, String st) { handleCmd(dev, st); };
        d3.onRpcReceived = [this](String dev, String st) { handleCmd(dev, st); };

        // Lệnh từ MCP
        mcp.onSwitchCmd = [this](String dev, String st) {
            handleCmd(dev, st);
        };

        // Trả trạng thái khi chatbot yêu cầu
        mcp.onStatusRequest = [this]() -> String {
            DynamicJsonDocument doc(256);
            doc["POWER1"] = d1.state;
            doc["POWER2"] = d2.state;
            doc["POWER3"] = d3.state;

            String json;
            serializeJson(doc, json);
            return json;
        };

        mcp.begin();
    }

    void loop() {
        d1.loop();
        d2.loop();
        d3.loop();
        mcp.loop();
    }

private:

    // ⭐⭐ MAP device ID
    String normalizeDevKey(String dev) {

        dev.toUpperCase();  // Nếu chatbot gửi 'power1'

        if (dev == "1" || dev == "POWER1") return "POWER1";
        if (dev == "2" || dev == "POWER2") return "POWER2";
        if (dev == "3" || dev == "POWER3") return "POWER3";

        return dev; // fallback
    }

    void handleCmd(const String& rawDev, const String& st) {

        String dev = normalizeDevKey(rawDev);

        // Điều khiển GPIO
        sw.set(dev, st);

        // Cập nhật trạng thái MQTT
        if (dev == "POWER1") {
            d1.state = st;
            d1.publishState();
        }
        else if (dev == "POWER2") {
            d2.state = st;
            d2.publishState();
        }
        else if (dev == "POWER3") {
            d3.state = st;
            d3.publishState();
        }

        Serial.printf("[STATE] %s = %s\n", dev.c_str(), st.c_str());
    }
};

#endif
