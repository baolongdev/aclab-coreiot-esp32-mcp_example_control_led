#ifndef LEDRGB_H
#define LEDRGB_H

#include <Adafruit_NeoPixel.h>

class LedRGB {
private:
    int pin;
    int count;
    Adafruit_NeoPixel* pixels;

public:
    int r = 0, g = 0, b = 0;

    LedRGB(int pin, int count = 1) : pin(pin), count(count) {
        pixels = new Adafruit_NeoPixel(count, pin, NEO_GRB + NEO_KHZ800);
    }

    void begin() {
        pixels->begin();
        setColor(0, 0, 0);
    }

    void setColor(int r, int g, int b) {
        this->r = r;
        this->g = g;
        this->b = b;

        pixels->setPixelColor(0, pixels->Color(r, g, b));
        pixels->show();

        Serial.printf("[LED] R=%d G=%d B=%d\n", r, g, b);
    }

    // TODO: Thêm các hiệu ứng LED (fade, rainbow, breathing)
};

#endif
