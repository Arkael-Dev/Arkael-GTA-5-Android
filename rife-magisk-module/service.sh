#!/system/bin/sh
# service.sh — Arkael RIFE Auto v1.1 (Magisk, jalan sebagai root saat late_start)
# $MODDIR sudah diset Magisk ke folder modul ini.
MODDIR=${0%/*}

# Start watcher uploader di background (tetap jalan setelah service.sh selesai).
# Watcher mengupload rekaman baru ke VPS RIFE (lihat scripts/rife-auto.sh).
# Kalau RIFE_LOCAL_FALLBACK=1 di /data/adb/arkael-rife-auto/rife.conf,
# watcher memproses lokal di HP seperti v1.0 (scripts/rife-2x.sh).
nohup "$MODDIR/scripts/rife-auto.sh" >/dev/null 2>&1 &
