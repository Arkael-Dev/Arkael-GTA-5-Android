#!/system/bin/sh
# rife-auto.sh — watcher uploader: kirim rekaman baru ke VPS RIFE (27 -> 54 fps)
# Modul Magisk, tanpa Termux. Jalan sebagai root (dimulai service.sh saat late_start).
# VERSI 1.1 — proses PINDAH KE VPS (dulu proses lokal di HP).
#
# Cara kerja: tiap 60 detik cek folder rekaman (ScreenRecords + ArkaelManager
# SAJA — bukan seluruh Movies/; itu penyebab bug lama: video WhatsApp/Telegram/
# KineMaster ikut terpantau dan tidak pernah stabil). File mp4 baru yang sudah
# stabil (ukuran TIDAK berubah DAN mtime sudah >60 detik = rekaman selesai)
# akan DI-UPLOAD ke VPS lewat curl, TAPI hanya kalau:
#   (a) HP sedang dicas (baca /sys/class/power_supply/battery/status:
#       Charging atau Full) — upload 50-200 MB boros baterai
#   (b) game / trainer tidak sedang jalan (cek proses com.luvhub.gtavmod
#       dan com.arkael.gta5 lewat pgrep) — upload bisa bikin lag
#   (c) HP terhubung WiFi (default ON, bisa dimatikan) — hemat kuota seluler
# Setelah upload, watcher memantau status job di VPS tiap ronde; kalau job
# selesai, hasilnya DIUNDUH OTOMATIS ke folder yang sama dengan nama
# *-54fps.mp4 (di samping file asli). Jadi alurnya tetap otomatis penuh:
# rekam -> (dicas + game tutup + WiFi) -> upload -> VPS proses -> hasil muncul.
#
# Konfigurasi: /data/adb/arkael-rife-auto/rife.conf (dibuat sekali, bertahan
# melewati update modul). Isi (lihat rife.conf.example):
#   RIFE_VPS_URL=https://rife.arkaelcliper.us.ci
#   RIFE_TOKEN=<token dari /etc/rife-vps.env di VPS>
#   RIFE_MODEL=v4.6            (atau lite)
#   RIFE_UPLOAD_WIFI_ONLY=1    (0 = boleh pakai data seluler)
#   RIFE_LOCAL_FALLBACK=0      (1 = proses lokal di HP seperti dulu,
#                               kalau VPS tidak bisa dihubungi)
#
# File yang dipakai:
#   $MODDIR/scripts/rife-2x.sh      script interpolasi LOKAL (dipakai hanya
#                               kalau RIFE_LOCAL_FALLBACK=1)
#   /sdcard/rife-auto.log           log semua keputusan (dengan jam)
#   /data/adb/arkael-rife-auto/     state: done / pending / failed / uploads / lock
#   /data/adb/arkael-rife-auto/rife.conf  konfigurasi (URL + token)
#
# Lihat log: tail -f /sdcard/rife-auto.log
#   (kalau tidak ada di /sdcard, cek /data/adb/arkael-rife-auto/rife-auto.log)
# Berhenti: hapus modul / matikan lewat Magisk, atau: kill $(cat /data/adb/arkael-rife-auto/pid)
#
# Variabel (opsional, untuk tes/atur): RIFE_AUTO_SLEEP (default 60),
# RIFE_AUTO_STABLE_SECS (default 60), RIFE_AUTO_WATCH_DIRS (default:
# ScreenRecords + ArkaelManager), RIFE_AUTO_ROUNDS (default 0 = jalan terus),
# RIFE_AUTO_STATE_DIR, RIFE_AUTO_LOG, RIFE_AUTO_BATTERY, RIFE_AUTO_CONF.

