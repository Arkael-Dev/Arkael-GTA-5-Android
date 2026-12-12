# Arkael RIFE Auto — Magisk Module: BUILD PLAN (status 13 Des 2026 ~02:45 WIB)

## Yang sudah selesai
- Struktur modul di `~/workspace/rife-magisk-module/module/`:
  - `module.prop` (id `arkael-rife-auto`, v1.0, author Arkael)
  - `customize.sh`, `service.sh` (bash -n OK)
  - `scripts/rife-2x.sh` — pipeline interpolasi, port dari versi Termux (bash -n OK)
  - `scripts/rife-auto.sh` — watcher otomatis, port ke POSIX sh (bash -n OK)
- Watcher terverifikasi dry-run harness `/tmp/rife-magisk-test/run-tests.sh`: **36/36 lolos**
  (happy path 1x, file tumbuh, gate charging, gate game, skip -54fps, nama spasi,
  output sudah ada, binary hilang, lock ganda, gagal-tidak-retry, file hilang,
  battery tidak ada). Harness pakai stub (rife-2x, pgrep, battery) — logika watcher
  saja, bukan run RIFE asli.
- URL terverifikasi bisa diakses: NDK r27c (`dl.google.com/.../android-ndk-r27c-linux.zip`),
  ffmpeg static arm64 (`johnvansickle.com/ffmpeg/releases/ffmpeg-release-arm64-static.tar.xz`).
- Lingkungan: git, cmake 3.28.3, make, curl, wget, unzip, zip, python3, readelf, file
  tersedia; ninja TIDAK ada (pakai generator "Unix Makefiles"); NDK/SDK TIDAK ada;
  disk 139 GB bebas; 4 CPU; sandbox x86_64 (binary arm64 TIDAK bisa dieksekusi di sini).

## BLOKIR — perlu persetujuan user dulu
- Pemrosesan kode eksternal (clone/build/extract) kena **execution-risk check**
  dari sistem keamanan: kode dari luar (repo GitHub, NDK, ffmpeg) bisa menjalankan
  kode saat diproses. Perintah sistem: jangan proses sendiri; tanya user dulu dan tunggu.
- Yang terblokir: menyelesaikan clone `nihui/rife-ncnn-vulkan` (sudah mulai sebelum
  blokir — proses clone masih jalan, 93 MB terunduh saat terakhir dicek; isinya
  BELUM dipakai/dibaca/di-build), download + extract NDK, build ncnn + rife,
  download model RIFE, download + extract ffmpeg, ambil update-binary Magisk,
  rakit ZIP.
- **JANGAN lanjutkan langkah di bawah ini sebelum user memberi go-ahead eksplisit.**
  Setelah user setuju, jalankan langkah 1–10 berurutan.

## Langkah build setelah disetujui
1. **Selesaikan clone rife-ncnn-vulkan** di `src/rife-ncnn-vulkan` (atau clone ulang
   kalau proses yang jalan gagal). Baca `README.md` + `CMakeLists.txt`: catat cara
   build Android + dari mana model diunduh (link model ada di README/release).
2. **Download NDK r27c** (~1,1 GB, beberapa menit):
   `curl -L -o ndk-r27c.zip https://dl.google.com/android/repository/android-ndk-r27c-linux.zip`
   lalu `unzip -q ndk-r27c.zip` ke `~/workspace/rife-magisk-module/ndk/`.
   Set `NDK=$PWD/ndk/android-ndk-r27c`.
3. **Siapkan ncnn untuk Android arm64-v8a (Vulkan ON, static).**
   Pilihan A (disarankan kalau tersedia): unduh ncnn Android prebuilt dari
   Tencent/ncnn releases (`ncnn-*-android-vulkan.zip`) dan verifikasi isinya
   (include + libncnn.a + libncnn.so per-ABI, vulkan aktif).
   Pilihan B: build ncnn dari source dengan toolchain NDK
   (`-DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake
   -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24 -DNCNN_VULKAN=ON
   -DNCNN_BUILD_TESTS=OFF -DNCNN_BUILD_BENCHMARK=OFF`).
   Catatan: ncnn Vulkan butuh glslang — kalau build dari source dan glslang
   tidak ketemu, ikuti `ncnn` docs (build glslang dulu) atau pakai Pilihan A.
