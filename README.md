# 🎛️ Arduino Step Sequencer (4-Track / 8-Step Drum Machine)

A hardware-based step sequencer built with Arduino that lets you program and play back drum patterns in real time. This project simulates a classic groovebox-style workflow (similar to TR-style drum machines) using buttons, LEDs, and a piezo buzzer/speaker.

---

## Overview

This project allows you to:

- Program drum patterns step-by-step
- Switch between 4 instruments (kick, snare, hi-hat, clap)
- Move a cursor across an 8-step grid
- Toggle steps on/off in real time
- Play back sequences with synchronized timing
- Visualize patterns using LEDs

---

## Features

- 🎚 4 instrument tracks:
  - Kick
  - Snare
  - Hi-hat
  - Clap

- 8-step sequencer grid
- Play / Pause toggle
- Cursor-based editing system
- LED step visualization
- Real-time synthesized drum sounds
- Instrument selection indicator LED
- Debounced button input handling

---

##  Hardware Requirements

- Arduino Uno / Nano
- 8× LEDs (step indicators)
- 4–5× Push buttons
- Piezo buzzer or small speaker
- Resistors (220Ω for LEDs recommended)
- Breadboard + jumper wires

---

##  Pin Mapping

### Buttons

| Function            | Pin |
|---------------------|-----|
| Select Instrument   | D2  |
| Move Cursor Right   | D3  |
| Move Cursor Left    | D4  |
| Place Note          | D5  |
| Play / Pause        | A0  |

---

### Output

| Component            | Pin |
|---------------------|-----|
| Speaker / Buzzer     | A5  |
| Instrument LED       | A1  |

---

### Step LEDs (8-step grid)

| Step | Pin |
|------|-----|
| 1    | D6  |
| 2    | D7  |
| 3    | D8  |
| 4    | D9  |
| 5    | D10 |
| 6    | D11 |
| 7    | D12 |
| 8    | D13 |
