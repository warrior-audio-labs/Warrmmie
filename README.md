# warrmmie

This is warrmmie A modular plugin for VCV Rack. Digidream drums has a particularly unique final compression and saturation stage. I wanted to make use of it in other places, and this is the module that allows me to do that. It is called warrmmie. A combination of a saturator and a compressor Insert it anywhere into your rack to make everything sound big and warm. It was vibe coded with AI, open code specifically. I am not a software developer and I do not claim to be. If you are a user, then feel free to enjoy this plugin and submit any bug reports or errors you may find. If you are a developer and feel that you can make a meaningful improvement or contribution to this project, then please submit your contributions for review.

An accessible stereo saturation and compressor output stage module for VCV
Rack, built RackAccess-first. Three parallel stereo paths — compressor only,
saturation only, and both stages in series — share Input Level, Saturation,
Compressor, and Output Level controls spoken in real units, so a mix bus can
be auditioned dry-ish, saturated, compressed, or fully warmed-up without
patching anything over.

## Using warrmmie with VoiceOver and RackAccess

Four knobs, every one speaking real values:

- **Input level** — −60 to +24 dB, spoken in dB.
- **Saturation** — 0–100%, spoken percent.
- **Compressor** — 0–100%, spoken percent.
- **Output level** — −60 to +24 dB, spoken in dB.

**Ports (three stereo paths, use any or all at once):**

- **Compressor input left (mono)** / **Compressor input right** →
  **Compressor output left/right** — compression only.
- **Saturation input left (mono)** / **Saturation input right** →
  **Saturation output left/right** — saturation only.
- **Both stages input left (mono)** / **Both stages input right** →
  **Both stages output left/right** — compressor and saturation in series.

All three paths share the Input Level, Saturation, Compressor, and Output
Level controls, so one set of knobs drives whichever outputs you patch —
handy for A/B comparisons or parallel processing in a live set.

## Controls reference

| Control | Range | Default | Spoken value |
|---|---|---|---|
| Input level | −60 to +24 dB | 0 dB | dB |
| Saturation | 0–100% | 0% | percent |
| Compressor | 0–100% | 0% | percent |
| Output level | −60 to +24 dB | 0 dB | dB |

## Ports

Compressor Input L/R → Compressor Output L/R; Saturation Input L/R →
Saturation Output L/R; Both Stages Input L/R → Both Stages Output L/R.
Left inputs are mono-capable (a single cable drives both sides of that path
where the port name says mono).

## Building from source

Requirements: [VCV Rack](https://vcvrack.com/) 2.x and the
[Rack SDK](https://vcvrack.com/downloads/) for your platform, plus GNU Make and a
C++11 compiler. This plugin has no extra dependencies.

```
export RACK_DIR=/path/to/Rack-SDK
make            # build plugin.dylib / plugin.dll / plugin.so
make dist       # create dist/Warrmmie-<version>-<os>-<cpu>.vcvplugin
make install    # build and install into your Rack user plugins folder
```

On Windows, build inside MSYS2 (mingw64 shell) with the Windows Rack SDK.
GitHub Actions builds all four packages (macOS x64 and ARM64, Windows x64,
Linux x64) on every push; pushing a tag such as `v2.0.0` publishes them as a
GitHub Release (the tag must match the version in `plugin.json`).

## Installation

Manual install: unzip the `.vcvplugin` package into Rack’s user plugins folder
(`Documents/Rack2/plugins-mac-arm64/` on macOS ARM64, `plugins-win-x64/` on
Windows, `plugins-lin-x64/` on Linux), then restart Rack. Or use `make install`
when building from source.

## Licence

warrmmie is free software under the **GNU General Public License v3.0 or
later** (see the `LICENSE` file). Original implementation; no third-party code
or content is included.