4. **Build rife-ncnn-vulkan** (arm64-v8a, API 24, static ncnn):
   `cmake -DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake
   -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24
   -Dncnn_DIR=<path-ke-ncnn-android>/lib/cmake/ncnn -B build -S .`
   lalu `cmake --build build -j4`. Hasil: `build/rife-ncnn-vulkan`.
5. **Verifikasi binary rife-ncnn-vulkan** (wajib):
   `file build/rife-ncnn-vulkan` → harus `ELF 64-bit LSB executable, ARM aarch64`.
   `readelf -d build/rife-ncnn-vulkan | grep NEEDED` → hanya library sistem
   (mis. `libvulkan.so`, `libc.so`, `libm.so`, `libdl.so`, `liblog.so`).
   TIDAK boleh ada path Termux (`/data/data/com.termux/...`) atau `libncnn.so`
   (ncnn harus static). Kalau ada NEEDED di luar sistem → build gagal, perbaiki.
6. **Download model RIFE** `rife-v4.6` dan `rife-v4-lite-latest` (file `.param` +
   `.bin` per model, dari link di README/release rife-ncnn-vulkan).
   Taruh di `module/models/rife-v4.6/` dan `module/models/rife-v4-lite-latest/`.
7. **Download ffmpeg static arm64** johnvansickle:
   `curl -L -o ffmpeg-arm64.tar.xz https://johnvansickle.com/ffmpeg/releases/ffmpeg-release-arm64-static.tar.xz`
   lalu extract, ambil `ffmpeg` + `ffprobe` (build ini juga berisi `qt-faststart`,
   tidak perlu). Verifikasi: `file ffmpeg` → `ARM aarch64`; `readelf -h` / `readelf -d`
   (static → NEEDED kosong/minimal). TIDAK bisa dieksekusi di sandbox x86_64 —
   verifikasi statis saja dan catat itu.
8. **Salin ke modul**: `build/rife-ncnn-vulkan` + `ffmpeg` + `ffprobe` ke
   `module/bin/` (chmod 755); model ke `module/models/`. Hapus file build
   yang tidak perlu dari ZIP.
9. **META-INF update-binary**: ambil dari template resmi Magisk
   (`topjohnwu/magisk-module-template`, file `META-INF/com/google/android/update-binary`
   + `updater-script` berisi `#MAGISK`). Jangan tulis dari ingatan — pakai file
   template aslinya. Salin ke `module/` (struktur ZIP: `META-INF/...` di root ZIP,
   berdampingan dengan `module.prop`, `customize.sh`, `service.sh`, `bin/`,
   `scripts/`, `models/`).
10. **Rakit ZIP**: dari dalam folder `module/`:
    `zip -r9 ../Arkael-RIFE-Auto-v1.0.zip META-INF module.prop customize.sh service.sh bin scripts models`
    lalu `sha256sum` + `unzip -l` (cek struktur) + `unzip -t` (cek integritas).
    Nama file: `Arkael-RIFE-Auto-v1.0.zip`.

## Yang masih butuh tes di HP (tidak bisa dites di sandbox)
- Flash ZIP di Magisk → reboot → cek `service.sh` jalan (watcher hidup).
- Log: `tail -f /sdcard/rife-auto.log` (atau `/data/adb/arkael-rife-auto/rife-auto.log`).
- Tes 10 detik dulu (seperti panduan RIFE Termux): rekam klip pendek, dicas,
  game tutup → watcher proses → hasil `*-54fps.mp4` 54 FPS, tidak hitam.
