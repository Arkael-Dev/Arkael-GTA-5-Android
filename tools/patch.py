import pathlib
H = pathlib.Path.home() / "workspace/arkael-gta5"
p = H / "build-v409/native/arkael_menyoo.c"
s = p.read_text()
def rep(a, b, n=1):
    global s
    assert s.count(a) == n, (a[:140], s.count(a))
    s = s.replace(a, b)

rep("build 408", "build 409", 2)

# v409 (user 21 Dec 2026 21:21: perbaiki Menyoo biar
# smooth, fix impor menu kaku pakai seperti mode
# setting biasa lebar gak usah menu kedua; v408 bagus).
# Menyoo: scroll + highlight dianimasikan (ease per
# frame) bukan lompat per baris. Logika sel/scroll_base/
# tap tidak berubah, hanya posisi gambar yang meluncur.
rep("""static void draw_menu(void) {
    int count = item_count(cur_cat);""",
"""/* v409 smooth scroll: posisi gambar meluncur ke target
   (scroll_base/sel) dengan ease per frame. */
static float anim_base_f, anim_sel_f;
static int anim_cat = -999, anim_init;
static void draw_menu(void) {
    int count = item_count(cur_cat);""")

rep("""    scroll_base = scroll_window(scroll_base, sel, count);
    int start = scroll_base;
    visible_base = start;    /* touch tap row = visible_base + row */""",
"""    scroll_base = scroll_window(scroll_base, sel, count);
    int start = scroll_base;
    visible_base = start;    /* touch tap row = visible_base + row */
    if (!anim_init || anim_cat != cur_cat ||
        anim_base_f - start > VISIBLE_ROWS ||
        start - anim_base_f > VISIBLE_ROWS ||
        anim_sel_f - sel > VISIBLE_ROWS ||
        sel - anim_sel_f > VISIBLE_ROWS) {
        anim_base_f = (float)start;
        anim_sel_f = (float)sel;
        anim_cat = cur_cat;
        anim_init = 1;
    } else {
        anim_base_f += ((float)start - anim_base_f) * 0.35f;
        anim_sel_f += ((float)sel - anim_sel_f) * 0.35f;
        if (anim_base_f - start < 0.01f &&
            start - anim_base_f < 0.01f)
            anim_base_f = (float)start;
        if (anim_sel_f - sel < 0.01f &&
            sel - anim_sel_f < 0.01f)
            anim_sel_f = (float)sel;
    }
    int anim_first = (int)anim_base_f;
    float anim_frac = anim_base_f - (float)anim_first;""")

# Header digambar SESUDAH baris supaya baris yang sedang
# meluncur tertutup header/footer, tidak bocor keluar.
header = """    /* header: theme titlebox, centred title font 7 + subtitle */
    draw_rect(mx, mtop + HEAD_H * 0.5f, MENU_W, HEAD_H,
              th->hr, th->hg, th->hb, 250);
    int tlen = 0;
    while (title[tlen]) tlen++;
    float tscale, ty;
    if (tlen <= 14)      { tscale = 0.75f; ty = 0.016f; }
    else if (tlen <= 18) { tscale = 0.62f; ty = 0.022f; }
    else if (tlen <= 22) { tscale = 0.51f; ty = 0.027f; }
    else                 { tscale = 0.40f; ty = 0.031f; }
    /* v335 (HO NG: layout not Menyoo): same layout/function,
       only the header writing differs -- root reads
       "Arkael Trainer" in the script font (1), categories
       keep font 7. */
    draw_text2c(title, mx, mtop + ty * L_S, tscale * L_S,
                cur_cat < 0 ? 1 : 7, 1, th->tr, th->tg, th->tb);
    /* Subtitle line shows the last action status (drawn, not only
       logged) so a toggle left ON is visible on screen; before any
       action it keeps the open/close hint. */
    draw_text2c(status_line[0] ? status_line : L(S_ST_HINT), mx,
                mtop + 0.0595f * L_S, 0.25f * L_S, 0, 1,
                th->tr, th->tg, th->tb);
"""
rep(header, "    const char *title = cur_cat < 0 ? \"Arkael Trainer\" : cat_title(cur_cat);\n")

rep("""    for (int i = 0; i < rows; i++) {
        int idx = start + i;
        float y = body_top + ROW_H * i;
        if (idx == sel)
            draw_rect(mx, y + ROW_H * 0.5f, MENU_W, ROW_H,
                      th->lr, th->lg, th->lb, 211);""",
"""    /* highlight meluncur mengikuti anim_sel_f */
    draw_rect(mx, body_top +
              (anim_sel_f - anim_base_f) * ROW_H + ROW_H * 0.5f,
              MENU_W, ROW_H, th->lr, th->lg, th->lb, 211);
    for (int i = 0; i <= rows; i++) {
        int idx = anim_first + i;
        if (idx < 0 || idx >= count) continue;
        float y = body_top + ROW_H * i - anim_frac * ROW_H;""")

rep("""    /* footer: titlebox again, count right, arrows if scrollable */""",
header + """    /* footer: titlebox again, count right, arrows if scrollable */""")

p.write_text(s)

# Smali: Mod Manager (menu impor) full lebar seperti
# Settings, bukan dialog kecil menu kedua di atasnya.
q = (H / "build-v409/decode/smali_classes2/com/thegwchr"
     "/fuzzy/ArkaelModManager.smali")
t = q.read_text()
def reps(a, b, n=1):
    global t
    assert t.count(a) == n, (a[:140], t.count(a))
    t = t.replace(a, b)

# show(): sesudah styleDialog, window MATCH_PARENT x
# MATCH_PARENT + dim 0, jadi lebar penuh seperti
# Settings biasa dan menu di belakang tidak kelihatan.
reps("""    invoke-static {v6, v0}, Lcom/thegwchr/fuzzy/ArkaelModManager;->styleDialog(Landroid/app/Activity;Landroid/app/AlertDialog;)V

    .line 892
    return-void
.end method""",
"""    invoke-static {v6, v0}, Lcom/thegwchr/fuzzy/ArkaelModManager;->styleDialog(Landroid/app/Activity;Landroid/app/AlertDialog;)V

    invoke-virtual {v0}, Landroid/app/AlertDialog;->getWindow()Landroid/view/Window;

    move-result-object v1

    if-eqz v1, :cond_v409_wide

    const/4 v2, -0x1

    invoke-virtual {v1, v2, v2}, Landroid/view/Window;->setLayout(II)V

    const/4 v2, 0x0

    invoke-virtual {v1, v2}, Landroid/view/Window;->setDimAmount(F)V

    :cond_v409_wide
    .line 892
    return-void
.end method""")

# Scroll daftar mod + toolbar smooth (tidak kaku).
reps("""    invoke-virtual {v11, v12}, Landroid/widget/HorizontalScrollView;->setHorizontalScrollBarEnabled(Z)V""",
"""    invoke-virtual {v11, v12}, Landroid/widget/HorizontalScrollView;->setHorizontalScrollBarEnabled(Z)V

    const/4 v12, 0x1

    invoke-virtual {v11, v12}, Landroid/widget/HorizontalScrollView;->setSmoothScrollingEnabled(Z)V

    const/4 v12, 0x0""")

reps("""    invoke-virtual {v1, v11}, Landroid/widget/ScrollView;->addView(Landroid/view/View;)V""",
"""    invoke-virtual {v1, v11}, Landroid/widget/ScrollView;->addView(Landroid/view/View;)V

    invoke-virtual {v1, v0}, Landroid/widget/ScrollView;->setSmoothScrollingEnabled(Z)V""")

q.write_text(t)
print("patched ok")
