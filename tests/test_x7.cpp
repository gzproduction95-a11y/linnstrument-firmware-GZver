TEST(gzver_custom_geometry_ignores_native_scale_rows) {
  srSetup(SR_C_MAJOR);
  CHECK_EQ(transposedNote(LEFT, 2, 0), 33);
  setCustomLayoutMode(HARPEJJI_LAYOUT_HARPEJJI);
  CHECK_EQ(transposedNote(LEFT, 2, 0), 45);
  CHECK_EQ(transposedNote(LEFT, 2, 7), 31);
  CHECK_EQ(getNoteNumColumn(LEFT, 45, 0), 2);
  linn::select(2, 0);
  CHECK_EQ(scaleRowsPitchX(171), 171);
  setCustomLayoutMode(HARPEJJI_LAYOUT_SCALAR_3X4);
  CHECK_EQ(cellTransposedNote(LEFT), 21);
  CHECK_EQ(transposedNote(LEFT, 1, 0), 18);
  setCustomLayoutMode(HARPEJJI_LAYOUT_NORMAL);
  CHECK_EQ(transposedNote(LEFT, 2, 0), 33);
}

TEST(gzver_clock_recovers_after_silence_and_sleep) {
  linn::reset();
  midiClockStatus = midiClockOn;
  lastMidiClockTime = micros();
  host::advanceMicros(2000001);
  handleMidiInput(micros());
  CHECK(!isSyncedToMidiClock());
  midiClockStatus = midiClockOn;
  lastMidiClockTime = micros();
  activateSleepMode();
  CHECK(!isSyncedToMidiClock());
  CHECK_EQ(lastMidiClockTime, 0u);
}

TEST(gzver_upgrade_preserves_native_scale_and_pressure_settings) {
  linn::reset();
  ConfigurationV18 old = {};
  old.device.version = 18;
  old.device.calibrated = true;
  old.settings.global.removedNotes[0] = SR_C_MAJOR;
  old.preset[2].global.removedNotes[3] = SR_C_PENTATONIC;
  old.settings.split[LEFT].sourceForZ = loudnessSourceHighest;
  old.project.tempo = 133;
  Device.harpejjiLayoutEnabled = true;
  CHECK(upgradeConfigurationSettings(sizeof(old), (byte*)&old));
  CHECK_EQ(Device.version, 20);
  CHECK(Device.calibrated);
  CHECK(!Device.harpejjiLayoutEnabled);
  CHECK_EQ(Global.removedNotes[0], SR_C_MAJOR);
  CHECK_EQ(config.preset[2].global.removedNotes[3], SR_C_PENTATONIC);
  CHECK_EQ(Split[LEFT].sourceForZ, loudnessSourceHighest);
  CHECK_EQ(Project.tempo, 133);
}

TEST(gzver_upgrade_preserves_published_x7_layout_and_strum) {
  linn::reset();
  ConfigurationV19GZ old = {};
  old.device.version = 19;
  old.device.calibrated = true;
  old.device.harpejjiLayoutEnabled = true;
  old.device.calCrc = 0x77112233;
  old.settings.split[LEFT].strum = STRUM_DYNAMIC;
  old.settings.split[RIGHT].sendX = true;
  old.preset[4].split[RIGHT].strum = STRUM_DYNAMIC;
  old.preset[4].split[RIGHT].transposeOctave = -12;
  Global.removedNotes[0] = SR_C_MAJOR;
  CHECK(upgradeConfigurationSettings(sizeof(old), (byte*)&old));
  CHECK_EQ(Device.version, 20);
  CHECK(Device.calibrated);
  CHECK(Device.harpejjiLayoutEnabled);
  CHECK_EQ(Device.calCrc, 0x77112233u);
  CHECK_EQ(Split[LEFT].strum, STRUM_DYNAMIC);
  CHECK(Split[RIGHT].sendX);
  CHECK_EQ(config.preset[4].split[RIGHT].strum, STRUM_DYNAMIC);
  CHECK_EQ(config.preset[4].split[RIGHT].transposeOctave, -12);
  CHECK_EQ(Global.removedNotes[0], 0);
  CHECK_EQ(Split[RIGHT].sourceForZ, loudnessSourceLast);
}

