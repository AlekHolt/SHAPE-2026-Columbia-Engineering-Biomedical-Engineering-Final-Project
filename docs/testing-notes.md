# Testing & Troubleshooting Notes

## Test procedure

1. Upload the sketch and open Serial Monitor at 9600 baud.
2. Rest a fingertip flat on the sensor face — light pressure, don't squeeze.
   Squeezing blanches the capillaries and kills the signal.
3. Hold still ~10 seconds. Expect "Heart rate: NN BPM" lines and the OLED
   updating on each beat.
4. Sanity-check against a manual pulse count (beats in 15 s × 4) or a
   smartwatch. Agreement within ±5 BPM at rest is normal for PPG.

## Threshold tuning

`THRESHOLD` in the sketch (default 550) is the analog level that separates a
beat's rising edge from noise:

- **Missed beats / BPM too low** → lower the threshold (try 530).
- **Double-counting / BPM way too high** → raise it (try 570–600).

The sensor idles near ~512 (mid-scale of the 10-bit ADC) with no finger.

## Common issues

| Symptom | Likely cause | Fix |
|---|---|---|
| OLED blank, "OLED screen not found" on Serial | Wrong I2C address or SDA/SCL swapped | Try 0x3D; check A4=SDA, A5=SCL |
| BPM jumps wildly | Finger moving or pressing too hard | Strap the sensor, relax the hand |
| No beats at all | Sensor wired to wrong pin, or dead sensor | Confirm Signal→A0; watch raw values with AnalogRead |
| Readings only work sometimes | Ambient light leaking into sensor | Shade the fingertip or dim room lights |

## Validation results

_(fill in during lab sessions)_

| Date | Subject | Manual count (BPM) | Device (BPM) | Error |
|---|---|---|---|---|
| | | | | |