# Lokasi modul (diwarisi dari service.sh, atau dihitung dari path script)
if [ -z "$MODDIR" ]; then
  _d=$(dirname "$0")
  case "$_d" in /*) ;; *) _d="$PWD/$_d" ;; esac
  MODDIR=$(dirname "$_d")
fi

STATE_DIR="${RIFE_AUTO_STATE_DIR:-/data/adb/arkael-rife-auto}"
CONF_FILE="${RIFE_AUTO_CONF:-$STATE_DIR/rife.conf}"
DONE="$STATE_DIR/done"
PENDING="$STATE_DIR/pending"
FAILED="$STATE_DIR/failed"
UPLOADS="$STATE_DIR/uploads"
LOCKDIR="$STATE_DIR/lock"
PIDFILE="$STATE_DIR/pid"
SLEEP_SECS="${RIFE_AUTO_SLEEP:-60}"
STABLE_SECS="${RIFE_AUTO_STABLE_SECS:-60}"
MAX_ROUNDS="${RIFE_AUTO_ROUNDS:-0}"
BATTERY_STATUS="${RIFE_AUTO_BATTERY:-/sys/class/power_supply/battery/status}"
RIFE2X="$MODDIR/scripts/rife-2x.sh"

# Baca konfigurasi (kalau ada). Nilai di conf menang atas default.
RIFE_VPS_URL="${RIFE_VPS_URL:-https://rife.arkaelcliper.us.ci}"
RIFE_TOKEN="${RIFE_TOKEN:-}"
RIFE_MODEL="${RIFE_MODEL:-v4.6}"
RIFE_UPLOAD_WIFI_ONLY="${RIFE_UPLOAD_WIFI_ONLY:-1}"
RIFE_LOCAL_FALLBACK="${RIFE_LOCAL_FALLBACK:-0}"
RIFE_REQUIRE_CHARGING="${RIFE_REQUIRE_CHARGING:-1}"
WATCH_DIRS="${RIFE_AUTO_WATCH_DIRS:-/storage/emulated/0/Movies/ScreenRecords /storage/emulated/0/Movies/ArkaelManager}"
if [ -f "$CONF_FILE" ]; then
  # hanya baca baris KEY=VALUE yang dikenal (aman dari perintah lain)
  while IFS='=' read -r _k _v; do
    case "$_k" in
      RIFE_VPS_URL|RIFE_TOKEN|RIFE_MODEL|RIFE_UPLOAD_WIFI_ONLY|RIFE_LOCAL_FALLBACK|RIFE_AUTO_WATCH_DIRS|RIFE_REQUIRE_CHARGING)
        eval "$_k=\"\$_v\"" ;;
    esac
  done < "$CONF_FILE"
  [ -n "$RIFE_AUTO_WATCH_DIRS" ] && WATCH_DIRS="$RIFE_AUTO_WATCH_DIRS"
fi
# normalisasi: hapus trailing slash di URL
RIFE_VPS_URL=$(echo "$RIFE_VPS_URL" | sed 's|/*$||')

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
touch "$DONE" "$PENDING" "$FAILED" "$UPLOADS" "$LOG"

# stat: "ukuran mtime" (satu panggilan; toybox stat dukung -c)
file_stat() { stat -c '%s %Y' -- "$1" 2>/dev/null || echo "0 0"; }

is_done() { grep -Fxq -- "$1" "$DONE" 2>/dev/null; }
mark_done() { echo "$1" >> "$DONE"; }
is_failed() { grep -Fxq -- "$1" "$FAILED" 2>/dev/null; }

# pending: format "epoch|ukuran|mtime|percobaan|path"
pending_get() { awk -F'|' -v p="$1" '$5 == p { print $1"|"$2"|"$3"|"$4; exit }' "$PENDING" 2>/dev/null; }
pending_del() {
  [ -f "$PENDING" ] || return 0
  awk -F'|' -v p="$1" '$5 != p' "$PENDING" > "$PENDING.tmp" && mv "$PENDING.tmp" "$PENDING"
}
pending_set() { pending_del "$1"; echo "$2|$3|$4|$5|$1" >> "$PENDING"; }

# uploads: format "job_id|path"
upload_get() { awk -F'|' -v p="$1" '$2 == p { print $1; exit }' "$UPLOADS" 2>/dev/null; }
upload_del() {
  [ -f "$UPLOADS" ] || return 0
  awk -F'|' -v p="$1" '$2 != p' "$UPLOADS" > "$UPLOADS.tmp" && mv "$UPLOADS.tmp" "$UPLOADS"
}
upload_del_by_job() {
  [ -f "$UPLOADS" ] || return 0
  awk -F'|' -v j="$1" '$1 != j' "$UPLOADS" > "$UPLOADS.tmp" && mv "$UPLOADS.tmp" "$UPLOADS"
}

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
  _pat=$(echo "$_pkg" | sed 's/\./[.]/g')
  pgrep -f "$_pat" >/dev/null 2>&1
}

# return 0 = WiFi terhubung (wlan0 up). 1 = tidak / tidak bisa dicek.
wifi_connected() {
  if [ ! -r /sys/class/net/wlan0/operstate ]; then return 1; fi
  [ "$(cat /sys/class/net/wlan0/operstate 2>/dev/null)" = "up" ]
}

# URL-encode nama file (untuk query ?name=...)
urlencode() {
  _s="$1"; _out=""
  _i=1
  while [ "$_i" -le "${#_s}" ]; do
    _c=$(echo "$_s" | cut -c "$_i")
    case "$_c" in
      [A-Za-z0-9._~-]) _out="$_out$_c" ;;
      *) _out="$_out%$(printf '%02X' "'$_c")" ;;
    esac
    _i=$((_i + 1))
  done
  echo "$_out"
}

# Upload 1 file ke VPS. Echo job_id kalau sukses, return 1 kalau gagal.
upload_file() {
  _f="$1"
  _name=$(basename "$_f")
  _enc=$(urlencode "$_name")
  _resp=$(curl -sS --retry 2 --retry-delay 10 --max-time 1800 \
    -H "X-Rife-Token: $RIFE_TOKEN" \
    --data-binary @"$_f" \
    "$RIFE_VPS_URL/api/upload?name=$_enc&model=$RIFE_MODEL&source=phone" 2>&1)
  _rc=$?
  if [ "$_rc" -ne 0 ]; then
    _last=$(printf '%s' "$_resp" | tail -1)
    log "Upload gagal (curl $_rc): $_f — $_last"
    return 1
  fi
  case "$_resp" in
    *'"ok":true'*) ;;
    *) log "Upload ditolak server: $_f — $_resp"; return 1 ;;
  esac
  _job=$(echo "$_resp" | sed -n 's/.*"job_id"[[:space:]]*:[[:space:]]*"\([^"]*\)".*/\1/p')
  [ -n "$_job" ] || { log "Upload OK tapi job_id tidak terbaca: $_resp"; return 1; }
  echo "$_job"
  return 0
}

