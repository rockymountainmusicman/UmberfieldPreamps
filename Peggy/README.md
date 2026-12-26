# Peggy

Three New York and New Jersey preamps from the 1960s in three acts. A VST3, Audio Unit (Mac)
and standalone app by Umberfield Audio, for guitar and bass.

It is the preamp only: the tubes, the tone circuit and the phase inverter, up to the point where the power tubes take over. Follow it with a
power stage and a speaker cabinet (The Bulbs, then Cabby), or a real amp.

## The three amps
| Name | Circuit | Knobs |
|---|---|---|
| Woodside '61 | A small guitar combo on octal tubes, dry path | Volume, Tone |
| Linden '68 | The big guitar combo, guitar channel | Volume, Treble, Bass, Ultra High |
| Flip Top '62 | The bass amp that folds into its own box | Volume, Treble, Bass, Ultra High, Ultra Low |

## Controls
* **Ultra High** lets highs hop over the Volume control. **Ultra Low** takes the middle and highs down.
* **Designer's Cut** (Flip Top '62) carries on past the preamp, the way the amp's designer later recommended it: power tubes on a solid state
  supply, a better speaker and a double baffle cabinet. Leave it off when a power stage or a cabinet plugin follows.
* **Kick**: *Boost* is a clean lift after the amp. *Push* drives the amp's input harder, so it distorts.
* **Input** and **Output**: levels. 0 dBFS counts as 1 volt from the guitar.
* **The footlights** come up as the tubes run out of room.

## How it works
Every stage is solved from its circuit: Koren's triode equation, grid current, a pentode, cathode capacitors, the complete tone
and volume networks, and the phase inverter. `Source/dsp/AmpCore.h` holds the parts any amp is made of, and `Peggy.h` these amps; both
are free of JUCE. It runs at four times the sample rate (at 44.1 and 48 kHz) with no added latency reported.

Not measured on real amps: part values come from the factory drawings as transcribed by the Circuit Codex project (circuitcodex.com), and
its public domain tube fits are used. Idle voltages match the ones printed on the drawings within 20 %, except at the Flip Top's driver,
where the printed values contradict each other. Reverb, tremolo and the second channel are not included. Neither are power tubes or speakers,
except in the Designer's Cut. Its power tubes, supply and wiring follow the factory drawing; the output transformer, the speaker, and the
cabinet's volume (65 litres) and tuning (60 Hz) are estimates, because no published figures were found.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. JUCE 8.0.12 is AGPLv3 or commercial; see juce.com. The
ASIO headers it carries have Steinberg's own terms. Fonts: Limelight and Josefin Sans (SIL Open Font License), texts in `assets`.

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
