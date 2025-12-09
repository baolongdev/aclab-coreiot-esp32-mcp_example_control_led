#include "DeviceController.h"

DeviceController dev;

void setup() {
    Serial.begin(115200);

    WiFi.begin("convey", "convey12");
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(300);
    }
    Serial.println("\nWiFi OK!");

    dev.begin();
}

void loop() {
    dev.loop();
}
