# v409 Menyoo smooth + impor lebar (basis v408)
APK ~/workspace/your_files/Arkael-GTA-5-v409.apk
SHA-256 bed1078ae1bc6d7c27aa192575725b9be15d19c1c5ce57ef43f56e7a099a191d
package com.arkael.gta5 1.2.0 (120), label build 409.
Basis v408 1e231addf296d6d206449d129392631f191d2086be7d71a15ea526bc00b7d9df
(user 21 Dec 2026 21:21 WIB: v408 sudah bagus,
perbaiki Menyoo biar smooth, fix impor menu kaku
pakai seperti mode setting biasa lebar gak usah
ada menu kedua).

## Fix ini saja
1. Menyoo smooth (native draw_menu): posisi scroll
   dan highlight meluncur dengan ease 0.35/frame ke
   target sel/scroll_base, bukan lompat per baris.
   Snap saat ganti kategori atau lompat jauh.
   Header/footer digambar sesudah baris supaya baris
   yang meluncur tidak bocor keluar panel. Logika
   sel, scroll_window, tap row (visible_base) tidak
   berubah.
2. Menu impor lebar (ArkaelModManager.show smali):
   window MATCH_PARENT x MATCH_PARENT + dim 0,
   jadi Mod Manager full lebar seperti Settings
   biasa, bukan dialog kecil menu kedua di atasnya.
   Scroll daftar mod + toolbar Pasang Mod
   setSmoothScrollingEnabled(true).
   Fungsi import/ON/OFF/hapus/riwayat/pulihkan dan
   register tombol tidak berubah.

Menu: Arkael Trainer (logo) scroll atas/bawah;
Settings > Launcher & Mod > Mod Manager Arkael.

Sudah ada semua v408: density budget aplikasi lama,
multiplier/populate/clear 0%/cfg, wall ride, NOS
pendek + percikan + Warna NOS, Ghost Rider, anti-FC,
tanpa HUD GTA 6. Diff vs v408 tepat 3 entry:
classes.dex label 409, classes2.dex 253408 ->
253548, libarkaelmenyoo.so 304392 -> 304824,
134 entry urutan sama.

## Verifikasi host
test/test_v409.py ALL PASS 17 cek.
audit_registers.py PASS 687 invoke (show locals=25).
Native clang --target=aarch64-linux-android
-mno-outline-atomics -nostdlib -shared -fPIC -Os
(gerbang v312), ekspor tepat 3, NEEDED
liblog/libdl/libc, 0 cas/swp/ldxr/stxr.
Apktool 3.0.3 build smali OK; zipalign -c -p 4 OK,
unzip -t OK, apksigner verify OK v3 saja cert
ce3d8eb2 sama v408, aapt2 120/1.2.0.

## Status: SEBAGIAN, belum uji HP
Tidak diklaim fix. Checklist tes user:
[ ] Label 409
[ ] Scroll Menyoo atas/bawah meluncur smooth,
    highlight tidak lompat kaku
[ ] Tap baris tetap kena baris yang benar
[ ] Mod Manager full lebar seperti Settings,
    tidak ada menu kedua kecil di atasnya
[ ] Scroll daftar mod smooth, Pasang Mod jalan
[ ] Density/wall ride/NOS/Ghost Rider tidak rusak
[ ] Tidak force close pindah app lalu kembali
Credit: STT/HO NG, D4 Trainer GPL-3.0, Arkael Project.
