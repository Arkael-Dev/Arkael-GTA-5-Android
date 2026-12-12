#!/system/bin/sh
# rife-2x.sh — interpolasi offline 2x (27fps -> 54fps) pakai RIFE (modul Magisk, tanpa Termux)
# Pemakaian: rife-2x.sh input.mp4 output.mp4 [v4.6|lite]
# Model default: rife-v4.6. Kalau terlalu lambat, pakai "lite".
# Kalau output hitam (masalah driver Adreno), jalankan dengan RIFE_GPU=-1 (CPU).
# Jalan sebagai root dari watcher (rife-auto.sh) atau manual lewat su.
set -e

IN="$1"
OUT="$2"
PICK="${3:-v4.6}"

if [ -z "$IN" ] || [ -z "$OUT" ]; then
  echo "Pakai: rife-2x.sh input.mp4 output.mp4 [v4.6|lite]" >&2
  exit 1
fi

# Lokasi modul (diwarisi dari service.sh/watcher, atau dihitung dari path script)
if [ -z "$MODDIR" ]; then
  _d=$(dirname "$0")
  case "$_d" in /*) ;; *) _d="$PWD/$_d" ;; esac
  MODDIR=$(dirname "$_d")
fi

FFMPEG="$MODDIR/bin/ffmpeg"
FFPROBE="$MODDIR/bin/ffprobe"
RIFE="$MODDIR/bin/rife-ncnn-vulkan"

for _b in "$FFMPEG" "$FFPROBE" "$RIFE"; do
  if [ ! -x "$_b" ]; then
    echo "ERROR: binary tidak ketemu / tidak executable: $_b" >&2
    exit 1
  fi
done

# Cari model: lite dulu kalau diminta, lalu v4.6, lalu v4-latest
MODEL=""
if [ "$PICK" = "lite" ] && [ -d "$MODDIR/models/rife-v4-lite-latest" ]; then
  MODEL="$MODDIR/models/rife-v4-lite-latest"
fi
if [ -z "$MODEL" ] && [ -d "$MODDIR/models/rife-v4.6" ]; then
  MODEL="$MODDIR/models/rife-v4.6"
fi
if [ -z "$MODEL" ] && [ -d "$MODDIR/models/rife-v4-latest" ]; then
  MODEL="$MODDIR/models/rife-v4-latest"
fi
if [ -z "$MODEL" ]; then
  echo "ERROR: model RIFE tidak ketemu di $MODDIR/models" >&2
  exit 1
fi

GPU="${RIFE_GPU:-0}"
WORK=/data/local/tmp/rife-work
rm -rf "$WORK"
mkdir -p "$WORK/in" "$WORK/out"

# FPS asli video, lalu kali 2 (mis. 27 -> 54)
FPS=$("$FFPROBE" -v error -select_streams v:0 -show_entries stream=r_frame_rate -of csv=p=0 "$IN")
case "$FPS" in
  */*) NUM=${FPS%/*}; DEN=${FPS#*/} ;;
  *)    NUM=$FPS; DEN=1 ;;
esac
OUT_FR="$((NUM * 2))/$DEN"
echo "Input FPS: $FPS  ->  Output FPS: $OUT_FR"
echo "Model: $MODEL  |  GPU: $GPU"

# 1. Pisahkan audio (kalau ada)
"$FFMPEG" -y -v error -i "$IN" -vn -acodec copy "$WORK/audio.m4a" || true

# 2. Ekstrak semua frame jadi PNG
echo "== Ekstrak frame =="
"$FFMPEG" -y -v error -i "$IN" "$WORK/in/frame_%08d.png"

# 3. Interpolasi 2x dengan RIFE
echo "== Interpolasi RIFE (ini yang lama) =="
"$RIFE" -i "$WORK/in" -o "$WORK/out" -m "$MODEL" -g "$GPU"

# 4. Gabung lagi jadi video (dengan audio kalau ada)
echo "== Encode video akhir =="
if [ -s "$WORK/audio.m4a" ]; then
  "$FFMPEG" -y -v error -framerate "$OUT_FR" -i "$WORK/out/%08d.png" -i "$WORK/audio.m4a" \
    -c:a copy -crf 20 -c:v libx264 -pix_fmt yuv420p -movflags +faststart "$OUT"
else
  "$FFMPEG" -y -v error -framerate "$OUT_FR" -i "$WORK/out/%08d.png" \
    -crf 20 -c:v libx264 -pix_fmt yuv420p -movflags +faststart "$OUT"
fi

# 5. Bersihkan frame sementara (hemat storage)
rm -rf "$WORK"
echo "SELESAI: $OUT"
