import os, pathlib
H = pathlib.Path.home() / "workspace/arkael-gta5"
B = pathlib.Path(os.environ.get("ARKAEL_BUILD_DIR", H / "build-v410"))
F = pathlib.Path(os.environ.get(
    "ARKAEL_SMALI_DIR",
    B / "decode/smali_classes2/com/thegwchr/fuzzy"))

# Native: label saja, isi v409 utuh.
p = pathlib.Path(os.environ.get(
    "ARKAEL_NATIVE_C", B / "native/arkael_menyoo.c"))
if p.exists():
    s = p.read_text()
    assert s.count("build 409") + s.count("build 410") == 2
    p.write_text(s.replace("build 409", "build 410"))

def patch(name, pairs):
    q = F / name
    t = q.read_text()
    for a, b in pairs:
        assert t.count(a) == 1, (name, a[:120], t.count(a))
        t = t.replace(a, b)
    q.write_text(t)
    print("patched", name, len(pairs))

# Warna brief: bg #140B2E (sudah), aksen #A855F7 (sudah),
# primary #8B5CF6=-0x74a30a, aksen muda #A78BFA=-0x587b06,
# teks sekunder #C4B5FD=-0x3b4a03, merah lembut
# #F87171=-0x78f8f, teks merah #FCA5A5=-0x35a5b.

