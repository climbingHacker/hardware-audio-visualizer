# Sound-Reactive 8×8 LED Matrix

A simple LED matrix Audio Visualizer built with a Waveshare RP2040-Zero and a KY-038 microphone sensor. The firmware samples the sensor’s analog output, runs an FFT, and displays the frequency magnitudes on a 64-pixel NeoPixel-compatible matrix, the Values are translated to hue.

<video src="demo.mp4" controls></video>
## Bill of materials

| Qty. | Item  | Example price |
|---:|---|----:|
| 1 | [Waveshare RP2040-Zero](https://openelab.io/products/rp2040-zero-a-pico) | €4.25 |
| 1 | [8×8 WS2812B RGB LED matrix](https://de.aliexpress.com/item/1005013254517446.html)  | €3.90 |
| 1 | [KY-038 microphone sound sensor](https://de.aliexpress.com/item/1005006465722707.html)  | €1.57 |
| 1 pack | [F-F Dupont jumper wires](https://de.aliexpress.com/item/1005006281276881.html) | €1.13  |


## Wiring

| From | Connect to |
|---|---|
| RP2040-Zero **GP8** | Matrix **DIN** / data input |
| External supply **+5 V** | Matrix **5 V** |
| External supply **GND** | Matrix **GND** |
| RP2040-Zero **GND** | Matrix **GND** and KY-038 **GND** |
| RP2040-Zero **3V3** | KY-038 **VCC** |
| KY-038 **AO** | RP2040-Zero **GP26 / ADC0** |

**Warning:** The matrix can draw to around 3.84 A at full white brightness, so use a good PSU not just your laptops USB port.

## Software

The supplied firmware is written for Platformio.

Clone the repository and open the Project in VSCode with PlatformIO.