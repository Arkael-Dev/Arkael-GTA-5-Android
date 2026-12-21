# Arkael GTA 5 Android — Source

Source for **Arkael GTA 5 Android v1.2.0, build 409**
(package `com.arkael.gta5`).

This repository contains the Arkael Trainer (Menyoo) native source
and the build tools used for build 409. It does not contain the
game data, the base APK, signing keys, or third-party binaries.

## Contents

- `native/arkael_menyoo.c` — Arkael Trainer native menu source
  (Ghost Rider mode, NOS flame colours, skin effects, density,
  wall ride, bodyguards, wardrobe, gamepad, and more)
- `tools/patch.py` — smali patch script for the build
- `tools/repack.py` — APK repack script
- `tools/audit_registers.py` — smali register audit
- `test/test_v409.py` — build 409 host tests
- `BUILD_NOTES.md` — build 409 notes and verification

## Build 409

- Smooth Menyoo scrolling (eased scroll and highlight)
- Full-width Mod Manager import screen, like Settings

Status: host-verified, phone test pending at publish time.

## Credits

STT / HO NG, D4 Trainer (GPL-3.0), Arkael Project.