# --- ArkaelModManager: statistik jelas, path kontras+ellipsis,
# Pasang Mod primary, Hapus merah lembut, footer tanpa abu,
# dim kuat + safe area.
patch("ArkaelModManager.smali", [
    # statistik dua baris jelas
    ('const-string v14, " mod DLC terpasang  |  "',
     'const-string v14, " mod DLC terpasang\\nAktif: "'),
    ('const-string v5, " aktif  |  "',
     'const-string v5, "  |  Nonaktif: "'),
    ('const-string v5, " nonaktif"',
     'const-string v5, ""'),
    # path: baris sendiri sudah, kontras naik + 11sp + ellipsis
    ("""    const/high16 v13, 0x41200000    # 10.0f

    const v14, -0x718048

    invoke-static {v6, v2, v13, v14, v12}, Lcom/thegwchr/fuzzy/ArkaelModManager;->text(Landroid/app/Activity;Ljava/lang/String;FIZ)Landroid/widget/TextView;

    move-result-object v2

    invoke-virtual {v10, v2}, Landroid/widget/LinearLayout;->addView(Landroid/view/View;)V""",
     """    const/high16 v13, 0x41300000    # 11.0f

    const v14, -0x3b4a03

    invoke-static {v6, v2, v13, v14, v12}, Lcom/thegwchr/fuzzy/ArkaelModManager;->text(Landroid/app/Activity;Ljava/lang/String;FIZ)Landroid/widget/TextView;

    move-result-object v2

    const/4 v13, 0x1

    invoke-virtual {v2, v13}, Landroid/widget/TextView;->setSingleLine(Z)V

    sget-object v13, Landroid/text/TextUtils$TruncateAt;->END:Landroid/text/TextUtils$TruncateAt;

    invoke-virtual {v2, v13}, Landroid/widget/TextView;->setEllipsize(Landroid/text/TextUtils$TruncateAt;)V

    invoke-virtual {v10, v2}, Landroid/widget/LinearLayout;->addView(Landroid/view/View;)V"""),
    # Pasang Mod = primary solid ungu
    ("""    invoke-static {v6, v0}, Lcom/thegwchr/fuzzy/ArkaelModManager;->btn(Landroid/app/Activity;Ljava/lang/String;)Landroid/widget/Button;

    move-result-object v15
""",
     """    invoke-static {v6, v0}, Lcom/thegwchr/fuzzy/ArkaelModManager;->btn(Landroid/app/Activity;Ljava/lang/String;)Landroid/widget/Button;

    move-result-object v15

    const v0, -0x74a30a

    const v12, -0x587b06

    const/high16 v3, 0x41400000    # 12.0f

    invoke-static {v6, v0, v12, v3}, Lcom/thegwchr/fuzzy/ArkaelModManager;->glass(Landroid/app/Activity;IIF)Landroid/graphics/drawable/GradientDrawable;

    move-result-object v0

    invoke-virtual {v15, v0}, Landroid/widget/Button;->setBackground(Landroid/graphics/drawable/Drawable;)V
"""),
    # Hapus = aksen merah lembut
    ("""    const-string v0, "Hapus"

    invoke-static {v6, v0}, Lcom/thegwchr/fuzzy/ArkaelModManager;->btn(Landroid/app/Activity;Ljava/lang/String;)Landroid/widget/Button;

    move-result-object v14
""",
     """    const-string v0, "Hapus"

    invoke-static {v6, v0}, Lcom/thegwchr/fuzzy/ArkaelModManager;->btn(Landroid/app/Activity;Ljava/lang/String;)Landroid/widget/Button;

    move-result-object v14

    const v0, -0x66d5ebb0

    const v12, -0x78f8f

    const/high16 v3, 0x41400000    # 12.0f

    invoke-static {v6, v0, v12, v3}, Lcom/thegwchr/fuzzy/ArkaelModManager;->glass(Landroid/app/Activity;IIF)Landroid/graphics/drawable/GradientDrawable;

    move-result-object v0

    invoke-virtual {v14, v0}, Landroid/widget/Button;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const v0, -0x35a5b

    invoke-virtual {v14, v0}, Landroid/widget/Button;->setTextColor(I)V
"""),
    # dim kuat (v409 dim 0 bikin latar bocor)
    ("""    const/4 v2, 0x0

    invoke-virtual {v1, v2}, Landroid/view/Window;->setDimAmount(F)V

    :cond_v409_wide""",
     """    const v2, 0x3f59999a    # 0.85f

    invoke-virtual {v1, v2}, Landroid/view/Window;->setDimAmount(F)V

    const/4 v2, 0x2

    invoke-virtual {v1, v2}, Landroid/view/Window;->addFlags(I)V

    :cond_v409_wide"""),
    # styleDialog: footer panel gelap (bukan abu) + safe area
    ("""    invoke-virtual {v0, v2}, Landroid/view/Window;->setBackgroundDrawable(Landroid/graphics/drawable/Drawable;)V

    .line 644
    :cond_0""",
     """    invoke-virtual {v0, v2}, Landroid/view/Window;->setBackgroundDrawable(Landroid/graphics/drawable/Drawable;)V

    const v2, 0x3f59999a    # 0.85f

    invoke-virtual {v0, v2}, Landroid/view/Window;->setDimAmount(F)V

    const/4 v2, 0x2

    invoke-virtual {v0, v2}, Landroid/view/Window;->addFlags(I)V

    invoke-virtual {v0}, Landroid/view/Window;->getDecorView()Landroid/view/View;

    move-result-object v2

    const/high16 v3, 0x41900000    # 18.0f

    invoke-static {p0, v3}, Lcom/thegwchr/fuzzy/ArkaelModManager;->dp(Landroid/app/Activity;F)I

    move-result v3

    const/high16 v6, 0x41400000    # 12.0f

    invoke-static {p0, v6}, Lcom/thegwchr/fuzzy/ArkaelModManager;->dp(Landroid/app/Activity;F)I

    move-result v6

    invoke-virtual {v2, v6, v3, v6, v3}, Landroid/view/View;->setPadding(IIII)V

    .line 644
    :cond_0"""),
    # sesudah loop tombol dialog: panel footer digelapkan
    ("""    .line 655
    :catchall_0
    move-exception p0

    :cond_2
    nop

    .line 656
    return-void
.end method

.method static text(""",
     """    const/4 v0, -0x2

    invoke-virtual {p1, v0}, Landroid/app/AlertDialog;->getButton(I)Landroid/widget/Button;

    move-result-object v0

    if-eqz v0, :cond_v410_footer

    invoke-virtual {v0}, Landroid/widget/Button;->getParent()Landroid/view/ViewParent;

    move-result-object v0

    if-eqz v0, :cond_v410_footer

    check-cast v0, Landroid/view/View;

    const v1, -0xf4f9e8

    invoke-virtual {v0, v1}, Landroid/view/View;->setBackgroundColor(I)V

    :cond_v410_footer
    .line 655
    :catchall_0
    move-exception p0

    :cond_2
    nop

    .line 656
    return-void
.end method

.method static text("""),
])

