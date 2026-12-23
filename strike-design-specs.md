# STRIKE design specs (from my U10 Technical Package)

Full PDFs are in `docs/`:
- `docs/VENKATESAM_MEGHA_U10_Technical.pdf` (46 pages): drawings, exploded views, components, batteries, CMF
- `docs/VENKATESAM_MEGHA_U10_Presentation.pdf` (17 pages): concept, user story, gestures, haptics
- `docs/VENKATESAM_MEGHA_U10_Portfolio_SDS.pdf` (250 pages): full process and research
Only open a PDF when a detail is not in this file, and read only the pages needed.

## Concept
Gesture-activated recorder for musicians: three rings on one hand capture an idea instantly,
with no phone. Works hands-free or directionally, alone or in a group.
User story: Tara, a songwriter (guitar and vocals). A phone is too slow and fiddly to start recording,
and recording harmonies over backing tracks on a phone is hard.

## Gestures
- Basic: slice, record, record while listening
- Actions: start/stop recording (hands-free or directional), start/stop listening,
  next/previous recording, delete recording
- Advanced (combinations): trim beginning, trim end, re-record a part, record a harmony,
  next/previous harmony
- Gesture design goals: intuitive, cultural/logical, easy to learn, prevent accidental activation
- Haptics: short mild buzz, 75 ms, as confirmation. Simple, intuitive, subtle.
- Companion app (minimal, not meant for daily use): memory, communication between rings,
  initial calibration, gesture guide, access recordings from cloud

## Rings and components (final design)
| Ring | Part | Model | Notes |
|---|---|---|---|
| Index | IMU (9-axis: accel, gyro, magnetometer) | TDK ICM-20948 | 3x3x1 mm; 3.11 mA full, 68.9 uA low. Magnetometer detects the thumb magnet |
| Index | Haptic motor (LRA) | Vybronics VG0832012 | 8 x 3.2 mm; 58 mA in use |
| Index | Haptic driver | TI DRV2605L-Q1 | I2C/PWM, built-in effects; 2.3 mA |
| Index | Bluetooth SoC | Nordic nRF52840 | 4.8 mA full, 0.4 uA low |
| Thumb | Magnet | 3 mm dia x 1 mm neodymium | No electronics |
| Mic | MEMS mic | Knowles SPH0641LM4H-1 | 3.5 x 2.65 x 0.98 mm; 620 uA full, 230 uA low |
| Mic | Bluetooth SoC | Nordic nRF52840 | same as index |
| Index, Mic | Battery | Custom curved LiPo (Grepow) | Min capacity: index 60 mAh, mic 20 mAh |
| All | PCB | Custom flex PCB, double-sided | 0.05 to 0.6 mm thick |

## Physical form and CMF
- C-ring shape, sized for a 20 mm finger diameter (resize inner circumference, keep height and thickness)
- Clear polycarbonate case 0.5 mm, silicone dip-coat skin 0.5 mm (soft, matte, translucent)
- Manufacturing: injection-moulded PC halves, heat-welded (no adhesives), silicone dip-coated
- Colours: black, white, darker pastels (#C3AAE0, #A0B780, #AA6152, #1571C0)
- Sizing: international ring sizes; in-between sizes by extra silicone coating

## Earlier proof of concept (portfolio pp. 141-147, 185-187)
- Built on an Arduino Uno + breadboard, sensor board strapped to the index finger in a knitted sleeve,
  3 x 1 mm magnet on a printed thumb ring
- IMU: 9-axis board read with the JY901 library (WitMotion-style, serial) -- accel + gyro for hand
  movement, magnetometer for thumb-magnet distance/orientation. Readings smoothed with running averages.
- Worked: simple gestures triggered haptic feedback. A small 3 x 1 mm magnet was enough.
- Haptics tests: 5 V buzz stronger than 3 V; balanced feedback 75-100 ms, 50 ms mild, 1 s too long;
  gaps 10-20 ms short, 100 ms long. LRA preferred over ERM (faster start/stop).
- Flex sensor test: detects finger bending, needs filtering (dropped from final design)
- Engineer feedback: "it will be expensive to manufacture and develop, but this will work"
- Plan for later: ML (e.g. TensorFlow) for gestures, plus a per-user calibration when first used

## Prototype parts (what I have)
- Controller: Adafruit Feather (exact model: TO CONFIRM from the board label, e.g. Feather nRF52840 Express/Sense)
- IMU: BNO085 9-axis breakout (accel + gyro + magnetometer, with onboard sensor fusion; I2C;
  Arduino library "Adafruit BNO08x"). Covers both hand-motion gestures and thumb-magnet detection.
- Mic: mic board (model: TO CONFIRM; not needed until step 2)
- Haptics: DRV2605L breakout + small LRA or coin motor (step 4)
- Battery: small flat LiPo plugged into the Feather's battery connector (step 5)
Note: these prototype parts are not in the Technical Package, which lists only the final production parts above.

## Note for step 5
Recheck the mic ring battery math before ordering batteries: it uses a mic current
(about 3.6 mA) that doesn't match the spec table (620 uA), and its Bluetooth low-power
energy figure looks too high.
