# Classic Fullerton

Eight American amp preamps from 1946 to 1965 in one orange crate. A VST3, Audio Unit (Mac) and standalone app by Umberfield Audio,
named after Umberto's hand-built Classic Fullerton pedal.

It is the preamp only: the tubes, the Volume and the tone circuit, up to the point where the power tubes take over. Follow it with a
power stage and a speaker cabinet (The Bulbs, then Cabby), or a real amp.

## The eight amps
| Name | Circuit | Knobs |
|---|---|---|
| Radio Shop '46 | One of the first, in a hardwood box, on metal octal tubes | Volume, Tone |
| Front Porch '55 | The tiny 1950s practice amp | Volume |
| Juke Joint '55 | The 15 watt tweed | Volume and Tone, which lean on each other |
| Fullerton '57 | The small tweed | Volume, Tone |
| Dance Hall '58 | The big tweed with a cathode follower | Volume, Treble, Bass, Bright |
| Roadhouse '58 | The tweed bass amp with four tens that guitarists took over | Volume, Treble, Middle, Bass, Bright |
| Boardwalk '64 | The 22 watt black panel amp | Volume, Treble, Bass, Bright |
| Ballroom '65 | The big clean black panel amp | Volume, Treble, Middle, Bass, Bright |

## Controls
* **Heart**: *Tubes* runs the amp's own 12AX7 and 12AY7 tubes on their own high voltage. *Fetzer* puts a J201 JFET on 9 volts in
  every tube socket, biased by the Fetzer Valve's published rules, with the same tone circuits around it.
* **Kick**: *Boost* is a clean lift after the amp. *Push* drives the amp's input harder, so it distorts.
* **Jack**: input 2 halves the signal, as on the real amps. On Radio Shop '46, 1 is the microphone input and 2 the instrument input.
* **Input** and **Output**: levels. 0 dBFS counts as 1 volt from the guitar.
* **The sun** burns hotter as the tubes run out of room.

## How it works
Every stage is solved from its circuit: Koren's triode equation, grid current, cathode capacitors, and the complete tone and volume
networks, including how they load the tubes. `Source/dsp/AmpCore.h` holds the parts any amp is made of, and `TweedTone.h` the tone
circuits; both are free of JUCE. It runs at four times the sample rate (at 44.1 and 48 kHz) with no added latency reported.

Not measured on real amps or on Umberto's pedal: part values come from the factory drawings as transcribed by the Circuit Codex project
(circuitcodex.com), and its public domain tube fits are used. The Fetzer's JFET uses the example values on runoffgroove.com. Radio Shop '46
comes from a published tracing (robrobinette.com) with no voltages on it, so its supply voltage is an estimate. Nothing after the preamp (phase inverter, power tubes, feedback, reverb, tremolo) is included.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. JUCE 8.0.12 is AGPLv3 or commercial; see juce.com. The
ASIO headers it carries have Steinberg's own terms. Fonts: Barlow and Abril Fatface (SIL Open Font License) and Yellowtail (Apache 2.0),
texts in `assets`.

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