- Gate charging (cabut charger → "Tunggu dicas") dan gate game (buka GTA → "Tunggu game selesai").
- `readelf` di HP tidak perlu; cukup pastikan hasil video benar + log bersih.
- Risiko yang sudah diketahui: frame hitam di Adreno (fallback `RIFE_GPU=-1` CPU,
  jauh lebih lambat); GridSample fallback CPU di Turnip (lambat); storage PNG
  ~4,5 GB/menit video; HUD bisa ghost; proses sambil dicas.

## File-file kerja
- Modul (skeleton, tanpa binary/model): `~/workspace/rife-magisk-module/module/`
- Harness watcher: `/tmp/rife-magisk-test/run-tests.sh` (36/36, sementara di /tmp)
- Script Termux asal (referensi port): `~/workspace/rife-2x-termux/rife-2x.sh`, `rife-auto.sh`

## SELESAI — ZIP terverifikasi 13 Des 2026 ~20:00 WIB
- **ZIP:** `~/workspace/rife-magisk-module/Arkael-RIFE-Auto-v1.0.zip`, 79.310.736 byte (75,6 MB), SHA-256 `f016082e3911c8435f116d7be71faf5a22159b9fc8bc1d649ac51c4a3a037268`. 32 file, `unzip -t` lolos semua, perms update-binary/customize.sh/service.sh/scripts/bin = 755.
- **Build:** NDK r27c; ncnn prebuilt 20261020-android-vulkan (arm64-v8a, libncnn.a + glslang statis); rife-ncnn-vulkan dari clone master `a7532fc`, USE_SYSTEM_NCNN + shim glslang (`glslang-shim/`, target old-style untuk CMakeLists rife). Binary: ELF64 ARM aarch64, stripped 10,7 MB, interp `/system/bin/linker64`, NEEDED hanya lib sistem (vulkan/android/jnigraphics/log/dl/m/c), 0 referensi Termux.
- **Dua patch terhadap upstream (terdokumentasi di source):** (1) `src/warp.cpp`: `if (opt.use_shader_pack8)` → `if (false)` — ncnn 20261020 belum punya `use_shader_pack8`; ncnn ini tidak pernah hasilkan elempack==8, jadi pipeline pack8 tidak pernah dipakai. (2) `src/hash_memory_shim.cpp` + 1 baris di `src/CMakeLists.txt`: shim FNV-1a untuk `std::__ndk1::__hash_memory`, dihapus dari libc++ di NDK r27 tapi masih direferensikan libglslang.a prebuilt (satu-satunya simbol hilang saat link).
- **Model:** rife-v4.6 dari repo nihui (flownet.param/bin, lengkap — v4 hanya butuh flownet); rife-v4-lite-latest = TNTwise rife-v4.25-lite (flownet.param/bin).
- **ffmpeg/ffprobe:** johnvansickle 7.0.2 arm64 static (ELF64 aarch64, statically linked, NEEDED kosong).
- **META-INF:** update-binary + updater-script diambil verbatim dari Magisk v31.1 APK resmi (update-binary identik dengan `topjohnwu/Magisk` scripts/update_binary.sh; updater-script = APK `assets/module_installer.sh`); libbusybox.so 4 ABI dari APK yang sama (update-binary mengekstraknya dari ZIP saat install).
- **Belum dites di HP** (binary arm64 tidak bisa jalan di sandbox x86_64): flash di Magisk → reboot → `tail -f /sdcard/rife-auto.log` → rekam klip 10 dtk, dicas, tutup GTA → harap `*-54fps.mp4`. Risiko diketahui: frame hitam Adreno (fallback RIFE_GPU=-1), GridSample fallback CPU di Turnip (lambat), storage PNG ~4,5 GB/menit, HUD ghost.
- **Catatan penempatan (user 13 Des 02:48 WIB):** modul ini TIDAK jadi repo terpisah — masukkan ke repo APK GTA (Arkael-Dev/Arkael-GTA-5-Android) sebagai folder (mis. `rife-magisk-module/`). Penempatan dilakukan SETELAH build + verifikasi ini; JANGAN push GitHub dulu.