# --- ArkaelGameBackup: desc ringkas, tombol backup primary +
# ikon + status, Restore outline, Hapus Backup merah lembut.
patch("ArkaelGameBackup.smali", [
    ('const-string v1, "Backup Data Game (sebelum pasang mod)\\nBackup folder mods + staging + dlcpacks + file .rpf yang diubah mod. Restore mengembalikan keadaan persis saat backup dibuat. Backup memakai hardlink, jadi tidak makan ruang dobel."',
     'const-string v1, "Backup Data Game\\nSimpan mods, staging, dlcpacks, dan file .rpf yang diubah mod (hardlink, tidak makan ruang dobel). Restore mengembalikan keadaan saat backup dibuat."'),
    ("""    const/4 v1, -0x1

    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextColor(I)V

    .line 63
    const/high16 v2, 0x41500000    # 13.0f""",
     """    const v1, -0x3b4a03

    invoke-virtual {v0, v1}, Landroid/widget/TextView;->setTextColor(I)V

    .line 63
    const/high16 v2, 0x41400000    # 12.0f"""),
    # tombol backup: btn() bertema + primary solid + ikon save
    ("""    new-instance v0, Landroid/widget/Button;

    invoke-direct {v0, p0}, Landroid/widget/Button;-><init>(Landroid/content/Context;)V

    .line 68
    const-string v2, "Backup Data Game Sekarang"

    invoke-virtual {v0, v2}, Landroid/widget/Button;->setText(Ljava/lang/CharSequence;)V
""",
     """    const-string v2, "Backup Data Game Sekarang"

    invoke-static {p0, v2}, Lcom/thegwchr/fuzzy/ArkaelModManager;->btn(Landroid/app/Activity;Ljava/lang/String;)Landroid/widget/Button;

    move-result-object v0

    const v2, -0x74a30a

    const v5, -0x587b06

    const/high16 v6, 0x41400000    # 12.0f

    invoke-static {p0, v2, v5, v6}, Lcom/thegwchr/fuzzy/ArkaelModManager;->glass(Landroid/app/Activity;IIF)Landroid/graphics/drawable/GradientDrawable;

    move-result-object v2

    invoke-virtual {v0, v2}, Landroid/widget/Button;->setBackground(Landroid/graphics/drawable/Drawable;)V

    const/high16 v2, 0x41500000    # 13.0f

    invoke-virtual {v0, v2}, Landroid/widget/Button;->setTextSize(F)V

    const v2, 0x108004e

    const/4 v5, 0x0

    invoke-virtual {v0, v2, v5, v5, v5}, Landroid/widget/Button;->setCompoundDrawablesWithIntrinsicBounds(IIII)V

    const/high16 v2, 0x41000000    # 8.0f

    invoke-static {p0, v2}, Lcom/thegwchr/fuzzy/ArkaelModManager;->dp(Landroid/app/Activity;F)I

    move-result v2

    invoke-virtual {v0, v2}, Landroid/widget/Button;->setCompoundDrawablePadding(I)V
"""),
    ('const-string p0, "Belum ada backup data game. Buat backup dulu sebelum pasang mod, biar bisa restore kalau gagal."',
     'const-string p0, "Belum ada backup. Buat backup dulu sebelum pasang mod."'),
    ("""    const p0, -0x333334

    invoke-virtual {v0, p0}, Landroid/widget/TextView;->setTextColor(I)V""",
     """    const p0, -0x3b4a03

    invoke-virtual {v0, p0}, Landroid/widget/TextView;->setTextColor(I)V"""),
    # Restore: outline bertema (btn)
    ("""    new-instance v2, Landroid/widget/Button;

    invoke-direct {v2, p0}, Landroid/widget/Button;-><init>(Landroid/content/Context;)V

    .line 113""",
     """    const-string v2, ""

    invoke-static {p0, v2}, Lcom/thegwchr/fuzzy/ArkaelModManager;->btn(Landroid/app/Activity;Ljava/lang/String;)Landroid/widget/Button;

    move-result-object v2

    .line 113"""),
    # Hapus Backup: btn + merah lembut
    ("""    new-instance v2, Landroid/widget/Button;

    invoke-direct {v2, p0}, Landroid/widget/Button;-><init>(Landroid/content/Context;)V

    .line 135""",
     """    const-string v2, ""

    invoke-static {p0, v2}, Lcom/thegwchr/fuzzy/ArkaelModManager;->btn(Landroid/app/Activity;Ljava/lang/String;)Landroid/widget/Button;

    move-result-object v2

    const v5, -0x35a5b

    invoke-virtual {v2, v5}, Landroid/widget/Button;->setTextColor(I)V

    .line 135"""),
])

