#!/system/bin/sh
# service.sh — Arkael RIFE Auto (Magisk, jalan sebagai root saat late_start)
# $MODDIR sudah diset Magisk ke folder modul ini.
MODDIR=${0%/*}

# Start watcher di background (tetap jalan setelah service.sh selesai)
nohup "$MODDIR/scripts/rife-auto.sh" >/dev/null 2>&1 &
