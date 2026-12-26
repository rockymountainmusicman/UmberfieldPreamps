# Classic Inglewood

Three California preamps from the late 1950s with true pitch vibrato, on a 1930s linen postcard. A VST3, Audio Unit (Mac) and standalone app
by Umberfield Audio, for guitar and bass.

It is the preamp only: the tubes, the tone circuit, the vibrato and the phase inverter, up to the point where the power tubes take over.
Follow it with a power stage and a speaker cabinet (The Bulbs, then Cabby), or a real amp.

## The three amps
| Name | Circuit | Knobs |
|---|---|---|
| Inglewood '57 | The small combo, one vibrato stage | Volume, Tone, Speed, Depth |
| Torrance '59 | The big combo, two vibrato stages in a row | Volume, Treble, Bass, Mellow, Speed, Depth |
| Lubbock '58 | The stereo combo, a vibrato for each speaker | the same, and Stereo |

## Controls
* **Vibrato** bends the pitch itself, up and down, about 4 to 7 times a second. It is not tremolo, which only changes the loudness.
* **Speed** and **Depth**: how fast, and how far. At full depth the pitch moves by about 27, 60 and 42 cents either way on the three amps.
* **Stereo** (Lubbock '58): the two sides swing opposite ways. Put it on a stereo track to hear it.
* **Mellow** takes the highs well down.
* **Kick**: *Boost* is a clean lift after the amp. *Push* drives the amp's input harder, so it distorts.
* **Input** and **Output**: levels. 0 dBFS counts as 1 volt from the guitar.
* **The palms** sway with the vibrato, one for each side. **The pier lights** come on as the tubes run out of room.

## How it works
Every stage is solved from its circuit, the vibrato included. A tube splits the signal into two mirror images; a capacitor and a pair of
varistors, resistors that change with voltage, join them again. A slow tube oscillator swings the varistors, so the notes keep sliding earlier and
later. `Source/dsp/AmpCore.h` holds the parts any amp is made of, and `Inglewood.h` these amps; both are free of JUCE. It runs at four times the
sample rate (at 44.1 and 48 kHz) with no added latency reported.

Not measured on real amps: part values come from the factory drawings, and the varistors follow four published points for the original part. Reverb,
the second channel, power tubes and speakers are not included.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. JUCE 8.0.12 is AGPLv3 or commercial; see juce.com. The
ASIO headers it carries have Steinberg's own terms. Fonts: League Gothic and Josefin Sans (SIL Open Font License) and Yellowtail (Apache 2.0), texts in `assets`.

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