TEST(gzver_dynamic_strum_keeps_a_voicing_until_gesture_ends) {
  linn::reset();
  Global.splitActive = true;
  setDynamicStrumMode(RIGHT, STRUM_DYNAMIC);
  srSent();
  srPress(1, 0);
  CHECK(srNoteOns(srSent()).empty());
  srPress(Global.splitPoint, 0);
  CHECK(srNoteOns(srSent()) == std::vector<int>{30});
  linn::release(1, 0);
  srPress(3, 0);
  srPress(Global.splitPoint, 1);
  CHECK(srNoteOns(srSent()) == std::vector<int>{42});
  linn::release(Global.splitPoint, 0);
  linn::release(Global.splitPoint, 1);
  srPress(Global.splitPoint, 0);
  CHECK(srNoteOns(srSent()) == std::vector<int>{32});
  setDynamicStrumMode(RIGHT, STRUM_OFF);
  CHECK(srNoteOffs(srSent()) == (std::vector<int>{30, 32, 42}));
}

TEST(gzver_dynamic_strum_split_off_releases_notes_and_touch_bits) {
  linn::reset();
  Global.splitActive = true;
  setDynamicStrumMode(LEFT, STRUM_DYNAMIC);
  byte voicingCol = Global.splitPoint;
  srPress(voicingCol, 0);
  srPress(1, 0);
  CHECK(srNoteOns(srSent()) == std::vector<int>{30 + voicingCol - 1});
  linn::midiInNrpn(200, 0, 0);
  CHECK(!Global.splitActive);
  CHECK(srNoteOffs(srSent()) == std::vector<int>{30 + voicingCol - 1});
  CHECK_EQ(rowsInColsTouched[voicingCol], 0);
  CHECK_EQ(rowsInColsTouched[1], 0);
  CHECK_EQ(colsInRowsTouched[0] & ~1, 0);
  CHECK_EQ(cellsTouched, 0);
}

TEST(gzver_layout_entries_follow_tempo_and_are_mutually_exclusive) {
  linn::reset();
  setDisplayMode(displayGlobal);
  clock24PPQ = 0;
  tempoLedOn = 0;
  paintGlobalSettingsFlashTempo(100);
  CHECK_EQ(getLedColor(19, 0, LED_LAYER_COMBINED), COLOR_BLUE);
  CHECK_EQ(getLedColor(20, 0, LED_LAYER_COMBINED), COLOR_BLUE);
  clock24PPQ = 1;
  paintGlobalSettingsFlashTempo(101 + LED_FLASH_DELAY);
  CHECK_EQ(getLedColor(19, 0, LED_LAYER_COMBINED), COLOR_OFF);
  CHECK_EQ(getLedColor(20, 0, LED_LAYER_COMBINED), COLOR_OFF);
  srPress(19, 0);
  linn::release(19, 0);
  CHECK(Device.scalarLayoutEnabled);
  CHECK_EQ(getLedColor(19, 0, LED_LAYER_COMBINED), COLOR_WHITE);
  srPress(20, 0);
  linn::release(20, 0);
  CHECK(Device.harpejjiLayoutEnabled);
  CHECK(!Device.scalarLayoutEnabled);
  CHECK_EQ(getLedColor(20, 0, LED_LAYER_COMBINED), COLOR_WHITE);
}

TEST(gzver_harpejji_bends_and_panel_switches_preserve_saved_settings) {
  linn::reset();
  Global.splitActive = true;
  Global.switchAssignment[SWITCH_SWITCH_1] = ASSIGNED_OCTAVE_UP;
  Global.switchAssignment[SWITCH_SWITCH_2] = ASSIGNED_OCTAVE_DOWN;
  Global.switchBothSplits[SWITCH_SWITCH_1] = false;
  Global.switchBothSplits[SWITCH_SWITCH_2] = false;
  Split[LEFT].sendX = true;
  setCustomLayoutMode(HARPEJJI_LAYOUT_HARPEJJI);
  CHECK(!effectiveSendX(LEFT));
  CHECK(Split[LEFT].sendX);
  linn::midiInNrpn(20, 1, 0);
  CHECK(effectiveSendX(LEFT));
  srPress(0, SWITCH_1_ROW);
  linn::release(0, SWITCH_1_ROW);
  CHECK_EQ(Split[LEFT].transposeOctave, 12);
  CHECK_EQ(Split[RIGHT].transposeOctave, 12);
  srPress(0, SWITCH_2_ROW);
  linn::release(0, SWITCH_2_ROW);
  CHECK_EQ(Split[LEFT].transposeOctave, 0);
  CHECK_EQ(Split[RIGHT].transposeOctave, 0);
  setCustomLayoutMode(HARPEJJI_LAYOUT_NORMAL);
  CHECK(effectiveSendX(LEFT));
  srPress(0, SWITCH_1_ROW);
  linn::release(0, SWITCH_1_ROW);
  CHECK_EQ(Split[LEFT].transposeOctave, 12);
  CHECK_EQ(Split[RIGHT].transposeOctave, 0);
}

