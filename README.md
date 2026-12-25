# Umberfield Preamps

Amp style preamp plugins by Umberfield Audio. Each is a VST3, Audio Unit (Mac) and standalone app with its own installer, for guitar and bass.

| Preamp | Amps inside |
|---|---|
| [Classic Fullerton](ClassicFullerton) | Eight American amps, 1946 to 1965, tweed and black panel |
| [Classic Dartford](ClassicDartford) | The British 30 watt chime amp of 1964 |
| [Golden Beast](GoldenBeast) | Three British stage amps, 1964 to 1982 |
| [Peggy](Peggy) | Three New York and New Jersey amps, 1961 to 1968, for guitar and bass |
| [Classic Inglewood](ClassicInglewood) | Three California amps with true pitch vibrato, 1957 to 1959, one of them in stereo |
| [Classic Petaluma](ClassicPetaluma) | Two many-voiced California amps, 1990 and 2007, with a five-band equalizer and a 5 or 50 watt switch |
| [The Bumblebee](TheBumblebee) | Three hand-built California amps, 1976 to 1997: two with smooth, singing drive and one big clean one, with a 50 or 100 watt switch |

They model the preamp only, apart from three switches that add power tubes (Peggy's Designer's Cut, and Power on Classic Petaluma and The Bumblebee). Follow them with a power stage and a speaker cabinet (The Bulbs, then Cabby), or a real amp. No amp maker is
connected with these plugins.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. To add a preamp, give it a folder and a line in
`installer/products.txt` and `installer/uninstaller/products.txt`.
