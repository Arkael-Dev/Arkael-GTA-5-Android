# Arkael GTA 5 Android

GTA V Android port + mod menu, rebranded as **Arkael Trainer**.

- App name: **Arkael GTA 5**
- Package: `com.arkael.gta5`
- Trainer menu: **Arkael Trainer 2.2.1** (logo robot Arkael, bukan LuvHub)
- Update check: `https://arkael.my.id/update.json` (siapkan file ini di server untuk auto-update)

## Fitur

- GTA V Android port (v1.73.0 base) dengan OpenIV Support (`mods/` folder)
- Mod & DLC Loader — pasang mod `.oiv` langsung dari aplikasi (OpenIV Android)
- RPF Archive Editor — buka/edit `update.rpf`
- Trainer menu in-game (Arkael Trainer): Player, Weapons, Vehicle, World
- Bhai Ultra Trainer overlay
- Touch controls + HUD

## Pasang mod .oiv

1. Buka aplikasi, masuk ke OpenIV / Mods.
2. Pilih file `.oiv` (misalnya HUD Arkael `GTA-VI-Inspired-HUD-2.8.2-Android-Lite.oiv`).
3. Import, lalu Enable Mods & Launch Game.

Mod `.oiv` yang sudah dites: HUD GTA VI 2.8.2 (varian Lite 23MB, tanpa animasi & tanpa loading screen, paling ringan untuk hape kelas bawah).

## Hape kelas bawah

- Varian Lite HUD (23MB) direkomendasikan — tanpa pack animasi `vihudanims` (23MB) dan tanpa loading screen.
- Resolusi render: coba `1600x720` dulu, naik ke `1920x864` kalau FPS stabil 60.
- V-SYNC ON, Target FPS 60.

## Build (rebrand)

APK ini hasil rebrand dari base LuvHub v2.2.1 via binary patching (bukan source code).
Script rebrand ada di `tools/`:

```bash
# 1. Extract APK base ke apk-extract/
unzip GTA_V_MOD_v2.2.1_by_luvhub_116_541x.zip -d apk-extract

# 2. Rebrand (logo + string + package name)
python3 tools/rebrand.py --extract-dir apk-extract --logo arkael-logo-1254.png

# 3. Build + sign APK
python3 tools/build_apk.py --extract-dir apk-extract --out Arkael-GTA-5-v2.2.1.apk --keydir keys
```

Yang diubah `tools/rebrand.py`:
- `assets/luvhub.png` -> `assets/arkael.png` (logo robot Arkael 1254x1254)
- Semua string `LuvHub` / `luvhub` / `LUV HUB` / `Luv Hub` di `classes.dex` -> `Arkael`
- Package `com.luvhub.gtavmod` -> `com.arkael.gta5` (dex, `libshv_ext.so`, `AndroidManifest.xml`)
- `LUVHUB_EXT` -> `ARKAEL_EXT` di `libshv_ext.so`
- Update URL `luvhub.my.id/update.json` -> `arkael.my.id/update.json`

Signing: JAR v1 (RSA 2048) via openssl, key disimpan di `keys/` (jangan commit key privat ke repo publik).

## Catatan

- APK hasil rebrand harus di-uninstall dulu versi LuvHub-nya (beda package, tidak bisa update langsung).
- Data game ada di `Android/data/com.arkael.gta5/files/game/` (dulu `com.luvhub.gtavmod`).
- Kalau update dari LuvHub ke Arkael, pindahkan folder `game/` dari path lama ke path baru sebelum uninstall.
- Credit base: LuvHub. Rebrand ini untuk pemakaian pribadi / komunitas Arkael.
