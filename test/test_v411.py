import zipfile, pathlib
H = pathlib.Path.home() / "workspace/arkael-gta5"
base = zipfile.ZipFile(pathlib.Path.home() / "workspace/your_files/Arkael-GTA-5-v410.apk")
new = zipfile.ZipFile(pathlib.Path.home() / "workspace/your_files/Arkael-GTA-5-v411.apk")
src = (H / "build-v411/native/arkael_menyoo.c").read_text()
mm = (H / "build-v411/decode/smali_classes2/com/thegwchr/fuzzy/ArkaelModManager.smali").read_text()
sd = mm[mm.index(".method static styleDialog"):mm.index(".method static text(")]
checks = []
def ck(n, ok): checks.append((n, bool(ok)))
bn = [i.filename for i in base.infolist()]; nn = [i.filename for i in new.infolist()]
ck("134 entry urutan sama v410", nn == bn and len(nn) == 134)
diff = [n for n in bn if base.read(n) != new.read(n)]
ck("diff tepat dex+classes2+so vs v410", diff == ["classes2.dex", "classes.dex", "lib/arm64-v8a/libarkaelmenyoo.so"])
dex = new.read("classes.dex")
ck("dex label 411", dex.count(b"build 411") == 1 and b"build 410" not in dex)
ck("label native 411", src.count("build 411") == 2)
# Fix FC: footer sesudah loop (:cond_2), return sebelum catchall,
# tidak ada fallthrough ke move-exception.
ck("footer di cond_2 sesudah loop", sd.rindex("goto :goto_0") < sd.rindex(":cond_2") < sd.index(":cond_v411_footer"))
ck("return sebelum catchall", sd.index(":cond_v411_footer") < sd.index("return-void", sd.index(":cond_v411_footer")) < sd.rindex(":catchall_0"))
ck("catchall move-exception lalu return", "move-exception p0\n\n    return-void" in sd)
ck("blok footer lama v410 hilang", "cond_v410_footer" not in mm)
ck("footer tetap gelap + instance-of aman", "-0xf4f9e8" in sd and "instance-of v1, v0, Landroid/view/View;" in sd)
ck("tema v410 utuh", "0x3f59999a" in mm and "setEllipsize" in mm and "mod DLC terpasang\\nAktif: " in mm)
ck("density/wallride/NOS/Ghost utuh", "density budget ped=" in src and "ghost wallride engage alasan=" in src and "nos_release_sparks" in src)
ck("tanpa HUD GTA6/Press Nos", "draw_hud6" not in src and "Press Nos to activate" not in src)
so = new.read("lib/arm64-v8a/libarkaelmenyoo.so")
ck("so label 411", b"build 411" in so and b"build 410" not in so)
ck("tanpa outline atomics symbol", b"__aarch64_" not in so)
for n, ok in checks: print(("PASS " if ok else "FAIL ") + n)
assert all(o for _, o in checks); print(f"ALL PASS {len(checks)} cek")
