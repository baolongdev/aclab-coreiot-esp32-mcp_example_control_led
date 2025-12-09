#ifndef XIAOZHIMCP_H
#define XIAOZHIMCP_H

#include <WebSocketMCP.h>
#include <ArduinoJson.h>

static class XiaoZhiMCP* _mcpInstance = nullptr;

class XiaoZhiMCP {
public:
    WebSocketMCP client;
    String endpoint;

    std::function<void(String dev, String st)> onSwitchCmd;
    std::function<String()> onStatusRequest;

    XiaoZhiMCP(const char* endpoint) : endpoint(endpoint) {
        _mcpInstance = this;
    }

    void begin() {
        client.begin(endpoint.c_str(), XiaoZhiMCP::onConnect);
    }

    void loop() {
        client.loop();
    }

private:
    static void onConnect(bool ok) {
        if (_mcpInstance) _mcpInstance->handleConnect(ok);
    }

    void handleConnect(bool ok) {
        Serial.println(ok ? "[MCP] Connected" : "[MCP] Disconnected");
        if (ok) registerTools();
    }

    void registerTools() {

        client.registerTool(
            "switch_control",
            "Điều khiển công tắc",
            R"({
                "type":"object",
                "properties":{
                    "device":{"type":"string"},
                    "state":{"type":"string","enum":["ON","OFF"]}
                },
                "required":["device","state"]
            })",
            [](const String& args){
                DynamicJsonDocument d(128);
                deserializeJson(d, args);

                String dev = d["device"];
                String st  = d["state"];

                if (_mcpInstance && _mcpInstance->onSwitchCmd)
                    _mcpInstance->onSwitchCmd(dev, st);

                return WebSocketMCP::ToolResponse("{\"success\":true}");
            }
        );

        client.registerTool(
            "switch_status",
            "Trạng thái 3 công tắc",
            R"({ "type":"object", "properties":{} })",
            [](const String& args){
                String json = "{}";

                if (_mcpInstance && _mcpInstance->onStatusRequest)
                    json = _mcpInstance->onStatusRequest();

                return WebSocketMCP::ToolResponse(json);
            }
        );

        Serial.println("[MCP] Tools OK");
    }
};

#endif
