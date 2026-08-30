# Validation blockers

Date: 2026-08-30

* `git ls-remote git@github.com:TTplugs/TTArp.git` returned `Permission denied (publickey)` from this workstation. No private key was inspected or exposed.
* SSH to `asier@10.10.20.61` returned `Permission denied (publickey,password,keyboard-interactive)`; therefore the prior S2400 VM toolchain could not be inspected or used.
* The local workstation has CMake and Git but no `g++`, `clang++`, `lv2ls`, `lv2info`, `lv2_validate`, or `lv2lint` in PATH.

Not yet tested: binary architecture, TTL validation, plugin discovery, S2400 Atom output acceptance, physical DIN transmission, or native sample triggering. The smallest operator action is to restore non-interactive access to the existing VM (or provide an approved connected session), then run `make arm64`, `file dist/TTArp.lv2/TTArp.so`, and the available LV2 validation tools. Hardware testing must then connect MIDI OUT to MIDI IN and verify an input note 35 produces output note 36/A1.
