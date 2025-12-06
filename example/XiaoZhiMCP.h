#ifndef XIAOZHIMCP_H
#define XIAOZHIMCP_H

#include <WebSocketMCP.h>
#include <ArduinoJson.h>

// Forward declaration
class XiaoZhiMCP;

// Biến static giữ instance hiện tại
static XiaoZhiMCP* _mcpInstance = nullptr;

class XiaoZhiMCP {
public:
    WebSocketMCP client;
    String endpoint;

    // Callback ra ngoài (điều khiển thiết bị)
    std::function<void(int,int,int)> onColorCommand;

    XiaoZhiMCP(const char* endpoint) : endpoint(endpoint) {
        _mcpInstance = this; // Lưu instance vào biến static
    }

    void begin() {
        client.begin(
            endpoint.c_str(),
            XiaoZhiMCP::connectionCallback   // STATIC callback
        );
    }

    void loop() {
        client.loop();
    }

private:

    // ---------- STATIC CALLBACK ----------
    static void connectionCallback(bool ok) {
        if (_mcpInstance) _mcpInstance->onConnection(ok);
    }

    // ---------- Non-static handler ----------
    void onConnection(bool ok) {
        Serial.println(ok ? "[MCP] Connected" : "[MCP] Disconnected");
        if (ok) registerTools();
    }

    // ---------- MCP TOOL REGISTRATION ----------
    void registerTools() {
        client.registerTool(
            "rgb_control",
            "Điều khiển LED RGB",
            R"({
                "type":"object",
                "properties":{
                    "r":{"type":"number"},
                    "g":{"type":"number"},
                    "b":{"type":"number"}
                },
                "required":["r","g","b"]
            })",
            [](const String& args) {
                DynamicJsonDocument doc(128);
                deserializeJson(doc, args);
                int r = doc["r"];
                int g = doc["g"];
                int b = doc["b"];

                if (_mcpInstance && _mcpInstance->onColorCommand)
                    _mcpInstance->onColorCommand(r, g, b);

                return WebSocketMCP::ToolResponse("{\"success\":true}");
            }
        );

        Serial.println("[MCP] Tools registered");
    }

    // TODO: Add more tools (status, telemetry, CoreIoT sync)
};

#endif