# Status job di VPS: echo queued|processing|done|failed|cancelled|unknown
job_status() {
  _resp=$(curl -sS --max-time 30 -H "X-Rife-Token: $RIFE_TOKEN" \
    "$RIFE_VPS_URL/api/jobs/$1" 2>/dev/null)
  [ $? -ne 0 ] && { echo "unknown"; return; }
  _st=$(echo "$_resp" | sed -n 's/.*"status"[[:space:]]*:[[:space:]]*"\([^"]*\)".*/\1/p' | head -1)
  [ -n "$_st" ] && echo "$_st" || echo "unknown"
}

# Unduh hasil job ke $2. Return 0 kalau file valid (ffprobe OK / ukuran > 0).
download_result() {
  _job="$1"; _out="$2"
  curl -sS --max-time 1800 -H "X-Rife-Token: $RIFE_TOKEN" \
    -o "$_out.tmp" "$RIFE_VPS_URL/api/download/$_job" 2>/dev/null || return 1
  [ -s "$_out.tmp" ] || return 1
  if [ -x "$MODDIR/bin/ffprobe" ]; then
    "$MODDIR/bin/ffprobe" -v error -show_entries stream=codec_type -of csv=p=0 -- "$_out.tmp" >/dev/null 2>&1 || return 1
  fi
  mv "$_out.tmp" "$_out"
  return 0
}

log "rife-auto mulai (upload ke VPS $RIFE_VPS_URL, cek tiap ${SLEEP_SECS} detik)"
log "Folder pantau: $WATCH_DIRS"
if [ -z "$RIFE_TOKEN" ]; then
  log "PERINGATAN: RIFE_TOKEN kosong — isi $CONF_FILE dulu (lihat rife.conf.example), upload tidak akan jalan"
