# ZeroDesk

An open-source Arduino DAW control surface you can build for under $15 in components. Professional controllers cost $150–600 and are hard to get in many places.

## Features
- 4 channel faders (10K rotary pots), smoothed with an 8-sample average and 2-step deadband
- Play, Stop and Record buttons with 15 ms debounce
- 0.96" I2C OLED showing a 4-channel mixer view and transport status
- Works with Reaper, Ableton, Logic, Cakewalk by BandLab and Cubase

## Build
1. Wire the parts as shown in [docs/WIRING.md](docs/WIRING.md).
2. In the Arduino IDE, install **Adafruit SSD1306** and **Adafruit GFX**.
3. Upload `firmware/ZeroDesk/ZeroDesk.ino` to an Arduino Uno.
4. Run [Hairless MIDI](https://projectgus.github.io/hairless-midiserial/) at **115200 baud**, routed to a virtual MIDI port (loopMIDI on Windows, IAC Driver on macOS).
5. Select that port in your DAW and use MIDI Learn to assign the controls.

| Control | MIDI CC (channel 1) |
|---|---|
| Faders 1–4 | 20–23 |
| Play / Stop / Record | 115 / 116 / 117 |

## Roadmap
- v1.1: per-channel mute and solo
- v1.2: Volume / EQ / Pan modes
- v2.0: 8 channels
- v3.0: wireless MIDI

## Author
Akinola Mofiyinfoluwa Emmanuel. Released under the [MIT License](LICENSE).
