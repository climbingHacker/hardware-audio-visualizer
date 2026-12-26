#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// Waveshare RP2040-Zero onboard WS2812 RGB LED is on GP16
#define RGB_PIN 16
#define NUM_PIXELS 1

Adafruit_NeoPixel pixel(NUM_PIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);
int32_t out;

void setup()
{
    Serial.begin(115200);

    pixel.begin();
    pixel.setBrightness(30); // Keep brightness low (0-255) to avoid blinding glare
    pixel.clear();
    pixel.show();
    analogReadResolution(12);
}

void loop()
{
    out = analogRead(26);
    Serial.println(out);
    // pixel.setPixelColor(0, pixel.Color(255, 0, 0));
    // pixel.show();
    delay(10);

    // Serial.println("Color: Green");
    // pixel.setPixelColor(0, pixel.Color(0, 255, 0));
    // pixel.show();
    // delay(500);

    // Serial.println("Color: Blue");
    // pixel.setPixelColor(0, pixel.Color(0, 0, 255));
    // pixel.show();
    // delay(500);
}