fi
if [ "$RIFE_LOCAL_FALLBACK" = "1" ]; then
  log "Mode fallback lokal AKTIF (RIFE_LOCAL_FALLBACK=1) — proses di HP, bukan upload"
fi

round=0
warned_no_batt=0
warned_no_token=0
warned_no_rife=0

while true; do
  round=$((round + 1))

  # --- 1. Bersihkan state yang filenya sudah tidak ada ---
  if [ -s "$PENDING" ]; then
    : > "$PENDING.tmp"
    while IFS='|' read -r pseen psize pmtime pattempt ppath; do
      [ -n "$ppath" ] || continue
      if [ -f "$ppath" ]; then
        echo "$pseen|$psize|$pmtime|$pattempt|$ppath" >> "$PENDING.tmp"
      else
        log "Pending dibersihkan (file hilang): $ppath"
      fi
    done < "$PENDING"
    mv "$PENDING.tmp" "$PENDING"
  fi
  if [ -s "$UPLOADS" ]; then
    : > "$UPLOADS.tmp"
    while IFS='|' read -r ujob upath; do
      [ -n "$upath" ] || continue
      if [ -f "$upath" ]; then
        echo "$ujob|$upath" >> "$UPLOADS.tmp"
      else
        log "Upload dibersihkan (file sumber hilang): $upath"
      fi
    done < "$UPLOADS"
    mv "$UPLOADS.tmp" "$UPLOADS"
  fi

  # --- 2. Cek hasil upload yang sudah selesai di VPS -> unduh ---
  if [ -s "$UPLOADS" ] && [ -n "$RIFE_TOKEN" ]; then
    : > "$UPLOADS.tmp"
    while IFS='|' read -r ujob upath; do
      [ -n "$ujob" ] || continue
      [ -n "$upath" ] || continue
      _st=$(job_status "$ujob")
      case "$_st" in
        done)
          _out="${upath%.*}-54fps.mp4"
          if [ -f "$_out" ]; then
            mark_done "$upath"; pending_del "$upath"
            log "Hasil sudah ada: $_out"
          elif download_result "$ujob" "$_out"; then
            mark_done "$upath"; pending_del "$upath"
            log "Hasil diunduh: $_out"
          else
            log "GAGAL unduh hasil job $ujob ($upath) — dicoba lagi ronde berikut"
            echo "$ujob|$upath" >> "$UPLOADS.tmp"
          fi
          ;;
        failed|cancelled)
          echo "$upath" >> "$FAILED"
          pending_del "$upath"
          log "Job VPS $_st: $upath (tidak dicoba lagi — lihat $FAILED)"
          ;;
        queued|processing|unknown)
          echo "$ujob|$upath" >> "$UPLOADS.tmp"
          ;;
      esac
    done < "$UPLOADS"
    mv "$UPLOADS.tmp" "$UPLOADS"
  fi

  # --- 3. Scan folder rekaman, upload file baru yang stabil ---
  if check_charging; then charging_ok=1; else charging_ok=0; fi

  # daftar file dari folder pantau SAJA (bukan seluruh Movies/)
  : > "$STATE_DIR/scan.tmp"
  for _d in $WATCH_DIRS; do
    [ -d "$_d" ] || continue
    find "$_d" -type f -iname '*.mp4' 2>/dev/null >> "$STATE_DIR/scan.tmp"
  done
  sort -u "$STATE_DIR/scan.tmp" -o "$STATE_DIR/scan.tmp" 2>/dev/null

  processed_this_round=0
  while IFS= read -r f; do
    [ "$processed_this_round" = "1" ] && break
    [ -n "$f" ] || continue
    base=$(basename "${f%.*}")
    case "$base" in *-54fps) continue ;; esac
    out="${f%.*}-54fps.mp4"
    # Hasil sudah ada (diunduh / dibuat lokal) -> anggap selesai
    if [ -f "$out" ]; then mark_done "$f"; continue; fi
    if is_done "$f"; then continue; fi
    if is_failed "$f"; then continue; fi
    # Sudah di-upload dan menunggu hasil -> jangan upload ulang
    if [ -n "$(upload_get "$f")" ]; then continue; fi
    [ -f "$f" ] || continue
    set -- $(file_stat "$f")
    size=$1; mtime=$2
    now=$(date +%s)
    entry=$(pending_get "$f")
    if [ -z "$entry" ]; then
      pending_set "$f" "$now" "$size" "$mtime" 0
      log "Baru: $f (tunggu stabil)"
      continue
    fi
    seen=${entry%%|*}; rest=${entry#*|}
    oldsize=${rest%%|*}; rest2=${rest#*|}
    oldmtime=${rest2%%|*}; attempts=${rest2##*|}
    # ukuran ATAU mtime berubah -> masih direkam (log sekali per perubahan)
    if [ "$oldsize" != "$size" ] || [ "$oldmtime" != "$mtime" ]; then
      pending_set "$f" "$now" "$size" "$mtime" "$attempts"
      log "Masih direkam: $f (ukuran/mtime berubah)"
      continue
    fi
    # stabil kalau mtime sudah cukup lama (lebih andal dari ukuran saja)
    if [ $((now - mtime)) -lt "$STABLE_SECS" ]; then
      continue
    fi
    # --- gate ---
    if [ "$charging_ok" = "0" ] && [ "$RIFE_REQUIRE_CHARGING" != "0" ]; then
      log "Tunggu dicas: $f"
      continue
    fi
    if game_running com.luvhub.gtavmod || game_running com.arkael.gta5; then
      log "Tunggu game selesai: $f"
      continue
    fi
    if [ "$RIFE_UPLOAD_WIFI_ONLY" = "1" ] && ! wifi_connected; then
      log "Tunggu WiFi: $f (upload hanya lewat WiFi — set RIFE_UPLOAD_WIFI_ONLY=0 untuk pakai data)"
      continue
    fi
    if [ ! -f "$f" ]; then
      pending_del "$f"
      log "File hilang sebelum upload: $f"
      continue
    fi
    # --- fallback lokal (opsional) ---
    if [ "$RIFE_LOCAL_FALLBACK" = "1" ]; then
      if [ ! -f "$RIFE2X" ]; then
        if [ "$warned_no_rife" = "0" ]; then
          warned_no_rife=1
          log "ERROR: $RIFE2X tidak ketemu — fallback lokal tidak bisa"
        fi
        continue
      fi
      log "Proses lokal (fallback): $f"
      if sh "$RIFE2X" "$f" "$out"; then
        mark_done "$f"; pending_del "$f"
        log "Selesai (lokal): $out"
      else
        mark_done "$f"; echo "$f" >> "$FAILED"; pending_del "$f"
        log "GAGAL (lokal): $f (tidak dicoba lagi — lihat $FAILED)"
      fi
      processed_this_round=1
      continue
    fi
    # --- upload ke VPS ---
    if [ -z "$RIFE_TOKEN" ]; then
      if [ "$warned_no_token" = "0" ]; then
        warned_no_token=1
        log "ERROR: RIFE_TOKEN kosong — isi $CONF_FILE (lihat rife.conf.example)"
      fi
      continue
    fi
    log "Upload ke VPS: $f ($(du -h "$f" 2>/dev/null | cut -f1))"
    if _job=$(upload_file "$f"); then
      echo "$_job|$f" >> "$UPLOADS"
      pending_del "$f"
      log "Upload OK: $f (job $_job — tunggu hasil di VPS)"
    else
      attempts=$((attempts + 1))
      if [ "$attempts" -ge 10 ]; then
        echo "$f" >> "$FAILED"; pending_del "$f"
        log "GAGAL upload 10x: $f (tidak dicoba lagi — lihat $FAILED)"
      else
        pending_set "$f" "$now" "$size" "$mtime" "$attempts"
        log "Upload gagal (percobaan $attempts/10): $f — coba lagi ronde berikut"
      fi
    fi
    processed_this_round=1
  done < "$STATE_DIR/scan.tmp"

  if [ "$MAX_ROUNDS" -gt 0 ] && [ "$round" -ge "$MAX_ROUNDS" ]; then
    break
  fi
  sleep "$SLEEP_SECS"
done
