# SHAPE 2026 — Columbia Engineering
## Biomedical Engineering Final Project: Arduino Heartbeat Monitor

A live heart-rate monitor built on an Elegoo UNO R3. An optical pulse sensor on
the fingertip detects each heartbeat, and the current BPM is shown on a 128x64
OLED display in real time. Built for the SHAPE 2026 (Summer High School Academic
Program for Engineers) Biomedical Engineering track at Columbia University.

## How it works

The PulseSensor shines green light into the fingertip and measures how much is
reflected back. Each heartbeat pushes a pulse of blood through the capillaries,
which absorbs more light — this is photoplethysmography (PPG), the same
principle used by smartwatches and pulse oximeters. The PulseSensor Playground
library detects the rising edge of each pulse wave and computes beats per
minute, which the sketch renders on the OLED.

## Hardware

| Part | Role |
|---|---|
| Elegoo UNO R3 | Microcontroller (ATmega328P) |
| PulseSensor (pulsesensor.com) | Optical heartbeat sensor on A0 |
| SSD1306 OLED, 128x64, I2C | Live BPM display |
| Jumper wires + breadboard | Connections |
| USB-B cable | Power + programming |

Full wiring in [docs/wiring-guide.md](docs/wiring-guide.md); complete parts
list in [docs/parts-list.md](docs/parts-list.md).

## Repository layout

```
HeartbeatMonitor/     Arduino sketch
docs/                 Wiring guide, parts list, testing notes
logos/                Project logo concepts (SVG)
```

## Running it

1. Open `HeartbeatMonitor/HeartbeatMonitor.ino` in the Arduino IDE.
2. Install libraries: **PulseSensor Playground** and **Adafruit SSD1306**
   (Library Manager).
3. Select **Arduino Uno** and the board's port, then Upload.
4. Rest a fingertip gently on the sensor and hold still — BPM appears on the
   OLED after a few beats. The built-in LED blinks on every detected beat.

If readings are erratic, see [docs/testing-notes.md](docs/testing-notes.md)
for threshold tuning and troubleshooting.
