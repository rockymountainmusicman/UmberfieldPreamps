# Classic Hanwell

Three British stage preamps from 1964 to 1982 on one variety theatre bill, named after the west London suburb where they began. A VST3, Audio
Unit (Mac) and standalone app by Umberfield Audio.

It is the preamp only: the tubes, the tone circuit and the phase inverter, up to the point where the power tubes take over. Follow it with a
power stage and a speaker cabinet (The Bulbs, then Cabby), or a real amp.

## The three amps
| Name | Circuit | Knobs |
|---|---|---|
| Hanwell '64 | JTM45, the big American tweed built with British parts | Bright and Normal Volume, Treble, Middle, Bass |
| Bletchley '68 | 1987 and 1959 lead heads, two channels voiced far apart | the same |
| Milton Keynes '82 | 2204, the master volume head | Gain, Master, Treble, Middle, Bass |

## Controls
* **Plug**: *Bright*, *Normal*, or *Both* channels at once, as with a jumper cable. The '82 has one channel.
* **Kick**: *Boost* is a clean lift after the amp. *Push* drives the amp's input harder, so it distorts.
* **Jack**: input 2 halves the signal. On the '82 it skips the first tube, as the real low jack does.
* **Input** and **Output**: levels. 0 dBFS counts as 1 volt from the guitar.
* **The drum's red rays** burst further as the tubes run out of room.

## How it works
Every stage is solved from its circuit: Koren's triode equation, grid current, cathode capacitors, the cathode follower, the complete tone
and volume networks, and the phase inverter. `Source/dsp/AmpCore.h` holds the parts any amp is made of, and `Hanwell.h` these amps; both
are free of JUCE. It runs at four times the sample rate (at 44.1 and 48 kHz) with no added latency reported.

Not measured on real amps: part values come from the factory drawings as transcribed by the Circuit Codex project (circuitcodex.com), and
its public domain tube fits are used. The '64 matches the idle voltages printed on its drawing within 20 %; the later drawings print none, so
their supply voltages are estimates. Presence is not included, because it lives in the power amp's feedback. Neither are power tubes or speakers.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. JUCE 8.0.12 is AGPLv3 or commercial; see juce.com. The
ASIO headers it carries have Steinberg's own terms. Fonts: Alfa Slab One, League Gothic and Zilla Slab (SIL Open Font License), texts in `assets`.
