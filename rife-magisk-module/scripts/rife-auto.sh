#!/system/bin/sh
# rife-auto.sh — watcher otomatis: proses rekaman baru dengan RIFE (27 -> 54 fps)
# Modul Magisk, tanpa Termux. Jalan sebagai root (dimulai service.sh saat late_start).
#
# Cara kerja: tiap 60 detik cek folder Movies (rekursif, termasuk
# Movies/ArkaelManager). File mp4 baru yang sudah stabil (ukuran tidak berubah
# selama 60 detik = rekaman sudah selesai) akan diproses dengan rife-2x.sh,
# TAPI hanya kalau dua syarat terpenuhi:
#   (a) HP sedang dicas (baca /sys/class/power_supply/battery/status:
#       Charging atau Full)
#   (b) game / trainer tidak sedang jalan (cek proses com.luvhub.gtavmod
#       dan com.arkael.gta5 lewat pgrep — sebagai root, pgrep lihat semua proses)
# Hasil disimpan di samping file asli dengan nama *-54fps.mp4.
#
# File yang dipakai:
#   $MODDIR/scripts/rife-2x.sh      script interpolasi (wajib sudah ada)
#   /sdcard/rife-auto.log           log semua keputusan (dengan jam)
#   /data/adb/arkael-rife-auto/     state: done / pending / failed / lock
#
# Lihat log: tail -f /sdcard/rife-auto.log
# Berhenti: hapus modul / matikan lewat Magisk, atau: kill $(cat /data/adb/arkael-rife-auto/pid)
#
# Variabel (opsional, untuk tes/atur): RIFE_AUTO_SLEEP (default 60),
# RIFE_AUTO_STABLE_SECS (default 60), RIFE_AUTO_MOVIES, RIFE_AUTO_ROUNDS
# (default 0 = jalan terus; isi angka untuk berhenti setelah N ronde — buat tes),
# RIFE_AUTO_STATE_DIR, RIFE_AUTO_LOG, RIFE_AUTO_BATTERY (default path produksi;
# bisa di-override buat tes di sandbox).

