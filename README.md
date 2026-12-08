# IR-Based Surface Detection System

A small Arduino project that reads a TCRT5000 infrared reflectance sensor and switches an LED according to the sensor reading.

## How it works

1. The Arduino reads the sensor's analog output on `A0`.
2. It samples the sensor every **100 milliseconds**.
3. The reading is compared with a configurable threshold.
4. The LED on digital pin `9` turns on when the code considers a surface detected; otherwise, it turns off.
5. The reading and detection state are printed to the Serial Monitor at 9600 baud.

## Components

- Arduino Uno
- TCRT5000 analog sensor module
- 1 LED
- 1 × 220 Ω resistor
- Jumper wires
- USB cable

## Wiring

See [`wiring.png`](wiring.png) for the wiring diagram. The editable vector version is [`wiring.svg`](wiring.svg).

| Component pin | Arduino Uno |
|---|---|
| TCRT5000 VCC | 5V |
| TCRT5000 GND | GND |
| TCRT5000 AO | A0 |
| LED anode (+), through a 220 Ω resistor | D9 |
| LED cathode (−) | GND |

**Important:** Keep the 220 Ω resistor in series with the LED. The diagram shows the resistor between Arduino D9 and the LED anode; placing it between the LED cathode and GND also works.

## Run the project

1. Connect the TCRT5000 module and LED as shown in the wiring diagram.
2. Open `ir_surface_detection.ino` in the Arduino IDE.
3. Select **Arduino Uno** and the correct serial port.
4. Upload the sketch.
5. Open **Tools → Serial Monitor** and set the baud rate to **9600**.
6. Move a light or dark surface close to the sensor. The reading and LED state should update approximately every 100 ms.

## Calibrate the detection threshold

The threshold value `500` in the sketch is only a starting point. Analog readings vary with the sensor module, surface, distance, and room lighting.

1. Open the Serial Monitor.
2. Note the readings with the sensor facing the background / no target.
3. Note the readings with the target surface at the intended distance.
4. Set `DETECTION_THRESHOLD` to a value between the two readings.
5. If the target gives a **lower** reading than the background, change `DETECT_WHEN_ABOVE_THRESHOLD` from `true` to `false`.

The LED should switch reliably between the two conditions after calibration.

## Files

```text
ir-surface-detection/
├── ir_surface_detection.ino
├── README.md
├── wiring.png
└── wiring.svg
```

## Notes

- This project uses the sensor module's **analog output (AO)**. If your board labels its analog pin differently, check the board's pin labels before connecting it.
- Keep the sensor at a consistent distance from the surface while testing.
- The project is intentionally kept small to demonstrate one sensor controlling one output.
