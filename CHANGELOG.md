# Changelog

## 2.4.0-x7

- Ported Scalar Layout, Dynamic Strum, Harpejji and MIDI Clock recovery to upstream 2.4.0 build 077.
- Kept native scale-row bend scaling separate from the custom layouts.
- Added settings format v20 and migration from official 2.4.0 and previous GZver settings.
- Covered Dynamic Strum cleanup on MIDI Split-off and note release in User Firmware Mode.

## 2.3.4-x7

Based on LinnStrument OS 2.3.4.

- Added Harpejji Mode with corrected left-to-right and bottom-to-top pitch orientation.
- Preserved Harpejji pitch mapping while previewing split settings.
- Added Harpejji-only Switch 1/2 routing for split-targeted actions across both splits.
- Updated the release documentation in English and Chinese.

## 2.3.4-x6

Based on LinnStrument firmware 2.3.4.

- Added the optional 3x4 Scalar Layout with fixed horizontal +/-3-semitone and vertical +/-4-semitone geometry.
- Added scale-aware Scalar Swipe, exact-MIDI-note played LEDs, and the x5 Scalar Layout lighting behavior.
- Added per-split Dynamic Strum with symmetric left/right Voicing and Strum roles.
- Added voicing-aware eight-row mapping that preserves inversions, note order, and open voicings.
- Added Dynamic Sustain, per-gesture voicing Snapshot, Retrigger, and original Legato integration.
- Fixed Split/mode-switch cleanup and Global Settings recovery behavior.
- Dynamic Strum setting cycles OFF -> Classic Strum -> Dynamic Strum -> OFF by short press.

## 2.3.4-x5

- Initial hardware-tested Scalar Layout release based on LinnStrument OS 2.3.4.
- Added atomic played-note LED refreshes, exact-MIDI-note red overlays, and one-octave virtual Scalar register offset.

Earlier S01, S02, x3, and x4 builds were internal development iterations and are not part of the public release.