# Lokasi modul (diwarisi dari service.sh, atau dihitung dari path script)
if [ -z "$MODDIR" ]; then
  _d=$(dirname "$0")
  case "$_d" in /*) ;; *) _d="$PWD/$_d" ;; esac
  MODDIR=$(dirname "$_d")
fi

MOVIES="${RIFE_AUTO_MOVIES:-/storage/emulated/0/Movies}"
RIFE2X="$MODDIR/scripts/rife-2x.sh"
STATE_DIR="${RIFE_AUTO_STATE_DIR:-/data/adb/arkael-rife-auto}"
DONE="$STATE_DIR/done"
PENDING="$STATE_DIR/pending"
FAILED="$STATE_DIR/failed"
LOCKDIR="$STATE_DIR/lock"
PIDFILE="$STATE_DIR/pid"
SLEEP_SECS="${RIFE_AUTO_SLEEP:-60}"
STABLE_SECS="${RIFE_AUTO_STABLE_SECS:-60}"
MAX_ROUNDS="${RIFE_AUTO_ROUNDS:-0}"
BATTERY_STATUS="${RIFE_AUTO_BATTERY:-/sys/class/power_supply/battery/status}"

mkdir -p "$STATE_DIR" 2>/dev/null

# Log utama di /sdcard (gampang dibaca user); kalau tidak bisa ditulis,
# fallback ke folder state (root selalu bisa tulis di sana).
LOG="${RIFE_AUTO_LOG:-/sdcard/rife-auto.log}"
if ! touch "$LOG" 2>/dev/null; then
  LOG="$STATE_DIR/rife-auto.log"
fi

# Jangan sampai ada dua watcher jalan bersamaan
if ! mkdir "$LOCKDIR" 2>/dev/null; then
  echo "rife-auto sudah jalan (lock: $LOCKDIR). Kalau yakin tidak jalan, hapus: rmdir $LOCKDIR" >&2
  exit 1
fi

log() { echo "[$(date '+%Y-%m-%d %H:%M:%S')] $*" >> "$LOG"; }

trap 'rmdir "$LOCKDIR" 2>/dev/null; rm -f "$PIDFILE" 2>/dev/null; log "rife-auto berhenti"; exit 0' INT TERM EXIT

echo "$$" > "$PIDFILE"
touch "$DONE" "$PENDING" "$FAILED" "$LOG"

file_size() { stat -c %s -- "$1" 2>/dev/null || echo 0; }

is_done() { grep -Fxq -- "$1" "$DONE" 2>/dev/null; }

mark_done() { echo "$1" >> "$DONE"; }

# pending: format "epoch|ukuran|path" (path terakhir supaya spasi aman)
pending_get() { awk -F'|' -v p="$1" '$3 == p { print $1"|"$2; exit }' "$PENDING" 2>/dev/null; }

pending_del() {
  [ -f "$PENDING" ] || return 0
  awk -F'|' -v p="$1" '$3 != p' "$PENDING" > "$PENDING.tmp" && mv "$PENDING.tmp" "$PENDING"
}

pending_set() { pending_del "$1"; echo "$2|$3|$1" >> "$PENDING"; }

# return 0 = dicas (atau tidak bisa cek -> lanjut), 1 = tidak dicas
check_charging() {
  if [ ! -r "$BATTERY_STATUS" ]; then
    if [ "$warned_no_batt" = "0" ]; then
      warned_no_batt=1
      log "PERINGATAN: $BATTERY_STATUS tidak bisa dibaca — cek charging dilewati"
    fi
    return 0
  fi
  _st=$(cat "$BATTERY_STATUS" 2>/dev/null)
  case "$_st" in
    Charging|Full) return 0 ;;
    *) return 1 ;;
  esac
}

# return 0 = game/trainer sedang jalan
game_running() {
  _pkg=$1
  # trik [.] supaya pgrep tidak match baris perintahnya sendiri
  _pat=$(echo "$_pkg" | sed 's/\./[.]/g')
  pgrep -f "$_pat" >/dev/null 2>&1
}

log "rife-auto mulai (cek tiap ${SLEEP_SECS} detik, folder: $MOVIES)"

round=0
warned_no_batt=0
warned_no_rife=0
warned_no_movies=0

while true; do
  round=$((round + 1))

  if [ ! -f "$RIFE2X" ]; then
    if [ "$warned_no_rife" = "0" ]; then
      warned_no_rife=1
      log "ERROR: $RIFE2X tidak ketemu — watcher tetap jalan, cek lagi ronde berikut"
    fi
  elif [ ! -d "$MOVIES" ]; then
    if [ "$warned_no_movies" = "0" ]; then
      warned_no_movies=1
      log "ERROR: folder $MOVIES tidak ketemu"
    fi
  else
    # Bersihkan pending yang filenya sudah tidak ada
    if [ -s "$PENDING" ]; then
      : > "$PENDING.tmp"
      while IFS='|' read -r pseen psize ppath; do
        [ -n "$ppath" ] || continue
        if [ -f "$ppath" ]; then
          echo "$pseen|$psize|$ppath" >> "$PENDING.tmp"
        else
          log "Pending dibersihkan (file hilang): $ppath"
        fi
      done < "$PENDING"
      mv "$PENDING.tmp" "$PENDING"
    fi

    # Cek charging sekali per ronde
    if check_charging; then charging_ok=1; else charging_ok=0; fi

    # Daftar file (newline-delimited; nama file rekaman tidak pakai newline).
    # Ditulis ke temp file supaya loop baca di shell yang sama (bukan subshell),
    # jadi processed_this_round tetap terlihat. Spasi di nama file aman (IFS= read -r).
    find "$MOVIES" -type f -iname '*.mp4' 2>/dev/null > "$STATE_DIR/scan.tmp"
    processed_this_round=0
    while IFS= read -r f; do
      [ "$processed_this_round" = "1" ] && break
      [ -n "$f" ] || continue
      base=$(basename "${f%.*}")
      case "$base" in *-54fps) continue ;; esac
      out="${f%.*}-54fps.mp4"
      # Output sudah ada -> anggap selesai, jangan proses lagi
      if [ -f "$out" ]; then mark_done "$f"; continue; fi
      if is_done "$f"; then continue; fi
      [ -f "$f" ] || continue
      size=$(file_size "$f")
      now=$(date +%s)
      entry=$(pending_get "$f")
      if [ -z "$entry" ]; then
        pending_set "$f" "$now" "$size"
        log "Baru: $f (tunggu stabil)"
        continue
      fi
      seen=${entry%%|*}
      oldsize=${entry##*|}
      if [ "$oldsize" != "$size" ]; then
        pending_set "$f" "$now" "$size"
        log "Masih direkam: $f (ukuran berubah)"
        continue
      fi
      if [ $((now - seen)) -lt "$STABLE_SECS" ]; then
        continue
      fi
      # File stabil -> cek gate keamanan
      if [ "$charging_ok" = "0" ]; then
        log "Tunggu dicas: $f"
        continue
      fi
      if game_running com.luvhub.gtavmod || game_running com.arkael.gta5; then
        log "Tunggu game selesai: $f"
        continue
      fi
      if [ ! -f "$f" ]; then
        pending_del "$f"
        log "File hilang sebelum diproses: $f"
        continue
      fi
      log "Mulai proses: $f"
      if sh "$RIFE2X" "$f" "$out"; then
        mark_done "$f"
        pending_del "$f"
        log "Selesai: $out"
      else
        mark_done "$f"
        echo "$f" >> "$FAILED"
        pending_del "$f"
        log "GAGAL: $f (tidak dicoba lagi — lihat $FAILED)"
      fi
      processed_this_round=1
    done < "$STATE_DIR/scan.tmp"
  fi

  if [ "$MAX_ROUNDS" -gt 0 ] && [ "$round" -ge "$MAX_ROUNDS" ]; then
    break
  fi
  sleep "$SLEEP_SECS"
done
