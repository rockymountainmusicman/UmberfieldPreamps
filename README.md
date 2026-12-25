# Umberfield Preamps

Amp style preamp plugins by Umberfield Audio. Each is a VST3, Audio Unit (Mac) and standalone app with its own installer, for guitar and bass.

| Preamp | Amps inside |
|---|---|
| [Classic Fullerton](ClassicFullerton) | Fender style |
| [Classic Dartford](ClassicDartford) | Vox AC30 style |
| [Classic Hanwell](ClassicHanwell) | Marshall style |
| [Classic Linden](ClassicLinden) | Ampeg style |

They model the preamp only. Follow them with a power stage and a speaker cabinet (The Bulbs, then Cabby), or a real amp. Names of real amps only
say which circuits were studied; no maker is connected with these plugins.

## Build
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
```
GitHub Actions builds the Windows, Mac and Linux installers on every push. To add a preamp, give it a folder and a line in
`installer/products.txt` and `installer/uninstaller/products.txt`.
