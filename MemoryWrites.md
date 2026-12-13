# Memory Writes - warrmmie

## 2026-12-06 - Initial build

### Project
- Separate plugin/module: `warrmmie` by Warrior Audio Labs.
- Purpose: extract digi dream drums output stage into its own accessible module.

### Confirmed by user
- Stereo pairs, left input mono-normalled when right not connected.
- Same controls/style as digi dream drums: Saturation + one-knob Compressor ("big drums" style).
- Inputs: Compressor input L/R, Saturation input L/R, Both stages input L/R.
- Outputs: Compressor output L/R, Saturation output L/R, Both stages output L/R.
- Both-stages path order: Saturation then Compressor.
- Keep saturation/compressor in digi dream drums too.

### Implementation
- Separate paths: saturation-only, compressor-only, both-stages.
- Same DSP algorithms as digi dream drums.
- RackAccess-friendly contiguous controls/ports.
- Build/dist passes.

### Dist
- `/Users/studiomac/Documents/open code projects/warrmmie/dist/Warrmmie-2.0.0-mac-arm64.vcvplugin`


## 2026-12-06 - Input/output level controls
- Added Input level and Output level (dB) per user request.
- Input level applies to all three input paths before processing.
- Output level applies to all three output paths after processing.
- Reset controls updated.
- Rebuilt and disted.
