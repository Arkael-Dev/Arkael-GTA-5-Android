# Arkael GTA 5 Android — Source

Source for **Arkael GTA 5 Android v1.2.0, build 410**
(package `com.arkael.gta5`).

This repository contains the Arkael Trainer (Menyoo) native source
and the build tools used for build 410. It does not contain the
game data, the base APK, signing keys, or third-party binaries.

## Contents

- `native/arkael_menyoo.c` — Arkael Trainer native menu source
  (Ghost Rider mode, NOS flame colours, skin effects, density,
  wall ride, bodyguards, wardrobe, gamepad, and more)
- `tools/patch.py` — smali theme patch script for the build
- `tools/repack.py` — APK repack script
- `tools/audit_registers.py` — smali register audit
- `test/test_v410.py` — build 410 host tests
- `BUILD_NOTES.md` — build 410 notes and verification
- `.github/workflows/build-apk.yml` — GitHub Actions build

## Build 410

- Mod Manager dark purple theme: primary backup button with
  icon and process status, dark footer, clear statistics,
  high-contrast folder path, strong dim, safe area
- Smooth Menyoo scrolling, full-width Mod Manager (build 409)

## GitHub Actions

The workflow always builds and verifies the native library.
The full APK job runs when a base APK URL is provided
(workflow_dispatch input `base_apk_url` or repository
variable `BASE_APK_URL`). Signing uses the optional secrets
`SIGNING_KEY_PK8_B64` and `SIGNING_CERT_DER_B64`; without
them the artifact is unsigned.

Status: host-verified, phone test pending at publish time.

## Credits

STT / HO NG, D4 Trainer (GPL-3.0), Arkael Project.
