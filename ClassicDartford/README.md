# Classic Dartford

The preamp of a 1964 British 30 watt amp with Normal and Top Boost channels, next to a 1930s railway poster of the Kent town where such amps
were made. A VST3, Audio Unit (Mac) and standalone app by Umberfield Audio.

It is the preamp only: both channels, the phase inverter and the Cut control, up to the point where the power tubes take over. Follow it
with a power stage and a speaker cabinet (The Bulbs, then Cabby), or a real amp.

## Controls
* **Plug**: which channel the guitar goes into. *Top Boost* has the chime and bite, with its own Treble and Bass. *Normal* is one tube, plain
  and round. *Both* feeds the two at once, as with a jumper cable.
* **Normal Volume**, and **Top Boost Volume, Treble and Bass**. Treble and Bass lean on each other, as on the real amp: both up scoops the middle.
* **Cut**: turn it up to take highs away. It works for both channels, after everything else.
* **Kick**: *Boost* is a clean lift after the amp. *Push* drives the amp's input harder, so it distorts.
* **Jack**: input 2 halves the signal.
* **Input** and **Output**: levels. 0 dBFS counts as 1 volt from the guitar.
* **The train** makes more steam as the tubes run out of room.

## How it works
Every stage is solved from its circuit: Koren's triode equation, grid current, cathode capacitors, the cathode follower, the complete tone and
volume networks, and the phase inverter with Cut across its outputs. `Source/dsp/AmpCore.h` holds the parts any amp is made of, and
`Dartford.h` this amp; both are free of JUCE. It runs at four times the sample rate (at 44.1 and 48 kHz) with no added latency reported.

Not measured on a real amp: part values come from the factory drawings as transcribed by the Circuit Codex project (circuitcodex.com), and
its public domain tube fits are used. The tremolo channel, the power tubes and the speakers are not included.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. JUCE 8.0.12 is AGPLv3 or commercial; see juce.com. The
ASIO headers it carries have Steinberg's own terms. Font: Cabin (SIL Open Font License), text in `assets`.

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
