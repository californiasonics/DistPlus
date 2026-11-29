# DistPlus - an MXR Distortion+ model on the Daisy Seed

A digital model of the MXR Distortion+ guitar pedal, written as an Arduino
sketch for the Electrosmith Daisy Seed. Each stage of the original circuit is
built from a simple filter or clipping function, so the code can be read
alongside the schematic. From the californiasonics YouTube channel.

## Watch the video

[![MXR Distortion+ on the Daisy Seed](https://img.youtube.com/vi/h58sXNZwoRI/hqdefault.jpg)](https://youtu.be/h58sXNZwoRI)

Video: https://youtu.be/h58sXNZwoRI

## Signal chain

The audio callback processes one sample at a time through these stages:

| Stage | Code | Circuit equivalent |
|-------|------|--------------------|
| Anti-alias low-pass, 12 kHz | `alias_cut` | Keeps high frequencies out of the gain stage |
| High-pass, 700 Hz | `pre_bass_cut` | Input coupling cap and gain-leg network that thin out the bass before clipping |
| Op-amp gain, 10 to 210 | `ampGain` | Non-inverting op-amp stage; the Drive pot sets the gain |
| Op-amp rail clipping, +4.0 / -0.5 | `ampPosClip`, `ampNegClip` | The op-amp running out of headroom (asymmetric) |
| High-pass, 10 Hz | `pre_diode_couple` | Output coupling cap, removes DC before the diodes |
| Diode clipping, +1.5 / -1.0 | `hard_clip_diode()` | The germanium clipping diodes to ground (asymmetric soft knee) |
| Low-pass, 15.9 kHz | `diode_cap_lpf` | 10 kΩ resistor and 1 nF cap at the output |

The mono result is sent to both the left and right outputs.

## Controls

| Knob | Daisy pin | Parameter |
|------|-----------|-----------|
| Drive | A1 | `drive_param`, sets the op-amp gain from 10 to 210 |
| Level | A2 | `level_param`, read but not yet applied to the output |

Wire each pot as a voltage divider: outer legs to 3V3 and GND, wiper to the
analog pin.

## Files

| File | What it does |
|------|--------------|
| `arduino/DistPlus/DistPlus.ino` | The complete sketch: filters, clipping and audio callback |

## Build and upload

1. Install the Arduino IDE and the **DaisyDuino** library (Library Manager).
2. Install the STM32 board support and select **Daisy Seed** as the board.
3. Open `arduino/DistPlus/DistPlus.ino`.
4. Put the Daisy in DFU mode (hold BOOT, tap RESET) and upload.