TEST(gzver_scalar_and_harpejji_light_the_same_pitch_only) {
  linn::reset();
  setCustomLayoutMode(HARPEJJI_LAYOUT_SCALAR_3X4);
  srPress(1, 3); // MIDI 30, also at column 5 row 0
  CHECK(srNoteOns(srSent()) == std::vector<int>{30});
  CHECK_EQ(getLedColor(5, 0, LED_LAYER_PLAYED), COLOR_RED);
  CHECK_EQ(getLedColor(9, 0, LED_LAYER_PLAYED), COLOR_OFF);
  linn::release(1, 3);
  CHECK_EQ(getLedColor(5, 0, LED_LAYER_PLAYED), COLOR_OFF);
  setCustomLayoutMode(HARPEJJI_LAYOUT_HARPEJJI);
  Split[LEFT].playedTouchMode = playedSame;
  srPress(1, 0); // MIDI 44, also at column 3 row 1
  CHECK(srNoteOns(srSent()) == std::vector<int>{44});
  CHECK_EQ(getLedColor(3, 1, LED_LAYER_PLAYED), Split[LEFT].colorPlayed);
  CHECK_EQ(getLedColor(15, 1, LED_LAYER_PLAYED), COLOR_OFF);
  linn::release(1, 0);
  CHECK_EQ(getLedColor(3, 1, LED_LAYER_PLAYED), COLOR_OFF);
}

TEST(gzver_scalar_swipe_retriggers_each_crossed_scale_step) {
  linn::reset();
  Global.mainNotes[Global.activeNotes] = 0xAB5; // C major
  setCustomLayoutMode(HARPEJJI_LAYOUT_SCALAR_3X4);
  srPress(1, 0); // F sharp, still playable although outside the scale
  CHECK(srNoteOns(srSent()) == std::vector<int>{18});
  linn::touch(3, 0, 400);
  linn::select(3, 0);
  transferScalarLayoutTouch(1, 0);
  auto events = srSent();
  CHECK(srNoteOffs(events) == (std::vector<int>{18, 19}));
  CHECK(srNoteOns(events) == (std::vector<int>{19, 21}));
  CHECK_EQ(getLedColor(2, 0, LED_LAYER_PLAYED), COLOR_RED);
  CHECK_EQ(getLedColor(3, 0, LED_LAYER_PLAYED), COLOR_OFF);
}

TEST(gzver_dynamic_strum_legato_holds_until_next_valid_strike) {
  linn::reset();
  Global.splitActive = true;
  setDynamicStrumMode(RIGHT, STRUM_DYNAMIC);
  byte outputCol = Global.splitPoint;
  switchTargetEnabled[RIGHT][ASSIGNED_LEGATO] = true;
  srPress(1, 0);
  srPress(outputCol, 0);
  CHECK(srNoteOns(srSent()) == std::vector<int>{30});
  linn::release(1, 0);
  linn::release(outputCol, 0);
  CHECK(srNoteOffs(srSent()).empty());
  srPress(outputCol, 0);
  CHECK(srNoteOns(srSent()).empty());
  linn::release(outputCol, 0);
  srPress(3, 0);
  srPress(outputCol, 0);
  auto events = srSent();
  CHECK(srNoteOffs(events) == std::vector<int>{30});
  CHECK(srNoteOns(events) == std::vector<int>{32});
  linn::release(outputCol, 0);
  linn::release(3, 0);
  handleDynamicLegatoStateChanged(RIGHT, false);
  CHECK(srNoteOffs(srSent()) == std::vector<int>{32});
}

