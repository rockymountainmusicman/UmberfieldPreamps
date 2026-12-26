# The Bumblebee

Three rare hand-built California amps, on a 1930s air race poster above a racer's cockpit. A VST3, Audio Unit (Mac) and standalone app by Umberfield Audio,
for guitar and bass.

## The amps
| Name | What it is | Its own controls |
|---|---|---|
| Hive '84, Clean and Drive | The classic layout. Drive adds two more tube stages after the clean ones: smooth, even and singing | Trim, Drive, Ratio, Deep, Jazz, Lift |
| Hive '97, Clean and Drive | The later layout: more open when clean, thicker when driven | Trim, Drive, and Treble, Middle and Bass after the drive |
| Meadow '76 | The big clean one. It stays clean almost all the way up | Low and High filters, Deep, Jazz |

## Controls
* **Volume, Treble, Middle, Bass** sit *before* the drive on all three amps, so they shape how it breaks up as well as the tone. Turn Bass down as you turn the
  drive up.
* **Trim** sets how much of the clean sound feeds the drive (on the real amps it is a small screw inside), **Drive** pushes the second drive stage, and **Ratio**
  sets how much of it goes on to the Master.
* **After the drive** (Hive '97 Drive): a second Treble, Middle and Bass that change the tone without changing the drive.
* **Low** and **High** (Meadow '76): seven steps each, from least to most.
* **Bright, Deep, Jazz, Lift**: sparkle at low Volume settings; a fuller middle (or bottom, on the Meadow); a rounder tone circuit; and a jump in level and drive that
  nearly takes the tone controls out.
* **Power tubes**: *Preamp* stops where the power tubes would take over, so follow it with a power stage and a cabinet (The Bulbs, then Cabby). *50 W* and *100 W* play on
  through two or four power tubes, so follow those with a cabinet only. The Meadow always uses all four. **Presence** works in those tubes, on the Hives.
* **Kick**: *Boost* is a clean lift after the amp. *Push* drives the amp's input harder, so it distorts.
* **Input** and **Output**: levels. 0 dBFS counts as 1 volt from the guitar.
* **The propeller** turns while you play, and **the exhaust flames** grow as the tubes run out of room.

## How it works
Every tube stage and tone circuit is solved from the circuit. `Source/dsp/AmpCore.h` holds the parts any amp is made of, `Bumblebee.h` these amps, and `PowerPair.h` the power
tubes with their feedback, transformer and speaker load. All are free of JUCE. It runs at four times the sample rate (at 44.1 and 48 kHz) with no added latency reported.

Not measured on real amps. No factory drawing was ever published, and each amp was built a little differently, so the part values come from hobbyists' tracings of
single amps: one from 1984, one from 1997, and one early big clean amp. The '84's Trim range follows that tracing. Estimates: the power tubes' bias, the output transformer, the
sag of the supply, the speaker load, and one unclear connection in the Meadow's Deep switch. The '97 was traced with a pair of a different power tube; here it shares the '84's.
Driven hard, the model gives about 110 watts at 100 W and 34 at 50 W, because the two tubes keep the four tubes' transformer. The input for active pickups, the effects loop and
the reverb are not included.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. JUCE 8.0.12 is AGPLv3 or commercial; see juce.com. The
ASIO headers it carries have Steinberg's own terms. Fonts: Righteous, Jost and Oleo Script Swash Caps (SIL Open Font License), texts in `assets`.

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
