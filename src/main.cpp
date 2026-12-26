#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <arduinoFFT.h>

#define RGB_PIN 8
#define NUM_PIXELS 64

#define ADC_PIN 26 // GP26 (ADC0) on RP2040-Zero
#define SAMPLES 512
#define SAMPLING_FREQ 10000.0 // Hz (Max detectable frequency is half: 5000 Hz)

Adafruit_NeoPixel pixel(NUM_PIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);
int32_t out;

unsigned int samplingPeriodUs;
unsigned long microseconds;

double vReal[SAMPLES];
double vImag[SAMPLES];
double peakMag;

ArduinoFFT<double> FFT = ArduinoFFT<double>(vReal, vImag, SAMPLES, SAMPLING_FREQ);

static double runningMax = 50.0; // Start low so weak signals register immediately

void setup()
{
    Serial.begin(115200);

    pixel.begin();
    pixel.setBrightness(30); // Keep brightness low (0-255) to avoid blinding glare
    pixel.clear();
    pixel.show();
    analogReadResolution(12);
    samplingPeriodUs = round(1000000.0 / SAMPLING_FREQ);
}

void loop()
{
    // 1. Sample the analog pin at exact intervals
    for (int i = 0; i < SAMPLES; i++)
    {
        microseconds = micros();
        vReal[i] = analogRead(ADC_PIN);
        vImag[i] = 0;

        while (micros() - microseconds < samplingPeriodUs)
        {
            // Wait for next sample window
        }
    }

    // 2. Process FFT
    FFT.dcRemoval(); // Center signal around 0
    FFT.windowing(FFTWindow::Hamming, FFTDirection::Forward);
    FFT.compute(FFTDirection::Forward);
    FFT.complexToMagnitude();

    double x;
    double v;
    FFT.majorPeak(&x, &v);
    Serial.print(x, 6); // frequency
    Serial.print(" | ");
    Serial.println(v, 6); // magnitude

    runningMax *= 0.995; // decay
    if (runningMax < 40.0)
    {
        runningMax = 40.0; 
    }

    for (int i = 0; i < (SAMPLES / 8); i++)
    {
        peakMag = vReal[i*4];
        if (peakMag > runningMax)
        {
            runningMax = peakMag; // Jump up instantly on loud peaks
        }

        uint32_t hue;
        uint8_t val = 255;
        hue = map(constrain((long)peakMag, 15, (long)runningMax), 15, (long)runningMax, 10, 48000);
        if (peakMag < 15.0)
        { // Ignore baseline ADC noise below 15
            val = 0;
        }
        pixel.setPixelColor(i, pixel.ColorHSV(hue, 255, val));
    }
    pixel.show();
    Serial.println();
}
