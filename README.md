# Arkael GTA 5 Android — Source

Source for **Arkael GTA 5 Android v1.2.0, build 411**
(package `com.arkael.gta5`).

This repository contains the Arkael Trainer (Menyoo) native source
and the build tools used for build 411. It does not contain the
game data, the base APK, signing keys, or third-party binaries.

## Contents

- `native/arkael_menyoo.c` — Arkael Trainer native menu source
  (Ghost Rider mode, NOS flame colours, skin effects, density,
  wall ride, bodyguards, wardrobe, gamepad, and more)
- `tools/patch.py` — smali patch script for the build
- `tools/repack.py` — APK repack script
- `tools/audit_registers.py` — smali register audit
- `test/test_v411.py` — build 411 host tests
- `BUILD_NOTES.md` — build 411 notes and verification

## Build 411

- Fix force close when opening the Mod Manager / import mod menu
  (build 410 theme footer block fell through to the exception
  handler, failing class verification)
- Dark purple Mod Manager theme from build 410 kept intact
- Smooth Menyoo scrolling, full-width Mod Manager

Status: host-verified, phone test pending at publish time.

## Credits

STT / HO NG, D4 Trainer (GPL-3.0), Arkael Project.
