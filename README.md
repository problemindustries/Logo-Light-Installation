# Logo Light Installation

![Logo Light](img/logo_light.webp)

A 16×16 WS2812B LED matrix driven by an ESP32, displaying my logo! Simple weekend project which happened accidentially when I figure oud I have all the materials for it.

Check out the full [article](https://problem-industries.com/projects/logo-light-installation/) on it.

## Hardware

| Part | Details |
|------|---------|
| **Microcontroller** | [Dasduino Connect Plus](https://soldered.com/) by Soldered (retired) — ESP32-WROVER-E |
| **LED matrix** | 16×16 WS2812B, find it on Aliexpress or something |
| **Diffuser** | [Adafruit LED Diffuser Sheet](https://www.adafruit.com/product/4594) |
| **Enclosure** | [3D-printable enclosure on Thingiverse](https://www.thingiverse.com/thing:6492828) |

## Software

**Arduino board definition:** use the standard `ESP32 Wrover Module` from [ESP32Arduino](https://github.com/espressif/arduino-esp32).

**Library:** [FastLED](https://github.com/FastLED/FastLED).

## Modes

| Mode | Description |
|------|-------------|
| **Static** | Logo rendered in warm white (default on boot) |
| **Wave** | Circular pulse ring expands outward from center, ~50 fps |

Press **IO0** to toggle between modes.

## Wiring

```
ESP32 GPIO 15  →  WS2812B Data In
ESP32 5V       →  WS2812B VCC
ESP32 GND      →  WS2812B GND
```

## Build & Flash

1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Add ESP32 board support via Boards Manager (`esp32` by Espressif)
3. Select board: **ESP32 Wrover Module**
4. Install **FastLED** via Library Manager
5. Open `problem_industries_logo_led_grid/problem_industries_logo_led_grid.ino`
6. Select correct port and flash

## License

Open source, as always. See [LICENSE](LICENSE).
