#ifndef SWITCHCONTROLLER_H
#define SWITCHCONTROLLER_H

class SwitchController {
public:
    int p1, p2, p3;

    SwitchController(int a, int b, int c) : p1(a), p2(b), p3(c) {}

    void begin() {
        pinMode(p1, OUTPUT);
        pinMode(p2, OUTPUT);
        pinMode(p3, OUTPUT);
    }

    void set(const String& devKey, const String& st) {
        bool on = (st == "ON");

        if (devKey == "POWER1") digitalWrite(p1, on);
        if (devKey == "POWER2") digitalWrite(p2, on);
        if (devKey == "POWER3") digitalWrite(p3, on);

        Serial.printf("[GPIO] %s = %s\n", devKey.c_str(), st.c_str());
    }
};

#endif
