# v411 Fix force close menu import mod (basis v410)
APK ~/workspace/your_files/Arkael-GTA-5-v411.apk
SHA-256 576098c584daf1873e5c0ed7b5c030cadd3bf618da935734aea857b72969b831
package com.arkael.gta5 1.2.0 (120), label build 411.
Basis v410 9b10c29ab91464ee6e9a98bf2c17ec7f05dd9011cb7d2f09ba3e8527736ddfbe
(user 21 Dec 2026 22:45 WIB: force close mau buka
menu import mod v410).

## Penyebab (terbukti kode)
Blok footer tema v410 di ArkaelModManager.styleDialog
disisipkan sesudah "goto :goto_0", jadi tidak
terjangkau, lalu jatuh (fallthrough) ke
:catchall_0 move-exception p0. move-exception yang
bisa dicapai fallthrough membuat class
ArkaelModManager gagal verifikasi (VerifyError),
force close saat menu import mod / Mod Manager
dibuka. v409 sebelum tema membuka Mod Manager normal
(screenshot user 21:41 WIB).

## Fix ini saja
Menu: Settings > Launcher & Mod > Mod Manager Arkael.
Footer panel gelap dijalankan sesudah loop tombol
dialog selesai (:cond_2), return-void sebelum
:catchall_0, catchall terpisah move-exception +
return. instance-of View sebelum check-cast parent.
Tema ungu v410 dan semua fungsi utuh: Menyoo smooth,
Mod Manager full lebar, density budget, wall ride,
NOS pendek + percikan + Warna NOS, Ghost Rider,
anti-FC, tanpa HUD GTA 6.
Diff vs v410 tepat 3 entry: classes.dex label 411,
classes2.dex 254224 -> 254232, libarkaelmenyoo.so
label 411 (ukuran sama 304824), 134 entry urutan sama.

## Verifikasi host
test/test_v411.py ALL PASS 14 cek (termasuk urutan
footer sesudah loop dan return sebelum catchall).
audit_registers.py: 900 invoke, 11 error lama yang
sama persis di v409/v410 (reuse register antar
cabang), tidak ada error baru.
Native clang --target=aarch64-linux-android
-mno-outline-atomics -nostdlib -shared -fPIC -Os
(gerbang v312), ekspor tepat 3, NEEDED
liblog/libdl/libc, tanpa simbol outline-atomics.
Apktool 3.0.3 build smali OK; zipalign -c -p 4 OK,
unzip -t OK, apksigner verify OK v3 saja cert
ce3d8eb2 sama v410, aapt2 120/1.2.0.

## Status: SEBAGIAN, belum uji HP
Tidak diklaim fix. Checklist tes user:
[ ] Label 411
[ ] Buka menu import mod / Mod Manager tidak
    force close
[ ] Tema ungu: Backup primary + ikon, footer gelap
    Tutup terbaca, statistik + path jelas
[ ] Pasang Mod/Hapus/ON/OFF/Riwayat/Pulihkan jalan
[ ] Menyoo smooth, density/NOS/Ghost Rider utuh
[ ] Tidak force close pindah app lalu kembali
Credit: STT/HO NG, D4 Trainer GPL-3.0, Arkael Project.
