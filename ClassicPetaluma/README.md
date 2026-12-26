# Classic Petaluma

Two many-voiced preamps from northern California, inside a 1940s jukebox. A VST3, Audio Unit (Mac) and standalone app by Umberfield Audio, for
guitar and bass.

## The two amps
| Name | Voices | Its own controls |
|---|---|---|
| Depot '07 | Clean, Crunch, Blues, Burn | Contour, and the Power switch |
| River Town '90 | Rhythm 1, Rhythm 2, Lead | Five-band equalizer, Fat, Bright, Drive (Lead) |

## Controls
* **Gain, Treble, Middle, Bass, Master**: the tone controls come before most of the gain, so Treble adds drive and Bass can make it loose. Turn Bass
  down as you turn Gain up, and shape the lows with the equalizer, which comes after the gain.
* **Power** (Depot '07): *Preamp* stops where the power tubes would take over, so follow it with a power stage and a cabinet (The Bulbs, then Cabby). *5 W*
  plays one power tube alone in Class A, and *50 W* plays two together. Follow those two with a cabinet only.
* **Contour** (Depot '07): one knob that lifts the lows and highs and scoops the middle.
* **Five bands** (River Town '90): 80, 240, 750, 2200 and 6600 Hz, as bubble tubes. Double-click one to centre it.
* **Kick**: *Boost* is a clean lift after the amp. *Push* drives the amp's input harder, so it distorts.
* **Input** and **Output**: levels. 0 dBFS counts as 1 volt from the guitar.
* **The record** turns while you play, and **the bulbs** light toward the middle as the tubes run out of room.

## How it works
Every tube stage, tone circuit and equalizer coil is solved from the circuit. `Source/dsp/AmpCore.h` holds the parts any amp is made of, `Petaluma.h` these
amps, `GraphicEq.h` both equalizers, and `PowerHouse.h` the power tubes with their feedback, transformer and speaker load. All are free of JUCE. It runs at
four times the sample rate (at 44.1 and 48 kHz) with no added latency reported.

Not measured on real amps: part values come from the factory drawings. The output transformer, the sag of the supply, the speaker load and the River Town's
knob tapers are estimates, because the drawings do not give them. Driven hard, the model gives about 53 watts at 50 W and just under 4 at 5 W. Reverb, the
effects loops and the River Town's own power stage are not included.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. JUCE 8.0.12 is AGPLv3 or commercial; see juce.com. The
ASIO headers it carries have Steinberg's own terms. Fonts: Monoton and Josefin Sans (SIL Open Font License), Yellowtail and Special Elite (Apache 2.0), texts in `assets`.

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
