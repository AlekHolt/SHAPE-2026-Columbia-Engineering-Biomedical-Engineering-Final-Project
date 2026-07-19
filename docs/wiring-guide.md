# Wiring Guide

## PulseSensor → Elegoo UNO R3

| PulseSensor wire | UNO pin |
|---|---|
| Signal (purple) | A0 |
| + (red) | 5V |
| − (black) | GND |

## SSD1306 OLED (I2C) → Elegoo UNO R3

| OLED pin | UNO pin |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

The display's I2C address is `0x3C` (the common default for 128x64 SSD1306
modules; a few use `0x3D` — change `OLED_ADDRESS` in the sketch if the screen
stays blank).

## Notes

- Share a single GND rail on the breadboard between the sensor, the display,
  and the UNO.
- The PulseSensor's exposed circuitry should not touch metal or skin oils
  directly for long sessions — a small vinyl sticker over the back is the
  manufacturer's recommended fix.
- Keep sensor leads short; the analog signal is small and picks up noise from
  long unshielded runs.
