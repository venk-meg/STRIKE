# STRIKE: working prototype

## What STRIKE is
STRIKE is my product design project: a gesture-controlled "inspiration recorder" for musicians.
Three rings are worn on the hand (index ring, thumb ring, mic ring). Simple gestures start and stop
recording and do basic edits, so a song idea can be captured without reaching for a phone.

Designed parts (from my portfolio):
- Index ring: IMU sensor, Bluetooth module, haptic motor, battery, flex PCB
- Thumb ring: magnet (index/thumb contact), battery, flex PCB
- Mic ring: MEMS mic, Bluetooth module, battery
- Haptics: short mild buzz, 75 ms, as confirmation feedback
- Basic gestures: slice, record, record while listening (start/stop), next/previous, delete
- Advanced gestures (combinations): trim beginning or end, re-record a part, record a harmony

## Design reference
Detailed specs (components, gestures, form, CMF, prototype part mapping) are in `strike-design-specs.md`.
Read it before hardware or gesture work. The original PDFs are in `docs/`; open them only for details
that aren't in the specs file, and read only the pages needed.

## Goal right now
Turn STRIKE from a concept into a working prototype, one step at a time.

## Hardware
- Laptop: ASUS TUF Dash 15 (Windows, NVIDIA GPU)
- Controller: Adafruit Feather (exact model to confirm)
- IMU: BNO085 9-axis breakout (I2C, Adafruit BNO08x library), also used for thumb-magnet detection
- Mic board (model to confirm; needed from step 2)
- Tools: Arduino IDE 2, Edge Impulse (gesture ML)

## Build plan
1. Feel a gesture: BNO085 wired to the Feather and strapped to my index finger, print IMU values,
   a finger flick turns the Feather's LED on. Then read the magnetometer change when the thumb magnet comes close.
2. The STRIKE moment: flick to start recording from the mic board, flick to stop, save the clip to the laptop.
3. Teach it my gestures: collect samples of record, slice and delete in Edge Impulse, train a model, run it on the board.
4. Add the details: 75 ms haptic buzz (DRV2605L breakout + small motor), thumb magnet detection
   with the BNO085's magnetometer, Bluetooth to phone or laptop.

Note: I already built a proof of concept (Arduino Uno + 9-axis IMU + thumb magnet + haptics) during the
project. See "Earlier proof of concept" in strike-design-specs.md. Build on what it already proved.
5. Shrink toward the real ring forms: custom PCB, battery, enclosure.

Current step: 1 (or Edge Impulse phone-sensor practice while the board is on its way).

## How I want to work
- I'm learning. I want to build things myself, so explain each step and why, in plain language.
- Go one small step at a time, and tell me how to check that each step worked before moving on.
- Keep it simple: one recommended way, not a list of options.
- When writing code, comment it so I can follow it, and keep sketches short.
