# linnstrument-firmware-GZver

[简体中文](README_zh-CN.md)

**2.4.0-x7** is GZ_Beatz's unofficial LinnStrument firmware, based on Roger Linn Design's [2.4.0 release source](https://github.com/rogerlinndesign/linnstrument-firmware/tree/2.4.0). It brings the GZver performance modes to the 2.4.0 firmware, including its native scale rows and single-channel pressure sources.

## Play

| Feature | Controls and behavior |
| --- | --- |
| **3×4 Scalar Layout** | On LinnStrument 200, tap the bottom pad of column 19 in Global Settings. The grid moves by three semitones horizontally and four vertically, with a virtual octave-down offset. Swipes retrigger successive notes of the selected scale. The red feedback marks matching MIDI pitches at the same octave. |
| **Dynamic Strum** | Turn on Split, then tap **Per-Split Settings → Special → Strum** to cycle Off → Classic → Dynamic → Off. The chosen split is the white strum surface, and the opposite split supplies the silent voicing. The eight rows use a snapshot taken at the start of each strum, with sustain, retrigger and Legato behavior. |
| **Harpejji Mode** | On LinnStrument 200, tap the bottom pad of column 20 in Global Settings. Turn the instrument with the function buttons nearest you. Pitch rises left to right and bottom to top. Set Played Touch to **SAME** for matching-pitch lights. In One Channel mode, Pitch/X starts temporarily off and can be re-enabled per split. Split-targeted Switch 1/2 assignments address both splits while this layout is enabled. |

The two layout switches are mutually exclusive. An enabled switch is steady white, and a disabled switch pulses blue with Tap Tempo. Normal MIDI performance reports the played pitch. [User Firmware Mode](user_firmware_mode.md) reports the pad's physical row and column in place of musical pitch.

## Install and verify

Use the [installation and hardware checklist](INSTALLATION.md). The panel shows **240-X7** on LinnStrument 200. The 2.4.0-x7 build has passed desktop regression checks and Arduino Due compilation. Real-hardware playability still needs verification, especially on LinnStrument 128, which lacks the two custom layout entry pads.

Builds and test results are available in [GitHub Actions](https://github.com/gzproduction95-a11y/linnstrument-firmware-GZver/actions). The previous [2.3.4-x7 release](https://github.com/gzproduction95-a11y/linnstrument-firmware-GZver/releases/tag/v2.3.4-x7) and its [documentation](https://github.com/gzproduction95-a11y/linnstrument-firmware-GZver/tree/v2.3.4-x7) remain available.

The settings format is **v20**. Back up settings, calibration and sequencer projects before flashing. Older firmware needs a pre-upgrade backup to recover those settings. When turning Split off by MIDI during Dynamic Strum, lift your fingers first. A pad held through that change can be picked up as a new normal note.

## Build and test

Use Go 1.25+, Arduino CLI and Arduino SAM Boards **1.6.12**. Place the checkout in a folder named `linnstrument-firmware` for the Arduino sketch builder. The target is Arduino Due (Native USB Port).

~~~sh
arduino-cli core install arduino:sam@1.6.12
go run ./tools/linnstrument test
go run ./tools/linnstrument build
~~~

See [contributor instructions](CONTRIBUTING.md), [Virtual LinnStrument](tools/virtual/README.md), [MIDI reference](midi.md) and the [changelog](CHANGELOG.md).

## Credits and license

Special thanks to Roger Linn and the entire LinnStrument / Roger Linn Design team for creating LinnStrument and making its firmware openly available for modification and experimentation.

Mike Gao’s Polyplayground app inspired the 3×4 Scalar Layout. GZ_Beatz maintains this fork. It is independently developed and unsupported by Roger Linn Design. [Apache License 2.0](LICENSE.txt)
