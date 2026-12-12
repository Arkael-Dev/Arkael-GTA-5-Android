# Arkael RIFE Auto — SKELETON (belum lengkap)

Modul ini BELUM bisa di-flash: binary dan model belum ada.

## Status (13 Des 2026 ~02:45 WIB)
- Script modul SUDAH jadi dan terverifikasi:
  - `module.prop`, `customize.sh`, `service.sh` (bash -n OK)
  - `scripts/rife-2x.sh` (pipeline, bash -n OK)
  - `scripts/rife-auto.sh` (watcher, bash -n OK, dry-run 36/36 lolos)
- Yang BELUM ada (blokir — butuh persetujuan user untuk proses kode eksternal):
  - `bin/rife-ncnn-vulkan` (harus di-build dari source, NDK)
  - `bin/ffmpeg`, `bin/ffprobe` (static arm64, johnvansickle)
  - `models/rife-v4.6/`, `models/rife-v4-lite-latest/`
  - `META-INF/com/google/android/update-binary` + `updater-script` (template Magisk)
- Lihat `../BUILD_PLAN.md` untuk langkah lengkap setelah disetujui.

## Cara kerja (setelah lengkap)
- `service.sh` jalan sebagai root saat boot (late_start) → start `scripts/rife-auto.sh`.
- Watcher cek `/storage/emulated/0/Movies/` (rekursif) tiap 60 detik.
- Rekaman baru ditunggu stabil 60 detik → diproses HANYA kalau HP dicas
  (`/sys/class/power_supply/battery/status` = Charging/Full) DAN game/trainer
  tidak jalan (`com.luvhub.gtavmod`, `com.arkael.gta5`).
- Hasil: `*-54fps.mp4` di samping file asli. Log: `/sdcard/rife-auto.log`.
- State: `/data/adb/arkael-rife-auto/` (done/pending/failed/lock/pid).