TEST(gzver_strum_settings_short_press_cycles_and_paints_modes) {
  linn::reset();
  Global.splitActive = true;
  setDisplayMode(displayPerSplit);
  for (byte mode : {STRUM_CLASSIC, STRUM_DYNAMIC, STRUM_OFF}) {
    srPress(14, 5);
    linn::release(14, 5);
    CHECK_EQ(Split[LEFT].strum, mode);
    if (mode == STRUM_DYNAMIC) {
      CHECK_EQ(getLedColor(14, 5, LED_LAYER_COMBINED), COLOR_RED);
      setDisplayMode(displayNormal);
      updateDisplay();
      CHECK_EQ(getLedColor(5, 3, LED_LAYER_COMBINED), COLOR_WHITE);
      setDisplayMode(displayPerSplit);
    }
  }
}

TEST(gzver_upgrade_distinguishes_the_older_scalar_version_18) {
  linn::reset();
  ConfigurationV18GZ old = {};
  old.device.version = 18;
  old.device.scalarLayoutEnabled = true;
  old.settings.split[RIGHT].strum = STRUM_DYNAMIC;
  old.settings.global.rowOffset = 7;
  CHECK(upgradeConfigurationSettings(sizeof(old), (byte*)&old));
  CHECK(Device.scalarLayoutEnabled);
  CHECK(!Device.harpejjiLayoutEnabled);
  CHECK_EQ(Split[RIGHT].strum, STRUM_DYNAMIC);
  CHECK_EQ(Global.rowOffset, 7);
  CHECK_EQ(Global.removedNotes[0], 0);
}

TEST(gzver_harpejji_layout_stays_visible_during_split_preview) {
  linn::reset();
  Global.splitActive = true;
  setCustomLayoutMode(HARPEJJI_LAYOUT_HARPEJJI);
  Global.mainNotes[Global.activeNotes] = 1 << 8; // MIDI 44, pad 1/0
  Global.accentNotes[Global.activeNotes] = 0;
  updateDisplay();
  CHECK_EQ(getLedColor(1, 0, LED_LAYER_MAIN), Split[LEFT].colorMain);
  srPress(0, SPLIT_ROW);
  CHECK_EQ(displayMode, displaySplitPoint);
  CHECK_EQ(getLedColor(1, 0, LED_LAYER_MAIN), Split[LEFT].colorMain);
  linn::release(0, SPLIT_ROW);
  CHECK_EQ(displayMode, displayNormal);
}

TEST(gzver_restores_x7_over_the_updater_serial_protocol) {
  linn::reset();
  switchSerialMode(true);
  ConfigurationV19GZ old = {};
  old.device.version = 19;
  old.device.calibrated = true;
  old.device.scalarLayoutEnabled = true;
  old.settings.split[RIGHT].strum = STRUM_DYNAMIC;
  old.project.tempo = 128;
  const byte* start = reinterpret_cast<const byte*>(&old);
  auto stream = restoreStream(std::vector<uint8_t>(start, start + sizeof(old)), sizeof(old));
  host::feedSerial("5, 4, 3, 2, 1 ...\n");
  host::feedSerial(stream.data(), stream.size());
  linn::pumpSerial();
  CHECK_EQ(displayMode, displayNormal);
  CHECK(!Device.serialMode);
  CHECK(Device.scalarLayoutEnabled);
  CHECK_EQ(Device.version, 20);
  CHECK_EQ(Split[RIGHT].strum, STRUM_DYNAMIC);
  loadSettings();
  CHECK(Device.scalarLayoutEnabled);
  CHECK_EQ(Split[RIGHT].strum, STRUM_DYNAMIC);
}

TEST(gzver_user_firmware_note_off_survives_configured_dynamic_strum) {
  enterUserFirmwareMode();
  Global.splitActive = true;
  Split[RIGHT].strum = STRUM_DYNAMIC;
  srPress(5, 3);
  CHECK(srNoteOns(srSent()) == std::vector<int>{5});
  linn::release(5, 3);
  CHECK(srNoteOffs(srSent()) == std::vector<int>{5});
}