# Status proses backup: klik -> "Memproses backup...",
# selesai/gagal di $4$1 (hanya tombol yang sedang memproses).
patch("ArkaelGameBackup$1.smali", [
    ("""    iget-object p1, p0, Lcom/thegwchr/fuzzy/ArkaelGameBackup$1;->val$create:Landroid/widget/Button;

    const/4 v0, 0x0

    invoke-virtual {p1, v0}, Landroid/widget/Button;->setEnabled(Z)V""",
     """    iget-object p1, p0, Lcom/thegwchr/fuzzy/ArkaelGameBackup$1;->val$create:Landroid/widget/Button;

    const/4 v0, 0x0

    invoke-virtual {p1, v0}, Landroid/widget/Button;->setEnabled(Z)V

    const-string v0, "Memproses backup..."

    invoke-virtual {p1, v0}, Landroid/widget/Button;->setText(Ljava/lang/CharSequence;)V"""),
])

patch("ArkaelGameBackup$4$1.smali", [
    ("""    invoke-virtual {v0, v2}, Landroid/widget/Button;->setEnabled(Z)V

    .line 182
    :cond_0
    return-void""",
     """    invoke-virtual {v0, v2}, Landroid/widget/Button;->setEnabled(Z)V

    invoke-virtual {v0}, Landroid/widget/Button;->getText()Ljava/lang/CharSequence;

    move-result-object v2

    invoke-virtual {v2}, Ljava/lang/Object;->toString()Ljava/lang/String;

    move-result-object v2

    const-string v1, "Memproses"

    invoke-virtual {v2, v1}, Ljava/lang/String;->startsWith(Ljava/lang/String;)Z

    move-result v2

    if-eqz v2, :cond_0

    iget-object v1, p0, Lcom/thegwchr/fuzzy/ArkaelGameBackup$4$1;->val$m:Ljava/lang/String;

    const-string v2, "selesai"

    invoke-virtual {v1, v2}, Ljava/lang/String;->contains(Ljava/lang/CharSequence;)Z

    move-result v1

    if-eqz v1, :cond_v410_gagal

    const-string v1, "Backup selesai"

    goto :goto_v410_status

    :cond_v410_gagal
    const-string v1, "Backup gagal, coba lagi"

    :goto_v410_status
    invoke-virtual {v0, v1}, Landroid/widget/Button;->setText(Ljava/lang/CharSequence;)V

    .line 182
    :cond_0
    return-void"""),
])

# --- ArkaelModRegistry: statistik jelas + desc ringkas +
# HAPUS SEMUA MOD merah lembut.
patch("ArkaelModRegistry.smali", [
    ('const-string v11, "Hapus Mod Terpasang ("',
     'const-string v11, "Mod tercatat dari import: "'),
    ('const-string v11, " tercatat)\\nGraphics "',
     'const-string v11, " import\\nGraphics: "'),
    ('const-string v10, " | Replacement "',
     'const-string v10, "  |  Replacement: "'),
    ('const-string v7, " | Add-on "',
     'const-string v7, "  |  Add-on: "'),
    ('const-string v7, " | Lainnya "',
     'const-string v7, "  |  Lainnya: "'),
    ('const-string v7, "\\nSemua import dicatat di sini termasuk .oiv langsung ke RPF. Hapus Mod + Restore Backup menghapus file mod dan mengembalikan file lama dari backup sebelum import."',
     'const-string v7, "\\nTermasuk .oiv ke RPF. Hapus + Restore Backup mengembalikan file lama sebelum import."'),
    ("""    const-string v6, "HAPUS SEMUA MOD"

    invoke-virtual {v5, v6}, Landroid/widget/Button;->setText(Ljava/lang/CharSequence;)V""",
     """    const-string v6, "HAPUS SEMUA MOD"

    invoke-virtual {v5, v6}, Landroid/widget/Button;->setText(Ljava/lang/CharSequence;)V

    const v6, -0x35a5b

    invoke-virtual {v5, v6}, Landroid/widget/Button;->setTextColor(I)V

    const v6, -0x66d5ebb0

    const v7, -0x78f8f

    const/high16 v8, 0x41400000    # 12.0f

    invoke-static {v0, v6, v7, v8}, Lcom/thegwchr/fuzzy/ArkaelModManager;->glass(Landroid/app/Activity;IIF)Landroid/graphics/drawable/GradientDrawable;

    move-result-object v6

    invoke-virtual {v5, v6}, Landroid/widget/Button;->setBackground(Landroid/graphics/drawable/Drawable;)V"""),
])
print("patched ok")
