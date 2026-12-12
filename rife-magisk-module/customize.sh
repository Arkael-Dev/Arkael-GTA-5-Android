#!/system/bin/sh
# customize.sh — Arkael RIFE Auto v1.1 (jalan saat install modul di Magisk)
# Variabel Magisk yang tersedia: $MODPATH, $ZIPFILE, $ARCH
ui_print " "
ui_print "- Arkael RIFE Auto v1.1.1"
ui_print "- Upload rekaman GTA ke VPS RIFE (27fps -> 54fps)"
ui_print "- Hasil diunduh otomatis sebagai *-54fps.mp4"
ui_print "- Upload saat HP dicas, game tutup, dan WiFi"
ui_print " "

# Script watcher harus executable
set_perm_recursive "$MODPATH/scripts" 0 0 0755 0755

# Binary lokal (rife/ffmpeg) hanya dipakai kalau fallback lokal aktif
# (RIFE_LOCAL_FALLBACK=1). Kalau tidak ada, upload ke VPS tetap jalan.
if [ ! -x "$MODPATH/bin/rife-ncnn-vulkan" ] || [ ! -x "$MODPATH/bin/ffmpeg" ] || [ ! -x "$MODPATH/bin/ffprobe" ]; then
  ui_print "! Catatan: binary lokal rife/ffmpeg tidak ditemukan."
  ui_print "! Upload ke VPS tetap jalan; fallback lokal tidak bisa."
fi

# Ingatkan konfigurasi token (wajib supaya upload jalan)
if [ ! -f /data/adb/arkael-rife-auto/rife.conf ]; then
  ui_print "! PENTING: isi dulu /data/adb/arkael-rife-auto/rife.conf"
  ui_print "! (RIFE_VPS_URL + RIFE_TOKEN dari /etc/rife-vps.env di VPS)"
  ui_print "! Lihat rife.conf.example di repo."
fi

ui_print "- Selesai. Reboot, lalu cek log di /sdcard/rife-auto.log"
ui_print " "
