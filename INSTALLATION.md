# Installing and testing 2.4.0-x7

[简体中文](INSTALLATION_zh-CN.md)

1. Back up your pre-upgrade settings, calibration and sequencer projects. Keep the firmware you are running now. The v20 settings saved by 2.4.0-x7 require a pre-upgrade backup when reverting to older firmware.
2. Build the x7 firmware using the [README](README.md#build-and-test), or use a verified firmware artifact from this repository matching the 2.4.0-x7 source. Unzip any artifact so you have the actual BIN.
3. Prepare a folder containing only the BIN you intend to flash and the official LinnStrument Updater. On macOS, drag the unzipped Updater app into that folder in Finder.
4. Connect LinnStrument directly via USB. In Global Settings, briefly tap **OS Update**, then open the Updater. Confirm that the filename shown is the intended x7 file before continuing. Keep USB and power connected until the update finishes.
5. On LinnStrument 200, check that **OS Version** shows `240-X7`. Test normal notes and pressure before enabling a custom mode.

## Check on the instrument

- Test native scale rows and their pitch slides with the custom layouts disabled.
- Check the layout switches in Global Settings, Scalar Swipe and exact-pitch LEDs, and Harpejji pitch direction, Split preview, Pitch/X and Switch 1/2.
- Test Dynamic Strum from each split. Change voicing during and between gestures. Release touches, switch modes and check for unwanted MIDI notes.
- Test Tap Tempo and both layout indicators after waking from sleep, including after an external MIDI Clock source stops.
- Reboot and check that calibration, presets and projects are present.

If the instrument misbehaves, use OS Update to return to a known-good firmware. If the panel is unresponsive, hold Global Settings while reconnecting USB to enter FWUP recovery. Follow [Roger Linn Design's updater procedure](https://www.rogerlinndesign.com/support/support-linnstrument-update-software).
