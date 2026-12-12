#!/system/bin/sh
# customize.sh — Arkael RIFE Auto (jalan saat install modul di Magisk)
# Variabel Magisk yang tersedia: $MODPATH, $ZIPFILE, $ARCH
ui_print " "
ui_print "- Arkael RIFE Auto v1.0"
ui_print "- Auto-interpolate rekaman GTA 27fps -> 54fps (RIFE)"
ui_print "- Tanpa Termux — jalan otomatis saat HP dicas & game tidak jalan"
ui_print " "

# Binary + script harus executable
set_perm_recursive "$MODPATH/bin" 0 0 0755 0755
set_perm_recursive "$MODPATH/scripts" 0 0 0755 0755

# Cek binary ada (kalau tidak ada, modul terpasang tapi tidak bisa memproses)
if [ ! -x "$MODPATH/bin/rife-ncnn-vulkan" ] || [ ! -x "$MODPATH/bin/ffmpeg" ] || [ ! -x "$MODPATH/bin/ffprobe" ]; then
  ui_print "! PERINGATAN: binary rife/ffmpeg/ffprobe tidak ditemukan di modul ini."
  ui_print "! Watcher akan jalan tapi tidak bisa memproses video."
fi

# Cek model ada
if [ ! -d "$MODPATH/models/rife-v4.6" ]; then
  ui_print "! PERINGATAN: model rife-v4.6 tidak ditemukan di modul ini."
fi

ui_print "- Selesai. Reboot, lalu cek log di /sdcard/rife-auto.log"
ui_print " "
