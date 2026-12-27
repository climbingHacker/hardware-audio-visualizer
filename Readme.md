# Sound-Reactive 8×8 LED Matrix

A simple LED matrix Audio Visualizer built with a Waveshare RP2040-Zero and a KY-038 microphone sensor. The firmware samples the sensor’s analog output, runs an FFT, and displays the frequency magnitudes on a 64-pixel NeoPixel-compatible matrix, the Values are translated to hue.

https://github.com/user-attachments/assets/3d0dee57-8f16-4900-ac2b-bfdcbba3191e

## Bill of materials

| Qty. | Item | price |
|---:|---|----:|
| 1 | [RP2040-Zero](https://de.aliexpress.com/item/1005010706978212.html) | $3.55 |
| 1 | [KY-038 microphone sound sensor](https://de.aliexpress.com/item/1005006465722707.html) | $1.52 |
| 50 | [Worldsemi WS2812B-V6](https://www.lcsc.com/product-detail/C52917433.html?s_z=s_q_t_WS2812B) | $3.42 |
| 1 | [PCB](https://cart.jlcpcb.com/quote) | $2 |
| 1 | Total | $10.49 |

## Software

The firmware is written for Platformio.

Clone the repository and open the Project in VSCode with PlatformIO to upload or simply put `firmware.uf2` on the flash device that appears when you plug in your RP2040 with boot pressed.

## PCB Screenshot

![PCB Screenshot](pcb.png)

## Schematic Screenshot

![Schematic Screenshot](schematic.png)

## PCB Rendering

![3D view Screenshot](3d-view.png)
