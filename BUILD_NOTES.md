# v410 Tema Mod Manager ungu gelap (basis v409)
APK ~/workspace/your_files/Arkael-GTA-5-v410.apk
SHA-256 9b10c29ab91464ee6e9a98bf2c17ec7f05dd9011cb7d2f09ba3e8527736ddfbe
package com.arkael.gta5 1.2.0 (120), label build 410.
Basis v409 bed1078ae1bc6d7c27aa192575725b9be15d19c1c5ce57ef43f56e7a099a191d
(user 21 Dec 2026 21:51 WIB: brief tema dialog
Mod Manager, fungsi jangan diubah; repo GitHub
dibuat Actions workflows build APK).

## Tema ini saja (fungsi tidak berubah)
Menu: Settings > Launcher & Mod > Mod Manager Arkael.
1. Tombol Backup Data Game Sekarang: primary solid
   ungu #8B5CF6, ikon save bawaan Android, status
   Memproses backup... lalu Backup selesai / Backup
   gagal, coba lagi. Deskripsi diringkas 2-3 baris,
   teks sekunder #C4B5FD. Restore outline ungu,
   Hapus Backup aksen merah lembut.
2. Footer: panel tombol dialog digelapkan #0B0618
   (bidang abu-abu hilang), Tutup outline ungu teks
   putih terbaca, gaya sama tombol lain.
3. Statistik jelas dua baris: N mod DLC terpasang /
   Aktif: X | Nonaktif: Y. Registry: Mod tercatat
   dari import: N import, Graphics/Replacement/
   Add-on/Lainnya berlabel, deskripsi ringkas,
   HAPUS SEMUA MOD merah lembut.
4. Path folder baris sendiri, #C4B5FD 11sp,
   single line ellipsis.
5. Pasang Mod primary solid ungu, Hapus merah
   lembut, tombol lain outline ungu (sudah).
6. Dim 0.85 + FLAG_DIM_BEHIND (v409 dim 0, latar
   bocor), decor padding safe area 12x18dp.
Latar dialog #140B2E sudut membulat (sudah),
aksen #A855F7/#A78BFA. Tidak ada kotak putih/abu
di tombol backup/restore/hapus lagi.

Sudah ada semua v409: Menyoo smooth, Mod Manager
full lebar, density budget, wall ride, NOS pendek
+ percikan + Warna NOS, Ghost Rider, anti-FC,
tanpa HUD GTA 6. Diff vs v409 tepat 3 entry:
classes.dex label 410, classes2.dex 253548 ->
254224, libarkaelmenyoo.so label 410 (ukuran sama
304824), 134 entry urutan sama.

## GitHub Actions
Repo Arkael-Dev/Arkael-GTA-5-Android source v410.
Workflow .github/workflows/build-apk.yml disiapkan
di source-github-v410/ + workflow-build-apk.txt:
job native selalu jalan (compile + verifikasi .so),
job apk jalan bila BASE_APK_URL diisi (download
base APK, apktool decode, patch tema, repack,
sign dari secret bila ada, upload artifact APK).
GitHub App tidak bisa edit .github/workflows/*
lewat API (403), file workflow harus dipasang
user lewat GitHub web / Termux git. Workflow
belum pernah jalan, belum terbukti.

## Verifikasi host
test/test_v410.py ALL PASS 22 cek.
audit_registers.py: 900 invoke, 11 error lama yang
sama persis di v409 (reuse register antar cabang,
bukan dari patch ini), tidak ada error baru.
Native clang --target=aarch64-linux-android
-mno-outline-atomics -nostdlib -shared -fPIC -Os
(gerbang v312), ekspor tepat 3, NEEDED
liblog/libdl/libc, tanpa simbol outline-atomics,
no version info.
Apktool 3.0.3 build smali OK; zipalign -c -p 4 OK,
unzip -t OK, apksigner verify OK v3 saja cert
ce3d8eb2 sama v409, aapt2 120/1.2.0.

## Status: SEBAGIAN, belum uji HP
Tidak diklaim fix. Checklist tes user:
[ ] Label 410
[ ] Mod Manager: tombol Backup ungu solid + ikon,
    tidak ada kotak putih/abu
[ ] Backup jalan: status Memproses lalu selesai/
    gagal, fungsi sama seperti sebelumnya
[ ] Footer gelap, Tutup terbaca, tidak ada bidang
    abu-abu
[ ] Statistik + path folder terbaca jelas
[ ] Latar belakang tidak bocor, dialog aman dari
    status/navigation bar (landscape)
[ ] Pasang Mod/Hapus/ON/OFF/Riwayat/Pulihkan jalan
[ ] Menyoo smooth, density/NOS/Ghost Rider utuh
[ ] Tidak force close pindah app lalu kembali
[ ] Workflow GitHub terpasang + run pertama hijau
Credit: STT/HO NG, D4 Trainer GPL-3.0, Arkael Project.
