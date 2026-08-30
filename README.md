# TTArp

TTArp is a pure MIDI LV2 generative arpeggiator intended to trigger the native ISLA S2400 sample tracks. One instance is one independent layer; eight instances can be used on eight DSP/MIDI tracks. No audio is generated.

The initial implementation provides a fixed-allocation note pool, held/latch semantics, MIDI Atom input/output, seeded selection, sample/pitched/slice/chord mode foundation, order/up/down/up-down/random/random-other/brownian/random-walk styles, probability, gate, configurable channel/base note, and block-safe note-off scheduling.

## Build

`make` builds `dist/TTArp.lv2/TTArp.so` for the host compiler. `make arm64` uses the S2400 convention `aarch64-linux-gnu-g++ -march=armv8-a`. `make test` runs deterministic engine tests. The current workstation has no C++ compiler or LV2 validator installed, so compilation and ARM64 inspection require the development VM/toolchain.

## S2400 deployment

Copy the complete `TTArp.lv2` bundle to the S2400 LV2 bundle location, assign one instance to a DSP track, map the corresponding S2400 MIDI track to it, and configure the host's MIDI output if supported. Connect S2400 MIDI OUT to MIDI IN with a short DIN cable, enable incoming notes for the intended native sample tracks, and begin with channel 10/base note 36 for A1. Confirm one sample trigger before adding layers. Disable MIDI echo/notes-out paths that would feed generated notes back into TTArp; exact setting names must be confirmed on the target firmware.

## Current validation blocker

See [BLOCKER.md](BLOCKER.md): repository SSH access and VM authentication could not be established from this workstation, so no claim is made about S2400 MIDI-output routing or ARM64 compilation.
