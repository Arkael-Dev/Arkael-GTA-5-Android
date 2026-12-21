import pathlib
B = pathlib.Path.home() / "workspace/arkael-gta5/build-v411"
F = B / "decode/smali_classes2/com/thegwchr/fuzzy"

# Native: label saja, isi v410 utuh.
p = B / "native/arkael_menyoo.c"
s = p.read_text()
assert s.count("build 410") == 2, s.count("build 410")
p.write_text(s.replace("build 410", "build 411"))
print("native label 411")

# Fix FC buka Mod Manager v410:
# Blok footer v410 disisipkan sesudah "goto :goto_0" di
# styleDialog, jadi tidak terjangkau, lalu jatuh ke
# :catchall_0 move-exception. move-exception yang bisa
# dicapai fallthrough = VerifyError, class
# ArkaelModManager gagal verifikasi, force close saat
# menu import mod dibuka.
# Perbaikan: footer dijalankan sesudah loop tombol
# selesai (:cond_2), catchall terpisah sesudah return.
q = F / "ArkaelModManager.smali"
t = q.read_text()
old = """    :cond_1
    add-int/lit8 v4, v4, 0x1

    goto :goto_0

    const/4 v0, -0x2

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

.method static text("""
new = """    :cond_1
    add-int/lit8 v4, v4, 0x1

    goto :goto_0

    :cond_2
    const/4 v0, -0x2

    invoke-virtual {p1, v0}, Landroid/app/AlertDialog;->getButton(I)Landroid/widget/Button;

    move-result-object v0

    if-eqz v0, :cond_v411_footer

    invoke-virtual {v0}, Landroid/widget/Button;->getParent()Landroid/view/ViewParent;

    move-result-object v0

    if-eqz v0, :cond_v411_footer

    instance-of v1, v0, Landroid/view/View;

    if-eqz v1, :cond_v411_footer

    check-cast v0, Landroid/view/View;

    const v1, -0xf4f9e8

    invoke-virtual {v0, v1}, Landroid/view/View;->setBackgroundColor(I)V

    :cond_v411_footer
    .line 656
    return-void

    .line 655
    :catchall_0
    move-exception p0

    return-void
.end method

.method static text("""
assert t.count(old) == 1, t.count(old)
q.write_text(t.replace(old, new))
print("patched styleDialog footer flow")
