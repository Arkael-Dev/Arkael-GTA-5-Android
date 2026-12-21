/* Arkael Menyoo native v322 -- own code.
   v324: skin fresh ped + ghostrid flaming skull, spawner map
   v323: skin components auto + vehicle categories
   v320: random headlight colour + underglow (neon) colour
   in Vehicle Options, 2 rows only (user 21 Dec 00:43 WIB).
   Neon flow from old Arkael v206 LAMPU KOLONG (build-v206/
   BUILD_NOTES.md): SET_VEHICLE_MOD_KIT(veh,0), neon 4 sides
   index 0-3, SET_VEHICLE_NEON_COLOUR clamp 0-255, full-
   saturation presets ungu 255,0,255 / biru 0,140,255 /
   hijau 0,255,120 / pink 255,0,200 / merah / putih / off.
   Engine .symtab name is SET_VEHICLE_NEON_ENABLED 0x17e6e2c
   (veh,side,enabled), SET_VEHICLE_NEON_COLOUR 0x17e6bf4
   (veh,r,g,b). Headlight: mod kit 0 + TOGGLE_VEHICLE_MOD
   22 ON + SET_VEHICLE_XENON_LIGHT_COLOR_INDEX 0x17d95cc
   (veh,index 0..12, 13 colours), GET_ 0x17d9668; wrapper
   arg slots verified by disassembly. Own code.
   v319: Wardrobe/Outfits in Player Options, STT flow
   (Player Options > Wardrobe > Default/Random outfit,
   Components, Props; audit-menyoo-stt-tampilan-v295.md),
   own code, credit STT/HO NG. 12 components + texture,
   5 props (0,1,2,6,7) + texture, counts from
   GET_NUMBER_OF_PED_*_VARIATIONS of the current model,
   prop drawable -1 = none (CLEAR_PED_PROP). All 13
   wardrobe natives verified in engine .symtab.
   v316: gamepad menu input separated from the game
   (community report 20 Dec 23:47: menu buttons also
   affected the game). While the menu is open every tick
   DISABLE_CONTROL_ACTION (verified .symtab 0x16c372c,
   3 args pad/control/related) blocks the D-pad, A/B,
   LB/RB and every game action those buttons trigger
   (jump/sprint/enter/cover/weapon/radio/camera/move and
   look axes, vehicle steer/accel/brake), groups 0 and 2;
   menu nav reads IS_DISABLED_CONTROL_* (0x16c266c /
   0x16c2614) OR the normal reads, Menyoo PC pattern.
   Menu closed: nothing disabled, all controls normal.
   RB + D-pad Left combo still opens/closes (read via the
   disabled variants while open). Pause stays enabled.
   STT pad mode (user video 23:49): panel stays fixed,
   left/right analog sticks only move the menu selection
   (up/down/left/right values, threshold + hold-repeat),
   character/vehicle/camera stay completely still.
   v315: real bodyguards in Bodyguards / Ped Options, flow
   from the old Arkael Squad Manager era (audit-bodyguard-
   v315.md: 12 spawn models, Squad God Mode, Dismiss All,
   regroup, weapon equip; commands bgspawn/bggod/bgclear/
   bgtp/bgweapon in the old libshv_ext). Own code: group
   member + relationship companion + follow offset + enter
   vehicle as passenger + combat attackers, max 7 (player
   group seats). No LuvHub code/binary copied.
   v311: D4 Trainer 2.5.1 feature parity inside the STT panel
   (audit-d4-fitur-vs-arkael-v311.md): full weather cycle incl.
   Snow/Blizzard/Xmas falling snow, cloud hats, ground snow in
   the exact D4 ext_wth_snow order, wind/waves/puddles/gravity,
   world actions (kill/explode/bounce/clear/fireworks/meteor/
   EMP/riot + loops), portable radio, big minimap, fake wanted,
   coordinates/FPS overlay, camera angle/top-down/cinematic/
   no-shake (native paths only), weapon max-ammo/attachments/
   parachute/infinite clip+reserve/explosive+fire ammo/damage/
   one-hit/bullet-time/tint/select list, teleport forward/up/
   objective/waypoint-here/ground, clock hour/minute/pause/
   slow-motion, and a persistent Menyoo menu theme (Settings).
   D4 source is GPL-3.0-only; flows/values taken from it are
   credited in BUILD_NOTES and the source zip. No D4/STT code
   or binary copied; every native below was verified in the
   Arkael engine .symtab with wrapper argument checks.
   v310: spawn pointer fix. v309:
   v309: old Arkael features the user missed, back inside the
   STT panel (audit-menyoo-lama-vs-stt-v309.md): Misc gains
   Hide HUD & Radar combined (exact old flow: DISPLAY_HUD/
   RADAR once + HIDE_HUD_AND_RADAR_THIS_FRAME +
   HIDE_HELP_TEXT_THIS_FRAME every tick; the old app never
   had minimap position), Ped/Vehicle/Traffic Density values
   (left/right, tap cycles, hard cap 5.0x like STT/SANBOX --
   old slider went to 30x and crashed at 6.7x on the user
   phone), Spawn Random NPC / Random Vehicle many at once
   (old pools, staged), and a build label row in Settings
   (Arkael GTA 5 v1.2.0 build 310) so nobody needs a Termux
   command to know the version.
   v308: toggle ON green (STT panel look), STT-style scroll
   window (cursor kept mid-list), gamepad hold-repeat +
   RB + D-pad Left open/close, and Menyoo bug fixes from
   audit-menyoo-bug-v308.md (proofs never cleared, Reset All
   incomplete, vehicle motion-blur desync, dead Settings
   rows, pending model leak, sel clamp on draw). Minimap
   bottom position has no proven native path in this engine
   (SET_MINIMAP_COMPONENT is map-component colouring, radar
   is not a HUD component) so no gimmick toggle was added.
   v307: add-on vehicle list also merges custom_vehicles.txt
   (the registry Arkael import writes) so pack imports show in
   Add-on Cars/Vehicles without re-import; Sort by Name /
   Sort by Newest installed rows like the STT Menyoo flow.
   v301: menu localization (13 languages, system language via
   Java action 2100000+langId, locale-property fallback).
   Flow follows the STT 2.18 Menyoo method (credit: STT / HO NG):
   libskin hooks the PLAYER_PED_ID script-command handler and, on
   the first tick, dlopens this library and calls menyoo_tick()
   once per frame; the menu is drawn in-game by the game itself
   through script natives, and native handlers are resolved by
   parsing the engine ELF .symtab for scrWrapped_<NAME>4Call.
   No STT code, binary or assets are copied; every line below is
   an Arkael implementation of that flow.
   ScrInfo layout (verified against engine handlers, e.g.
   GET_ENTITY_COORDS writes a padded Vector3 -- floats at
   result+0/+8/+0x10 -- and GET_CURRENT_PED_WEAPON writes through
   the pointer stored in arg slot 1):
     +0x00 result ptr (32-byte buffer)
     +0x08 argCount u32
     +0x10 args ptr (u64 slots; float bits / int / pointer)
     +0x18 outCount u32
     +0x20 out ptrs ptr
   Built -nostdlib: declarations are our own, no libc headers. */
typedef unsigned long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef long i64;

extern int __android_log_print(int prio, const char *tag, const char *fmt, ...);
extern int dl_iterate_phdr(int (*cb)(void *info, u64 size, void *data), void *data);
extern void *fopen(const char *path, const char *mode);
extern u64 fread(void *ptr, u64 size, u64 nmemb, void *stream);
extern char *fgets(char *buf, int size, void *stream);
extern int fclose(void *stream);
extern int fprintf(void *stream, const char *fmt, ...);
extern int fseek(void *stream, long off, int whence);
extern long ftell(void *stream);
extern int snprintf(char *buf, u64 size, const char *fmt, ...);
extern int strcmp(const char *a, const char *b);
extern int strncmp(const char *a, const char *b, u64 n);
extern u64 strlen(const char *s);
extern char *getcwd(char *buf, u64 size);

#define LOGI(...) __android_log_print(4, "ArkaelMenyoo", __VA_ARGS__)
#define LOGW(...) __android_log_print(5, "ArkaelMenyoo", __VA_ARGS__)

/* ---------------- small helpers (own code) ---------------- */
static int s_eq(const char *a, const char *b) { return !strcmp(a, b); }
static void s_copy(char *dst, u64 cap, const char *src) {
    u64 i = 0;
    if (!cap) return;
    while (src && src[i] && i + 1 < cap) { dst[i] = src[i]; i++; }
    dst[i] = 0;
}
static u64 fbits(float f) { union { float f; u32 u; } v; v.f = f; return v.u; }
#define AI(x) ((u64)(u32)(x))          /* int / bool / hash arg */
#define AF(x) fbits(x)                 /* float arg */
#define AS(x) ((u64)(x))               /* string / pointer arg */

/* ---------------- localization (v301, own code) ----------------
   Java sends the system language synchronously through the JNI
   door as action 2100000+langId (never queued): 0=en 1=id 2=ms
   3=fil/tl 4=es 5=pt 6=fr 7=de 8=it 9=nl 10=pl 11=tr 12=vi.
   If Java has not sent one yet, fall back to the system locale
   properties. All strings are ASCII-only on purpose: the game
   font's coverage of accented / Vietnamese glyphs is unproven,
   so translations use plain transliteration instead of risking
   missing glyphs. Vehicle/ped/add-on model names and place
   names stay as-is; ON/OFF stays universal. */
extern int __system_property_get(const char *name, char *value);
#define LANG_COUNT 13
static volatile int menyoo_lang = -1;  /* -1 = not decided yet */
enum {
    S_CAT_PLAYER, S_CAT_VEHICLE, S_CAT_ADDON_CARS, S_CAT_WEAPON,
    S_CAT_TELEPORT, S_CAT_WEATHER, S_CAT_TIME, S_CAT_MISC,
    S_CAT_FUEL, S_CAT_SPEEDO, S_CAT_GRAPHICS, S_CAT_BENNY,
    S_CAT_SETTINGS, S_CAT_BODYGUARDS, S_CAT_ANIM, S_CAT_SAVELOG,
    S_ADDON_PEDS, S_VEH_SPAWNER, S_ADDON_VEHS, S_P_INVINC,
    S_P_NEVER, S_P_HEAL, S_P_ARMOUR, S_P_FAST,
    S_P_JUMP, S_P_INVIS, S_V_FIXWASH, S_V_INVINC,
    S_V_AUTOREPAIR, S_V_AUTOFLIP, S_V_SEATBELT, S_V_BOOST,
    S_V_SLIDY, S_V_NOGRAV, S_V_ENGON, S_V_ENGOFF,
    S_V_DELETE, S_W_GIVEALL, S_W_INFAMMO, S_W_REMOVE,
    S_TP_WAYPOINT, S_WE_SUNNY, S_WE_RAIN, S_WE_THUNDER,
    S_WE_FOG, S_WE_SNOW, S_T_MORNING, S_T_NOON,
    S_T_EVENING, S_T_MIDNIGHT, S_M_HIDEHUD, S_M_HIDERADAR,
    S_M_BLACKOUT, S_M_NOPEDS, S_M_NOTRAFFIC, S_F_FILL,
    S_F_CHECK, S_F_REPAIRENG, S_SP_SHOW, S_SP_SAVE,
    S_SP_BRING, S_SP_SIT, S_G_MBP, S_G_MBV,
    S_G_CLEAR, S_G_SHOWHUD, S_B_MAX, S_B_TURBO,
    S_B_XENON, S_B_TELEPORT, S_A_YOGA, S_A_GUARD,
    S_A_PICNIC, S_A_SMOKING, S_A_STOP, S_SET_MENU_FMT,
    S_SET_TOUCH, S_SET_RESET, S_SET_CLOSE, S_ADDON_EMPTY,
    S_ADDON_VEHS_FMT, S_ST_HINT, S_ST_MODEL_INVALID, S_ST_LOADING,
    S_ST_SKIN, S_ST_SPAWN, S_ST_SPAWN_FAIL, S_ST_SPAWN_PED,
    S_ST_SPAWN_PED_FAIL, S_ST_MODEL_TIMEOUT, S_ST_WEAPONS_GIVEN, S_ST_TELEPORT,
    S_ST_NO_WAYPOINT, S_ST_SAVELOG_FAIL, S_ST_LOG_SAVED, S_ST_NOT_IN_VEH,
    S_ST_VEH_REPAIRED, S_ST_VEH_DELETED, S_ST_WEAPONS_REMOVED, S_ST_WEATHER_FMT,
    S_ST_TIME_FMT, S_ST_TANK_FULL, S_ST_TANK_HEALTH, S_ST_ENGINE_REPAIRED,
    S_ST_PERSONAL_SAVED, S_ST_NO_PERSONAL, S_ST_PERSONAL_ARRIVED, S_ST_PERSONAL_SIT,
    S_ST_TIMECYCLE_CLEARED, S_ST_HUD_SHOWN, S_ST_ANIM_FMT, S_ST_ANIM_STOPPED,
    S_ST_ALL_RESET, S_SORT_NAME, S_SORT_NEWEST,
    S_M_HIDEHUDRADAR, S_M_PEDDENS, S_M_VEHDENS, S_M_TRFDENS,
    S_M_SPAWNNPC_FMT, S_M_SPAWNVEH_FMT, S_ST_SPAWNED_NPC_FMT,
    S_ST_SPAWNED_VEH_FMT, S_ST_DENSITY_FMT,
    S_WE_TYPE, S_WE_CLOUD, S_WE_SNOWGROUND,
    S_WE_WIND, S_WE_WAVES, S_WE_PUDDLES,
    S_WE_GRAVITY, S_WE_RESET, S_WLD_KILL,
    S_WLD_EXPVEH, S_WLD_JUMPVEH, S_WLD_CLEAR,
    S_WLD_FIREWORK, S_WLD_METEOR, S_WLD_EMP,
    S_WLD_RIOT, S_WLD_FWLOOP, S_WLD_METLOOP,
    S_WLD_JUMPLOOP, S_M_RADIO, S_M_BIGMAP,
    S_M_FAKEWANT, S_M_COORDS, S_M_FPS,
    S_M_CAMMODE, S_M_TOPDOWN, S_M_CINEMATIC,
    S_M_NOSHAKE, S_W_MAXAMMO, S_W_ATTACH,
    S_W_PARACHUTE, S_W_INFCLIP, S_W_INFRES,
    S_W_EXPMELEE, S_W_EXPAMMO, S_W_FIREAMMO,
    S_W_DAMAGE, S_W_ONEHIT, S_W_BULLETTIME,
    S_W_TINT, S_W_SELECT, S_TP_FORWARD,
    S_TP_UP50, S_TP_OBJECTIVE, S_TP_WPHERE,
    S_TP_GROUND, S_T_HOUR, S_T_MINUTE,
    S_T_PAUSE, S_T_SLOWMO, S_SET_THEME,
    S_ST_NONE_NEAR, S_SET_NOSBTN,
    S_BG_ACTIVE_FMT, S_BG_GOD, S_BG_WEAPON, S_BG_DISMISS,
    S_ST_BG_SPAWNED_FMT, S_ST_BG_FULL, S_ST_BG_DISMISSED_FMT,
    S_ST_BG_REGROUP_FMT, S_P_ORIGINAL,
    S_P_WARDROBE, S_WD_RANDOM, S_WD_DEFAULT,
    S_WD_COMPONENTS, S_WD_PROPS, S_WD_TEXTURE,
    S_V_LAMP_RANDOM, S_V_NEON,
    S_NEON_OFF, S_NEON_PURPLE, S_NEON_BLUE, S_NEON_GREEN,
    S_NEON_PINK, S_NEON_RED, S_NEON_WHITE,
    S_VCAT_CAR, S_VCAT_BIKE, S_VCAT_PLANE, S_VCAT_BOAT,
    S_P_GHOSTMODE,
    S_SET_KILLCAM, S_SET_CRASHCAM, S_V_BLUESPARK, S_SET_HUD6,
    S_P_GHOSTCOLOR, S_P_SKINEFFECT,
    S_M_TAXI, S_M_POLICE, S_M_BLOOD,
    S_P_GHOSTSIZE,
    S_P_PHANTOMCOLOR, S_P_PHANTOMMODE, S_P_AUTOFXTYPE,
    S_V_NOSCOLOR,
    S_COUNT
};
/* STRINGS[lang][id]; lang order en id ms fil es pt fr de it nl pl tr vi */
static const char *STRINGS[LANG_COUNT][S_COUNT] = {
    { /* en */
        "Player Options", "Vehicle Options", "Add-on Cars",
        "Weapon Options", "Teleport Options", "Weather Options",
        "Time Options", "Misc Options", "Fuel",
        "Speedometer & Personal Vehicle", "Graphics", "Benny's Motor Works",
        "Settings", "Bodyguards / Ped Options", "Animations",
        "Save log now", "Add-on Peds", "Vehicle Spawner",
        "Add-on Vehicles", "Invincibility", "Never Wanted",
        "Heal & Armour", "Armour", "Fast Run",
        "Super Jump", "Invisibility", "Fix & Wash",
        "Invincibility (Looped)", "Auto-Repair", "Auto-Flip",
        "Seatbelt", "Race Boost On Horn", "Slidy Tyres",
        "No Gravity", "Engine On", "Engine Off",
        "Delete Vehicle", "Give all weapons", "Infinite Ammo",
        "Remove all weapons", "Teleport to Waypoint", "Extra Sunny",
        "Rain", "Thunder", "Foggy",
        "Snow", "Morning (08:00)", "Noon (12:00)",
        "Evening (18:00)", "Midnight (00:00)", "Hide HUD",
        "Hide Radar", "Blackout", "No Pedestrians",
        "No Traffic", "Fill Tank", "Check Tank Health",
        "Repair Engine", "Show Speedometer", "Save Personal Vehicle",
        "Bring Personal Vehicle", "Sit in Personal Vehicle", "Motion Blur (Player)",
        "Motion Blur (Vehicle)", "Clear Timecycle", "Show HUD & Radar",
        "Max Upgrade", "Turbo", "Xenon Lights",
        "Teleport to Benny's", "Yoga", "Guard Stand",
        "Picnic", "Smoking", "Stop Animation",
        "Menu: %s", "Tap menu rows directly", "Reset All Toggles",
        "Close Menu", "None (addon_meta empty)", "Add-on Vehicles (%d)",
        "Open / close: RB + D-pad Left", "Invalid model: %s", "Loading model %s...",
        "Skin: %s", "Spawn: %s", "Spawn failed: %s",
        "Spawn ped: %s", "Spawn ped failed: %s", "Model timeout: %s",
        "All weapons given (%d)", "Teleport: %s", "No waypoint",
        "Save log failed", "Log saved", "Not in a vehicle",
        "Vehicle repaired", "Vehicle deleted", "Weapons removed",
        "Weather: %s", "Time %02d:00", "Tank full",
        "Tank health %.0f", "Engine repaired", "Personal vehicle saved",
        "No personal vehicle yet", "Personal vehicle arrived", "Sitting in personal vehicle",
        "Timecycle cleared", "HUD & Radar shown", "Animation: %s",
        "Animation stopped", "All toggles reset",
        "Sort by Name", "Sort by Newest installed",
        "Hide HUD & Radar", "Ped Density", "Vehicle Density",
        "Traffic Density", "Spawn Random NPC x%d",
        "Spawn Random Vehicle x%d", "Spawned %d NPC",
        "Spawned %d vehicles", "%s %d%%",
        "Weather Type", "Cloud Style", "Snow on Ground",
        "Wind", "Waves", "Puddles",
        "Gravity", "Reset Weather", "Kill Nearest Enemies",
        "Explode Nearest Vehicle", "Bounce Nearest Vehicle", "Clear Vehicles & NPCs",
        "Fireworks", "Meteor", "EMP Mode",
        "Riot Mode", "Fireworks Loop", "Meteor Loop",
        "Bounce Vehicles Loop", "Portable Radio", "Big Minimap",
        "Fake Wanted", "Show Coordinates", "Show FPS",
        "Camera Angle", "Top-Down Camera", "Cinematic Camera",
        "Stop Camera Shake", "Max Ammo", "All Attachments",
        "Parachute", "Infinite Magazine", "Infinite Reserve Ammo",
        "Explosive Melee", "Explosive Ammo", "Fire Ammo",
        "Weapon Damage", "One Hit Kill", "Bullet Time",
        "Weapon Tint", "Select Weapon", "Teleport Forward",
        "Teleport Up 50m", "Teleport to Objective", "Waypoint to Player",
        "Teleport to Ground", "Hour", "Minute",
        "Pause Clock", "Slow Motion", "Menu Theme",
        "Nothing nearby",
        "NOS Button",
        "Bodyguards Active: %d/%d (Regroup)",
        "Squad God Mode",
        "Bodyguard Weapon",
        "Dismiss All Bodyguards",
        "Bodyguard spawned (%d active)",
        "Bodyguard squad full (max %d)",
        "Bodyguards dismissed: %d",
        "Squad regrouping: %d",
        "Back to Original Character",
        "Wardrobe", "Random Outfit", "Default Outfit", "Components", "Props", "Texture",
        "Random Headlight Colour", "Underglow Colour", "Off", "Purple", "Blue", "Green", "Pink", "Red", "White",
        "Cars", "Motorcycles", "Planes", "Boats",
        "Ghost Rider Mode",
        "Kill Camera", "Crash Camera", "Vehicle Blue Sparks", "", "Ghost Rider Flame Colour", "Auto Skin Effect", "Become Taxi Driver", "Become Police", "Blood Splatter Effect", "Ghost Rider Flame Size", "Phantom Effect Colour", "Phantom Effect Mode", "Auto Effect Type", "NOS Colour"
    },
    { /* id */
        "Opsi Pemain", "Opsi Kendaraan", "Mobil Add-on",
        "Opsi Senjata", "Opsi Teleport", "Opsi Cuaca",
        "Opsi Waktu", "Opsi Lainnya", "Bahan Bakar",
        "Speedometer & Kendaraan Pribadi", "Grafik", "Benny's Motor Works",
        "Pengaturan", "Pengawal / Opsi Ped", "Animasi",
        "Simpan log sekarang", "Ped Add-on", "Spawner Kendaraan",
        "Kendaraan Add-on", "Kebal", "Anti Polisi",
        "Pulih & Armor", "Armor", "Lari Cepat",
        "Lompat Super", "Tidak Terlihat", "Perbaiki & Cuci",
        "Kebal (Terus)", "Perbaiki Otomatis", "Balik Otomatis",
        "Sabuk Pengaman", "Boost Saat Klakson", "Ban Licin",
        "Tanpa Gravitasi", "Mesin Nyala", "Mesin Mati",
        "Hapus Kendaraan", "Beri semua senjata", "Peluru Tak Terbatas",
        "Hapus semua senjata", "Teleport ke Waypoint", "Sangat Cerah",
        "Hujan", "Petir", "Berkabut",
        "Salju", "Pagi (08:00)", "Siang (12:00)",
        "Sore (18:00)", "Tengah Malam (00:00)", "Sembunyikan HUD",
        "Sembunyikan Radar", "Mati Lampu", "Tanpa Pejalan Kaki",
        "Tanpa Lalu Lintas", "Isi Tangki Penuh", "Cek Kesehatan Tangki",
        "Perbaiki Mesin", "Tampilkan Speedometer", "Simpan Kendaraan Pribadi",
        "Datangkan Kendaraan Pribadi", "Duduk Kendaraan Pribadi", "Motion Blur (Pemain)",
        "Motion Blur (Kendaraan)", "Bersihkan Timecycle", "Tampilkan HUD & Radar",
        "Upgrade Maksimal", "Turbo", "Lampu Xenon",
        "Teleport ke Benny's", "Yoga", "Berdiri Jaga",
        "Piknik", "Merokok", "Hentikan Animasi",
        "Menu: %s", "Sentuh baris menu langsung", "Reset Semua Toggle",
        "Tutup Menu", "Tidak ada (addon_meta kosong)", "Kendaraan Add-on (%d)",
        "Buka / tutup: RB + D-pad Kiri", "Model tidak valid: %s", "Memuat model %s...",
        "Skin: %s", "Spawn: %s", "Spawn gagal: %s",
        "Spawn ped: %s", "Spawn ped gagal: %s", "Model timeout: %s",
        "Semua senjata diberikan (%d)", "Teleport: %s", "Waypoint tidak ada",
        "Save log gagal", "Log disimpan", "Tidak di kendaraan",
        "Kendaraan diperbaiki", "Kendaraan dihapus", "Senjata dihapus",
        "Cuaca: %s", "Jam %02d:00", "Tangki penuh",
        "Kesehatan tangki %.0f", "Engine diperbaiki", "Kendaraan pribadi disimpan",
        "Belum ada kendaraan pribadi", "Kendaraan pribadi datang", "Duduk kendaraan pribadi",
        "Timecycle dibersihkan", "HUD & Radar tampil", "Animasi: %s",
        "Animasi berhenti", "Semua toggle reset",
        "Urutkan Nama", "Urutkan Terbaru Dipasang",
        "Sembunyikan HUD & Radar", "Kepadatan Ped",
        "Kepadatan Kendaraan", "Kepadatan Lalu Lintas",
        "Spawn NPC Acak x%d", "Spawn Kendaraan Acak x%d",
        "%d NPC muncul", "%d kendaraan muncul", "%s %d%%",
        "Jenis Cuaca", "Gaya Awan", "Salju di Daratan",
        "Angin", "Ombak", "Genangan",
        "Gravitasi", "Reset Cuaca", "Bunuh Musuh Terdekat",
        "Ledakkan Kendaraan Terdekat", "Lompatkan Kendaraan Terdekat", "Bersihkan Kendaraan & NPC",
        "Kembang Api", "Meteor", "Mode EMP",
        "Mode Kerusuhan", "Kembang Api Terus", "Meteor Terus",
        "Lompatkan Kendaraan Terus", "Radio Portabel", "Perbesar Minimap",
        "Bintang Palsu", "Tampilkan Koordinat", "Tampilkan FPS",
        "Sudut Kamera", "Kamera Tampak Atas", "Kamera Sinematik",
        "Hentikan Guncangan Kamera", "Isi Peluru Maksimal", "Pasang Semua Aksesori",
        "Parasut", "Peluru Magazin Tak Terbatas", "Peluru Cadangan Tak Terbatas",
        "Pukulan Peledak", "Peluru Peledak", "Peluru Api",
        "Kerusakan Senjata", "Sekali Tembak Mati", "Bullet Time",
        "Warna Senjata", "Pilih Senjata", "Maju ke Depan",
        "Naik 50m", "Tujuan Misi", "Waypoint ke Pemain",
        "Ke Tanah", "Jam", "Menit",
        "Jeda Jam", "Slow Motion", "Warna Menu",
        "Tidak ada di dekat",
        "Tombol NOS",
        "Pengawal Aktif: %d/%d (Kumpul)",
        "Mode Kebal Pengawal",
        "Senjata Pengawal",
        "Bubarkan Semua Pengawal",
        "Pengawal muncul (%d aktif)",
        "Pasukan pengawal penuh (maks %d)",
        "Pengawal dibubarkan: %d",
        "Pasukan berkumpul: %d",
        "Kembali ke Karakter Ori",
        "Pakaian", "Pakaian Acak", "Pakaian Default", "Komponen", "Props", "Tekstur",
        "Warna Lampu Depan Acak", "Warna Lampu Kolong", "Mati", "Ungu", "Biru", "Hijau", "Pink", "Merah", "Putih",
        "Mobil", "Motor", "Pesawat", "Perahu",
        "Mode Ghost Rider",
        "Kamera Kill", "Kamera Tabrakan", "Percikan Biru Kendaraan", "", "Warna Api Ghost Rider", "Efek Skin Otomatis", "Jadi Supir Taksi", "Jadi Polisi", "Efek Darah Muncrat", "Ukuran Api Ghost Rider", "Warna Efek Phantom", "Mode Efek Phantom", "Jenis Efek Otomatis", "Warna NOS"
    },
    { /* ms */
        "Pilihan Pemain", "Pilihan Kenderaan", "Kereta Add-on",
        "Pilihan Senjata", "Pilihan Teleport", "Pilihan Cuaca",
        "Pilihan Masa", "Pilihan Lain", "Bahan Api",
        "Speedometer & Kenderaan Sendiri", "Grafik", "Benny's Motor Works",
        "Tetapan", "Pengawal / Pilihan Ped", "Animasi",
        "Simpan log sekarang", "Ped Add-on", "Spawner Kenderaan",
        "Kenderaan Add-on", "Kebal", "Anti Polis",
        "Pulih & Perisai", "Perisai", "Lari Pantas",
        "Lompatan Super", "Tidak Kelihatan", "Baiki & Cuci",
        "Kebal (Berterusan)", "Baiki Automatik", "Terbalik Automatik",
        "Tali Pinggang", "Boost Bila Hon", "Tayar Licin",
        "Tanpa Graviti", "Enjin Hidup", "Enjin Mati",
        "Padam Kenderaan", "Beri semua senjata", "Peluru Tanpa Had",
        "Buang semua senjata", "Teleport ke Waypoint", "Sangat Cerah",
        "Hujan", "Ribut Petir", "Berkabus",
        "Salji", "Pagi (08:00)", "Tengah Hari (12:00)",
        "Petang (18:00)", "Tengah Malam (00:00)", "Sembunyi HUD",
        "Sembunyi Radar", "Blackout", "Tiada Pejalan Kaki",
        "Tiada Trafik", "Isi Tangki", "Semak Kesihatan Tangki",
        "Baiki Enjin", "Tunjuk Speedometer", "Simpan Kenderaan Peribadi",
        "Bawa Kenderaan Peribadi", "Duduk Kenderaan Peribadi", "Motion Blur (Pemain)",
        "Motion Blur (Kenderaan)", "Bersihkan Timecycle", "Tunjuk HUD & Radar",
        "Naik Taraf Maksimum", "Turbo", "Lampu Xenon",
        "Teleport ke Benny's", "Yoga", "Berdiri Pengawal",
        "Piknik", "Merokok", "Hentikan Animasi",
        "Menu: %s", "Sentuh baris menu terus", "Set Semula Semua Toggle",
        "Tutup Menu", "Tiada (addon_meta kosong)", "Kenderaan Add-on (%d)",
        "Buka / tutup: RB + D-pad Kiri", "Model tidak sah: %s", "Memuatkan model %s...",
        "Skin: %s", "Spawn: %s", "Spawn gagal: %s",
        "Spawn ped: %s", "Spawn ped gagal: %s", "Model timeout: %s",
        "Semua senjata diberi (%d)", "Teleport: %s", "Tiada waypoint",
        "Simpan log gagal", "Log disimpan", "Tidak dalam kenderaan",
        "Kenderaan dibaiki", "Kenderaan dipadam", "Senjata dibuang",
        "Cuaca: %s", "Jam %02d:00", "Tangki penuh",
        "Kesihatan tangki %.0f", "Enjin dibaiki", "Kenderaan peribadi disimpan",
        "Belum ada kenderaan peribadi", "Kenderaan peribadi tiba", "Duduk kenderaan peribadi",
        "Timecycle dibersihkan", "HUD & Radar dipapar", "Animasi: %s",
        "Animasi berhenti", "Semua toggle diset semula",
        "Susun Ikut Nama", "Susun Terbaru Dipasang",
        "Sembunyi HUD & Radar", "Kepadatan Ped",
        "Kepadatan Kenderaan", "Kepadatan Trafik",
        "Spawn NPC Rawak x%d", "Spawn Kenderaan Rawak x%d",
        "%d NPC muncul", "%d kenderaan muncul", "%s %d%%",
        "Jenis Cuaca", "Gaya Awan", "Salji di Daratan",
        "Angin", "Ombak", "Genangan Air",
        "Graviti", "Set Semula Cuaca", "Bunuh Musuh Terdekat",
        "Letupkan Kenderaan Terdekat", "Lompatkan Kenderaan Terdekat", "Bersihkan Kenderaan & NPC",
        "Bunga Api", "Meteor", "Mod EMP",
        "Mod Rusuhan", "Bunga Api Berterusan", "Meteor Berterusan",
        "Lompatkan Kenderaan Berterusan", "Radio Mudah Alih", "Besarkan Minimap",
        "Bintang Palsu", "Tunjuk Koordinat", "Tunjuk FPS",
        "Sudut Kamera", "Kamera Pandangan Atas", "Kamera Sinematik",
        "Hentikan Goncangan Kamera", "Isi Peluru Maksimum", "Pasang Semua Aksesori",
        "Payung Terjun", "Magazin Tak Terhad", "Peluru Simpanan Tak Terhad",
        "Pukulan Meletup", "Peluru Meletup", "Peluru Api",
        "Kerosakan Senjata", "Satu Tembakan Mati", "Bullet Time",
        "Warna Senjata", "Pilih Senjata", "Maju ke Depan",
        "Naik 50m", "Objektif Misi", "Waypoint ke Pemain",
        "Ke Tanah", "Jam", "Minit",
        "Jeda Jam", "Gerak Perlahan", "Warna Menu",
        "Tiada berdekatan",
        "Butang NOS",
        "Pengawal Aktif: %d/%d (Kumpul)",
        "Mod Kebal Pengawal",
        "Senjata Pengawal",
        "Bubarkan Semua Pengawal",
        "Pengawal muncul (%d aktif)",
        "Skuad pengawal penuh (maks %d)",
        "Pengawal dibubarkan: %d",
        "Skuad berkumpul: %d",
        "Kembali ke Watak Asal",
        "Pakaian", "Pakaian Rawak", "Pakaian Lalai", "Komponen", "Props", "Tekstur",
        "Warna Lampu Depan Rawak", "Warna Lampu Bawah", "Mati", "Ungu", "Biru", "Hijau", "Merah Jambu", "Merah", "Putih",
        "Kereta", "Motosikal", "Kapal Terbang", "Bot",
        "Mod Ghost Rider",
        "Kamera Kill", "Kamera Perlanggaran", "Percikan Biru Kenderaan", "", "Warna Api Ghost Rider", "Efek Skin Automatik", "Jadi Pemandu Teksi", "Jadi Polis", "Kesan Darah Muncrat", "Saiz Api Ghost Rider", "Warna Kesan Phantom", "Mod Kesan Phantom", "Jenis Kesan Automatik", "Warna NOS"
    },
    { /* fil */
        "Opsyon ng Player", "Opsyon ng Sasakyan", "Kotseng Add-on",
        "Opsyon ng Armas", "Opsyon ng Teleport", "Opsyon ng Panahon",
        "Opsyon ng Oras", "Iba Pang Opsyon", "Gatong",
        "Speedometer & Personal na Auto", "Graphics", "Benny's Motor Works",
        "Mga Setting", "Bodyguard / Opsyon Ped", "Mga Animasyon",
        "I-save ang log ngayon", "Mga Ped Add-on", "Spawner ng Sasakyan",
        "Mga Sasakyang Add-on", "Hindi Tinatablan", "Hindi Wanted",
        "Pagaling & Armor", "Armor", "Mabilis Tumakbo",
        "Super Talon", "Hindi Nakikita", "Ayusin & Hugasan",
        "Di Tinatablan (Loop)", "Auto-Ayos", "Auto-Baliktad",
        "Seatbelt", "Boost sa Busina", "Madulas na Gulong",
        "Walang Gravity", "Buksan Makina", "Patayin Makina",
        "Burahin Sasakyan", "Ibigay lahat armas", "Walang Hanggang Bala",
        "Alisin lahat armas", "Teleport sa Waypoint", "Sobrang Araw",
        "Ulan", "Kulog", "Mahamog",
        "Niyebe", "Umaga (08:00)", "Tanghali (12:00)",
        "Hapon (18:00)", "Hatinggabi (00:00)", "Itago HUD",
        "Itago Radar", "Blackout", "Walang Pedestrian",
        "Walang Trapiko", "Punuin Tangke", "Suriin Tangke",
        "Ayusin Makina", "Ipakita Speedometer", "I-save Personal Auto",
        "Dalhin Personal Auto", "Sumakay Personal Auto", "Motion Blur (Player)",
        "Motion Blur (Sasakyan)", "Linisin Timecycle", "Ipakita HUD & Radar",
        "Max Upgrade", "Turbo", "Ilaw Xenon",
        "Teleport kay Benny's", "Yoga", "Tayong Guwardya",
        "Picnic", "Naninigarilyo", "Itigil Animasyon",
        "Menu: %s", "Pindutin ang menu row", "I-reset Lahat ng Toggle",
        "Isara Menu", "Wala (walang addon_meta)", "Mga Sasakyang Add-on (%d)",
        "Buka/isara: RB + D-pad Kaliwa", "Hindi valid modelo: %s", "Naglo-load modelo %s...",
        "Skin: %s", "Spawn: %s", "Nabigo spawn: %s",
        "Spawn ped: %s", "Nabigo spawn ped: %s", "Model timeout: %s",
        "Lahat armas ibinigay (%d)", "Teleport: %s", "Walang waypoint",
        "Nabigo save log", "Na-save ang log", "Wala sa sasakyan",
        "Naayos ang sasakyan", "Nabura ang sasakyan", "Inalis ang armas",
        "Panahon: %s", "Oras %02d:00", "Puno ang tangke",
        "Kalusugan tangke %.0f", "Naayos ang makina", "Na-save personal auto",
        "Wala pang personal auto", "Dumating personal auto", "Nakaupo sa personal auto",
        "Nalinis ang timecycle", "Nakikita HUD & Radar", "Animasyon: %s",
        "Tumigil animasyon", "Na-reset lahat toggle",
        "Ayos ayon sa Pangalan", "Ayos Pinakabagong Install",
        "Itago HUD & Radar", "Dami ng Ped", "Dami ng Sasakyan",
        "Dami ng Trapiko", "Spawn Random NPC x%d",
        "Spawn Random Sasakyan x%d", "%d NPC lumabas",
        "%d sasakyan lumabas", "%s %d%%",
        "Uri ng Panahon", "Estilo ng Ulap", "Niyebe sa Lupa",
        "Hangin", "Alon", "Tubig sa Lupa",
        "Grabidad", "I-reset ang Panahon", "Patayin Pinakamalapit na Kalaban",
        "Pasabugin Pinakamalapit na Sasakyan", "Patalsikin Pinakamalapit na Sasakyan", "Linisin Sasakyan at NPC",
        "Paputok", "Meteor", "Mode EMP",
        "Mode Kaguluhan", "Paputok Tuloy-tuloy", "Meteor Tuloy-tuloy",
        "Patalsikin Sasakyan Tuloy-tuloy", "Portable na Radyo", "Palakihin Minimap",
        "Pekeng Wanted", "Ipakita Koordinato", "Ipakita FPS",
        "Angulo ng Camera", "Camera Mula Itaas", "Cinematic Camera",
        "Itigil Pag-uga ng Camera", "Punuin Bala", "Lahat ng Attachment",
        "Parachute", "Walang Hanggang Magazine", "Walang Hanggang Reserbang Bala",
        "Sumasabog na Suntok", "Sumasabog na Bala", "Balang Apoy",
        "Pinsala ng Sandata", "Isang Tama Patay", "Bullet Time",
        "Kulay ng Sandata", "Pumili ng Sandata", "Teleport Pasulong",
        "Teleport Pataas 50m", "Teleport sa Layunin", "Waypoint sa Manlalaro",
        "Teleport sa Lupa", "Oras", "Minuto",
        "I-pause Orasan", "Slow Motion", "Kulay ng Menu",
        "Walang malapit",
        "Pindutan ng NOS",
        "Aktibong Bodyguard: %d/%d (Regroup)",
        "Squad God Mode",
        "Sandata ng Bodyguard",
        "Tanggalin Lahat ng Bodyguard",
        "Lumabas ang bodyguard (%d aktibo)",
        "Puno ang squad (max %d)",
        "Tinanggal na bodyguard: %d",
        "Nagregroup ang squad: %d",
        "Bumalik sa Orihinal na Karakter",
        "Wardrobe", "Random na Damit", "Default na Damit", "Mga Component", "Mga Prop", "Texture",
        "Random na Kulay ng Ilaw", "Kulay ng Ilaw sa Ilalim", "Patay", "Lila", "Asul", "Berde", "Rosas", "Pula", "Puti",
        "Kotse", "Motorsiklo", "Eroplano", "Bangka",
        "Ghost Rider Mode",
        "Kill Camera", "Crash Camera", "Blue Sparks ng Sasakyan", "", "Kulay ng Apoy ng Ghost Rider", "Auto Skin Effect", "Maging Taxi Driver", "Maging Pulis", "Epekto ng Dugo", "Laki ng Apoy ng Ghost Rider", "Kulay ng Epekto Phantom", "Mode ng Epekto Phantom", "Uri ng Auto Effect", "Kulay ng NOS"
    },
    { /* es */
        "Opciones de Jugador", "Opciones de Vehiculo", "Coches Add-on",
        "Opciones de Armas", "Opciones de Teleport", "Opciones de Clima",
        "Opciones de Hora", "Otras Opciones", "Combustible",
        "Velocimetro & Vehiculo Personal", "Graficos", "Benny's Motor Works",
        "Configuracion", "Guardaespaldas / Ped", "Animaciones",
        "Guardar log ahora", "Peds Add-on", "Generador de Vehiculos",
        "Vehiculos Add-on", "Invencibilidad", "Sin Busqueda",
        "Curar & Blindaje", "Blindaje", "Correr Rapido",
        "Salto Super", "Invisibilidad", "Reparar & Lavar",
        "Invencible (Bucle)", "Auto-Reparacion", "Auto-Volteo",
        "Cinturon", "Turbo al Claxon", "Neumaticos Lisos",
        "Sin Gravedad", "Motor Encendido", "Motor Apagado",
        "Borrar Vehiculo", "Dar todas las armas", "Municion Infinita",
        "Quitar todas armas", "Teleport al Waypoint", "Muy Soleado",
        "Lluvia", "Truenos", "Niebla",
        "Nieve", "Manana (08:00)", "Mediodia (12:00)",
        "Tarde (18:00)", "Medianoche (00:00)", "Ocultar HUD",
        "Ocultar Radar", "Apagon", "Sin Peatones",
        "Sin Trafico", "Llenar Tanque", "Revisar Tanque",
        "Reparar Motor", "Mostrar Velocimetro", "Guardar Vehiculo Personal",
        "Traer Vehiculo Personal", "Sentarse en Vehiculo", "Motion Blur (Jugador)",
        "Motion Blur (Vehiculo)", "Limpiar Timecycle", "Mostrar HUD & Radar",
        "Mejora Maxima", "Turbo", "Luces Xenon",
        "Teleport a Benny's", "Yoga", "Guardia de Pie",
        "Picnic", "Fumar", "Detener Animacion",
        "Menu: %s", "Toca filas del menu", "Restablecer Toggles",
        "Cerrar Menu", "Ninguno (addon_meta vacio)", "Vehiculos Add-on (%d)",
        "Abrir / cerrar: RB + D-pad Izq", "Modelo invalido: %s", "Cargando modelo %s...",
        "Skin: %s", "Spawn: %s", "Spawn fallo: %s",
        "Spawn ped: %s", "Spawn ped fallo: %s", "Model timeout: %s",
        "Todas armas dadas (%d)", "Teleport: %s", "Sin waypoint",
        "Guardar log fallo", "Log guardado", "No estas en vehiculo",
        "Vehiculo reparado", "Vehiculo borrado", "Armas eliminadas",
        "Clima: %s", "Hora %02d:00", "Tanque lleno",
        "Salud tanque %.0f", "Motor reparado", "Vehiculo personal guardado",
        "Aun sin vehiculo personal", "Vehiculo personal llego", "Sentado en vehiculo personal",
        "Timecycle limpiado", "HUD & Radar visibles", "Animacion: %s",
        "Animacion detenida", "Toggles restablecidos",
        "Ordenar por Nombre", "Ordenar por Recientes",
        "Ocultar HUD y Radar", "Densidad de Peds",
        "Densidad de Vehiculos", "Densidad de Trafico",
        "Crear NPC Aleatorio x%d", "Crear Vehiculo Aleatorio x%d",
        "%d NPC creados", "%d vehiculos creados", "%s %d%%",
        "Tipo de clima", "Estilo de nubes", "Nieve en el suelo",
        "Viento", "Olas", "Charcos",
        "Gravedad", "Restablecer clima", "Matar enemigos cercanos",
        "Explotar vehiculo cercano", "Saltar vehiculo cercano", "Limpiar vehiculos y NPC",
        "Fuegos artificiales", "Meteoro", "Modo EMP",
        "Modo disturbios", "Fuegos artificiales continuo", "Meteoro continuo",
        "Saltar vehiculos continuo", "Radio portatil", "Minimapa grande",
        "Buscado falso", "Mostrar coordenadas", "Mostrar FPS",
        "Angulo de camara", "Camara cenital", "Camara cinematografica",
        "Detener temblor camara", "Municion maxima", "Todos los accesorios",
        "Paracaidas", "Cargador infinito", "Municion reserva infinita",
        "Golpe explosivo", "Municion explosiva", "Municion incendiaria",
        "Dano de arma", "Muerte de un disparo", "Tiempo bala",
        "Color de arma", "Elegir arma", "Teleportar adelante",
        "Subir 50m", "Teleportar al objetivo", "Waypoint al jugador",
        "Teleportar al suelo", "Hora", "Minuto",
        "Pausar reloj", "Camara lenta", "Tema del menu",
        "Nada cerca",
        "Boton NOS",
        "Guardaespaldas activos: %d/%d (Reagrupar)",
        "Modo Dios Escuadron",
        "Arma Guardaespaldas",
        "Despedir Todos",
        "Guardaespaldas creado (%d activos)",
        "Escuadron lleno (max %d)",
        "Guardaespaldas despedidos: %d",
        "Escuadron reagrupando: %d",
        "Volver al personaje original",
        "Ropa", "Ropa Aleatoria", "Ropa Predeterminada", "Componentes", "Props", "Textura",
        "Color Aleatorio de Faros", "Color de Neones", "Apagado", "Morado", "Azul", "Verde", "Rosa", "Rojo", "Blanco",
        "Coches", "Motos", "Aviones", "Barcos",
        "Modo Ghost Rider",
        "Camara de muerte", "Camara de choque", "Chispas azules del vehiculo", "", "Color de llama Ghost Rider", "Efecto auto de skin", "Ser taxista", "Ser policia", "Efecto de sangre", "Tamano de llama Ghost Rider", "Color efecto Phantom", "Modo efecto Phantom", "Tipo efecto auto", "Color NOS"
    },
    { /* pt */
        "Opcoes do Jogador", "Opcoes do Veiculo", "Carros Add-on",
        "Opcoes de Armas", "Opcoes de Teleporte", "Opcoes de Clima",
        "Opcoes de Hora", "Outras Opcoes", "Combustivel",
        "Velocimetro & Veiculo Pessoal", "Graficos", "Benny's Motor Works",
        "Ajustes", "Guarda-Costas / Ped", "Animacoes",
        "Salvar log agora", "Peds Add-on", "Gerador de Veiculos",
        "Veiculos Add-on", "Invencibilidade", "Sem Procurado",
        "Curar & Colete", "Colete", "Correr Rapido",
        "Salto Super", "Invisibilidade", "Reparar & Lavar",
        "Invencivel (Loop)", "Auto-Reparo", "Auto-Virar",
        "Cinto", "Turbo na Buzina", "Pneus Lisos",
        "Sem Gravidade", "Motor Ligado", "Motor Desligado",
        "Excluir Veiculo", "Dar todas as armas", "Municao Infinita",
        "Remover todas armas", "Teleport ao Waypoint", "Muito Ensolarado",
        "Chuva", "Trovoada", "Neblina",
        "Neve", "Manha (08:00)", "Meio-Dia (12:00)",
        "Tarde (18:00)", "Meia-Noite (00:00)", "Ocultar HUD",
        "Ocultar Radar", "Apagao", "Sem Pedestres",
        "Sem Trafego", "Encher Tanque", "Verificar Tanque",
        "Reparar Motor", "Mostrar Velocimetro", "Salvar Veiculo Pessoal",
        "Trazer Veiculo Pessoal", "Sentar no Veiculo", "Motion Blur (Jogador)",
        "Motion Blur (Veiculo)", "Limpar Timecycle", "Mostrar HUD & Radar",
        "Upgrade Maximo", "Turbo", "Luzes Xenon",
        "Teleport ao Benny's", "Yoga", "Guarda em Pe",
        "Piquenique", "Fumar", "Parar Animacao",
        "Menu: %s", "Toque nas linhas do menu", "Redefinir Toggles",
        "Fechar Menu", "Nenhum (addon_meta vazio)", "Veiculos Add-on (%d)",
        "Abrir / fechar: RB + D-pad Esq", "Modelo invalido: %s", "Carregando modelo %s...",
        "Skin: %s", "Spawn: %s", "Spawn falhou: %s",
        "Spawn ped: %s", "Spawn ped falhou: %s", "Model timeout: %s",
        "Todas armas dadas (%d)", "Teleport: %s", "Sem waypoint",
        "Salvar log falhou", "Log salvo", "Nao esta em veiculo",
        "Veiculo reparado", "Veiculo excluido", "Armas removidas",
        "Clima: %s", "Hora %02d:00", "Tanque cheio",
        "Saude tanque %.0f", "Motor reparado", "Veiculo pessoal salvo",
        "Ainda sem veiculo pessoal", "Veiculo pessoal chegou", "Sentado no veiculo pessoal",
        "Timecycle limpo", "HUD & Radar visiveis", "Animacao: %s",
        "Animacao parada", "Toggles redefinidos",
        "Ordenar por Nome", "Ordenar por Recentes",
        "Ocultar HUD e Radar", "Densidade de Peds",
        "Densidade de Veiculos", "Densidade de Trafego",
        "Criar NPC Aleatorio x%d", "Criar Veiculo Aleatorio x%d",
        "%d NPC criados", "%d veiculos criados", "%s %d%%",
        "Tipo de clima", "Estilo de nuvens", "Neve no chao",
        "Vento", "Ondas", "Pocas",
        "Gravidade", "Redefinir clima", "Matar inimigos proximos",
        "Explodir veiculo proximo", "Saltar veiculo proximo", "Limpar veiculos e NPC",
        "Fogos de artificio", "Meteoro", "Modo EMP",
        "Modo tumulto", "Fogos continuo", "Meteoro continuo",
        "Saltar veiculos continuo", "Radio portatil", "Minimapa grande",
        "Procurado falso", "Mostrar coordenadas", "Mostrar FPS",
        "Angulo da camera", "Camera de cima", "Camera cinematografica",
        "Parar tremor camera", "Municao maxima", "Todos acessorios",
        "Paraquedas", "Carregador infinito", "Municao reserva infinita",
        "Golpe explosivo", "Municao explosiva", "Municao de fogo",
        "Dano da arma", "Morte com um tiro", "Tempo de bala",
        "Cor da arma", "Escolher arma", "Teleportar para frente",
        "Subir 50m", "Teleportar ao objetivo", "Waypoint ao jogador",
        "Teleportar ao chao", "Hora", "Minuto",
        "Pausar relogio", "Camera lenta", "Tema do menu",
        "Nada perto",
        "Botao NOS",
        "Guarda-costas ativos: %d/%d (Reagrupar)",
        "Modo Deus Esquadrao",
        "Arma Guarda-costas",
        "Dispensar Todos",
        "Guarda-costas criado (%d ativos)",
        "Esquadrao cheio (max %d)",
        "Guarda-costas dispensados: %d",
        "Esquadrao reagrupando: %d",
        "Voltar ao personagem original",
        "Roupa", "Roupa Aleatoria", "Roupa Padrao", "Componentes", "Props", "Textura",
        "Cor Aleatoria do Farol", "Cor do Neon", "Desligado", "Roxo", "Azul", "Verde", "Rosa", "Vermelho", "Branco",
        "Carros", "Motos", "Avioes", "Barcos",
        "Modo Ghost Rider",
        "Camera de morte", "Camera de colisao", "Faiscas azuis do veiculo", "", "Cor da chama Ghost Rider", "Efeito auto de skin", "Ser taxista", "Ser policia", "Efeito de sangue", "Tamanho da chama Ghost Rider", "Cor efeito Phantom", "Modo efeito Phantom", "Tipo efeito auto", "Cor NOS"
    },
    { /* fr */
        "Options Joueur", "Options Vehicule", "Voitures Add-on",
        "Options Armes", "Options Teleport", "Options Meteo",
        "Options Heure", "Autres Options", "Carburant",
        "Compteur & Vehicule Personnel", "Graphismes", "Benny's Motor Works",
        "Parametres", "Gardes / Options Ped", "Animations",
        "Enregistrer le log", "Peds Add-on", "Generateur Vehicules",
        "Vehicules Add-on", "Invincibilite", "Jamais Recherche",
        "Soigner & Armure", "Armure", "Course Rapide",
        "Saut Super", "Invisibilite", "Reparer & Laver",
        "Invincible (Boucle)", "Auto-Reparation", "Auto-Retourner",
        "Ceinture", "Boost au Klaxon", "Pneus Glissants",
        "Sans Gravite", "Moteur Allume", "Moteur Eteint",
        "Supprimer Vehicule", "Donner toutes armes", "Munitions Infinies",
        "Retirer toutes armes", "Teleport au Waypoint", "Tres Ensoleille",
        "Pluie", "Orage", "Brouillard",
        "Neige", "Matin (08:00)", "Midi (12:00)",
        "Soir (18:00)", "Minuit (00:00)", "Masquer HUD",
        "Masquer Radar", "Blackout", "Sans Pietons",
        "Sans Trafic", "Remplir Reservoir", "Verifier Reservoir",
        "Reparer Moteur", "Afficher Compteur", "Sauver Vehicule Personnel",
        "Amener Vehicule Personnel", "S'asseoir Vehicule", "Flou (Joueur)",
        "Flou (Vehicule)", "Effacer Timecycle", "Afficher HUD & Radar",
        "Amelioration Max", "Turbo", "Phares Xenon",
        "Teleport chez Benny's", "Yoga", "Garde Debout",
        "Pique-Nique", "Fumer", "Arreter Animation",
        "Menu: %s", "Toucher lignes du menu", "Reinitialiser Toggles",
        "Fermer Menu", "Aucun (addon_meta vide)", "Vehicules Add-on (%d)",
        "Ouvrir/fermer: RB + Croix G.", "Modele invalide: %s", "Chargement modele %s...",
        "Skin: %s", "Spawn: %s", "Echec spawn: %s",
        "Spawn ped: %s", "Echec spawn ped: %s", "Model timeout: %s",
        "Toutes armes donnees (%d)", "Teleport: %s", "Pas de waypoint",
        "Echec enregistrement log", "Log enregistre", "Pas dans un vehicule",
        "Vehicule repare", "Vehicule supprime", "Armes retirees",
        "Meteo: %s", "Heure %02d:00", "Reservoir plein",
        "Sante reservoir %.0f", "Moteur repare", "Vehicule personnel sauve",
        "Pas encore vehicule personnel", "Vehicule personnel arrive", "Assis dans vehicule personnel",
        "Timecycle efface", "HUD & Radar affiches", "Animation: %s",
        "Animation arretee", "Toggles reinitialises",
        "Trier par Nom", "Trier par Recent",
        "Masquer HUD et Radar", "Densite Peds",
        "Densite Vehicules", "Densite Trafic",
        "Spawn NPC Aleatoire x%d", "Spawn Vehicule Aleatoire x%d",
        "%d NPC apparus", "%d vehicules apparus", "%s %d%%",
        "Type de meteo", "Style de nuages", "Neige au sol",
        "Vent", "Vagues", "Flaques",
        "Gravite", "Reinitialiser meteo", "Tuer ennemis proches",
        "Exploser vehicule proche", "Faire sauter vehicule proche", "Nettoyer vehicules et PNJ",
        "Feux d artifice", "Meteore", "Mode EMP",
        "Mode emeute", "Feux d artifice en boucle", "Meteore en boucle",
        "Faire sauter vehicules en boucle", "Radio portable", "Grande minicarte",
        "Faux recherche", "Afficher coordonnees", "Afficher FPS",
        "Angle camera", "Camera du dessus", "Camera cinematique",
        "Stopper tremblement camera", "Munitions max", "Tous accessoires",
        "Parachute", "Chargeur infini", "Reserve munitions infinie",
        "Melee explosif", "Munitions explosives", "Munitions feu",
        "Degats arme", "Mort en un tir", "Bullet Time",
        "Couleur arme", "Choisir arme", "Teleport avant",
        "Monter 50m", "Teleport objectif", "Waypoint au joueur",
        "Teleport au sol", "Heure", "Minute",
        "Pause horloge", "Ralenti", "Theme du menu",
        "Rien a proximite",
        "Bouton NOS",
        "Gardes actifs: %d/%d (Regrouper)",
        "Mode Dieu Escouade",
        "Arme Garde du Corps",
        "Renvoyer Tous les Gardes",
        "Garde cree (%d actifs)",
        "Escouade pleine (max %d)",
        "Gardes renvoyes: %d",
        "Escouade regroupee: %d",
        "Retour au personnage original",
        "Tenues", "Tenue Aleatoire", "Tenue par Defaut", "Composants", "Props", "Texture",
        "Couleur Phares Aleatoire", "Couleur Neons", "Eteint", "Violet", "Bleu", "Vert", "Rose", "Rouge", "Blanc",
        "Voitures", "Motos", "Avions", "Bateaux",
        "Mode Ghost Rider",
        "Camera de kill", "Camera de crash", "Etincelles bleues vehicule", "", "Couleur flamme Ghost Rider", "Effet auto de skin", "Devenir chauffeur taxi", "Devenir policier", "Effet de sang", "Taille flamme Ghost Rider", "Couleur effet Phantom", "Mode effet Phantom", "Type effet auto", "Couleur NOS"
    },
    { /* de */
        "Spieler-Optionen", "Fahrzeug-Optionen", "Autos Add-on",
        "Waffen-Optionen", "Teleport-Optionen", "Wetter-Optionen",
        "Zeit-Optionen", "Sonstige Optionen", "Kraftstoff",
        "Tacho & Eigenes Fahrzeug", "Grafik", "Benny's Motor Works",
        "Einstellungen", "Bodyguards / Ped-Optionen", "Animationen",
        "Log jetzt speichern", "Add-on Peds", "Fahrzeug-Spawner",
        "Add-on Fahrzeuge", "Unbesiegbarkeit", "Nie Gesucht",
        "Heilen & Rustung", "Rustung", "Schnell Laufen",
        "Super Sprung", "Unsichtbarkeit", "Reparieren & Waschen",
        "Unbesiegbar (Loop)", "Auto-Reparatur", "Auto-Umdrehen",
        "Sicherheitsgurt", "Boost per Hupe", "Rutschige Reifen",
        "Keine Schwerkraft", "Motor An", "Motor Aus",
        "Fahrzeug Loschen", "Alle Waffen geben", "Unendliche Munition",
        "Alle Waffen entfernen", "Teleport zum Wegpunkt", "Extra Sonnig",
        "Regen", "Gewitter", "Neblig",
        "Schnee", "Morgen (08:00)", "Mittag (12:00)",
        "Abend (18:00)", "Mitternacht (00:00)", "HUD Ausblenden",
        "Radar Ausblenden", "Blackout", "Keine Fussganger",
        "Kein Verkehr", "Tank Fuellen", "Tankzustand Prufen",
        "Motor Reparieren", "Tacho Anzeigen", "Eigenes Fahrzeug Speichern",
        "Eigenes Fahrzeug Holen", "Ins Eigene Fahrzeug", "Motion Blur (Spieler)",
        "Motion Blur (Fahrzeug)", "Timecycle Loschen", "HUD & Radar Zeigen",
        "Max Upgrade", "Turbo", "Xenon Licht",
        "Teleport zu Benny's", "Yoga", "Wache Stehen",
        "Picknick", "Rauchen", "Animation Stoppen",
        "Menu: %s", "Menureihen direkt tippen", "Alle Toggles Zurucksetzen",
        "Menu Schliessen", "Keine (addon_meta leer)", "Add-on Fahrzeuge (%d)",
        "Offnen: RB + D-pad Links", "Ungultiges Modell: %s", "Modell laden %s...",
        "Skin: %s", "Spawn: %s", "Spawn fehlgeschlagen: %s",
        "Spawn ped: %s", "Ped-Spawn fehlgeschlagen: %s", "Model timeout: %s",
        "Alle Waffen gegeben (%d)", "Teleport: %s", "Kein Wegpunkt",
        "Log speichern fehlgeschlagen", "Log gespeichert", "Nicht in Fahrzeug",
        "Fahrzeug repariert", "Fahrzeug geloscht", "Waffen entfernt",
        "Wetter: %s", "Zeit %02d:00", "Tank voll",
        "Tankzustand %.0f", "Motor repariert", "Eigenes Fahrzeug gespeichert",
        "Noch kein eigenes Fahrzeug", "Eigenes Fahrzeug da", "Im eigenen Fahrzeug sitzen",
        "Timecycle geloscht", "HUD & Radar sichtbar", "Animation: %s",
        "Animation gestoppt", "Alle Toggles zuruckgesetzt",
        "Sortieren nach Name", "Sortieren nach Neueste",
        "HUD & Radar Ausblenden", "Ped Dichte",
        "Fahrzeug Dichte", "Verkehr Dichte",
        "Zufaellige NPC x%d", "Zufaellige Fahrzeuge x%d",
        "%d NPC gespawnt", "%d Fahrzeuge gespawnt", "%s %d%%",
        "Wettertyp", "Wolkenstil", "Schnee am Boden",
        "Wind", "Wellen", "Pfuetzen",
        "Schwerkraft", "Wetter zuruecksetzen", "Naechste Feinde toeten",
        "Naechstes Fahrzeug sprengen", "Naechstes Fahrzeug huepfen", "Fahrzeuge und NPCs raeumen",
        "Feuerwerk", "Meteor", "EMP-Modus",
        "Aufruhr-Modus", "Feuerwerk Dauer", "Meteor Dauer",
        "Fahrzeuge Dauer huepfen", "Tragbares Radio", "Grosse Minimap",
        "Falsche Fahndung", "Koordinaten zeigen", "FPS zeigen",
        "Kamerawinkel", "Kamera von oben", "Kino-Kamera",
        "Kamerawackeln stoppen", "Max Munition", "Alle Anbauteile",
        "Fallschirm", "Unendliches Magazin", "Unendliche Reserve",
        "Explosiver Nahkampf", "Explosive Munition", "Feuermunition",
        "Waffenschaden", "Ein Schuss tot", "Bullet Time",
        "Waffenfarbe", "Waffe waehlen", "Vorwaerts teleportieren",
        "50m hoch", "Zum Ziel teleportieren", "Wegpunkt zum Spieler",
        "Zum Boden teleportieren", "Stunde", "Minute",
        "Uhr pausieren", "Zeitlupe", "Menu-Farbe",
        "Nichts in der Naehe",
        "NOS-Taste",
        "Bodyguards aktiv: %d/%d (Sammeln)",
        "Squad-Gottmodus",
        "Bodyguard-Waffe",
        "Alle Bodyguards entlassen",
        "Bodyguard gespawnt (%d aktiv)",
        "Squad voll (max %d)",
        "Bodyguards entlassen: %d",
        "Squad sammelt sich: %d",
        "Zurueck zum Originalcharakter",
        "Kleidung", "Zufaellige Kleidung", "Standardkleidung", "Komponenten", "Props", "Textur",
        "Zufaellige Scheinwerferfarbe", "Unterbodenfarbe", "Aus", "Lila", "Blau", "Gruen", "Rosa", "Rot", "Weiss",
        "Autos", "Motorraeder", "Flugzeuge", "Boote",
        "Ghost Rider Modus",
        "Kill-Kamera", "Crash-Kamera", "Blaue Fahrzeugfunken", "", "Ghost Rider Flammenfarbe", "Auto Skin Effekt", "Taxifahrer werden", "Polizist werden", "Blut Effekt", "Ghost Rider Flammengroesse", "Phantom Effektfarbe", "Phantom Effektmodus", "Auto Effektart", "NOS Farbe"
    },
    { /* it */
        "Opzioni Giocatore", "Opzioni Veicolo", "Auto Add-on",
        "Opzioni Armi", "Opzioni Teleport", "Opzioni Meteo",
        "Opzioni Ora", "Altre Opzioni", "Carburante",
        "Tachimetro & Veicolo Personale", "Grafica", "Benny's Motor Works",
        "Impostazioni", "Guardie / Opzioni Ped", "Animazioni",
        "Salva log ora", "Ped Add-on", "Generatore Veicoli",
        "Veicoli Add-on", "Invincibilita", "Mai Ricercato",
        "Cura & Armatura", "Armatura", "Corsa Veloce",
        "Salto Super", "Invisibilita", "Ripara & Lava",
        "Invincibile (Loop)", "Auto-Riparazione", "Auto-Ribalta",
        "Cintura", "Boost col Clacson", "Gomme Scivolose",
        "Niente Gravita", "Motore Acceso", "Motore Spento",
        "Elimina Veicolo", "Dai tutte le armi", "Munizioni Infinite",
        "Rimuovi tutte armi", "Teleport al Waypoint", "Molto Soleggiato",
        "Pioggia", "Temporale", "Nebbia",
        "Neve", "Mattina (08:00)", "Mezzogiorno (12:00)",
        "Sera (18:00)", "Mezzanotte (00:00)", "Nascondi HUD",
        "Nascondi Radar", "Blackout", "Niente Pedoni",
        "Niente Traffico", "Riempi Serbatoio", "Controlla Serbatoio",
        "Ripara Motore", "Mostra Tachimetro", "Salva Veicolo Personale",
        "Porta Veicolo Personale", "Sediti nel Veicolo", "Motion Blur (Giocatore)",
        "Motion Blur (Veicolo)", "Pulisci Timecycle", "Mostra HUD & Radar",
        "Upgrade Massimo", "Turbo", "Luci Xenon",
        "Teleport da Benny's", "Yoga", "Guardia in Piedi",
        "Picnic", "Fumare", "Ferma Animazione",
        "Menu: %s", "Tocca righe del menu", "Reimposta Toggle",
        "Chiudi Menu", "Nessuno (addon_meta vuoto)", "Veicoli Add-on (%d)",
        "Apri/chiudi: RB + D-pad Sin.", "Modello non valido: %s", "Caricamento modello %s...",
        "Skin: %s", "Spawn: %s", "Spawn fallito: %s",
        "Spawn ped: %s", "Spawn ped fallito: %s", "Model timeout: %s",
        "Tutte armi date (%d)", "Teleport: %s", "Nessun waypoint",
        "Salvataggio log fallito", "Log salvato", "Non sei in veicolo",
        "Veicolo riparato", "Veicolo eliminato", "Armi rimosse",
        "Meteo: %s", "Ora %02d:00", "Serbatoio pieno",
        "Salute serbatoio %.0f", "Motore riparato", "Veicolo personale salvato",
        "Nessun veicolo personale", "Veicolo personale arrivato", "Seduto nel veicolo personale",
        "Timecycle pulito", "HUD & Radar visibili", "Animazione: %s",
        "Animazione fermata", "Toggle reimpostati",
        "Ordina per Nome", "Ordina per Recenti",
        "Nascondi HUD e Radar", "Densita Ped",
        "Densita Veicoli", "Densita Traffico",
        "Spawn NPC Casuali x%d", "Spawn Veicoli Casuali x%d",
        "%d NPC creati", "%d veicoli creati", "%s %d%%",
        "Tipo di meteo", "Stile nuvole", "Neve a terra",
        "Vento", "Onde", "Pozzanghere",
        "Gravita", "Ripristina meteo", "Uccidi nemici vicini",
        "Esplodi veicolo vicino", "Fai saltare veicolo vicino", "Pulisci veicoli e NPC",
        "Fuochi d artificio", "Meteora", "Modalita EMP",
        "Modalita sommossa", "Fuochi continui", "Meteora continua",
        "Fai saltare veicoli continui", "Radio portatile", "Minimappa grande",
        "Ricercato finto", "Mostra coordinate", "Mostra FPS",
        "Angolo camera", "Camera dall alto", "Camera cinematografica",
        "Ferma vibrazione camera", "Munizioni max", "Tutti accessori",
        "Paracadute", "Caricatore infinito", "Munizioni riserva infinite",
        "Mischia esplosiva", "Munizioni esplosive", "Munizioni fuoco",
        "Danno arma", "Uccisione un colpo", "Bullet Time",
        "Colore arma", "Scegli arma", "Teletrasporto avanti",
        "Su 50m", "Teletrasporto obiettivo", "Waypoint al giocatore",
        "Teletrasporto a terra", "Ora", "Minuto",
        "Pausa orologio", "Movimento lento", "Tema menu",
        "Niente vicino",
        "Pulsante NOS",
        "Guardie attive: %d/%d (Raduna)",
        "Modalita Dio Squadra",
        "Arma Guardia",
        "Congeda Tutte le Guardie",
        "Guardia creata (%d attive)",
        "Squadra piena (max %d)",
        "Guardie congedate: %d",
        "Squadra si raduna: %d",
        "Torna al personaggio originale",
        "Abbigliamento", "Abbigliamento Casuale", "Abbigliamento Predefinito", "Componenti", "Props", "Texture",
        "Colore Fari Casuale", "Colore Neon", "Spento", "Viola", "Blu", "Verde", "Rosa", "Rosso", "Bianco",
        "Auto", "Moto", "Aerei", "Barche",
        "Modalita Ghost Rider",
        "Telecamera kill", "Telecamera crash", "Scintille blu veicolo", "", "Colore fiamma Ghost Rider", "Effetto auto skin", "Diventa tassista", "Diventa poliziotto", "Effetto sangue", "Dimensione fiamma Ghost Rider", "Colore effetto Phantom", "Modalita effetto Phantom", "Tipo effetto auto", "Colore NOS"
    },
    { /* nl */
        "Speler Opties", "Voertuig Opties", "Add-on Autos",
        "Wapen Opties", "Teleport Opties", "Weer Opties",
        "Tijd Opties", "Overige Opties", "Brandstof",
        "Snelheidsmeter & Eigen Auto", "Grafisch", "Benny's Motor Works",
        "Instellingen", "Bodyguards / Ped Opties", "Animaties",
        "Log nu opslaan", "Add-on Peds", "Voertuig Spawner",
        "Add-on Voertuigen", "Onkwetsbaarheid", "Nooit Gezocht",
        "Genees & Pantser", "Pantser", "Snel Rennen",
        "Super Sprong", "Onzichtbaarheid", "Repareer & Was",
        "Onkwetsbaar (Loop)", "Auto-Reparatie", "Auto-Omdraaien",
        "Gordel", "Boost op Toeter", "Gladde Banden",
        "Geen Zwaartekracht", "Motor Aan", "Motor Uit",
        "Voertuig Wissen", "Geef alle wapens", "Oneindige Munitie",
        "Verwijder alle wapens", "Teleport naar Waypoint", "Extra Zonnig",
        "Regen", "Onweer", "Mistig",
        "Sneeuw", "Ochtend (08:00)", "Middag (12:00)",
        "Avond (18:00)", "Middernacht (00:00)", "HUD Verbergen",
        "Radar Verbergen", "Blackout", "Geen Voetgangers",
        "Geen Verkeer", "Tank Vullen", "Tank Controle",
        "Motor Repareren", "Toon Snelheidsmeter", "Eigen Auto Opslaan",
        "Eigen Auto Brengen", "Zit in Eigen Auto", "Motion Blur (Speler)",
        "Motion Blur (Voertuig)", "Timecycle Wissen", "Toon HUD & Radar",
        "Max Upgrade", "Turbo", "Xenon Lichten",
        "Teleport naar Benny's", "Yoga", "Wacht Staan",
        "Picknick", "Roken", "Animatie Stoppen",
        "Menu: %s", "Tik direct op menurijen", "Reset Alle Toggles",
        "Menu Sluiten", "Geen (addon_meta leeg)", "Add-on Voertuigen (%d)",
        "Open / sluit: RB + D-pad Links", "Ongeldig model: %s", "Model laden %s...",
        "Skin: %s", "Spawn: %s", "Spawn mislukt: %s",
        "Spawn ped: %s", "Ped spawn mislukt: %s", "Model timeout: %s",
        "Alle wapens gegeven (%d)", "Teleport: %s", "Geen waypoint",
        "Log opslaan mislukt", "Log opgeslagen", "Niet in voertuig",
        "Voertuig gerepareerd", "Voertuig gewist", "Wapens verwijderd",
        "Weer: %s", "Tijd %02d:00", "Tank vol",
        "Tankstatus %.0f", "Motor gerepareerd", "Eigen auto opgeslagen",
        "Nog geen eigen auto", "Eigen auto gearriveerd", "Zittend in eigen auto",
        "Timecycle gewist", "HUD & Radar zichtbaar", "Animatie: %s",
        "Animatie gestopt", "Alle toggles gereset",
        "Sorteren op Naam", "Sorteren op Nieuwste",
        "Verberg HUD & Radar", "Ped Dichtheid",
        "Voertuig Dichtheid", "Verkeer Dichtheid",
        "Spawn Willekeurige NPC x%d",
        "Spawn Willekeurige Voertuigen x%d",
        "%d NPC gespawnd", "%d voertuigen gespawnd", "%s %d%%",
        "Weertype", "Wolkenstijl", "Sneeuw op grond",
        "Wind", "Golven", "Plassen",
        "Zwaartekracht", "Weer resetten", "Dood naaste vijanden",
        "Laat naaste voertuig ontploffen", "Laat naaste voertuig springen", "Wis voertuigen en NPCs",
        "Vuurwerk", "Meteoor", "EMP-modus",
        "Relmodus", "Vuurwerk doorlopend", "Meteoor doorlopend",
        "Voertuigen doorlopend springen", "Draagbare radio", "Grote minimap",
        "Nep wanted", "Toon coordinaten", "Toon FPS",
        "Camerahoek", "Camera van boven", "Cinematische camera",
        "Stop cameratrilling", "Max munitie", "Alle accessoires",
        "Parachute", "Oneindig magazijn", "Oneindige reserve",
        "Explosieve melee", "Explosieve munitie", "Vuurmunitie",
        "Wapenschade", "Een schot dood", "Bullet Time",
        "Wapenkleur", "Kies wapen", "Teleport vooruit",
        "50m omhoog", "Teleport naar doel", "Waypoint naar speler",
        "Teleport naar grond", "Uur", "Minuut",
        "Pauzeer klok", "Slow motion", "Menu thema",
        "Niets in de buurt",
        "NOS-knop",
        "Bodyguards actief: %d/%d (Verzamelen)",
        "Squad God Mode",
        "Bodyguard Wapen",
        "Alle Bodyguards Wegsturen",
        "Bodyguard gespawned (%d actief)",
        "Squad vol (max %d)",
        "Bodyguards weggestuurd: %d",
        "Squad verzamelt: %d",
        "Terug naar origineel personage",
        "Kleding", "Willekeurige Kleding", "Standaardkleding", "Componenten", "Props", "Textuur",
        "Willekeurige Koplampkleur", "Neonkleur", "Uit", "Paars", "Blauw", "Groen", "Roze", "Rood", "Wit",
        "Autos", "Motoren", "Vliegtuigen", "Boten",
        "Ghost Rider Modus",
        "Killcamera", "Crashcamera", "Blauwe voertuigvonken", "", "Ghost Rider vlamkleur", "Auto skin effect", "Word taxichauffeur", "Word politie", "Bloed effect", "Ghost Rider vlamgrootte", "Phantom effectkleur", "Phantom effectmodus", "Auto effecttype", "NOS Kleur"
    },
    { /* pl */
        "Opcje Gracza", "Opcje Pojazdu", "Samochody Add-on",
        "Opcje Broni", "Opcje Teleportu", "Opcje Pogody",
        "Opcje Czasu", "Inne Opcje", "Paliwo",
        "Predkosciomierz & Wlasne Auto", "Grafika", "Benny's Motor Works",
        "Ustawienia", "Ochroniarze / Opcje Ped", "Animacje",
        "Zapisz log teraz", "Pedy Add-on", "Spawner Pojazdow",
        "Pojazdy Add-on", "Niesmiertelnosc", "Nigdy Scigany",
        "Ulecz & Pancerz", "Pancerz", "Szybki Bieg",
        "Super Skok", "Niewidzialnosc", "Napraw & Umyj",
        "Niesmiertelny (Petla)", "Auto-Naprawa", "Auto-Obroc",
        "Pasy Bezpieczenstwa", "Boost na Klakson", "Sliskie Opony",
        "Brak Grawitacji", "Silnik Wlaczony", "Silnik Wylaczony",
        "Usun Pojazd", "Daj wszystkie bronie", "Nieskonczona Amunicja",
        "Usun wszystkie bronie", "Teleport do Waypoint", "Bardzo Slonecznie",
        "Deszcz", "Burza", "Mgla",
        "Snieg", "Rano (08:00)", "Poludnie (12:00)",
        "Wieczor (18:00)", "Polnoc (00:00)", "Ukryj HUD",
        "Ukryj Radar", "Blackout", "Brak Pieszych",
        "Brak Ruchu", "Napelnij Bak", "Sprawdz Bak",
        "Napraw Silnik", "Pokaz Predkosciomierz", "Zapisz Wlasne Auto",
        "Sprowadz Wlasne Auto", "Usiadz w Wlasnym Aucie", "Motion Blur (Gracz)",
        "Motion Blur (Pojazd)", "Wyczysc Timecycle", "Pokaz HUD & Radar",
        "Maks Ulepszenie", "Turbo", "Swiatla Xenon",
        "Teleport do Benny's", "Yoga", "Stanie na Warcie",
        "Piknik", "Palenie", "Zatrzymaj Animacje",
        "Menu: %s", "Dotknij wierszy menu", "Resetuj Wszystkie Toggle",
        "Zamknij Menu", "Brak (addon_meta pusty)", "Pojazdy Add-on (%d)",
        "Otworz/zamknij: RB + D-pad Lewo", "Nieprawidlowy model: %s", "Ladowanie modelu %s...",
        "Skin: %s", "Spawn: %s", "Spawn nieudany: %s",
        "Spawn ped: %s", "Spawn peda nieudany: %s", "Model timeout: %s",
        "Wszystkie bronie dane (%d)", "Teleport: %s", "Brak waypointu",
        "Zapis logu nieudany", "Log zapisany", "Nie jestes w pojezdzie",
        "Pojazd naprawiony", "Pojazd usuniety", "Bronie usuniete",
        "Pogoda: %s", "Godzina %02d:00", "Bak pelny",
        "Stan baku %.0f", "Silnik naprawiony", "Wlasne auto zapisane",
        "Brak wlasnego auta", "Wlasne auto przyjechalo", "Siedzisz w wlasnym aucie",
        "Timecycle wyczyszczony", "HUD & Radar widoczne", "Animacja: %s",
        "Animacja zatrzymana", "Wszystkie toggle zresetowane",
        "Sortuj wedlug Nazwy", "Sortuj od Najnowszych",
        "Ukryj HUD i Radar", "Gestosc Pedow",
        "Gestosc Pojazdow", "Gestosc Ruchu",
        "Spawn Losowych NPC x%d", "Spawn Losowych Pojazdow x%d",
        "Stworzono %d NPC", "Stworzono %d pojazdow", "%s %d%%",
        "Typ pogody", "Styl chmur", "Snieg na ziemi",
        "Wiatr", "Fale", "Kaluze",
        "Grawitacja", "Resetuj pogode", "Zabij najblizszych wrogow",
        "Wysadz najblizszy pojazd", "Podrzuc najblizszy pojazd", "Wyczysc pojazdy i NPC",
        "Fajerwerki", "Meteor", "Tryb EMP",
        "Tryb zamieszek", "Fajerwerki ciagle", "Meteor ciagly",
        "Podrzucaj pojazdy ciagle", "Radio przenosne", "Duza minimapa",
        "Falszywe poszukiwanie", "Pokaz wspolrzedne", "Pokaz FPS",
        "Kat kamery", "Kamera z gory", "Kamera filmowa",
        "Zatrzymaj drzenie kamery", "Maks amunicja", "Wszystkie dodatki",
        "Spadochron", "Nieskonczony magazynek", "Nieskonczona rezerwa",
        "Wybuchowy atak wrecz", "Wybuchowa amunicja", "Amunicja ogniowa",
        "Obrazenia broni", "Zabojstwo jednym strzalem", "Bullet Time",
        "Kolor broni", "Wybierz bron", "Teleport w przod",
        "W gore 50m", "Teleport do celu", "Waypoint do gracza",
        "Teleport na ziemie", "Godzina", "Minuta",
        "Wstrzymaj zegar", "Spowolnienie", "Motyw menu",
        "Nic w poblizu",
        "Przycisk NOS",
        "Aktywni ochroniarze: %d/%d (Zbierz)",
        "Tryb Boga Oddzialu",
        "Bron Ochroniarza",
        "Odpraw Wszystkich",
        "Ochroniarz utworzony (%d aktywnych)",
        "Oddzial pelny (max %d)",
        "Odprawiono ochroniarzy: %d",
        "Oddzial sie zbiera: %d",
        "Powrot do oryginalnej postaci",
        "Ubrania", "Losowy Stroj", "Domyslny Stroj", "Komponenty", "Props", "Tekstura",
        "Losowy Kolor Swiatel", "Kolor Neonow", "Wylaczone", "Fioletowy", "Niebieski", "Zielony", "Rozowy", "Czerwony", "Bialy",
        "Samochody", "Motocykle", "Samoloty", "Lodzie",
        "Tryb Ghost Rider",
        "Kamera zabojstwa", "Kamera wypadku", "Niebieskie iskry pojazdu", "", "Kolor plomienia Ghost Rider", "Auto efekt skina", "Zostan taksowkarzem", "Zostan policjantem", "Efekt krwi", "Rozmiar plomienia Ghost Rider", "Kolor efektu Phantom", "Tryb efektu Phantom", "Typ auto efektu", "Kolor NOS"
    },
    { /* tr */
        "Oyuncu Secenekleri", "Arac Secenekleri", "Add-on Arabalar",
        "Silah Secenekleri", "Isinlanma Secenekleri", "Hava Durumu",
        "Zaman Secenekleri", "Diger Secenekler", "Yakit",
        "Hiz Gostergesi & Kisisel Arac", "Grafik", "Benny's Motor Works",
        "Ayarlar", "Koruma / Ped Secenekleri", "Animasyonlar",
        "Logu simdi kaydet", "Add-on Pedler", "Arac Cagirici",
        "Add-on Araclar", "Oluumsuzluk", "Asla Aranma",
        "Iyiles & Zirh", "Zirh", "Hizli Kos",
        "Super Ziplama", "Gorunmezlik", "Tamir & Yika",
        "Oluumsuz (Surekli)", "Otomatik Tamir", "Otomatik Cevir",
        "Emniyet Kemeri", "Kornayla Boost", "Kaygan Lastik",
        "Yercekimsiz", "Motor Acik", "Motor Kapali",
        "Araci Sil", "Tum silahlari ver", "Sinirsiz Cephane",
        "Tum silahlari kaldir", "Waypoint'e Isinlan", "Cok Gunesli",
        "Yagmur", "Gok Gurultusu", "Sisli",
        "Kar", "Sabah (08:00)", "Oglen (12:00)",
        "Aksam (18:00)", "Gece Yarisi (00:00)", "HUD Gizle",
        "Radar Gizle", "Karartma", "Yaya Yok",
        "Trafik Yok", "Depoyu Doldur", "Depoyu Kontrol Et",
        "Motoru Tamir Et", "Hiz Gostergesini Goster", "Kisisel Araci Kaydet",
        "Kisisel Araci Getir", "Kisisel Araca Bin", "Motion Blur (Oyuncu)",
        "Motion Blur (Arac)", "Timecycle Temizle", "HUD & Radar Goster",
        "Maks Yukseltme", "Turbo", "Xenon Farlar",
        "Benny's'e Isinlan", "Yoga", "Nobet Durusu",
        "Piknik", "Sigara Icme", "Animasyonu Durdur",
        "Menu: %s", "Menu satirina dokun", "Tum Toggle'lari Sifirla",
        "Menuyu Kapat", "Yok (addon_meta bos)", "Add-on Araclar (%d)",
        "Ac / kapat: RB + D-pad Sol", "Gecersiz model: %s", "Model yukleniyor %s...",
        "Skin: %s", "Spawn: %s", "Spawn basarisiz: %s",
        "Spawn ped: %s", "Ped spawn basarisiz: %s", "Model timeout: %s",
        "Tum silahlar verildi (%d)", "Teleport: %s", "Waypoint yok",
        "Log kaydetme basarisiz", "Log kaydedildi", "Aracta degilsin",
        "Arac tamir edildi", "Arac silindi", "Silahlar kaldirildi",
        "Hava: %s", "Saat %02d:00", "Depo dolu",
        "Depo sagligi %.0f", "Motor tamir edildi", "Kisisel arac kaydedildi",
        "Henuz kisisel arac yok", "Kisisel arac geldi", "Kisisel aracta oturuyorsun",
        "Timecycle temizlendi", "HUD & Radar gorunur", "Animasyon: %s",
        "Animasyon durdu", "Tum toggle'lar sifirlandi",
        "Ada Gore Sirala", "En Yeniye Gore Sirala",
        "HUD ve Radari Gizle", "Yaya Yogunlugu",
        "Arac Yogunlugu", "Trafik Yogunlugu",
        "Rastgele NPC x%d", "Rastgele Arac x%d",
        "%d NPC cikti", "%d arac cikti", "%s %d%%",
        "Hava Tipi", "Bulut Stili", "Yerde Kar",
        "Ruzgar", "Dalgalar", "Su Birikintisi",
        "Yercekimi", "Havayi Sifirla", "En Yakin Dusmanlari Oldur",
        "En Yakin Araci Patlat", "En Yakin Araci Ziplat", "Arac ve NPC Temizle",
        "Havai Fisek", "Meteor", "EMP Modu",
        "Isyan Modu", "Surekli Havai Fisek", "Surekli Meteor",
        "Surekli Araclari Ziplat", "Tasinabilir Radyo", "Buyuk Minimap",
        "Sahte Aranma", "Koordinatlari Goster", "FPS Goster",
        "Kamera Acisi", "Ustten Kamera", "Sinematik Kamera",
        "Kamera Sarsintisini Durdur", "Maks Mermi", "Tum Aksesuarlar",
        "Parasut", "Sonsuz Sarjor", "Sonsuz Yedek Mermi",
        "Patlayici Yakin Dovus", "Patlayici Mermi", "Atesli Mermi",
        "Silah Hasari", "Tek Atis Olum", "Bullet Time",
        "Silah Rengi", "Silah Sec", "Ileri Isinlan",
        "50m Yukari", "Gorev Hedefine Isinlan", "Oyuncuya Waypoint",
        "Yere Isinlan", "Saat", "Dakika",
        "Saati Duraklat", "Yavas Cekim", "Menu Rengi",
        "Yakinda bir sey yok",
        "NOS Dugmesi",
        "Aktif Korumalar: %d/%d (Toplan)",
        "Takim Tanri Modu",
        "Koruma Silahi",
        "Tum Korumalari Gonder",
        "Koruma cikti (%d aktif)",
        "Takim dolu (max %d)",
        "Gonderilen koruma: %d",
        "Takim toplaniyor: %d",
        "Orijinal karaktere don",
        "Kiyafet", "Rastgele Kiyafet", "Varsayilan Kiyafet", "Bilesenler", "Props", "Doku",
        "Rastgele Far Rengi", "Neon Rengi", "Kapali", "Mor", "Mavi", "Yesil", "Pembe", "Kirmizi", "Beyaz",
        "Arabalar", "Motosikletler", "Ucaklar", "Tekneler",
        "Ghost Rider Modu",
        "Oldurme Kamerasi", "Kaza Kamerasi", "Arac mavi kivilcim", "", "Ghost Rider alev rengi", "Otomatik skin efekti", "Taksi soforu ol", "Polis ol", "Kan efekti", "Ghost Rider alev boyutu", "Phantom efekt rengi", "Phantom efekt modu", "Otomatik efekt turu", "NOS Rengi"
    },
    { /* vi */
        "Tuy Chon Nguoi Choi", "Tuy Chon Xe", "Xe Add-on",
        "Tuy Chon Vu Khi", "Tuy Chon Dich Chuyen", "Tuy Chon Thoi Tiet",
        "Tuy Chon Thoi Gian", "Tuy Chon Khac", "Nhien Lieu",
        "Dong Ho Toc Do & Xe Ca Nhan", "Do Hoa", "Benny's Motor Works",
        "Cai Dat", "Ve Si / Tuy Chon Ped", "Hoat Anh",
        "Luu log ngay", "Ped Add-on", "Tao Xe",
        "Xe Add-on", "Bat Tu", "Khong Bi Truy Na",
        "Hoi Mau & Giap", "Giap", "Chay Nhanh",
        "Nhay Sieu Cao", "Tang Hinh", "Sua & Rua Xe",
        "Bat Tu (Lien Tuc)", "Tu Dong Sua", "Tu Lat Xe",
        "Day An Toan", "Tang Toc Khi Coi", "Lop Tron",
        "Khong Trong Luc", "Bat May", "Tat May",
        "Xoa Xe", "Nhan tat ca vu khi", "Dan Vo Han",
        "Xoa tat ca vu khi", "Dich Chuyen Den Diem", "Nang Gat",
        "Mua", "Sam Set", "Suong Mu",
        "Tuyet", "Sang (08:00)", "Trua (12:00)",
        "Chieu (18:00)", "Nua Dem (00:00)", "An HUD",
        "An Radar", "Mat Dien", "Khong Nguoi Di Bo",
        "Khong Giao Thong", "Do Day Binh", "Kiem Tra Binh Xang",
        "Sua Dong Co", "Hien Dong Ho Toc Do", "Luu Xe Ca Nhan",
        "Mang Xe Ca Nhan Den", "Ngoi Vao Xe Ca Nhan", "Mo Anh (Nguoi Choi)",
        "Mo Anh (Xe)", "Xoa Timecycle", "Hien HUD & Radar",
        "Nang Cap Toi Da", "Turbo", "Den Xenon",
        "Dich Chuyen Den Benny's", "Yoga", "Dung Gac",
        "Da Ngoai", "Hut Thuoc", "Dung Hoat Anh",
        "Menu: %s", "Cham truc tiep hang menu", "Dat Lai Tat Ca Toggle",
        "Dong Menu", "Khong co (addon_meta trong)", "Xe Add-on (%d)",
        "Mo / dong: RB + D-pad Trai", "Model khong hop le: %s", "Dang tai model %s...",
        "Skin: %s", "Spawn: %s", "Spawn that bai: %s",
        "Spawn ped: %s", "Spawn ped that bai: %s", "Model timeout: %s",
        "Da nhan tat ca vu khi (%d)", "Teleport: %s", "Khong co waypoint",
        "Luu log that bai", "Da luu log", "Khong o trong xe",
        "Da sua xe", "Da xoa xe", "Da xoa vu khi",
        "Thoi tiet: %s", "Gio %02d:00", "Binh day",
        "Suc khoe binh %.0f", "Da sua dong co", "Da luu xe ca nhan",
        "Chua co xe ca nhan", "Xe ca nhan da den", "Dang ngoi xe ca nhan",
        "Da xoa timecycle", "Da hien HUD & Radar", "Hoat anh: %s",
        "Da dung hoat anh", "Da dat lai tat ca toggle",
        "Sap xep theo Ten", "Sap xep Moi nhat",
        "An HUD & Radar", "Mat do Ped", "Mat do Xe",
        "Mat do Giao thong", "Spawn NPC Ngau nhien x%d",
        "Spawn Xe Ngau nhien x%d", "Da tao %d NPC",
        "Da tao %d xe", "%s %d%%",
        "Loai thoi tiet", "Kieu may", "Tuyet tren mat dat",
        "Gio", "Song", "Vung nuoc",
        "Trong luc", "Dat lai thoi tiet", "Giet ke dich nhat",
        "No xe gan nhat", "Bat xe gan nhat", "Don xe va NPC",
        "Phao hoa", "Thien thach", "Che do EMP",
        "Che do bao loan", "Phao hoa lien tuc", "Thien thach lien tuc",
        "Bat xe lien tuc", "Radio di dong", "Phong to minimap",
        "Sao gia", "Hien toa do", "Hien FPS",
        "Goc camera", "Camera tu tren", "Camera dien anh",
        "Dung rung camera", "Dan toi da", "Tat ca phu kien",
        "Du", "Bang dan vo han", "Dan du tru vo han",
        "Danh no", "Dan no", "Dan lua",
        "Sat thuong vu khi", "Mot phat chet", "Bullet Time",
        "Mau vu khi", "Chon vu khi", "Dich chuyen tien",
        "Len 50m", "Dich den muc tieu", "Waypoint den nguoi choi",
        "Dich xuong dat", "Gio", "Phut",
        "Tam dung dong ho", "Chuyen dong cham", "Mau menu",
        "Khong co gi gan",
        "Nut NOS",
        "Ve si dang hoat dong: %d/%d (Tap hop)",
        "Che do Bat tu Doi",
        "Vu khi Ve si",
        "Giai tan Tat ca Ve si",
        "Ve si da xuat hien (%d dang hoat dong)",
        "Doi ve si da day (toi da %d)",
        "Da giai tan ve si: %d",
        "Doi dang tap hop: %d",
        "Tro lai nhan vat goc",
        "Trang Phuc", "Trang Phuc Ngau Nhien", "Trang Phuc Mac Dinh", "Thanh Phan", "Props", "Ket Cau",
        "Mau Den Pha Ngau Nhien", "Mau Den Gam", "Tat", "Tim", "Xanh Duong", "Xanh La", "Hong", "Do", "Trang",
        "O to", "Xe may", "May bay", "Thuyen",
        "Che do Ghost Rider",
        "Camera giet", "Camera va cham", "Tia lua xanh xe", "", "Mau lua Ghost Rider", "Hieu ung skin tu dong", "Lam tai xe taxi", "Lam canh sat", "Hieu ung mau", "Kich thuoc lua Ghost Rider", "Mau hieu ung Phantom", "Che do hieu ung Phantom", "Loai hieu ung tu dong", "Mau NOS"
    },
};

static int lang_from_locale(const char *loc) {
    /* first 2-3 letters, lowercased: "id-ID", "in_ID", "fil_PH" */
    char code[4];
    int n = 0;
    while (loc && loc[n] && n < 3) {
        char c = loc[n];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        if (c < 'a' || c > 'z') break;
        code[n++] = c;
    }
    code[n] = 0;
    if (n < 2) return -1;
    static const struct { const char *code; int lang; } map[] = {
        {"en",0},{"eng",0},{"id",1},{"in",1},{"ind",1},{"ms",2},
        {"msa",2},{"fil",3},{"tl",3},{"tgl",3},{"es",4},{"spa",4},
        {"pt",5},{"por",5},{"fr",6},{"fra",6},{"fre",6},{"de",7},
        {"deu",7},{"ger",7},{"it",8},{"ita",8},{"nl",9},{"nld",9},
        {"dut",9},{"pl",10},{"pol",10},{"tr",11},{"tur",11},
        {"vi",12},{"vie",12}
    };
    for (unsigned i = 0; i < sizeof map / sizeof map[0]; i++)
        if (s_eq(code, map[i].code)) return map[i].lang;
    /* unknown 3-letter code: retry with its 2-letter prefix */
    if (n == 3) { code[2] = 0;
        for (unsigned i = 0; i < sizeof map / sizeof map[0]; i++)
            if (s_eq(code, map[i].code)) return map[i].lang;
    }
    return -1;
}
static void set_lang(int lang) {
    if (lang < 0) lang = 0;
    if (lang >= LANG_COUNT) lang = LANG_COUNT - 1;
    __atomic_store_n(&menyoo_lang, lang, __ATOMIC_RELEASE);
    LOGI("menyoo lang=%d", lang);
}
static int ensure_lang(void) {
    int lang = __atomic_load_n(&menyoo_lang, __ATOMIC_ACQUIRE);
    if (lang >= 0) return lang;
    char buf[96];
    buf[0] = 0;
    if (__system_property_get("persist.sys.locale", buf) > 0)
        lang = lang_from_locale(buf);
    if (lang < 0) {
        buf[0] = 0;
        if (__system_property_get("ro.product.locale", buf) > 0)
            lang = lang_from_locale(buf);
    }
    if (lang < 0) lang = 0;              /* default English */
    /* store only if Java still has not sent an explicit language */
    int unset = -1;
    if (__atomic_compare_exchange_n(&menyoo_lang, &unset, lang, 0,
                                    __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE))
        LOGI("menyoo lang=%d", lang);
    return __atomic_load_n(&menyoo_lang, __ATOMIC_ACQUIRE);
}
static const char *L(int id) {
    if (id < 0 || id >= S_COUNT) return "";
    const char *s = STRINGS[ensure_lang()][id];
    if (!s || !s[0]) s = STRINGS[0][id];   /* fallback English */
    return s ? s : "";
}


/* ---------------- native table ---------------- */
/* Every name below was verified present as scrWrapped_<NAME>4Call
   in libgtav_173.so .symtab before use (see NOTES.md). */
enum {
    N_PLAYER_PED_ID, N_PLAYER_ID, N_GET_FRAME_COUNT,
    N_SET_PLAYER_INVINCIBLE, N_SET_ENTITY_INVINCIBLE, N_SET_ENTITY_PROOFS,
    N_CLEAR_PLAYER_WANTED_LEVEL, N_SET_PLAYER_WANTED_LEVEL,
    N_SET_POLICE_IGNORE_PLAYER, N_SET_MAX_WANTED_LEVEL,
    N_SET_ENTITY_HEALTH, N_GET_ENTITY_MAX_HEALTH, N_SET_PED_ARMOUR,
    N_SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER, N_RESTORE_PLAYER_STAMINA,
    N_SET_SUPER_JUMP_THIS_FRAME, N_SET_ENTITY_VISIBLE,
    N_GIVE_WEAPON_TO_PED, N_REMOVE_ALL_PED_WEAPONS,
    N_SET_PED_INFINITE_AMMO, N_SET_PED_INFINITE_AMMO_CLIP,
    N_GET_VEHICLE_PED_IS_IN, N_IS_PED_IN_ANY_VEHICLE, N_SET_PED_INTO_VEHICLE,
    N_SET_VEHICLE_FIXED, N_SET_VEHICLE_ENGINE_ON, N_SET_VEHICLE_DIRT_LEVEL,
    N_SET_VEHICLE_TYRES_CAN_BURST, N_SET_VEHICLE_ON_GROUND_PROPERLY,
    N_REQUEST_MODEL, N_HAS_MODEL_LOADED, N_SET_MODEL_AS_NO_LONGER_NEEDED,
    N_CREATE_VEHICLE, N_CREATE_PED, N_SET_PLAYER_MODEL,
    N_SET_CLOCK_TIME, N_SET_WEATHER_TYPE_NOW,
    N_GET_FIRST_BLIP_INFO_ID, N_DOES_BLIP_EXIST, N_GET_BLIP_COORDS,
    N_SET_ENTITY_COORDS, N_GET_ENTITY_COORDS, N_GET_ENTITY_HEADING,
    N_SET_ENTITY_HEADING, N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS,
    N_REQUEST_COLLISION_AT_COORD, N_GET_GROUND_Z_FOR_3D_COORD,
    N_GET_HASH_KEY, N_SET_ENTITY_AS_MISSION_ENTITY, N_DOES_ENTITY_EXIST,
    N_DRAW_RECT, N_SET_TEXT_FONT, N_SET_TEXT_SCALE, N_SET_TEXT_COLOUR,
    N_SET_TEXT_OUTLINE, N_BEGIN_TEXT_COMMAND_DISPLAY_TEXT,
    N_ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME,
    N_END_TEXT_COMMAND_DISPLAY_TEXT, N_IS_CONTROL_JUST_PRESSED,
    N_DRAW_SPRITE, N_REQUEST_STREAMED_TEXTURE_DICT,
    N_HAS_STREAMED_TEXTURE_DICT_LOADED, N_SET_TEXT_CENTRE,
    N_SET_TEXT_RIGHT_JUSTIFY, N_SET_TEXT_WRAP, N_PLAY_SOUND_FRONTEND,
    N_SET_VEHICLE_GRAVITY, N_SET_VEHICLE_REDUCE_GRIP,
    N_SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE, N_SET_ENTITY_ROTATION,
    N_GET_ENTITY_ROTATION, N_SET_VEHICLE_BOOST_ACTIVE,
    N_IS_CONTROL_PRESSED, N_SET_VEHICLE_ENGINE_HEALTH,
    N_SET_VEHICLE_BODY_HEALTH, N_SET_VEHICLE_PETROL_TANK_HEALTH,
    N_DELETE_ENTITY,
    N_DISPLAY_HUD, N_DISPLAY_RADAR, N_SET_ARTIFICIAL_LIGHTS_STATE,
    N_SET_PED_DENSITY_MULTIPLIER_THIS_FRAME,
    N_SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
    N_GET_VEHICLE_PETROL_TANK_HEALTH, N_GET_ENTITY_SPEED,
    N_SET_PED_MOTION_BLUR, N_SET_ENTITY_MOTION_BLUR,
    N_CLEAR_TIMECYCLE_MODIFIER, N_SET_VEHICLE_MOD_KIT,
    N_GET_NUM_VEHICLE_MODS, N_SET_VEHICLE_MOD, N_TOGGLE_VEHICLE_MOD,
    N_TASK_START_SCENARIO_IN_PLACE, N_CLEAR_PED_TASKS,
    N_SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME,
    N_SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
    N_SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
    N_CREATE_RANDOM_PED, N_SET_PED_AS_NO_LONGER_NEEDED,
    N_SET_VEHICLE_AS_NO_LONGER_NEEDED, N_TASK_WANDER_STANDARD,
    N_HIDE_HUD_AND_RADAR_THIS_FRAME, N_HIDE_HELP_TEXT_THIS_FRAME,
    N_SET_WEATHER_TYPE_NOW_PERSIST, N_CLEAR_WEATHER_TYPE_PERSIST,
    N_REQUEST_NAMED_PTFX_ASSET, N_FORCE_GROUND_SNOW_PASS_B3889,
    N_USE_SNOW_FOOT_VFX_WHEN_UNSHELTERED, N_USE_SNOW_WHEEL_VFX_WHEN_UNSHELTERED,
    N_SET_SNOW, N_LOAD_CLOUD_HAT,
    N_UNLOAD_ALL_CLOUD_HATS, N_SET_WIND,
    N_SET_WIND_SPEED, N_WATER_OVERRIDE_SET_OCEANWAVEAMPLITUDE,
    N_WATER_OVERRIDE_SET_SHOREWAVEAMPLITUDE, N_SET_RAIN,
    N_SET_GRAVITY_LEVEL, N_GET_CLOSEST_PED,
    N_GET_CLOSEST_VEHICLE, N_IS_PED_IN_COMBAT,
    N_IS_ENTITY_DEAD, N_EXPLODE_VEHICLE,
    N_APPLY_FORCE_TO_ENTITY, N_CLEAR_AREA_OF_VEHICLES,
    N_CLEAR_AREA_OF_PEDS, N_CLEAR_AREA_OF_COPS,
    N_CLEAR_AREA_OF_PROJECTILES, N_ADD_EXPLOSION,
    N_SET_RIOT_MODE_ENABLED, N_SET_MOBILE_RADIO_ENABLED_DURING_GAMEPLAY,
    N_SET_MOBILE_PHONE_RADIO_STATE, N_SET_BIGMAP_ACTIVE,
    N_SET_FAKE_WANTED_LEVEL, N_GET_FRAME_TIME,
    N_SET_CAM_VIEW_MODE_FOR_CONTEXT, N_SET_FOLLOW_PED_CAM_VIEW_MODE,
    N_SET_FOLLOW_VEHICLE_CAM_VIEW_MODE, N_CREATE_CAM,
    N_SET_CAM_COORD, N_SET_CAM_ROT,
    N_SET_CAM_FOV, N_SET_CAM_ACTIVE,
    N_RENDER_SCRIPT_CAMS, N_DESTROY_CAM,
    N_GET_RENDERING_CAM, N_IS_GAMEPLAY_CAM_RENDERING,
    N_SET_CINEMATIC_BUTTON_ACTIVE, N_SET_CINEMATIC_MODE_ACTIVE,
    N_FORCE_CINEMATIC_RENDERING_THIS_UPDATE, N_STOP_GAMEPLAY_CAM_SHAKING,
    N_SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE, N_GET_CURRENT_PED_WEAPON,
    N_HAS_PED_GOT_WEAPON, N_GET_MAX_AMMO,
    N_SET_PED_AMMO, N_GIVE_WEAPON_COMPONENT_TO_PED,
    N_SET_PED_WEAPON_TINT_INDEX, N_SET_PLAYER_WEAPON_DAMAGE_MODIFIER,
    N_SET_EXPLOSIVE_MELEE_THIS_FRAME, N_SET_EXPLOSIVE_AMMO_THIS_FRAME,
    N_SET_FIRE_AMMO_THIS_FRAME, N_GET_ENTITY_FORWARD_VECTOR,
    N_GET_NEXT_BLIP_INFO_ID, N_SET_NEW_WAYPOINT,
    N_GET_CLOCK_HOURS, N_GET_CLOCK_MINUTES,
    N_PAUSE_CLOCK, N_SET_TIME_SCALE,
    N_GET_PED_IN_VEHICLE_SEAT, N_SET_ENTITY_VELOCITY,
    N_SET_VEHICLE_FORWARD_SPEED,
    N_GET_PLAYER_GROUP, N_SET_PED_AS_GROUP_MEMBER, N_REMOVE_PED_FROM_GROUP, N_SET_PED_NEVER_LEAVES_GROUP, N_SET_GROUP_FORMATION, N_SET_GROUP_SEPARATION_RANGE, N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, N_TASK_ENTER_VEHICLE, N_TASK_LEAVE_VEHICLE, N_TASK_COMBAT_PED, N_ADD_RELATIONSHIP_GROUP, N_SET_PED_RELATIONSHIP_GROUP_HASH, N_SET_RELATIONSHIP_BETWEEN_GROUPS, N_SET_PED_COMBAT_ABILITY, N_SET_PED_COMBAT_RANGE, N_SET_PED_COMBAT_ATTRIBUTES, N_SET_PED_FLEE_ATTRIBUTES, N_SET_PED_ACCURACY, N_SET_CURRENT_PED_WEAPON, N_IS_PED_DEAD_OR_DYING, N_IS_VEHICLE_SEAT_FREE, N_GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS, N_SET_PED_DROPS_WEAPONS_WHEN_DEAD, N_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, N_CLEAR_PED_TASKS_IMMEDIATELY,
    N_DISABLE_CONTROL_ACTION, N_IS_DISABLED_CONTROL_JUST_PRESSED,
    N_IS_DISABLED_CONTROL_PRESSED, N_GET_CONTROL_NORMAL,
    N_GET_DISABLED_CONTROL_NORMAL, N_GET_ENTITY_MODEL,
    N_SET_PED_COMPONENT_VARIATION, N_GET_PED_DRAWABLE_VARIATION,
    N_GET_PED_TEXTURE_VARIATION, N_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS,
    N_GET_NUMBER_OF_PED_TEXTURE_VARIATIONS,
    N_SET_PED_RANDOM_COMPONENT_VARIATION,
    N_SET_PED_DEFAULT_COMPONENT_VARIATION, N_SET_PED_PROP_INDEX,
    N_GET_PED_PROP_INDEX, N_GET_PED_PROP_TEXTURE_INDEX,
    N_GET_NUMBER_OF_PED_PROP_DRAWABLE_VARIATIONS,
    N_GET_NUMBER_OF_PED_PROP_TEXTURE_VARIATIONS, N_CLEAR_PED_PROP,
    N_SET_VEHICLE_XENON_LIGHT_COLOR_INDEX,
    N_GET_VEHICLE_XENON_LIGHT_COLOR_INDEX,
    N_SET_VEHICLE_NEON_ENABLED, N_SET_VEHICLE_NEON_COLOUR,
    N_HAS_NAMED_PTFX_ASSET_LOADED, N_USE_PARTICLE_FX_ASSET,
    N_START_PARTICLE_FX_LOOPED_ON_PED_BONE,
    N_STOP_PARTICLE_FX_LOOPED, N_DOES_PARTICLE_FX_LOOPED_EXIST,
    N_REMOVE_PARTICLE_FX_FROM_ENTITY,
    N_START_PARTICLE_FX_LOOPED_ON_ENTITY, N_STOP_ENTITY_FIRE,
    N_GET_PLAYER_TARGET_ENTITY,
    N_GET_ENTITY_PLAYER_IS_FREE_AIMING_AT,
    N_GET_PED_SOURCE_OF_DEATH, N_POINT_CAM_AT_ENTITY,
    N_DISABLE_AIM_CAM_THIS_UPDATE, N_IS_PAUSE_MENU_ACTIVE,
    N_GET_RANDOM_INT_IN_RANGE, N_SHAKE_GAMEPLAY_CAM,
    N_IS_PED_RAGDOLL, N_IS_PED_FALLING,
    N_HAS_ENTITY_COLLIDED_WITH_ANYTHING, N_IS_ENTITY_A_PED,
    N_GET_ENTITY_VELOCITY,
    N_START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE,
    N_GET_SHAPE_TEST_RESULT, N_IS_VEHICLE_ON_ALL_WHEELS,
    N_SET_PARTICLE_FX_LOOPED_OFFSETS,
    N_SET_PARTICLE_FX_LOOPED_COLOUR, N_GET_MODEL_DIMENSIONS,
    N_IS_THIS_MODEL_A_BIKE,
    N_DRAW_LIGHT_WITH_RANGE, N_GET_PED_BONE_COORDS,
    N_SET_PARTICLE_FX_LOOPED_ALPHA,
    N_GET_PLAYER_WANTED_LEVEL, N_GET_ENTITY_HEALTH,
    N_GET_PED_ARMOUR, N_IS_PLAYER_FREE_AIMING,
    N_GET_AMMO_IN_PED_WEAPON, N_HIDE_HUD_COMPONENT_THIS_FRAME,
    N_SET_RADAR_ZOOM, N_GET_AMMO_IN_CLIP,
    /* v351 exhaust bone per vehicle */
    N_GET_ENTITY_BONE_INDEX_BY_NAME,
    N_GET_WORLD_POSITION_OF_ENTITY_BONE,
    N_GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,
    /* v353 exhaust bone attach, .symtab libgtav_173.so */
    N_START_PARTICLE_FX_LOOPED_ON_ENTITY_BONE,
    /* v358 seatbelt D4, .symtab libgtav_173.so */
    N_SET_PED_CONFIG_FLAG, N_SET_PED_CAN_BE_DRAGGED_OUT,
    N_SET_PED_STAY_IN_VEHICLE_WHEN_JACKED,
    N_SET_PED_RAGDOLL_ON_COLLISION, N_SET_PED_CAN_RAGDOLL,
    N_SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT,
    /* v360 taksi/polisi/darah, .symtab libgtav_173.so */
    N_START_PARTICLE_FX_NON_LOOPED_ON_PED_BONE,
    N_START_PARTICLE_FX_NON_LOOPED_AT_COORD,
    N_SET_PARTICLE_FX_BLOOD_SCALE,
    N_HAS_ENTITY_BEEN_DAMAGED_BY_WEAPON,
    N_CLEAR_ENTITY_LAST_WEAPON_DAMAGE,
    N_GET_PED_NEARBY_PEDS, N_SET_PED_AS_COP,
    N_ADD_BLIP_FOR_COORD, N_SET_BLIP_ROUTE, N_REMOVE_BLIP,
    N_GET_PED_MONEY, N_SET_PED_MONEY, N_SET_VEHICLE_SIREN,
    /* v361 back-map, .symtab libgtav_173.so */
    N_SET_PAUSE_MENU_ACTIVE,
    /* v399 wall ride anti-nabrak, .symtab 173 */
    N_SET_ENTITY_COLLISION,
    /* v400 wall ride quaternion, .symtab 173 */
    N_SET_ENTITY_QUATERNION,
    /* v403 kepadatan clear/populate/ambient, .symtab 173 */
    N_POPULATE_NOW,
    N_SET_AMBIENT_PED_RANGE_MULTIPLIER_THIS_FRAME,
    N_SET_AMBIENT_VEHICLE_RANGE_MULTIPLIER_THIS_FRAME,
    /* v408 budget populasi aplikasi lama, .symtab 173 */
    N_SET_PED_POPULATION_BUDGET,
    N_SET_VEHICLE_POPULATION_BUDGET,
    N_SET_REDUCE_PED_MODEL_BUDGET,
    N_SET_REDUCE_VEHICLE_MODEL_BUDGET,
    N_COUNT
};
static const char *NATIVE_NAMES[N_COUNT] = {
    "PLAYER_PED_ID", "PLAYER_ID", "GET_FRAME_COUNT",
    "SET_PLAYER_INVINCIBLE", "SET_ENTITY_INVINCIBLE", "SET_ENTITY_PROOFS",
    "CLEAR_PLAYER_WANTED_LEVEL", "SET_PLAYER_WANTED_LEVEL",
    "SET_POLICE_IGNORE_PLAYER", "SET_MAX_WANTED_LEVEL",
    "SET_ENTITY_HEALTH", "GET_ENTITY_MAX_HEALTH", "SET_PED_ARMOUR",
    "SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER", "RESTORE_PLAYER_STAMINA",
    "SET_SUPER_JUMP_THIS_FRAME", "SET_ENTITY_VISIBLE",
    "GIVE_WEAPON_TO_PED", "REMOVE_ALL_PED_WEAPONS",
    "SET_PED_INFINITE_AMMO", "SET_PED_INFINITE_AMMO_CLIP",
    "GET_VEHICLE_PED_IS_IN", "IS_PED_IN_ANY_VEHICLE", "SET_PED_INTO_VEHICLE",
    "SET_VEHICLE_FIXED", "SET_VEHICLE_ENGINE_ON", "SET_VEHICLE_DIRT_LEVEL",
    "SET_VEHICLE_TYRES_CAN_BURST", "SET_VEHICLE_ON_GROUND_PROPERLY",
    "REQUEST_MODEL", "HAS_MODEL_LOADED", "SET_MODEL_AS_NO_LONGER_NEEDED",
    "CREATE_VEHICLE", "CREATE_PED", "SET_PLAYER_MODEL",
    "SET_CLOCK_TIME", "SET_WEATHER_TYPE_NOW",
    "GET_FIRST_BLIP_INFO_ID", "DOES_BLIP_EXIST", "GET_BLIP_COORDS",
    "SET_ENTITY_COORDS", "GET_ENTITY_COORDS", "GET_ENTITY_HEADING",
    "SET_ENTITY_HEADING", "GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS",
    "REQUEST_COLLISION_AT_COORD", "GET_GROUND_Z_FOR_3D_COORD",
    "GET_HASH_KEY", "SET_ENTITY_AS_MISSION_ENTITY", "DOES_ENTITY_EXIST",
    "DRAW_RECT", "SET_TEXT_FONT", "SET_TEXT_SCALE", "SET_TEXT_COLOUR",
    "SET_TEXT_OUTLINE", "BEGIN_TEXT_COMMAND_DISPLAY_TEXT",
    "ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME",
    "END_TEXT_COMMAND_DISPLAY_TEXT", "IS_CONTROL_JUST_PRESSED",
    "DRAW_SPRITE", "REQUEST_STREAMED_TEXTURE_DICT",
    "HAS_STREAMED_TEXTURE_DICT_LOADED", "SET_TEXT_CENTRE",
    "SET_TEXT_RIGHT_JUSTIFY", "SET_TEXT_WRAP", "PLAY_SOUND_FRONTEND",
    "SET_VEHICLE_GRAVITY", "SET_VEHICLE_REDUCE_GRIP",
    "SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE", "SET_ENTITY_ROTATION",
    "GET_ENTITY_ROTATION", "SET_VEHICLE_BOOST_ACTIVE",
    "IS_CONTROL_PRESSED", "SET_VEHICLE_ENGINE_HEALTH",
    "SET_VEHICLE_BODY_HEALTH", "SET_VEHICLE_PETROL_TANK_HEALTH",
    "DELETE_ENTITY",
    "DISPLAY_HUD", "DISPLAY_RADAR", "SET_ARTIFICIAL_LIGHTS_STATE",
    "SET_PED_DENSITY_MULTIPLIER_THIS_FRAME",
    "SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME",
    "GET_VEHICLE_PETROL_TANK_HEALTH", "GET_ENTITY_SPEED",
    "SET_PED_MOTION_BLUR", "SET_ENTITY_MOTION_BLUR",
    "CLEAR_TIMECYCLE_MODIFIER", "SET_VEHICLE_MOD_KIT",
    "GET_NUM_VEHICLE_MODS", "SET_VEHICLE_MOD", "TOGGLE_VEHICLE_MOD",
    "TASK_START_SCENARIO_IN_PLACE", "CLEAR_PED_TASKS",
    "SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME",
    "SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME",
    "SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME",
    "CREATE_RANDOM_PED", "SET_PED_AS_NO_LONGER_NEEDED",
    "SET_VEHICLE_AS_NO_LONGER_NEEDED", "TASK_WANDER_STANDARD",
    "HIDE_HUD_AND_RADAR_THIS_FRAME", "HIDE_HELP_TEXT_THIS_FRAME",
    "SET_WEATHER_TYPE_NOW_PERSIST", "CLEAR_WEATHER_TYPE_PERSIST",
    "REQUEST_NAMED_PTFX_ASSET", "FORCE_GROUND_SNOW_PASS_B3889",
    "USE_SNOW_FOOT_VFX_WHEN_UNSHELTERED", "USE_SNOW_WHEEL_VFX_WHEN_UNSHELTERED",
    "SET_SNOW", "LOAD_CLOUD_HAT",
    "UNLOAD_ALL_CLOUD_HATS", "SET_WIND",
    "SET_WIND_SPEED", "WATER_OVERRIDE_SET_OCEANWAVEAMPLITUDE",
    "WATER_OVERRIDE_SET_SHOREWAVEAMPLITUDE", "SET_RAIN",
    "SET_GRAVITY_LEVEL", "GET_CLOSEST_PED",
    "GET_CLOSEST_VEHICLE", "IS_PED_IN_COMBAT",
    "IS_ENTITY_DEAD", "EXPLODE_VEHICLE",
    "APPLY_FORCE_TO_ENTITY", "CLEAR_AREA_OF_VEHICLES",
    "CLEAR_AREA_OF_PEDS", "CLEAR_AREA_OF_COPS",
    "CLEAR_AREA_OF_PROJECTILES", "ADD_EXPLOSION",
    "SET_RIOT_MODE_ENABLED", "SET_MOBILE_RADIO_ENABLED_DURING_GAMEPLAY",
    "SET_MOBILE_PHONE_RADIO_STATE", "SET_BIGMAP_ACTIVE",
    "SET_FAKE_WANTED_LEVEL", "GET_FRAME_TIME",
    "SET_CAM_VIEW_MODE_FOR_CONTEXT", "SET_FOLLOW_PED_CAM_VIEW_MODE",
    "SET_FOLLOW_VEHICLE_CAM_VIEW_MODE", "CREATE_CAM",
    "SET_CAM_COORD", "SET_CAM_ROT",
    "SET_CAM_FOV", "SET_CAM_ACTIVE",
    "RENDER_SCRIPT_CAMS", "DESTROY_CAM",
    "GET_RENDERING_CAM", "IS_GAMEPLAY_CAM_RENDERING",
    "SET_CINEMATIC_BUTTON_ACTIVE", "SET_CINEMATIC_MODE_ACTIVE",
    "FORCE_CINEMATIC_RENDERING_THIS_UPDATE", "STOP_GAMEPLAY_CAM_SHAKING",
    "SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE", "GET_CURRENT_PED_WEAPON",
    "HAS_PED_GOT_WEAPON", "GET_MAX_AMMO",
    "SET_PED_AMMO", "GIVE_WEAPON_COMPONENT_TO_PED",
    "SET_PED_WEAPON_TINT_INDEX", "SET_PLAYER_WEAPON_DAMAGE_MODIFIER",
    "SET_EXPLOSIVE_MELEE_THIS_FRAME", "SET_EXPLOSIVE_AMMO_THIS_FRAME",
    "SET_FIRE_AMMO_THIS_FRAME", "GET_ENTITY_FORWARD_VECTOR",
    "GET_NEXT_BLIP_INFO_ID", "SET_NEW_WAYPOINT",
    "GET_CLOCK_HOURS", "GET_CLOCK_MINUTES",
    "PAUSE_CLOCK", "SET_TIME_SCALE",
    "GET_PED_IN_VEHICLE_SEAT", "SET_ENTITY_VELOCITY",
    "SET_VEHICLE_FORWARD_SPEED",
    "GET_PLAYER_GROUP", "SET_PED_AS_GROUP_MEMBER", "REMOVE_PED_FROM_GROUP", "SET_PED_NEVER_LEAVES_GROUP", "SET_GROUP_FORMATION", "SET_GROUP_SEPARATION_RANGE", "TASK_FOLLOW_TO_OFFSET_OF_ENTITY", "TASK_ENTER_VEHICLE", "TASK_LEAVE_VEHICLE", "TASK_COMBAT_PED", "ADD_RELATIONSHIP_GROUP", "SET_PED_RELATIONSHIP_GROUP_HASH", "SET_RELATIONSHIP_BETWEEN_GROUPS", "SET_PED_COMBAT_ABILITY", "SET_PED_COMBAT_RANGE", "SET_PED_COMBAT_ATTRIBUTES", "SET_PED_FLEE_ATTRIBUTES", "SET_PED_ACCURACY", "SET_CURRENT_PED_WEAPON", "IS_PED_DEAD_OR_DYING", "IS_VEHICLE_SEAT_FREE", "GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS", "SET_PED_DROPS_WEAPONS_WHEN_DEAD", "SET_BLOCKING_OF_NON_TEMPORARY_EVENTS", "CLEAR_PED_TASKS_IMMEDIATELY",
    "DISABLE_CONTROL_ACTION", "IS_DISABLED_CONTROL_JUST_PRESSED",
    "IS_DISABLED_CONTROL_PRESSED", "GET_CONTROL_NORMAL",
    "GET_DISABLED_CONTROL_NORMAL", "GET_ENTITY_MODEL",
    "SET_PED_COMPONENT_VARIATION", "GET_PED_DRAWABLE_VARIATION",
    "GET_PED_TEXTURE_VARIATION", "GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS",
    "GET_NUMBER_OF_PED_TEXTURE_VARIATIONS",
    "SET_PED_RANDOM_COMPONENT_VARIATION",
    "SET_PED_DEFAULT_COMPONENT_VARIATION", "SET_PED_PROP_INDEX",
    "GET_PED_PROP_INDEX", "GET_PED_PROP_TEXTURE_INDEX",
    "GET_NUMBER_OF_PED_PROP_DRAWABLE_VARIATIONS",
    "GET_NUMBER_OF_PED_PROP_TEXTURE_VARIATIONS", "CLEAR_PED_PROP",
    "SET_VEHICLE_XENON_LIGHT_COLOR_INDEX",
    "GET_VEHICLE_XENON_LIGHT_COLOR_INDEX",
    "SET_VEHICLE_NEON_ENABLED", "SET_VEHICLE_NEON_COLOUR",
    "HAS_NAMED_PTFX_ASSET_LOADED", "USE_PARTICLE_FX_ASSET",
    "START_PARTICLE_FX_LOOPED_ON_PED_BONE",
    "STOP_PARTICLE_FX_LOOPED", "DOES_PARTICLE_FX_LOOPED_EXIST",
    "REMOVE_PARTICLE_FX_FROM_ENTITY",
    "START_PARTICLE_FX_LOOPED_ON_ENTITY", "STOP_ENTITY_FIRE",
    "GET_PLAYER_TARGET_ENTITY",
    "GET_ENTITY_PLAYER_IS_FREE_AIMING_AT",
    "GET_PED_SOURCE_OF_DEATH", "POINT_CAM_AT_ENTITY",
    "DISABLE_AIM_CAM_THIS_UPDATE", "IS_PAUSE_MENU_ACTIVE",
    "GET_RANDOM_INT_IN_RANGE", "SHAKE_GAMEPLAY_CAM",
    "IS_PED_RAGDOLL", "IS_PED_FALLING",
    "HAS_ENTITY_COLLIDED_WITH_ANYTHING", "IS_ENTITY_A_PED",
    "GET_ENTITY_VELOCITY",
    "START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE",
    "GET_SHAPE_TEST_RESULT", "IS_VEHICLE_ON_ALL_WHEELS",
    "SET_PARTICLE_FX_LOOPED_OFFSETS",
    "SET_PARTICLE_FX_LOOPED_COLOUR", "GET_MODEL_DIMENSIONS",
    "IS_THIS_MODEL_A_BIKE",
    "DRAW_LIGHT_WITH_RANGE", "GET_PED_BONE_COORDS",
    "SET_PARTICLE_FX_LOOPED_ALPHA",
    "GET_PLAYER_WANTED_LEVEL", "GET_ENTITY_HEALTH",
    "GET_PED_ARMOUR", "IS_PLAYER_FREE_AIMING",
    "GET_AMMO_IN_PED_WEAPON", "HIDE_HUD_COMPONENT_THIS_FRAME",
    "SET_RADAR_ZOOM", "GET_AMMO_IN_CLIP",
    "GET_ENTITY_BONE_INDEX_BY_NAME",
    "GET_WORLD_POSITION_OF_ENTITY_BONE",
    "GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS",
    "START_PARTICLE_FX_LOOPED_ON_ENTITY_BONE",
    "SET_PED_CONFIG_FLAG", "SET_PED_CAN_BE_DRAGGED_OUT",
    "SET_PED_STAY_IN_VEHICLE_WHEN_JACKED",
    "SET_PED_RAGDOLL_ON_COLLISION", "SET_PED_CAN_RAGDOLL",
    "SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT",
    "START_PARTICLE_FX_NON_LOOPED_ON_PED_BONE",
    "START_PARTICLE_FX_NON_LOOPED_AT_COORD",
    "SET_PARTICLE_FX_BLOOD_SCALE",
    "HAS_ENTITY_BEEN_DAMAGED_BY_WEAPON",
    "CLEAR_ENTITY_LAST_WEAPON_DAMAGE",
    "GET_PED_NEARBY_PEDS", "SET_PED_AS_COP",
    "ADD_BLIP_FOR_COORD", "SET_BLIP_ROUTE", "REMOVE_BLIP",
    "GET_PED_MONEY", "SET_PED_MONEY", "SET_VEHICLE_SIREN",
    "SET_PAUSE_MENU_ACTIVE",
    "SET_ENTITY_COLLISION",
    "SET_ENTITY_QUATERNION",
    "POPULATE_NOW",
    "SET_AMBIENT_PED_RANGE_MULTIPLIER_THIS_FRAME",
    "SET_AMBIENT_VEHICLE_RANGE_MULTIPLIER_THIS_FRAME",
    "SET_PED_POPULATION_BUDGET",
    "SET_VEHICLE_POPULATION_BUDGET",
    "SET_REDUCE_PED_MODEL_BUDGET",
    "SET_REDUCE_VEHICLE_MODEL_BUDGET"
};

/* Fallback offsets, same enum order, read from the .symtab of
   build-v294/work/ark libgtav_173.so (20 Dec 2026). Used ONLY
   when the engine file cannot be opened for .symtab parsing
   (e.g. dlpi_name points inside an APK zip) AND the
   PLAYER_PED_ID prologue at base+0x1721670 matches this exact
   engine build, so a different engine can never be misread. */
static const u32 NATIVE_FALLBACK_OFFSETS[N_COUNT] = {
    0x1721670, 0x172163c, 0x160355c, 0x1721b28, 0x15a3ab0, 0x15a40f8,
    0x171e990, 0x171e378, 0x171ec70, 0x171ec3c, 0x15a3a9c, 0x15a0064,
    0x16f4f34, 0x17224bc, 0x17207e8, 0x16096e8, 0x15a4420, 0x17f9b44,
    0x17f9b90, 0x17f9924, 0x17f9940, 0x16f5524, 0x16f4058, 0x16f4f44,
    0x17da910, 0x17d8d5c, 0x17d8ad4, 0x17d4730, 0x17d0230, 0x176c690,
    0x176c6b8, 0x176c8cc, 0x17cf88c, 0x16f3dbc, 0x171de84, 0x157a8e4,
    0x1602aec, 0x15e6988, 0x15e81e8, 0x15e7104, 0x15a39d0, 0x159fb28,
    0x159fe3c, 0x15a3a8c, 0x15a06c0, 0x176cc0c, 0x1603708, 0x1603e28,
    0x15a3258, 0x159eb94, 0x15c365c, 0x15e5e9c, 0x15e5dd0, 0x15e5dec,
    0x15e5edc, 0x15e4260, 0x15e48cc, 0x15e42c4, 0x16c1670,
    0x15c38f4, 0x15c3468, 0x15c3480, 0x15e5e1c,
    0x15e5e34, 0x15e5e68, 0x155cd60,
    0x17e41ac, 0x17de9b0, 0x16faf88, 0x15a4408, 0x15a0994, 0x1561f84,
    0x16c109c, 0x17dbd44, 0x17e7308, 0x17dbed8, 0x15a2e60,
    0x15e53f0, 0x15e5458, 0x15c4bf4, 0x16f5600, 0x17d0db0,
    0x17dbe28, 0x15a0c30, 0x17056d0, 0x15a53c4, 0x15c89b0,
    0x17e0464, 0x17e1824, 0x17e1458, 0x17e1948, 0x1795f68,
    0x17943cc,
    0x16f5620, 0x17d0de4, 0x17d0e04, 0x16f50ec, 0x15a3320,
    0x15a33c4, 0x1792d94, 0x15e8ad8, 0x15e8b90,
    0x1602a74, 0x1602d68, 0x176d7dc, 0x15c191c,
    0x15c85d8, 0x15c85f4, 0x1603320, 0x16033d0,
    0x16034ec, 0x1603270, 0x1603284, 0x160317c,
    0x160312c, 0x16032f8, 0x16072fc, 0x16ffe50,
    0x17d7898, 0x16f8b0c, 0x15a1ca8, 0x17d15c4,
    0x15a292c, 0x1604270, 0x1604440, 0x1604458,
    0x1604470, 0x15acb5c, 0x160944c, 0x155f744,
    0x155e354, 0x15e9e6c, 0x1605988, 0x1603534,
    0x1578844, 0x157834c, 0x1578758, 0x1572350,
    0x1573100, 0x1573204, 0x1573218, 0x1572938,
    0x1572260, 0x15726b8, 0x1572c50, 0x1577940,
    0x1579908, 0x1579ff4, 0x1579fb4, 0x1577870,
    0x1577850, 0x17f908c, 0x17f9578, 0x17fa43c,
    0x17f990c, 0x17fb100, 0x17fbbf4, 0x1724ec8,
    0x16096dc, 0x16096c4, 0x16096d0, 0x159fbfc,
    0x15e6964, 0x15e8398, 0x157aa08, 0x157aa1c,
    0x157a998, 0x16025a0, 0x17d38bc, 0x15a4594,
    0x17d3c98,
    0x1720c70, 0x16f878c, 0x16f8870, 0x16faa48, 0x16fa3b8, 0x16f88d0, 0x1792c0c, 0x1792570, 0x1792594, 0x1795864, 0x16f9618, 0x16f9438, 0x16f9448, 0x1705b98, 0x1705c20, 0x1705d54, 0x1706638, 0x16f4c48, 0x17f9070, 0x16f43b0, 0x17d3884, 0x17d0a04, 0x17f9e14, 0x16ffca0, 0x1795404,
    0x16c372c, 0x16c266c, 0x16c2614, 0x16c207c, 0x16c26c4,
    0x15a0450, /* GET_ENTITY_MODEL, .symtab libgtav_173.so */
    0x16fd5f8, 0x16fd00c, 0x16fd0f8, 0x16fd0d0, 0x16fd1bc,
    0x16fd708, 0x16fd954, 0x16ff5e8, 0x16ff470, 0x16ff8dc,
    0x16fd1e8, 0x16fd210, 0x16ff6e0, /* wardrobe, .symtab */
    0x17d95cc, 0x17d9668, 0x17e6e2c, 0x17e6bf4, /* lampu v320 */
    /* PTFX api Ghost Rider v326/v327, .symtab libgtav_173.so */
    0x176d7e8, 0x15c76b8, 0x15c6648, 0x15c68a4, 0x15c6b04,
    0x15c68d4, 0x15c66a4, 0x15ac5b8,
    /* killcam/crashcam v333, .symtab libgtav_173.so */
    0x171ff4c, 0x172023c, 0x16f8f58, 0x1574910,
    0x1578c54, 0x15ec000, 0x16035b4, 0x1577818,
    0x17003e0, 0x16f70d4, 0x159f4d8, 0x15a13c0,
    /* ghost bike v335, .symtab libgtav_173.so */
    0x15a0f1c, 0x173581c, 0x17359ec, 0x17d9fc0,
    /* wind flame v337, .symtab libgtav_173.so */
    0x15c6bbc,
    /* NOS colour flame v343, .symtab libgtav_173.so */
    0x15c6d08, 0x1605804, 0x17d8124,
    /* v345 ghost head glow, .symtab libgtav_173.so */
    0x15c2980, 0x1702c8c, 0x15c6d2c,
    /* v347 HUD GTA6, .symtab libgtav_173.so */
    0x171eba4, 0x159ff70, 0x16f6770, 0x1720030,
    0x17f97bc, 0x15ea034, 0x15e5950, 0x17fa3dc,
    /* v351 exhaust bone, .symtab libgtav_173.so */
    0x15a2ba8, 0x15a1058, 0x15a0598,
    /* v353 ON_ENTITY_BONE, .symtab libgtav_173.so */
    0x15c6720,
    /* v358 seatbelt D4, .symtab libgtav_173.so */
    0x17044f8, 0x16f52f0, 0x16f6868,
    0x17003c8, 0x170076c, 0x1704b70,
    /* v360 taksi/polisi/darah, .symtab libgtav_173.so */
    0x15c6288, 0x15c60f4, 0x15c70a0, 0x17fa11c, 0x17fa2f8,
    0x1708e68, 0x16fab98, 0x15e6ec0, 0x15e5764, 0x15e7e6c,
    0x16f5aa8, 0x16f5a18, 0x17d33c0,
    /* v361 back-map, .symtab libgtav_173.so */
    0x15ebfa0,
    /* v399 SET_ENTITY_COLLISION, .symtab 173 */
    0x15a38d0,
    /* v400 SET_ENTITY_QUATERNION, .symtab 173 */
    0x15a4360,
    /* v403 POPULATE_NOW + ambient range, .symtab 173 */
    0x160721c, 0x16c831c, 0x17d0e40,
    /* v408 budget, .symtab libgtav_173.so v255:
       ped 0x176d918 veh 0x176d8e8 red_ped 0x176d764
       red_veh 0x176d780 */
    0x176d918, 0x176d8e8, 0x176d764, 0x176d780
};
typedef void (*handler_fn)(void *info);
static handler_fn handlers[N_COUNT];
static int handlers_found;
static u64 engine_base;
static char engine_path[512];
static int resolve_tried;      /* frame of last resolve attempt */
static int resolve_done;

struct scr_info {
    void *result;              /* +0x00 */
    u32 arg_count;             /* +0x08 */
    u32 pad0;
    void *args;                /* +0x10 */
    u32 out_count;             /* +0x18 */
    u32 pad1;
    void *out_ptrs;            /* +0x20 */
};
static unsigned char result_buf[32];
static void *out_slots[4];

static int res_i(void) { return *(int *)result_buf; }
static float res_f(void) { return *(float *)result_buf; }

/* v363 anti-FC device lain (user 21 Dec 2026 11:46 WIB:
   fix juga untuk device lain gak force close, cek isinya
   jangan sampai berubah): guards only, no feature/menu/
   content change. PTFX spawn budget per tick so a burst
   (ghost head + skin + blood + NOS + blue spark together)
   cannot stall low-RAM devices; callers retry handle 0
   next tick, same effects staggered over a few ticks. */
static long tick_count;   /* v363 fwd, defined below */
static int ptfx_budget_tick;
static long ptfx_budget_frame = -1;
static int ptfx_over_budget(int idx) {
    if (idx != N_START_PARTICLE_FX_LOOPED_ON_PED_BONE &&
        idx != N_START_PARTICLE_FX_LOOPED_ON_ENTITY &&
        idx != N_START_PARTICLE_FX_LOOPED_ON_ENTITY_BONE &&
        idx != N_START_PARTICLE_FX_NON_LOOPED_ON_PED_BONE &&
        idx != N_START_PARTICLE_FX_NON_LOOPED_AT_COORD)
        return 0;
    if (ptfx_budget_frame != tick_count) {
        ptfx_budget_frame = tick_count;
        ptfx_budget_tick = 0;
    }
    return ++ptfx_budget_tick > 14;
}
static void calln(int idx, int nargs, const u64 *args) {
    for (int i = 0; i < 32; i++) result_buf[i] = 0;
    if (idx < 0 || idx >= N_COUNT || !handlers[idx]) return;
    if (ptfx_over_budget(idx)) return;   /* v363, retry next tick */
    u64 slots[16];
    for (int i = 0; i < 16; i++) slots[i] = (args && i < nargs) ? args[i] : 0;
    struct scr_info info;
    info.result = result_buf;
    info.arg_count = (u32)nargs;
    info.pad0 = 0;
    info.args = slots;
    info.out_count = 0;
    info.pad1 = 0;
    info.out_ptrs = out_slots;
    handlers[idx](&info);
}
/* call with one pointer out-arg registered in ScrInfo as well */
static void calln_out(int idx, int nargs, const u64 *args, void *out_ptr) {
    for (int i = 0; i < 32; i++) result_buf[i] = 0;
    if (idx < 0 || idx >= N_COUNT || !handlers[idx]) return;
    u64 slots[16];
    for (int i = 0; i < 16; i++) slots[i] = (args && i < nargs) ? args[i] : 0;
    out_slots[0] = out_ptr;
    struct scr_info info;
    info.result = result_buf;
    info.arg_count = (u32)nargs;
    info.pad0 = 0;
    info.args = slots;
    info.out_count = 1;
    info.pad1 = 0;
    info.out_ptrs = out_slots;
    handlers[idx](&info);
}
static void calln_outs(int idx, int nargs, const u64 *args,
                       void **outs, int nouts) {
    for (int i = 0; i < 32; i++) result_buf[i] = 0;
    if (idx < 0 || idx >= N_COUNT || !handlers[idx]) return;
    u64 slots[16];
    for (int i = 0; i < 16; i++) slots[i] = (args && i < nargs) ? args[i] : 0;
    for (int i = 0; i < nouts && i < 4; i++) out_slots[i] = outs[i];
    struct scr_info info;
    info.result = result_buf; info.arg_count = (u32)nargs; info.pad0 = 0;
    info.args = slots; info.out_count = (u32)nouts; info.pad1 = 0;
    info.out_ptrs = out_slots;
    handlers[idx](&info);
}
static int c0(int i) { calln(i, 0, 0); return res_i(); }
static int c1(int i, u64 a) { u64 v[1] = {a}; calln(i, 1, v); return res_i(); }
static int c2(int i, u64 a, u64 b) { u64 v[2] = {a, b}; calln(i, 2, v); return res_i(); }
static int c3(int i, u64 a, u64 b, u64 c) { u64 v[3] = {a, b, c}; calln(i, 3, v); return res_i(); }
static int c4(int i, u64 a, u64 b, u64 c, u64 d) { u64 v[4] = {a, b, c, d}; calln(i, 4, v); return res_i(); }
static int c5(int i, u64 a, u64 b, u64 c, u64 d, u64 e) { u64 v[5] = {a, b, c, d, e}; calln(i, 5, v); return res_i(); }
static int c6(int i, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f) {
    u64 v[6] = {a, b, c, d, e, f}; calln(i, 6, v); return res_i();
}
static int c8(int i, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f, u64 g, u64 h) {
    u64 v[8] = {a, b, c, d, e, f, g, h}; calln(i, 8, v); return res_i();
}
static int c9(int i, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f, u64 g, u64 h, u64 k) {
    u64 v[9] = {a, b, c, d, e, f, g, h, k}; calln(i, 9, v); return res_i();
}

/* ---------------- engine + .symtab resolution ---------------- */
static int find_engine_cb(void *info, u64 size, void *data) {
    (void)size;
    const char *want = (const char *)data;
    u64 addr = *(u64 *)info;
    const char *name = *(const char **)((char *)info + 8);
    if (!name || !name[0]) return 0;
    u64 n = strlen(name), w = strlen(want);
    if (n >= w && s_eq(name + n - w, want)) {
        engine_base = addr;
        s_copy(engine_path, sizeof engine_path, name);
        return 1;
    }
    return 0;
}
static u16 rd16(const unsigned char *p) { return (u16)(p[0] | (p[1] << 8)); }
static u32 rd32(const unsigned char *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}
static u64 rd64(const unsigned char *p) {
    return (u64)rd32(p) | ((u64)rd32(p + 4) << 32);
}
static int read_at(void *f, u64 off, void *buf, u64 len) {
    if (fseek(f, (long)off, 0) != 0) return 0;
    return fread(buf, 1, len, f) == len;
}


static void resolve_fallback_offsets(void) {
    /* v363: fallback offsets are verified libgtav_173
       offsets only. On another engine (libgtav.so) they
       would call wrong addresses = force close, so refuse
       and leave the menu inert instead of crashing. */
    int is173 = 0;
    for (const char *q = engine_path; *q; q++)
        if (!strncmp(q, "libgtav_173.so", 14)) { is173 = 1; break; }
    if (!is173) {
        LOGW("fallback refused: engine %s is not libgtav_173", engine_path);
        return;
    }
    const u32 *pro = (const u32 *)(engine_base + 0x1721670UL);
    /* Original prologue, or libskin's hook patch (ldr x16/br x16)
       which libskin only writes after verifying that prologue. */
    int pro_ok = (pro[0] == 0xa9bf4ffe && pro[1] == 0xb000fd08 &&
                  pro[2] == 0xaa0003f3 && pro[3] == 0xf945e908) ||
                 (pro[0] == 0x58000050 && pro[1] == 0xd61f0200);
    if (!pro_ok) {
        LOGW("fallback refused: PLAYER_PED_ID prologue %08x %08x %08x %08x",
             pro[0], pro[1], pro[2], pro[3]);
        return;
    }
    handlers_found = 0;
    for (int k = 0; k < N_COUNT; k++) {
        handlers[k] = (handler_fn)(engine_base + NATIVE_FALLBACK_OFFSETS[k]);
        handlers_found++;
    }
    LOGI("resolved %d/%d natives via verified offsets base=%llx",
         handlers_found, N_COUNT, (unsigned long long)engine_base);
    resolve_done = 1;
}

/* Parse the engine file's .symtab once and cache every handler
   whose symbol contains scrWrapped_<NAME>4Call (STT method). */
static void resolve_handlers(void) {
    engine_base = 0;
    engine_path[0] = 0;
    dl_iterate_phdr(find_engine_cb, (void *)"libgtav_173.so");
    if (!engine_base)
        dl_iterate_phdr(find_engine_cb, (void *)"libgtav.so");
    if (!engine_base || !engine_path[0]) {
        LOGW("engine not found via dl_iterate_phdr");
        return;
    }
    void *f = fopen(engine_path, "rb");
    if (!f) {
        LOGW("cannot open engine file %s, trying verified offsets", engine_path);
        resolve_fallback_offsets();
        return;
    }
    unsigned char eh[64];
    if (!read_at(f, 0, eh, sizeof eh) || eh[0] != 0x7f || eh[1] != 'E' ||
        eh[4] != 2 /* ELFCLASS64 */) {
        LOGW("engine file %s is not ELF64", engine_path);
        fclose(f);
        return;
    }
    u64 shoff = rd64(eh + 0x28);
    u16 shentsize = rd16(eh + 0x3a);
    u16 shnum = rd16(eh + 0x3c);
    if (!shoff || shentsize < 64 || !shnum || shnum > 512) {
        LOGW("engine has no usable section headers shoff=%llx shnum=%u",
             (unsigned long long)shoff, shnum);
        fclose(f);
        return;
    }
    u64 sym_off = 0, sym_size = 0, sym_entsize = 24, str_off = 0, str_size = 0;
    for (int i = 0; i < shnum; i++) {
        unsigned char sh[64];
        if (!read_at(f, shoff + (u64)i * shentsize, sh, sizeof sh)) continue;
        if (rd32(sh + 4) != 2) continue;              /* SHT_SYMTAB */
        u32 link = rd32(sh + 40);
        unsigned char strsh[64];
        if (link >= shnum ||
            !read_at(f, shoff + (u64)link * shentsize, strsh, sizeof strsh))
            continue;
        sym_off = rd64(sh + 24);
        sym_size = rd64(sh + 32);
        sym_entsize = rd64(sh + 56);
        str_off = rd64(strsh + 24);
        str_size = rd64(strsh + 32);
        break;
    }
    if (!sym_off || !sym_size || sym_entsize < 24 || !str_off || !str_size) {
        LOGW("engine .symtab not found");
        fclose(f);
        return;
    }
    /* strtab is a few MB; read symbol names one at a time instead
       of holding the whole table (cheap enough, once). */
    handlers_found = 0;
    u64 count = sym_size / sym_entsize;
    for (u64 i = 0; i < count; i++) {
        unsigned char sym[24];
        if (!read_at(f, sym_off + i * sym_entsize, sym, sizeof sym)) break;
        u32 name_off = rd32(sym);
        u64 value = rd64(sym + 8);
        if (!name_off || !value || value > 0x4000000UL ||
            name_off >= str_size) continue;   /* v363 sanity */
        char name[256];
        if (fseek(f, (long)(str_off + name_off), 0) != 0) continue;
        u64 got = fread(name, 1, sizeof name - 1, f);
        if (!got) continue;
        name[got] = 0;
        /* locate scrWrapped_ ... 4Call and compare the middle */
        const char *p = 0;
        for (const char *q = name; *q; q++)
            if (!strncmp(q, "scrWrapped_", 11)) { p = q + 11; break; }
        if (!p) continue;
        u64 plen = strlen(p);
        if (plen <= 5 || strcmp(p + plen - 5, "4Call")) continue;
        char native_name[128];
        u64 nl = plen - 5;
        if (nl >= sizeof native_name) continue;
        for (u64 j = 0; j < nl; j++) native_name[j] = p[j];
        native_name[nl] = 0;
        for (int k = 0; k < N_COUNT; k++) {
            if (!handlers[k] && s_eq(native_name, NATIVE_NAMES[k])) {
                handlers[k] = (handler_fn)(engine_base + value);
                handlers_found++;
                break;
            }
        }
        if (handlers_found == N_COUNT) break;
    }
    fclose(f);
    LOGI("resolved %d/%d natives from %s base=%llx",
         handlers_found, N_COUNT, engine_path,
         (unsigned long long)engine_base);
    for (int k = 0; k < N_COUNT; k++)
        if (!handlers[k]) LOGW("native missing: %s", NATIVE_NAMES[k]);
    /* v363: core natives are mandatory; without them the
       tick stays inert and resolve retries, the game itself
       keeps running instead of force closing half-blind. */
    resolve_done = handlers[N_PLAYER_PED_ID] &&
                   handlers[N_PLAYER_ID] &&
                   handlers[N_GET_FRAME_COUNT] &&
                   handlers[N_DOES_ENTITY_EXIST] &&
                   handlers[N_GET_ENTITY_COORDS];
    if (!resolve_done)
        LOGW("core natives missing (%d/%d), menu inert, retrying",
             handlers_found, N_COUNT);
}

/* ---------------- menu state ---------------- */
/* Java nav action queue (ring buffer, single producer = Java
   thread, single consumer = menyoo_tick). A bitmask cannot hold
   action > 30 nor repeated taps, so actions queue in order;
   when full the newest action is dropped, never overwritten. */
#define NAV_Q_SIZE 64            /* power of two */
static volatile int nav_q[NAV_Q_SIZE];
static volatile unsigned nav_head;   /* producer index */
static volatile unsigned nav_tail;   /* consumer index */
static int visible_base;         /* first visible row, set by draw_menu */
static int scroll_base;          /* STT option_base: stateful scroll window */
/* submenu stack: parent category + selection to restore on back */
static int stack_cat[4];
static int stack_sel[4];
static int stack_depth;
static volatile int in_tick;     /* reentrancy guard */
static int menu_open;
/* v361 (community report 21 Dec 2026 11:37 WIB: every time
   you press the back menu, the map menu always comes out).
   Cause: pause 199/200 was deliberately NOT in the menu
   disabled-controls table, and back at the root closes the
   menu, so the same back/pause press leaked to the game
   and opened the pause menu on its map tab. Fix: 199/200
   blocked while the menu is open (STT disables them too),
   plus this grace counter keeps 199/200 blocked for 30
   ticks after any back or menu close, and a pause menu
   that still slipped through is closed again. Once the
   grace runs out with the menu closed, pause is normal. */
static int pause_block_ticks;
/* Menu position state (v299): packed cxMilli*1000+topMilli, Java owns
   it and writes it synchronously through the JNI door (never queued);
   draw_menu reads it once per frame. Default 340/60 = old fixed
   L_X 0.34 / L_TOP 0.06. One packed int: no frame can read a new cx
   with an old top. */
static volatile int menu_pos_milli = 340 * 1000 + 60;
static int cur_cat = -1;         /* -1 = main category list */
static int sel;
static int last_frame = -1;
/* tick_count fwd-declared above (v363) */
static char status_line[96];  /* empty = draw localized hint */

static int t_godmode, t_never_wanted, t_fast_run, t_super_jump,
           t_invisible, t_inf_ammo, t_veh_godmode, t_veh_invisible,
           t_veh_autorepair, t_veh_autoflip, t_seatbelt,
           t_race_boost, t_slidy_tyres, t_no_gravity,
           t_hide_hud, t_hide_radar, t_blackout, t_no_peds,
           t_no_traffic, t_speedo, t_motion_blur, t_veh_motion_blur,
           t_turbo, t_xenon, t_hide_hud_radar;
/* v358 seatbelt: ragdoll diblokir hanya selama di kendaraan,
   dipulihkan saat keluar / toggle OFF (alur D4). */
static int seatbelt_blocked_ragdoll;
/* v311 state (D4 parity). Values keep the D4 slider units:
   wind in half units 0..24 (0..12 step 0.5, default 1.0),
   waves in quarters 0..40 (0..10 step 0.25, default 1.0),
   puddles in tenths 0..50 (0..5 step 0.1, default 0),
   weapon damage in tenths 1..1000 (0.1..100 step 0.5),
   slow motion in tenths 1..10 (default 1.0). */
static int weather_idx;              /* 0..12 D4 weather list */
static int cloud_idx;                /* 0..12, 0 = default */
static int t_snow_ground;
static int wind_half = 2;
static int waves_quarter = 4;
static int puddles_tenths;
static int gravity_idx;              /* 0 normal 1 low 2 lower 3 zero */
static int t_emp, t_riot, t_fw_loop, t_met_loop, t_jump_loop;
static int t_radio, t_bigmap, fake_wanted;
static int t_coords, t_fps, cam_mode_idx = 1;
static int t_topdown, topdown_cam, topdown_grace;
static float topdown_h = 34.0f;
static int t_cinematic, t_noshake;
static int t_inf_clip, t_inf_reserve;
static int t_exp_melee, t_exp_ammo, t_fire_ammo;
static int weapon_damage_tenths = 10;
static int t_onehit, t_bullet_time, weapon_tint;
static int t_pause_clock, slowmo_tenths = 10;
/* Menu theme (v311, user request): header/footer + highlight
   colours, header text contrast; toggle ON stays bright green
   60,255,90 in every theme. Persisted in arkael_menyoo.cfg. */
#define THEME_COUNT 8
static int theme_idx;
static int theme_loaded;
/* v313 NOS button: user 22:45 WIB, passenger in someone else's
   taxi must not see the NOS button. Toggle default ON, persisted
   in the same cfg (nosbtn=N). nos_state bits for the Java poll:
   bit0 = toggle enabled, bit1 = player is the driver (seat -1).
   Java shows the button only when both bits are set, and hides
   it fail-closed when the JNI query throws. */
static int t_nos_button = 1;
/* v334 killcam/crashcam selectable in Menyoo Settings
   (user 21 Dec 2026 09:08 WIB), default ON = v333 auto,
   persisted in arkael_menyoo.cfg killcam=/crashcam=. */
static int t_killcam = 1;
static int t_crashcam = 1;
/* v345 blue vehicle sparks toggle (user 21 Dec 2026
   10:20 WIB): blue sparks belong on the VEHICLE, menu in
   Vehicle Options, any car/bike, not only Ghost Rider;
   colour changes automatically by itself. Head flame
   stays without blue. Persisted bluespark= in cfg. */
static int t_blue_spark;
/* v357 Warna Api Ghost Rider, cfg ghostcol= 0..6 */
static int ghost_flame_colour;
static int ghost_colour_dirty;
/* v362 Ukuran Api Ghost Rider (community 21 Dec 2026
   11:42 WIB: effect flame gede banget, minta dihilangkan;
   user promised it in the menu): 0 Mati, 1 Kecil,
   2 Sedang (default, exactly the v361 scale), 3 Besar.
   Persisted ghostsize= in cfg. Mati removes every Ghost
   Rider flame/spark (head, falling sparks, daemon
   exhaust/lava); the skull, chain glow, wall ride and
   proofs stay. */
static int ghost_flame_size = 2;
static int ghost_size_dirty;
static const char *GHOST_SIZE_NAMES[4] = {
    "Mati", "Kecil", "Sedang", "Besar"
};
static const float GHOST_SIZE_SCALE[4] = {
    0.0f, 0.75f, 1.0f, 1.45f   /* v386 Kecil tidak titik lampu */
};
static float ghost_flame_scale(void) {
    int v = ghost_flame_size;
    if (v < 0) v = 0;
    if (v > 3) v = 3;
    return GHOST_SIZE_SCALE[v];
}
/* v359 Efek Skin Otomatis toggle, default ON,
   persisted skineffect= in cfg; v364 effect itself is
   electric zap, see tick_skin_effect. */
static int t_skin_effect = 1;
/* v364 Phantom Blade manual effect (user 21 Dec 2026
   11:53 WIB: bukan warna-warni, sengatan listrik khusus
   Phantom Blade, ganti manual warnanya, banyak fitur
   efek dan warna). Colour/mode picked by hand in the
   menu, persisted phantomcol=/phantommode= in cfg.
   Modes: 0 Sengatan (body+hands), 1 Tangan Saja,
   2 Badan Saja, 3 Ledakan Sengatan (big + falling),
   4 Mati. Default Biru (cyan electric, like the
   screenshot) + Sengatan. */
static int phantom_colour;
static int phantom_mode;
static int phantom_dirty;
/* v366 efek otomatis jangan seperti lampu (user 21 Dec
   2026 12:12 WIB video Phantom ungu kedap-kedip: sudah
   bagus efeknya, efek otomatis jangan seperti lampu,
   efek banyak bisa ganti efek apapun, jangan cuma
   lampu kedap kedip aneh nyalanya; 12:13 WIB efek
   asap percikan api tambahin). Jenis efek dipilih
   manual di menu (Jenis Efek Otomatis), berlaku untuk
   Phantom Blade, baju Ghost Rider, dan tangan skin
   normal pas mukul. Default Campuran: sengatan +
   percikan api + asap + api kecil bergantian per slot,
   nyala alami. Glow titik kedap-kedip dihapus.
   Persisted autofx= in cfg. */
static int auto_fx_type = 4;   /* 4 = Campuran */
static int auto_fx_dirty_ghost;
static int auto_fx_dirty_skin;
static const char *AUTO_FX_NAMES[5] = {
    "Sengatan", "Percikan Api", "Asap", "Api Kecil",
    "Campuran"
};
/* effect kind for one slot: 0 elec, 1 cinder sparks,
   2 smoke, 3 small torch fire */
static int auto_fx_kind(int slot) {
    if (auto_fx_type >= 0 && auto_fx_type <= 3)
        return auto_fx_type;
    /* v367 Campuran TANPA flame/api kecil (user 12:21
       WIB: benerin efek percikannya jangan flame gitu
       untuk yang otomatis Campuran): sengatan listrik,
       percikan, asap, percikan, sengatan saja. Api
       Kecil hanya bila dipilih manual jenis 3. */
    static const int mix[5] = { 0, 1, 2, 1, 0 };
    int i = slot % 5;
    return mix[i < 0 ? i + 5 : i];
}
static const char *auto_fx_name(int slot) {
    static const char *names[4] = {
        "ent_dst_elec_fire_sp", "ent_amb_fbi_cinder",
        "ent_amb_fbi_smoulder_sm", "ent_amb_torch_fire"
    };
    return names[auto_fx_kind(slot)];
}
static float auto_fx_alpha(int slot) {
    int k = auto_fx_kind(slot);
    return k == 2 ? 0.42f : 0.92f;   /* smoke stays soft */
}
static float auto_fx_scale_mul(int slot) {
    static const float mul[4] = { 1.0f, 1.15f, 1.5f, 0.55f };
    return mul[auto_fx_kind(slot)];
}
static const char *PHANTOM_COL_NAMES[7] = {
    "Biru", "Ungu", "Merah", "Hijau", "Emas", "Pink",
    "Putih"
};
static const float PHANTOM_COL_PAL[7][3] = {
    {0.15f,0.75f,1.00f},{0.62f,0.25f,1.00f},
    {1.00f,0.15f,0.12f},{0.20f,1.00f,0.45f},
    {1.00f,0.82f,0.25f},{1.00f,0.35f,0.75f},
    {0.95f,0.98f,1.00f}
};
static const char *PHANTOM_MODE_NAMES[5] = {
    "Sengatan", "Tangan Saja", "Badan Saja",
    "Ledakan Sengatan", "Mati"
};
/* v360 (user 21 Dec 2026 11:34 WIB): Jadi Supir Taksi,
   Jadi Polisi, Efek Darah Muncrat (default ON). */
static int t_taxi, t_police, t_blood = 1;
static const char *GHOST_COL_NAMES[7] = {
    "Oranye", "Biru", "Ungu", "Hijau", "Merah", "Pink", "Emas"
};
/* palette RGB; index 0 = original orange gradient per slot */
/* v386 palet murni: warna menu = warna api persis,
   bukan kuning lampu (Merah hijau/biru hampir 0) */
static const float GHOST_COL_PAL[7][3] = {
    {1.0f,0.45f,0.05f},{0.05f,0.35f,1.0f},{0.55f,0.10f,1.0f},
    {0.05f,1.0f,0.25f},{1.0f,0.02f,0.01f},{1.0f,0.15f,0.65f},
    {1.0f,0.72f,0.05f}
};
/* v394 Warna NOS di Opsi Kendaraan (user 21 Dec 2026
   17:09 WIB: tambahin di menu kendaraan Menyoo ganti
   warna NOS campuran dan bebas warnanya). Preset 0 =
   campuran v393 persis (inti oranye, tengah pink, ekor
   ungu) jadi default tidak berubah. Preset campuran
   lain + warna tunggal bebas dipilih tap / kiri-kanan
   di menu, tersimpan noscol= di cfg. Lapisan palet:
   [0]=ekor asap, [1]=awan tengah, [2]=inti api. */
#define NOS_COL_COUNT 16
static int nos_colour;
/* v395 fix warna NOS tidak berubah (video user 21 Dec
   2026 17:16 WIB: menu Warna NOS diganti Biru/Cyan/
   Ungu/Pink/Merah/Oranye/Hijau/Emas, api knalpot tetap
   oranye kuning). Penyebab sama pola v386 api kepala:
   v394 hanya men-tint handle lama tiap tick, handle
   torch yang sudah lahir kuning bawaan tidak berubah
   warnanya, dan lapisan awan smoulder yang ditint
   memang terbukti hampir tidak terlihat (v388/v391).
   Fix: ganti warna di menu = restart semua handle NOS,
   lahir langsung dengan warna preset (diterapkan saat
   spawn, bukan sesudahnya), plus awan warna tengah/
   ekor diperbesar+didekatkan supaya warna preset yang
   terlihat, bukan kuning torch saja. */
static int nos_colour_dirty;
static int nos_colour_applied = -1;
static const char *NOS_COL_NAMES[NOS_COL_COUNT] = {
    "Campuran Oranye Pink Ungu",
    "Campuran Biru Cyan Ungu",
    "Campuran Merah Pink Oranye",
    "Campuran Hijau Cyan Biru",
    "Campuran Emas Oranye Merah",
    "Campuran Ungu Pink Biru",
    "Campuran Pelangi",
    "Biru", "Cyan", "Ungu", "Pink", "Merah",
    "Oranye", "Hijau", "Emas", "Putih"
};
static const float NOS_COL_PAL[NOS_COL_COUNT][3][3] = {
    {{0.60f,0.20f,1.00f},{1.00f,0.25f,0.75f},{1.00f,0.45f,0.05f}},
    {{0.55f,0.10f,1.00f},{0.10f,0.85f,1.00f},{0.05f,0.35f,1.00f}},
    {{1.00f,0.45f,0.05f},{1.00f,0.25f,0.75f},{1.00f,0.08f,0.08f}},
    {{0.05f,0.35f,1.00f},{0.10f,0.85f,1.00f},{0.10f,1.00f,0.40f}},
    {{1.00f,0.08f,0.08f},{1.00f,0.45f,0.05f},{1.00f,0.78f,0.10f}},
    {{0.05f,0.35f,1.00f},{1.00f,0.25f,0.75f},{0.60f,0.20f,1.00f}},
    {{0.60f,0.20f,1.00f},{0.10f,1.00f,0.40f},{1.00f,0.85f,0.10f}},
    {{0.05f,0.25f,1.00f},{0.10f,0.45f,1.00f},{0.20f,0.65f,1.00f}},
    {{0.05f,0.70f,1.00f},{0.10f,0.85f,1.00f},{0.35f,0.95f,1.00f}},
    {{0.45f,0.10f,1.00f},{0.60f,0.20f,1.00f},{0.75f,0.40f,1.00f}},
    {{1.00f,0.20f,0.65f},{1.00f,0.30f,0.80f},{1.00f,0.50f,0.90f}},
    {{1.00f,0.05f,0.05f},{1.00f,0.15f,0.10f},{1.00f,0.30f,0.15f}},
    {{1.00f,0.35f,0.05f},{1.00f,0.45f,0.05f},{1.00f,0.60f,0.15f}},
    {{0.05f,0.85f,0.30f},{0.10f,1.00f,0.40f},{0.40f,1.00f,0.55f}},
    {{1.00f,0.65f,0.05f},{1.00f,0.78f,0.10f},{1.00f,0.88f,0.30f}},
    {{0.85f,0.90f,1.00f},{0.92f,0.96f,1.00f},{1.00f,1.00f,1.00f}}
};
static int blue_spark_fx[4];
static int blue_spark_veh;
static int blue_spark_colour;
static void blue_spark_stop(void);
static volatile int nos_state = 1;   /* enabled, not driver yet */
/* v343: Java NOS button press/release (nativeMenyooNav
   action 60/61 from onNosTouch) so the native tick can
   light the small rainbow exhaust flame while held. */
static volatile int nos_pressed;
/* v315 bodyguards (old Squad Manager flow, own code): player
   group holds leader + 7 members, so BG_MAX is the safe cap.
   Modes: 0 none, 1 follow, 2 enter vehicle, 3 seated,
   4 leave vehicle, 5 combat. */
#define BG_MAX 7
enum { BG_NONE, BG_FOLLOW, BG_ENTER, BG_SEATED, BG_LEAVE,
       BG_COMBAT };
static int bg_ids[BG_MAX];
static int bg_mode[BG_MAX];
static int bg_cooldown[BG_MAX];
static int bg_target;
static int t_bg_god;
static int bg_weapon_idx;
static u32 bg_rel_hash;
static const char *BG_WEAPONS[] = {
    "WEAPON_CARBINERIFLE", "WEAPON_SMG", "WEAPON_ASSAULTRIFLE",
    "WEAPON_PUMPSHOTGUN", "WEAPON_COMBATPISTOL"
};
static const char *BG_WEAPON_NAMES[] = {
    "Carbine Rifle", "SMG", "Assault Rifle", "Pump Shotgun",
    "Combat Pistol"
};
#define BG_WEAPON_COUNT \
    (int)(sizeof BG_WEAPONS / sizeof BG_WEAPONS[0])
/* formation offsets behind the player, per slot (pure) */
static const float BG_FORM_X[BG_MAX] = {
    -1.5f, 1.5f, -2.5f, 2.5f, 0.0f, -3.5f, 3.5f
};
static const float BG_FORM_Y[BG_MAX] = {
    -2.0f, -2.0f, -3.5f, -3.5f, -4.5f, -5.0f, -5.0f
};
static int bg_count_active(void) {
    int n = 0;
    for (int i = 0; i < BG_MAX; i++) if (bg_ids[i]) n++;
    return n;
}
static int bg_free_slot(void) {
    for (int i = 0; i < BG_MAX; i++) if (!bg_ids[i]) return i;
    return -1;
}
static int bg_is_bodyguard(int id) {
    if (!id) return 0;
    for (int i = 0; i < BG_MAX; i++) if (bg_ids[i] == id) return 1;
    return 0;
}
/* passenger seat for a slot: 0 = front passenger, then rear
   seats; -2 = does not fit this vehicle (pure, host-tested) */
static int bg_seat_for_slot(int slot, int max_passengers) {
    if (slot < 0 || max_passengers <= 0) return -2;
    return slot < max_passengers ? slot : -2;
}
struct theme_def { int hr, hg, hb, lr, lg, lb, tr, tg, tb; };
static const struct theme_def THEMES[THEME_COUNT] = {
    {42,166,185, 255,62,0,    255,255,255},  /* Teal STT default */
    {124,58,237, 168,85,247,  255,255,255},  /* Ungu Arkael */
    {200,30,40,  255,80,80,   255,255,255},  /* Merah */
    {30,100,220, 80,160,255,  255,255,255},  /* Biru */
    {20,150,70,  16,110,55,   255,255,255},  /* Hijau */
    {230,120,20, 255,160,40,  255,255,255},  /* Oranye */
    {230,80,160, 255,120,190, 255,255,255},  /* Pink */
    {20,20,20,   70,70,70,    255,255,255}   /* Hitam */
};
static const char *THEME_NAMES[LANG_COUNT][THEME_COUNT] = {
    {"Teal STT","Purple Arkael","Red","Blue","Green","Orange","Pink","Black"},
    {"Teal STT","Ungu Arkael","Merah","Biru","Hijau","Oranye","Pink","Hitam"},
    {"Teal STT","Ungu Arkael","Merah","Biru","Hijau","Oren","Pink","Hitam"},
    {"Teal STT","Lila Arkael","Pula","Asul","Berde","Kahel","Rosas","Itim"},
    {"Teal STT","Morado Arkael","Rojo","Azul","Verde","Naranja","Rosa","Negro"},
    {"Teal STT","Roxo Arkael","Vermelho","Azul","Verde","Laranja","Rosa","Preto"},
    {"Teal STT","Violet Arkael","Rouge","Bleu","Vert","Orange","Rose","Noir"},
    {"Teal STT","Lila Arkael","Rot","Blau","Gruen","Orange","Pink","Schwarz"},
    {"Teal STT","Viola Arkael","Rosso","Blu","Verde","Arancione","Rosa","Nero"},
    {"Teal STT","Paars Arkael","Rood","Blauw","Groen","Oranje","Roze","Zwart"},
    {"Teal STT","Fiolet Arkael","Czerwony","Niebieski","Zielony","Pomaranczowy","Rozowy","Czarny"},
    {"Teal STT","Mor Arkael","Kirmizi","Mavi","Yesil","Turuncu","Pembe","Siyah"},
    {"Teal STT","Tim Arkael","Do","Xanh duong","Xanh la","Cam","Hong","Den"}
};
static int clamp_theme(int v) {
    if (v < 0) return 0;
    if (v >= THEME_COUNT) return THEME_COUNT - 1;
    return v;
}
static int clamp_range(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static int cycle_wrap(int v, int count) {
    v %= count;
    return v < 0 ? v + count : v;
}
/* Density values in tenths (10 = 1.0x), hard cap 50 = 5.0x
   (STT/SANBOX reference; old Arkael slider allowed 30x and
   crashed at 6.7x on the user phone). No Peds / No Traffic
   toggles override these to 0. Launcher Settings % is the
   engine popDensity base at PLAY; these are live native
   multipliers on top, Reset All returns them to 100% (1.0x).
   Displayed as percent like the old app (100% = 1.0x).
   v403: tersimpan densped/densveh/denstrf= di cfg seperti
   prefs APK lama, jadi definisi di atas theme_save. */
#define DENSITY_MAX_TENTHS 50
static int dens_ped_tenths = 10;
static int dens_veh_tenths = 10;
static int dens_trf_tenths = 10;
/* theme persist: menyooStuff/arkael_menyoo.cfg (same folder
   pattern as the save-log), fallback game root. theme=N */
static void theme_save(void) {
    char cwd[512];
    const char *root = getcwd(cwd, sizeof cwd);
    if (!root) root = ".";
    char path[768];
    snprintf(path, sizeof path, "%s/menyooStuff/arkael_menyoo.cfg", root);
    void *f = fopen(path, "w");
    if (!f) {
        snprintf(path, sizeof path, "%s/arkael_menyoo.cfg", root);
        f = fopen(path, "w");
    }
    if (!f) { LOGW("theme save failed under %s", root); return; }
    fprintf(f, "theme=%d\nnosbtn=%d\nkillcam=%d\ncrashcam=%d\nbluespark=%d\nghostcol=%d\nskineffect=%d\nghostsize=%d\nphantomcol=%d\nphantommode=%d\nautofx=%d\nblood=%d\nnoscol=%d\ndensped=%d\ndensveh=%d\ndenstrf=%d\n",
            theme_idx, t_nos_button ? 1 : 0,
            t_killcam ? 1 : 0, t_crashcam ? 1 : 0,
            t_blue_spark ? 1 : 0,
            ghost_flame_colour, t_skin_effect ? 1 : 0,
            ghost_flame_size, phantom_colour,
            phantom_mode, auto_fx_type, t_blood ? 1 : 0,
            nos_colour, dens_ped_tenths, dens_veh_tenths,
            dens_trf_tenths);
    fclose(f);
    LOGI("theme saved %d -> %s", theme_idx, path);
}
static int theme_parse(const char *line) {
    const char *p = line;
    while (*p && !(p[0] == 't' && p[1] == 'h' && p[2] == 'e' &&
                   p[3] == 'm' && p[4] == 'e' && p[5] == '='))
        p++;
    if (!*p) return -1;
    p += 6;
    int neg = 0;
    if (*p == '-') { neg = 1; p++; }
    if (*p < '0' || *p > '9') return -1;
    int v = 0;
    while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
    return clamp_theme(neg ? -v : v);
}
static void theme_load_once(void) {
    if (theme_loaded) return;
    theme_loaded = 1;
    char cwd[512];
    const char *root = getcwd(cwd, sizeof cwd);
    if (!root) root = ".";
    const char *rel[] = {"menyooStuff/arkael_menyoo.cfg",
                         "arkael_menyoo.cfg"};
    for (int i = 0; i < 2; i++) {
        char path[768];
        snprintf(path, sizeof path, "%s/%s", root, rel[i]);
        void *f = fopen(path, "r");
        if (!f) continue;
        char line[128];
        while (fgets(line, sizeof line, f)) {
            int v = theme_parse(line);
            if (v >= 0) theme_idx = v;
            const char *p = line;
            while (*p && !(p[0] == 'n' && p[1] == 'o' && p[2] == 's' &&
                           p[3] == 'b' && p[4] == 't' && p[5] == 'n' &&
                           p[6] == '='))
                p++;
            if (*p && (p[7] == '0' || p[7] == '1'))
                t_nos_button = p[7] - '0';
            p = line;
            while (*p && !(p[0] == 'k' && p[1] == 'i' && p[2] == 'l' &&
                           p[3] == 'l' && p[4] == 'c' && p[5] == 'a' &&
                           p[6] == 'm' && p[7] == '='))
                p++;
            if (*p && (p[8] == '0' || p[8] == '1'))
                t_killcam = p[8] - '0';
            p = line;
            while (*p && !(p[0] == 'c' && p[1] == 'r' && p[2] == 'a' &&
                           p[3] == 's' && p[4] == 'h' && p[5] == 'c' &&
                           p[6] == 'a' && p[7] == 'm' && p[8] == '='))
                p++;
            if (*p && (p[9] == '0' || p[9] == '1'))
                t_crashcam = p[9] - '0';
            p = line;
            while (*p && !(p[0] == 'b' && p[1] == 'l' && p[2] == 'u' &&
                           p[3] == 'e' && p[4] == 's' && p[5] == 'p' &&
                           p[6] == 'a' && p[7] == 'r' && p[8] == 'k' &&
                           p[9] == '='))
                p++;
            if (*p && (p[10] == '0' || p[10] == '1'))
                t_blue_spark = p[10] - '0';
            p = line;
            while (*p && !(p[0] == 'g' && p[1] == 'h' && p[2] == 'o' &&
                           p[3] == 's' && p[4] == 't' && p[5] == 'c' &&
                           p[6] == 'o' && p[7] == 'l' && p[8] == '='))
                p++;
            if (*p && p[9] >= '0' && p[9] <= '6')
                ghost_flame_colour = p[9] - '0';
            p = line;
            while (*p && !(p[0] == 's' && p[1] == 'k' &&
                           p[2] == 'i' && p[3] == 'n' &&
                           p[4] == 'e' && p[5] == 'f' &&
                           p[6] == 'f' && p[7] == 'e' &&
                           p[8] == 'c' && p[9] == 't' &&
                           p[10] == '='))
                p++;
            if (*p && (p[11] == '0' || p[11] == '1'))
                t_skin_effect = p[11] - '0';
            p = line;
            while (*p && !(p[0] == 'g' && p[1] == 'h' &&
                           p[2] == 'o' && p[3] == 's' &&
                           p[4] == 't' && p[5] == 's' &&
                           p[6] == 'i' && p[7] == 'z' &&
                           p[8] == 'e' && p[9] == '='))
                p++;
            if (*p && p[10] >= '0' && p[10] <= '3')
                ghost_flame_size = p[10] - '0';
            p = line;
            while (*p && !(p[0] == 'p' && p[1] == 'h' &&
                           p[2] == 'a' && p[3] == 'n' &&
                           p[4] == 't' && p[5] == 'o' &&
                           p[6] == 'm' && p[7] == 'c' &&
                           p[8] == 'o' && p[9] == 'l' &&
                           p[10] == '='))
                p++;
            if (*p && p[11] >= '0' && p[11] <= '6')
                phantom_colour = p[11] - '0';
            p = line;
            while (*p && !(p[0] == 'p' && p[1] == 'h' &&
                           p[2] == 'a' && p[3] == 'n' &&
                           p[4] == 't' && p[5] == 'o' &&
                           p[6] == 'm' && p[7] == 'm' &&
                           p[8] == 'o' && p[9] == 'd' &&
                           p[10] == 'e' && p[11] == '='))
                p++;
            if (*p && p[12] >= '0' && p[12] <= '4')
                phantom_mode = p[12] - '0';
            p = line;
            while (*p && !(p[0] == 'a' && p[1] == 'u' &&
                           p[2] == 't' && p[3] == 'o' &&
                           p[4] == 'f' && p[5] == 'x' &&
                           p[6] == '='))
                p++;
            if (*p && p[7] >= '0' && p[7] <= '4')
                auto_fx_type = p[7] - '0';
            /* v370 blood= tersimpan; cfg lama tanpa key
               ini tetap default ON (t_blood = 1). */
            p = line;
            while (*p && !(p[0] == 'b' && p[1] == 'l' &&
                           p[2] == 'o' && p[3] == 'o' &&
                           p[4] == 'd' && p[5] == '='))
                p++;
            if (*p && (p[6] == '0' || p[6] == '1'))
                t_blood = p[6] - '0';
            /* v394 noscol=0..15; cfg lama tanpa key ini
               tetap default campuran v393 (0). */
            p = line;
            while (*p && !(p[0] == 'n' && p[1] == 'o' &&
                           p[2] == 's' && p[3] == 'c' &&
                           p[4] == 'o' && p[5] == 'l' &&
                           p[6] == '='))
                p++;
            if (*p && p[7] >= '0' && p[7] <= '9') {
                int nv = p[7] - '0';
                if (p[8] >= '0' && p[8] <= '9')
                    nv = nv * 10 + (p[8] - '0');
                if (nv >= 0 && nv < NOS_COL_COUNT)
                    nos_colour = nv;
            }
            /* v403 densped/densveh/denstrf=0..50; cfg lama
               tanpa key ini tetap default 100% (10). */
            {
                static const char *dkeys[3] = {
                    "densped=", "densveh=", "denstrf=" };
                int *dslots[3] = { &dens_ped_tenths,
                    &dens_veh_tenths, &dens_trf_tenths };
                for (int di = 0; di < 3; di++) {
                    const char *k = dkeys[di];
                    int klen = 8;
                    p = line;
                    while (*p) {
                        int m = 0;
                        while (m < klen && p[m] == k[m]) m++;
                        if (m == klen) break;
                        p++;
                    }
                    if (*p && p[klen] >= '0' &&
                        p[klen] <= '9') {
                        int dv = 0;
                        const char *q = p + klen;
                        while (*q >= '0' && *q <= '9')
                            dv = dv * 10 + (*q++ - '0');
                        if (dv < 0) dv = 0;
                        if (dv > DENSITY_MAX_TENTHS)
                            dv = DENSITY_MAX_TENTHS;
                        *dslots[di] = dv;
                    }
                }
            }
        }
        LOGI("cfg loaded theme=%d nosbtn=%d killcam=%d crashcam=%d from %s",
             theme_idx, t_nos_button, t_killcam, t_crashcam, path);
        fclose(f);
        return;
    }
}
static int spawn_npc_count = 10;   /* left/right 1..50 */
static int spawn_veh_count = 6;    /* left/right 1..30 */
static int pend_spawn_npc_left;    /* staged random NPC queue */
static int pend_spawn_veh_left;    /* staged random vehicle queue */
static int pend_spawn_veh_done;    /* spawned so far this batch */
static int pend_spawn_npc_done;
static unsigned spawn_rng = 0x9e3779b9u;
static int personal_veh;
/* Last vehicle Vehicle Invisibility actually hid (v299). Turning the
   toggle OFF (even on foot), leaving the vehicle, or Reset All must
   restore THIS vehicle; the old code only restored the vehicle the
   player was sitting in at toggle-off time, so a vehicle hidden and
   then exited stayed invisible. */
static int last_hidden_veh;
static int last_motion_veh;      /* vehicle motion blur applied to (v308) */
/* v346 invisibility ("mode hantu") desync fix. Before: OFF
   restored visibility only once, on the ped handle current
   at toggle-off time, and apply_toggles only ever HID the
   ped while ON -- it never showed it while OFF. The toggle
   also survived skin change / back-to-original / death, so
   apply_toggles hid the NEW ped every tick and the person
   stayed invisible in Ghost Rider mode and non-Ghost mode
   alike (user 21 Dec 2026 10:23 WIB). Track the ped we hid
   like last_hidden_veh, enforce visible while OFF, and
   clear both invisibility toggles on skin/original/death/
   respawn so nothing is left invisible. */
static int last_hidden_ped;
static int last_seen_ped;        /* respawn / model-change detect */
static int cur_vehicle(int ped);
static void restore_hidden_vehicle(void);
static void clear_invisibility(int ped);

/* Root = STT Menyoo screenshot order, 16 rows (user screenshot
   20 Dec 2026, footer 1/16): Player, Vehicle, Add-on Cars,
   Weapon, Teleport, Weather, Time, Misc, Fuel, Speedometer &
   Personal Vehicle, Graphics, Benny's Motor Works, Settings,
   Bodyguards / Ped Options, Animations, Save log now (action).
   Add-on Peds lives under Player Options (STT flow), id 102.
   Header titles lowercase like STT; root title "Menyoo". */
enum {
    CAT_PLAYER = 0, CAT_VEHICLE, CAT_ADDON_CARS, CAT_WEAPON,
    CAT_TELEPORT, CAT_WEATHER, CAT_TIME, CAT_MISC, CAT_FUEL,
    CAT_SPEEDO, CAT_GRAPHICS, CAT_BENNY, CAT_SETTINGS,
    CAT_BODYGUARDS, CAT_ANIMATIONS, CAT_SAVE_LOG,
    CAT_VEH_SPAWNER = 100, CAT_ADDON_VEHS = 101, CAT_ADDON_PEDS = 102,
    CAT_WEAPON_SELECT = 103, CAT_ORIGINAL = 104,
    CAT_WARDROBE = 105, CAT_WARD_COMP = 106, CAT_WARD_PROP = 107,
    CAT_VCAT_CAR = 108, CAT_VCAT_BIKE = 109,
    CAT_VCAT_PLANE = 110, CAT_VCAT_BOAT = 111
};
#define CAT_COUNT 16
static const int CAT_NAME_IDS[CAT_COUNT] = {
    S_CAT_PLAYER, S_CAT_VEHICLE, S_CAT_ADDON_CARS, S_CAT_WEAPON,
    S_CAT_TELEPORT, S_CAT_WEATHER, S_CAT_TIME, S_CAT_MISC, S_CAT_FUEL,
    S_CAT_SPEEDO, S_CAT_GRAPHICS, S_CAT_BENNY, S_CAT_SETTINGS,
    S_CAT_BODYGUARDS, S_CAT_ANIM, S_CAT_SAVELOG
};
static const char *cat_title(int cat) {
    /* English keeps the lowercase STT header look; other languages
       use their root label as the header title. */
    if (ensure_lang() != 0) {
        if (cat >= 0 && cat < CAT_COUNT) return L(CAT_NAME_IDS[cat]);
        if (cat == CAT_ADDON_PEDS) return L(S_ADDON_PEDS);
        if (cat == CAT_VEH_SPAWNER) return L(S_VEH_SPAWNER);
        if (cat == CAT_ADDON_VEHS) return L(S_ADDON_VEHS);
        if (cat == CAT_WEAPON_SELECT) return L(S_W_SELECT);
        if (cat == CAT_ORIGINAL) return L(S_P_ORIGINAL);
        if (cat == CAT_WARDROBE) return L(S_P_WARDROBE);
        if (cat == CAT_WARD_COMP) return L(S_WD_COMPONENTS);
        if (cat == CAT_WARD_PROP) return L(S_WD_PROPS);
        if (cat >= CAT_VCAT_CAR && cat <= CAT_VCAT_BOAT)
            return L(S_VCAT_CAR + cat - CAT_VCAT_CAR);
        return "Arkael Trainer";
    }
    switch (cat) {
    case CAT_PLAYER: return "player options";
    case CAT_VEHICLE: return "vehicle options";
    case CAT_ADDON_CARS: return "add-on cars";
    case CAT_WEAPON: return "weapon options";
    case CAT_TELEPORT: return "teleport options";
    case CAT_WEATHER: return "weather options";
    case CAT_TIME: return "time options";
    case CAT_MISC: return "misc options";
    case CAT_FUEL: return "fuel";
    case CAT_SPEEDO: return "speedometer & personal vehicle";
    case CAT_GRAPHICS: return "graphics";
    case CAT_BENNY: return "benny's motor works";
    case CAT_SETTINGS: return "settings";
    case CAT_BODYGUARDS: return "bodyguards / ped options";
    case CAT_ANIMATIONS: return "animations";
    case CAT_ADDON_PEDS: return "add-on peds";
    case CAT_VEH_SPAWNER: return "vehicle spawner";
    case CAT_ADDON_VEHS: return "add-on vehicles";
    case CAT_WEAPON_SELECT: return "select weapon";
    case CAT_ORIGINAL: return "original character";
    case CAT_WARDROBE: return "wardrobe";
    case CAT_WARD_COMP: return "components";
    case CAT_WARD_PROP: return "props";
    case CAT_VCAT_CAR: return "cars";
    case CAT_VCAT_BIKE: return "motorcycles";
    case CAT_VCAT_PLANE: return "planes";
    case CAT_VCAT_BOAT: return "boats";
    }
    return "Arkael Trainer";
}

static const char *WEAPONS[] = {
    "WEAPON_PISTOL", "WEAPON_COMBATPISTOL", "WEAPON_APPISTOL",
    "WEAPON_PISTOL50", "WEAPON_MICROSMG", "WEAPON_SMG",
    "WEAPON_ASSAULTSMG", "WEAPON_ASSAULTRIFLE", "WEAPON_CARBINERIFLE",
    "WEAPON_ADVANCEDRIFLE", "WEAPON_SPECIALCARBINE", "WEAPON_BULLPUPRIFLE",
    "WEAPON_PUMPSHOTGUN", "WEAPON_SAWNOFFSHOTGUN", "WEAPON_ASSAULTSHOTGUN",
    "WEAPON_BULLPUPSHOTGUN", "WEAPON_SNIPERRIFLE", "WEAPON_HEAVYSNIPER",
    "WEAPON_GRENADELAUNCHER", "WEAPON_RPG", "WEAPON_MINIGUN",
    "WEAPON_GRENADE", "WEAPON_STICKYBOMB", "WEAPON_MOLOTOV",
    "WEAPON_KNIFE", "WEAPON_BAT", "WEAPON_CROWBAR", "WEAPON_HAMMER",
    "WEAPON_GOLFCLUB", "WEAPON_NIGHTSTICK", "WEAPON_FIREEXTINGUISHER",
    "WEAPON_PETROLCAN", "WEAPON_FLARE", "WEAPON_MG", "WEAPON_COMBATMG",
    "WEAPON_GUSENBERG", "WEAPON_MARKSMANRIFLE", "WEAPON_HEAVYSHOTGUN",
    "WEAPON_PROXMINE", "WEAPON_SNOWBALL", "WEAPON_HOMINGLAUNCHER",
    "WEAPON_COMPACTRIFLE", "WEAPON_DBSHOTGUN", "WEAPON_MACHINEPISTOL",
    "WEAPON_REVOLVER", "WEAPON_SWITCHBLADE", "WEAPON_AUTOSHOTGUN",
    "WEAPON_BATTLEAXE", "WEAPON_COMPACTLAUNCHER", "WEAPON_PIPEBOMB",
    "WEAPON_POOLCUE", "WEAPON_WRENCH", "WEAPON_FLASHLIGHT",
    "WEAPON_MACHETE", "WEAPON_RAILGUN", "WEAPON_FLAREGUN"
};
#define WEAPON_COUNT (int)(sizeof WEAPONS / sizeof WEAPONS[0])

/* v323: spawner categories like D4 (Motorcycles/Planes/Boats
   separate), short stock lists, all base-game 1.73 models.
   Add-on Vehicles stays first row. */
static const char *CAR_MODELS[] = {
    "adder", "t20", "zentorno", "osiris", "kuruma2", "sultan",
    "buffalo2", "comet2", "elegy2", "futo", "insurgent2", "rhino"
};
static const char *BIKE_MODELS[] = {
    "daemon", "bati", "sanchez", "akuma", "hakuchou", "lectro",
    "faggio", "pcj", "nemesis", "double", "enduro"
};
static const char *PLANE_MODELS[] = {
    "hydra", "buzzard", "luxor", "shamal", "duster", "cuban800",
    "velum", "frogger", "maverick", "annihilator"
};
static const char *BOAT_MODELS[] = {
    "dinghy", "jetmax", "marquis", "seashark", "speeder",
    "suntrap", "tropic", "tug", "predator", "squalo"
};
static const char *const *VCAT_MODELS[4] = {
    CAR_MODELS, BIKE_MODELS, PLANE_MODELS, BOAT_MODELS
};
/* v324 explicit spawner row map (user: Motor became planes):
   row 0 Add-on, 1 Mobil/Cars, 2 Motor/Motorcycles,
   3 Pesawat/Planes, 4 Perahu/Boats. Label, submenu and model
   list all derive from this one table, no bare arithmetic. */
static const int VCAT_BY_ROW[5] = {
    CAT_ADDON_VEHS, CAT_VCAT_CAR, CAT_VCAT_BIKE,
    CAT_VCAT_PLANE, CAT_VCAT_BOAT
};
static const int VCAT_COUNTS[4] = {
    (int)(sizeof CAR_MODELS / sizeof CAR_MODELS[0]),
    (int)(sizeof BIKE_MODELS / sizeof BIKE_MODELS[0]),
    (int)(sizeof PLANE_MODELS / sizeof PLANE_MODELS[0]),
    (int)(sizeof BOAT_MODELS / sizeof BOAT_MODELS[0])
};

static const char *PED_MODELS[] = {
    "a_m_y_business_01", "a_f_y_business_01", "a_m_m_business_01",
    "a_m_y_hipster_01", "a_f_y_hipster_01", "s_m_y_cop_01",
    "s_m_y_swat_01", "s_m_y_marine_01", "u_m_y_zombie_01",
    "a_m_y_beach_01", "a_f_y_beach_01", "g_m_y_ballasout_01"
};
#define PED_COUNT (int)(sizeof PED_MODELS / sizeof PED_MODELS[0])

struct teleport_spot { const char *name; float x, y, z; };
static const struct teleport_spot TELEPORTS[] = {
    {"Mount Chiliad", -499.0f, 5593.0f, 793.0f},
    {"Los Santos Airport", -1037.0f, -2737.0f, 20.0f},
    {"Maze Bank Roof", -75.0f, -818.0f, 326.0f},
    {"Sandy Shores", 1847.0f, 3672.0f, 33.0f},
    {"Paleto Bay", -448.0f, 6019.0f, 32.0f},
    {"Vespucci Beach", -1200.0f, -1500.0f, 5.0f},
    {"Vinewood Sign", 711.0f, 1198.0f, 326.0f},
    {"Fort Zancudo", -2345.0f, 3250.0f, 32.0f}
};
#define TELEPORT_COUNT (int)(sizeof TELEPORTS / sizeof TELEPORTS[0])

/* add-on peds + vehicles: menyooStuff/addon_meta.txt (STT flow,
   v|model|pack|installTime / p|model|pack|installTime) merged
   with custom_vehicles.txt, the registry Arkael pack import
   writes (Name:model lines). Before v307 the pack import never
   wrote v| lines, so Add-on Cars/Vehicles was empty even with
   vehicles registered; merging both registries fixes existing
   installs without re-import. */
#define MAX_ADDON_PEDS 256
#define MAX_ADDON_VEHS 512
static char addon_peds[MAX_ADDON_PEDS][64];
static int addon_count;
static char addon_vehs[MAX_ADDON_VEHS][64];
static i64 addon_veh_ts[MAX_ADDON_VEHS];
static int addon_veh_seq[MAX_ADDON_VEHS];
static int addon_veh_count;
static int addon_veh_seq_next;
static int addon_sort_mode; /* 0 = by name, 1 = newest installed */

static void addon_add(char (*list)[64], int *count, int max,
                      const char *model) {
    char name[64];
    int j = 0;
    while (model[j] && model[j] != '|' && model[j] != ' ' &&
           model[j] != '\t' && j < 63) {
        name[j] = model[j];
        j++;
    }
    name[j] = 0;
    if (!j || *count >= max) return;
    for (int i = 0; i < *count; i++)
        if (s_eq(list[i], name)) return;      /* dedupe */
    s_copy(list[(*count)++], 64, name);
}

static void addon_add_veh(const char *model, i64 ts) {
    char name[64];
    int j = 0;
    while (model[j] && model[j] != '|' && model[j] != ' ' &&
           model[j] != '\t' && model[j] != '\r' &&
           model[j] != '\n' && j < 63) {
        name[j] = model[j];
        j++;
    }
    name[j] = 0;
    if (!j) return;
    for (int i = 0; i < addon_veh_count; i++) {
        if (s_eq(addon_vehs[i], name)) {
            if (ts > addon_veh_ts[i]) addon_veh_ts[i] = ts;
            return;                           /* dedupe */
        }
    }
    if (addon_veh_count >= MAX_ADDON_VEHS) return;
    s_copy(addon_vehs[addon_veh_count], 64, name);
    addon_veh_ts[addon_veh_count] = ts;
    addon_veh_seq[addon_veh_count] = addon_veh_seq_next++;
    addon_veh_count++;
}

static int addon_name_cmp(const char *a, const char *b) {
    for (int i = 0;; i++) {
        int ca = (unsigned char)a[i], cb = (unsigned char)b[i];
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return ca - cb;
        if (!ca) return 0;
    }
}

static void sort_addon_vehs(void) {
    for (int i = 1; i < addon_veh_count; i++) {
        char name[64];
        s_copy(name, 64, addon_vehs[i]);
        i64 ts = addon_veh_ts[i];
        int seq = addon_veh_seq[i];
        int j = i - 1;
        while (j >= 0) {
            int before;
            if (addon_sort_mode == 1) {
                /* newest first; equal/unknown time keeps registry
                   order (custom_vehicles.txt lists newest first) */
                before = ts > addon_veh_ts[j] ||
                    (ts == addon_veh_ts[j] && seq < addon_veh_seq[j]);
            } else {
                before = addon_name_cmp(name, addon_vehs[j]) < 0;
            }
            if (!before) break;
            s_copy(addon_vehs[j + 1], 64, addon_vehs[j]);
            addon_veh_ts[j + 1] = addon_veh_ts[j];
            addon_veh_seq[j + 1] = addon_veh_seq[j];
            j--;
        }
        s_copy(addon_vehs[j + 1], 64, name);
        addon_veh_ts[j + 1] = ts;
        addon_veh_seq[j + 1] = seq;
    }
}

/* install time = last |-field of a v| line, 0 when absent */
static i64 addon_line_ts(const char *line) {
    const char *last = 0;
    for (int i = 0; line[i]; i++)
        if (line[i] == '|') last = line + i + 1;
    if (!last || !*last) return 0;
    i64 v = 0;
    for (int i = 0; last[i] >= '0' && last[i] <= '9'; i++)
        v = v * 10 + (last[i] - '0');
    return v;
}

static void load_addon_meta(void) {
    addon_count = 0;
    addon_veh_count = 0;
    addon_veh_seq_next = 0;
    char cwd[512];
    const char *root = getcwd(cwd, sizeof cwd);
    if (!root) root = ".";
    /* STT reads menyooStuff/addon_meta.txt relative to the game
       cwd; Arkael writes it under mods_manager/, so try both. */
    const char *rel[] = {
        "menyooStuff/addon_meta.txt",
        "mods_manager/menyooStuff/addon_meta.txt"
    };
    void *f = 0;
    char path[768];
    path[0] = 0;
    for (int i = 0; i < 2 && !f; i++) {
        snprintf(path, sizeof path, "%s/%s", root, rel[i]);
        f = fopen(path, "r");
    }
    char line[512];
    if (f) {
        while (fgets(line, sizeof line, f)) {
            for (int i = 0; line[i]; i++)
                if (line[i] == '\n' || line[i] == '\r') { line[i] = 0; break; }
            if (!line[0] || line[0] == '#') continue;
            if (line[0] == 'p' && line[1] == '|')
                addon_add(addon_peds, &addon_count, MAX_ADDON_PEDS, line + 2);
            else if (line[0] == 'v' && line[1] == '|')
                addon_add_veh(line + 2, addon_line_ts(line));
            else
                addon_add(addon_peds, &addon_count, MAX_ADDON_PEDS, line);
        }
        fclose(f);
    } else {
        LOGI("addon_meta not found under %s", root);
    }
    /* Merge the Arkael import registry: custom_vehicles.txt at the
       game root, lines "Name:model" plus "# folder:"/"# vtype:"
       markers. This is where pack imports register vehicles. */
    int from_custom = 0;
    const char *crel[] = {
        "custom_vehicles.txt",
        "mods_manager/custom_vehicles.txt"
    };
    void *cf = 0;
    char cpath[768];
    cpath[0] = 0;
    for (int i = 0; i < 2 && !cf; i++) {
        snprintf(cpath, sizeof cpath, "%s/%s", root, crel[i]);
        cf = fopen(cpath, "r");
    }
    if (cf) {
        while (fgets(line, sizeof line, cf)) {
            for (int i = 0; line[i]; i++)
                if (line[i] == '\n' || line[i] == '\r') { line[i] = 0; break; }
            if (!line[0] || line[0] == '#') continue;
            const char *model = line;
            for (int i = 0; line[i]; i++)
                if (line[i] == ':') model = line + i + 1;
            while (*model == ' ' || *model == '\t') model++;
            int before = addon_veh_count;
            addon_add_veh(model, 0);
            if (addon_veh_count > before) from_custom++;
        }
        fclose(cf);
    }
    sort_addon_vehs();
    LOGI("addon_meta peds=%d vehs=%d (custom_vehicles +%d) sort=%d from %s",
         addon_count, addon_veh_count, from_custom,
         addon_sort_mode, path[0] ? path : cpath);
}


/* ---- v318 back to original character (old Arkael flow) ----
   Old app evidence (workspace): build-v254 BhaiMenuService
   buildSkinCategories() first category "Story Characters" =
   Michael De Santa:player_zero, Franklin Clinton:player_one,
   Trevor Philips:player_two (explicit choice); libshv_ext
   skin-guard (audit-apply-arkael-v246.md section 5) read
   GET_ENTITY_MODEL(ped) each tick, compared the three
   protagonist hashes, saved g_safe_ped_model when the current
   model was a protagonist, and restored that safe model
   (fallback player_zero 0x0d7114c9 when safe was empty).
   Same flow here, own code: track the safe protagonist while
   playing, auto row restores it, explicit rows follow the old
   Story Characters list so a wrong auto guess is impossible. */
static const char *ORIGINAL_MODELS[3] = {
    "player_zero", "player_one", "player_two"
};
static const char *ORIGINAL_NAMES[3] = {
    "Michael De Santa", "Franklin Clinton", "Trevor Philips"
};
static const u32 ORIGINAL_HASHES[3] = {
    0x0d7114c9u, /* player_zero */
    0x9b22dbafu, /* player_one */
    0x9b810fa2u  /* player_two */
};
static u32 safe_ped_model;       /* old g_safe_ped_model */
static int custom_skin_applied;  /* old g_custom_skin_applied */
static int protagonist_index(u32 hash) {
    for (int i = 0; i < 3; i++)
        if (hash == ORIGINAL_HASHES[i]) return i;
    return -1;
}
/* Auto target: last protagonist seen, else Michael (old
   skin-guard fallback player_zero when safe was empty). */
static int original_auto_index(void) {
    int i = protagonist_index(safe_ped_model);
    return i >= 0 ? i : 0;
}
static void note_current_model(int ped) {
    if (!ped) return;
    u32 model = (u32)c1(N_GET_ENTITY_MODEL, AI(ped));
    if (protagonist_index(model) >= 0) {
        if (safe_ped_model != model)
            LOGI("original character noted %s hash=%08x",
                 ORIGINAL_NAMES[protagonist_index(model)], model);
        safe_ped_model = model;
        custom_skin_applied = 0;
    }
}

/* ---------------- pending model request ---------------- */
enum { PEND_NONE, PEND_VEHICLE, PEND_PED, PEND_PLAYER_MODEL,
       PEND_RANDOM_VEHICLE, PEND_RANDOM_PED, PEND_BODYGUARD };
static int pend_kind;
static u32 pend_hash;
static int pend_ticks;
static char pend_name[64];
/* v313 spawn settle (D4 type-6 flow): after a seated spawn,
   re-zero velocity and re-seat for a few frames so the new
   vehicle stays still and the player stays driver. */
static int spawn_settle_veh;
static int spawn_settle_frames;
/* Pure plan, host-tested: in a vehicle -> spawn at that
   vehicle's position/heading (never 6 m in front, which threw
   the player out / let the car roll); delete the old vehicle
   only when the player was its driver (passenger must never
   delete someone else's taxi). */
static int spawn_plan_at_old(int in_veh) { return in_veh != 0; }
static int spawn_plan_delete_old(int in_veh, int is_driver) {
    return in_veh && is_driver;
}

static void start_pending(int kind, const char *model_name) {
    if (pend_kind != PEND_NONE)
        c1(N_SET_MODEL_AS_NO_LONGER_NEEDED, AI(pend_hash));
    u32 hash = (u32)c1(N_GET_HASH_KEY, AS(model_name));
    if (!hash) {
        LOGW("hash 0 for model %s", model_name);
        snprintf(status_line, sizeof status_line, L(S_ST_MODEL_INVALID), model_name);
        return;
    }
    pend_kind = kind;
    pend_hash = hash;
    pend_ticks = 0;
    s_copy(pend_name, sizeof pend_name, model_name);
    c1(N_REQUEST_MODEL, AI(hash));
    snprintf(status_line, sizeof status_line, L(S_ST_LOADING), model_name);
    LOGI("pending kind=%d model=%s hash=%08x", kind, model_name, hash);
}


/* SET_PED/VEHICLE_AS_NO_LONGER_NEEDED take an Entity pointer,
   not the id: the engine wrappers load arg0 as a pointer and
   dereference it (libgtav_173.so 0x15a3320/0x15a33c4:
   ldr x19,[args]; ldr w9,[x19]). v309 passed the integer id,
   so the engine dereferenced a tiny address -> force close on
   both random spawns (user phone 20 Dec 2026 21:46 WIB).
   Same pointer pattern DELETE_ENTITY already used below. */
static void release_ped(int id) {
    int v = id;
    c1(N_SET_PED_AS_NO_LONGER_NEEDED, AS(&v));
}
static void release_vehicle(int id) {
    int v = id;
    c1(N_SET_VEHICLE_AS_NO_LONGER_NEEDED, AS(&v));
}

static int cur_vehicle(int ped);
static void ped_pos(int ped, float *x, float *y, float *z);
static void apply_time_scale(void);
static void tick_kill_crash_cam(int ped, int player);
static void stop_kill_crash_cam(void);

/* ---- v315 bodyguards: configure / follow / protect ---- */
static void bg_equip_weapon(int bg) {
    u32 hash = (u32)c1(N_GET_HASH_KEY,
                       AS(BG_WEAPONS[bg_weapon_idx]));
    if (!hash) return;
    c5(N_GIVE_WEAPON_TO_PED, AI(bg), AI(hash), AI(9999),
       AI(0), AI(1));
    c3(N_SET_CURRENT_PED_WEAPON, AI(bg), AI(hash), AI(1));
    c3(N_SET_PED_INFINITE_AMMO, AI(bg), AI(1), AI(hash));
    c2(N_SET_PED_DROPS_WEAPONS_WHEN_DEAD, AI(bg), AI(0));
}
static void bg_issue_follow(int slot, int ped) {
    int bg = bg_ids[slot];
    if (!bg) return;
    u64 v[9] = {AI(bg), AI(ped), AF(BG_FORM_X[slot]),
                AF(BG_FORM_Y[slot]), AF(0.0f), AF(2.0f),
                AI(-1), AF(1.5f), AI(1)};
    calln(N_TASK_FOLLOW_TO_OFFSET_OF_ENTITY, 9, v);
    bg_mode[slot] = BG_FOLLOW;
}
static void bg_configure(int slot, int bg, int ped, int player) {
    c2(N_SET_ENTITY_AS_MISSION_ENTITY, AI(bg), AI(1));
    if (!bg_rel_hash) {
        u32 h = 0;
        u64 args[2] = {AS("ARKAEL_BG"), AS(&h)};
        calln_out(N_ADD_RELATIONSHIP_GROUP, 2, args, &h);
        bg_rel_hash = h;
        u32 player_hash = (u32)c1(N_GET_HASH_KEY, AS("PLAYER"));
        if (bg_rel_hash && player_hash) {
            /* 0 = companion both ways: never attack player or
               each other */
            c3(N_SET_RELATIONSHIP_BETWEEN_GROUPS, AI(0),
               AI(bg_rel_hash), AI(player_hash));
            c3(N_SET_RELATIONSHIP_BETWEEN_GROUPS, AI(0),
               AI(player_hash), AI(bg_rel_hash));
            c3(N_SET_RELATIONSHIP_BETWEEN_GROUPS, AI(0),
               AI(bg_rel_hash), AI(bg_rel_hash));
        }
        LOGI("bodyguard relationship group hash=%08x", bg_rel_hash);
    }
    if (bg_rel_hash)
        c2(N_SET_PED_RELATIONSHIP_GROUP_HASH, AI(bg),
           AI(bg_rel_hash));
    int group = c1(N_GET_PLAYER_GROUP, AI(player));
    if (group) {
        c2(N_SET_PED_AS_GROUP_MEMBER, AI(bg), AI(group));
        c2(N_SET_PED_NEVER_LEAVES_GROUP, AI(bg), AI(1));
        c2(N_SET_GROUP_FORMATION, AI(group), AI(0));
        c2(N_SET_GROUP_SEPARATION_RANGE, AI(group), AF(100.0f));
    }
    bg_equip_weapon(bg);
    c2(N_SET_PED_COMBAT_ABILITY, AI(bg), AI(2));
    c2(N_SET_PED_COMBAT_RANGE, AI(bg), AI(2));
    c2(N_SET_PED_ACCURACY, AI(bg), AI(75));
    c2(N_SET_PED_FLEE_ATTRIBUTES, AI(bg), AI(0));
    /* combat attrs: use cover / vehicles / driveby / fight
       armed peds while unarmed */
    static const int attrs[4] = {0, 1, 2, 5};
    for (int i = 0; i < 4; i++)
        c3(N_SET_PED_COMBAT_ATTRIBUTES, AI(bg), AI(attrs[i]),
           AI(1));
    c2(N_SET_PED_ARMOUR, AI(bg), AI(100));
    int maxhp = c1(N_GET_ENTITY_MAX_HEALTH, AI(bg));
    c3(N_SET_ENTITY_HEALTH, AI(bg), AI(maxhp > 0 ? maxhp : 200),
       AI(0));
    c2(N_SET_ENTITY_INVINCIBLE, AI(bg), AI(t_bg_god));
    c2(N_SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE, AI(bg), AI(0));
    bg_ids[slot] = bg;
    bg_cooldown[slot] = 0;
    bg_issue_follow(slot, ped);
    LOGI("bodyguard configured slot=%d id=%d group=%d weapon=%s",
         slot, bg, group, BG_WEAPONS[bg_weapon_idx]);
}
static void bg_dismiss_all(void) {
    int n = 0;
    for (int i = 0; i < BG_MAX; i++) {
        int bg = bg_ids[i];
        if (!bg) continue;
        bg_ids[i] = 0;
        bg_mode[i] = BG_NONE;
        n++;
        if (!c1(N_DOES_ENTITY_EXIST, AI(bg))) continue;
        c1(N_REMOVE_PED_FROM_GROUP, AI(bg));
        c2(N_SET_ENTITY_INVINCIBLE, AI(bg), AI(0));
        c2(N_SET_ENTITY_AS_MISSION_ENTITY, AI(bg), AI(1));
        int del = bg;
        u64 dargs[1] = {AS(&del)};
        calln_out(N_DELETE_ENTITY, 1, dargs, &del);
    }
    bg_target = 0;
    snprintf(status_line, sizeof status_line,
             L(S_ST_BG_DISMISSED_FMT), n);
    LOGI("bodyguards dismissed %d", n);
}
static void bg_regroup(int ped) {
    int n = 0;
    int player_veh = cur_vehicle(ped);
    for (int i = 0; i < BG_MAX; i++) {
        int bg = bg_ids[i];
        if (!bg || !c1(N_DOES_ENTITY_EXIST, AI(bg))) continue;
        if (player_veh && cur_vehicle(bg) == player_veh) {
            n++;
            continue;               /* already riding along */
        }
        c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS, AI(ped),
           AF(BG_FORM_X[i]), AF(BG_FORM_Y[i]), AF(0.0f));
        float fx = *(float *)(result_buf + 0);
        float fy = *(float *)(result_buf + 8);
        float fz = *(float *)(result_buf + 0x10);
        c3(N_REQUEST_COLLISION_AT_COORD, AF(fx), AF(fy), AF(fz));
        c8(N_SET_ENTITY_COORDS, AI(bg), AF(fx), AF(fy), AF(fz),
           AI(0), AI(0), AI(0), AI(1));
        c1(N_CLEAR_PED_TASKS_IMMEDIATELY, AI(bg));
        bg_cooldown[i] = 0;
        bg_issue_follow(i, ped);
        n++;
    }
    snprintf(status_line, sizeof status_line,
             L(S_ST_BG_REGROUP_FMT), n);
    LOGI("bodyguard regroup n=%d", n);
}
static float bg_dist2(int a, int b) {
    float ax, ay, az, bx, by, bz;
    ped_pos(a, &ax, &ay, &az);
    ped_pos(b, &bx, &by, &bz);
    float dx = ax - bx, dy = ay - by, dz = az - bz;
    return dx * dx + dy * dy + dz * dz;
}
/* Nearest ped in combat with the player or a bodyguard.
   Same GET_CLOSEST_PED out-pointer shape as world_kill. */
static int bg_find_attacker(int ped) {
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    int out = 0;
    u64 args[10] = {AF(x), AF(y), AF(z), AF(45.0f), AI(1),
                    AI(0), AS(&out), AI(0), AI(0), AI(-1)};
    calln_out(N_GET_CLOSEST_PED, 10, args, &out);
    if (!res_i() || !out || out == ped || bg_is_bodyguard(out))
        return 0;
    if (!c1(N_DOES_ENTITY_EXIST, AI(out)) ||
        c2(N_IS_ENTITY_DEAD, AI(out), AI(0)))
        return 0;
    if (c2(N_IS_PED_IN_COMBAT, AI(out), AI(ped))) return out;
    for (int i = 0; i < BG_MAX; i++)
        if (bg_ids[i] &&
            c2(N_IS_PED_IN_COMBAT, AI(out), AI(bg_ids[i])))
            return out;
    return 0;
}
static void tick_bodyguards(int ped, int player) {
    (void)player;
    if (!bg_count_active()) return;
    int player_veh = cur_vehicle(ped);
    /* threat scan throttled: every 15 ticks */
    if (tick_count % 15 == 0) {
        int attacker = bg_find_attacker(ped);
        if (attacker) bg_target = attacker;
        else if (bg_target &&
                 (!c1(N_DOES_ENTITY_EXIST, AI(bg_target)) ||
                  c2(N_IS_ENTITY_DEAD, AI(bg_target), AI(0))))
            bg_target = 0;
    }
    for (int i = 0; i < BG_MAX; i++) {
        int bg = bg_ids[i];
        if (!bg) continue;
        if (!c1(N_DOES_ENTITY_EXIST, AI(bg)) ||
            c2(N_IS_PED_DEAD_OR_DYING, AI(bg), AI(1))) {
            LOGI("bodyguard slot=%d id=%d gone/dead, cleared",
                 i, bg);
            if (c1(N_DOES_ENTITY_EXIST, AI(bg)))
                release_ped(bg);
            bg_ids[i] = 0;
            bg_mode[i] = BG_NONE;
            continue;
        }
        if (bg_cooldown[i] > 0) bg_cooldown[i]--;
        if (tick_count % 60 == i)
            c2(N_SET_ENTITY_INVINCIBLE, AI(bg), AI(t_bg_god));
        int bg_veh = cur_vehicle(bg);
        if (player_veh) {
            if (bg_veh == player_veh) {
                bg_mode[i] = BG_SEATED;
                continue;
            }
            int max_pass = c1(N_GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS,
                              AI(player_veh));
            int seat = bg_seat_for_slot(i, max_pass);
            if (seat == -2) {       /* does not fit: follow */
                if (bg_mode[i] != BG_FOLLOW)
                    bg_issue_follow(i, ped);
                continue;
            }
            if (bg_mode[i] != BG_ENTER || bg_cooldown[i] == 0) {
                if (bg_dist2(bg, ped) > 900.0f) {
                    /* too far to walk: regroup beside vehicle */
                    c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS,
                       AI(player_veh), AF(BG_FORM_X[i]),
                       AF(-3.0f), AF(0.0f));
                    float fx = *(float *)(result_buf + 0);
                    float fy = *(float *)(result_buf + 8);
                    float fz = *(float *)(result_buf + 0x10);
                    c8(N_SET_ENTITY_COORDS, AI(bg), AF(fx), AF(fy),
                       AF(fz), AI(0), AI(0), AI(0), AI(1));
                }
                if (c3(N_IS_VEHICLE_SEAT_FREE, AI(player_veh),
                       AI(seat), AI(0))) {
                    u64 v[7] = {AI(bg), AI(player_veh), AI(-1),
                                AI(seat), AF(2.0f), AI(1), AI(0)};
                    calln(N_TASK_ENTER_VEHICLE, 7, v);
                    bg_mode[i] = BG_ENTER;
                    bg_cooldown[i] = 240;
                    LOGI("bodyguard slot=%d enter veh=%d seat=%d",
                         i, player_veh, seat);
                }
            }
            continue;
        }
        if (bg_veh) {               /* player on foot: get out */
            if (bg_mode[i] != BG_LEAVE || bg_cooldown[i] == 0) {
                c3(N_TASK_LEAVE_VEHICLE, AI(bg), AI(bg_veh),
                   AI(0));
                bg_mode[i] = BG_LEAVE;
                bg_cooldown[i] = 180;
            }
            continue;
        }
        if (bg_target && c1(N_DOES_ENTITY_EXIST, AI(bg_target)) &&
            !c2(N_IS_ENTITY_DEAD, AI(bg_target), AI(0))) {
            if (bg_mode[i] != BG_COMBAT || bg_cooldown[i] == 0) {
                c4(N_TASK_COMBAT_PED, AI(bg), AI(bg_target),
                   AI(0), AI(16));
                bg_mode[i] = BG_COMBAT;
                bg_cooldown[i] = 240;
                LOGI("bodyguard slot=%d combat target=%d",
                     i, bg_target);
            }
            continue;
        }
        if (bg_mode[i] != BG_FOLLOW) {
            bg_issue_follow(i, ped);
        } else if (tick_count % 60 == i &&
                   bg_dist2(bg, ped) > 3600.0f) {
            /* auto-regroup when left far behind (old Squad
               God description: invincible & auto-regrouped) */
            c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS, AI(ped),
               AF(BG_FORM_X[i]), AF(BG_FORM_Y[i]), AF(0.0f));
            float fx = *(float *)(result_buf + 0);
            float fy = *(float *)(result_buf + 8);
            float fz = *(float *)(result_buf + 0x10);
            c8(N_SET_ENTITY_COORDS, AI(bg), AF(fx), AF(fy), AF(fz),
               AI(0), AI(0), AI(0), AI(1));
            bg_issue_follow(i, ped);
            LOGI("bodyguard slot=%d auto-regroup", i);
        }
    }
}
/* v324: apply add-on skin components to the CURRENT player ped.
   v323 called SET_PED_DEFAULT_COMPONENT_VARIATION on the ped
   handle captured BEFORE SET_PLAYER_MODEL; that handle is the
   old ped, so on the user's phone the body stayed invisible
   until Wardrobe (which reads a fresh ped) was used. STT flow
   (audit-apply-arkael-v246.md): SET_PLAYER_MODEL, then fresh
   PLAYER_PED_ID, then SET_PED_DEFAULT_COMPONENT_VARIATION,
   then release the model.
   Ghost Rider (v326 audit, textures decoded from the raw zip):
   default outfit is human Nicolas Cage (berd_000 human face;
   mod comment: stuck on Nicolas Cage, change beard/hair/upper
   in clothes menu to get the skull). berd_001 is the HALF
   form (texture half human skin + skull jaw, orange eye) --
   that is what the user's phone showed in v325. berd_002 is
   the full light-bone skull, berd_003 the same geometry with
   a dark charred skull texture. hair_000 and hair_001 are
   both black hair, so hair drawable -1 removes it. uppr_001
   is the leather jacket torso; task_001 (armor slot, only
   variant, GhostRider_Norm material, spine/arm bones) is the
   chest chain overlay; lowr_001 leather pants. No flame
   texture/geometry exists in the ped files: the flaming head
   in the mod pictures comes from the recommended JulioNIB
   Ghost Rider script (PC .asi), which cannot run on Android.
   ghostrid is named explicitly; every other add-on skin keeps
   the generic default outfit. */
static int skin_fix_frames;
static char skin_fix_name[64];
/* v328: Ghost Rider is a Menyoo toggle, not automatic.
   Selecting ghostrid = normal human mode; Mode Ghost Rider
   ON in Player Options transforms (skull+chain+flame+
   fireproof), OFF returns to human face+hair. */
static int ghost_mode_on;
static char current_skin_name[64];
static void apply_skin_components(int ped, const char *name) {
    if (!ped) return;
    c1(N_SET_PED_DEFAULT_COMPONENT_VARIATION, AI(ped));
    if (s_eq(name, "ghostrid")) {
        /* ON: berd full skull, hair removed, jacket, leather
           pants, chest chain. OFF (normal): berd human face,
           hair, jacket, leather pants, no chain. */
        static const int comps_on[5][2] = {
            { 1, 2 }, { 2, -1 }, { 3, 1 }, { 4, 1 }, { 9, 1 }
        };
        static const int comps_off[5][2] = {
            { 1, 0 }, { 2, 0 }, { 3, 1 }, { 4, 1 }, { 9, 0 }
        };
        /* v331: mode 1 = half form berd_001 (half human,
           skull jaw, orange eye, hair kept) WITH flame;
           mode 2 = full skull berd_002 with flame. */
        static const int comps_half[5][2] = {
            { 1, 1 }, { 2, 0 }, { 3, 1 }, { 4, 1 }, { 9, 1 }
        };
        const int (*comps)[2] = ghost_mode_on == 2 ? comps_on
                              : ghost_mode_on == 1 ? comps_half
                                                   : comps_off;
        for (int i = 0; i < 5; i++) {
            int n = c2(N_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS,
                       AI(ped), AI(comps[i][0]));
            if (comps[i][1] < 0 || n > comps[i][1])
                c5(N_SET_PED_COMPONENT_VARIATION, AI(ped),
                   AI(comps[i][0]), AI(comps[i][1]), AI(0), AI(0));
        }
        LOGI("ghostrid components mode=%d ped=%d",
             ghost_mode_on, ped);
    }
    /* v346: a (re)skinned ped is visible unless mode hantu
       is explicitly ON; never inherit a hidden body. */
    c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(!t_invisible), AI(0));
    if (!t_invisible) last_hidden_ped = 0;
    else last_hidden_ped = ped;
}
/* v327 Ghost Rider head flame, fixed from the v326 phone
   video (21 Dec 2026 07:39 WIB): the flame jetted sideways
   from the neck like a flamethrower and the player caught
   fire and fell. Two causes, both proven against the D4
   Trainer GPL Ghost Rider source (tickGhostRider):
   1. v326 attached ent_sht_flame to head bone 31086 with
      zero rotation. The bone matrix turns the effect, so it
      sprays sideways instead of rising around the skull.
      D4 attaches the same effect to six bones; here the
      flame must wrap only the skull, so it is attached to
      the ENTITY (upright local axes, rotation zero = flame
      rises) at head height, three small looped flames
      around the skull. D4's own fallback for a missing
      bone is START_PARTICLE_FX_LOOPED_ON_ENTITY.
   2. v326 set no proofs. D4 applyPlayerProofs sets fire +
      explosion proof while Ghost Rider is on, every 30
      frames, and STOP_ENTITY_FIRE on stop. Without it the
      flame ignites the ped, who burns and ragdolls.
   Own implementation: fire/explosion proof + extinguish
   while ghostrid is active, restored on any other skin /
   original character (godmode toggle keeps its own all-
   proofs loop in apply_toggles). */
static int ghost_flame_on;
static int ghost_flame_ped;
#define GHOST_HEAD_FX 20
/* v340: TWO overlapping layers per head slot. The v339
   single layer per slot all spawned the same tick on a
   fresh ped, so the short-lived looped emitters expired
   together and the v332 1-spawn/tick budget refilled
   them over 9 ticks: the head visibly blinked on/off
   (user phone test 21 Dec 2026 09:56 WIB). Layer 1
   starts half a renewal period after layer 0, each
   layer renews proactively on its own staggered age
   while its twin keeps burning, and a handle the
   engine kills respawns the same tick with no budget,
   so there is never a flameless gap. */
static int ghost_flame_fx[GHOST_HEAD_FX][2];
static int ghost_flame_age[GHOST_HEAD_FX][2];
/* v357 percikan bara jatuh pas jalan (kaki/motor) */
#define GHOST_SPARK_FX 6
static int ghost_spark_fx[GHOST_SPARK_FX];
static int ghost_spark_age[GHOST_SPARK_FX];
/* v367 rantai besi panas: cinder oranye-merah kecil
   menempel diagonal dada tempat rantai, nyala selama
   kepala nyala (gscale>0), bukan point light lampu */
#define GHOST_CHAIN_FX 4
static int ghost_chain_fx[GHOST_CHAIN_FX];
static int ghost_chain_age[GHOST_CHAIN_FX];
/* v365 baju Ghost Rider sengatan listrik (user 21 Dec
   2026 11:55 WIB: baju Ghost Rider jangan efek
   warna-warni gitu kaya lampu, ganti di bajunya efek
   sengatan listrik). Electric zap ent_dst_elec_fire_sp
   on the jacket/chest (6 slots, chest bone 24818) +
   both hands (57005/18905), ONE colour following
   Warna Api Ghost Rider (ghost_flame_colour), never
   rotating rainbow by itself. Head flame unchanged.
   Ukuran Api Mati (gscale 0) also stops the zap. */
#define GHOST_ZAP_FX 10
static int ghost_zap_fx[GHOST_ZAP_FX];
static int ghost_zap_age[GHOST_ZAP_FX];
/* v335 ghost bike (daemon, Mode Ghost Rider ON): exhaust
   flame + lava sparks on the bike, wall ride, fireproof. */
#define GHOST_BIKE_FX 6
static int ghost_bike_fx[GHOST_BIKE_FX];
static int ghost_bike_veh;
static int ghost_wallride;
/* v337 wind tilt degrees, smoothed toward speed target */
static float ghost_wind_tilt;
/* v340: tilt last pushed via SET_PARTICLE_FX_LOOPED_
   OFFSETS; -999 = nothing applied yet. Offsets are only
   re-pushed when the tilt actually changed, instead of
   resetting every emitter every tick (on foot, tilt 0,
   v339 still re-aimed all 9 handles each tick). */
static float ghost_wind_applied = -999.0f;
static int ghost_wall_miss;
static u32 ghost_daemon_hash;
/* v341 wall ride state: wall normal (horizontal, pointing
   away from the wall), entry heading, smoothed pitch,
   climb speed from throttle/brake, steer angle in the
   wall plane (0 = straight up). */
static float ghost_wall_nx, ghost_wall_ny;
static float ghost_wall_yaw, ghost_wall_pitch;
static float ghost_wall_speed, ghost_wall_angle;
/* v399: 1 while SET_ENTITY_COLLISION(veh,0,0) is held
   for wall ride; every exit path restores collision. */
static int ghost_wall_collision_off;
/* v400: ticks with no gas/analog/brake while stuck on the
   wall (release = back to normal), and the rider ped so
   SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE can be restored. */
static int ghost_wall_release_ticks;
static int ghost_wall_ped;
/* v401 cooldown sesudah mati/WASTED, nutup loading
   respawn seperti ghost_flame_cooldown v332. */
static int ghost_bike_cooldown;
/* v402 tick nyangkut gas+analog bawah di tembok
   (fallback engage kalau probe meleset) */
static int ghost_wall_stuck;
/* v332: death/loading guard. cooldown ticks after a death
   stop during which no PTFX is spawned at all (respawn
   loading), retry ticks per slot after a failed spawn. */
static int ghost_flame_cooldown;
static int ghost_flame_retry[GHOST_HEAD_FX][2];
/* v340: STOP_ENTITY_FIRE only on activation/stop, NOT
   on the 30-tick proof re-assert: extinguishing the ped
   every 30 ticks also snuffs the attached head flame,
   a rhythmic on/off. Fire+explosion proofs alone keep
   him from igniting. */
static void ghost_proofs(int ped, int on, int extinguish) {
    if (!ped || !c1(N_DOES_ENTITY_EXIST, AI(ped))) return;
    if (on) {
        /* bullet, fire, explosion, collision, melee, steam,
           p7, drown: fire + explosion only, D4 ghost mode.
           Godmode already applies all proofs every tick. */
        if (!t_godmode)
            c9(N_SET_ENTITY_PROOFS, AI(ped), AI(0), AI(1), AI(1),
               AI(0), AI(0), AI(0), AI(0), AI(0));
        if (extinguish) c1(N_STOP_ENTITY_FIRE, AI(ped));
    } else if (!t_godmode) {
        c9(N_SET_ENTITY_PROOFS, AI(ped), AI(0), AI(0), AI(0),
           AI(0), AI(0), AI(0), AI(0), AI(0));
        c1(N_STOP_ENTITY_FIRE, AI(ped));
    }
}
static void ghost_bike_stop(void) {
    for (int i = 0; i < GHOST_BIKE_FX; i++) {
        if (ghost_bike_fx[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED, AI(ghost_bike_fx[i]), AI(0));
            ghost_bike_fx[i] = 0;
        }
    }
    if (ghost_bike_veh &&
        c1(N_DOES_ENTITY_EXIST, AI(ghost_bike_veh))) {
        /* v399 collision balik normal di semua jalan keluar */
        if (ghost_wall_collision_off)
            c3(N_SET_ENTITY_COLLISION, AI(ghost_bike_veh),
               AI(1), AI(1));
        /* v400 rider bisa jatuh lagi seperti biasa */
        if (ghost_wall_ped && !t_seatbelt &&
            c1(N_DOES_ENTITY_EXIST, AI(ghost_wall_ped)))
            c2(N_SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE,
               AI(ghost_wall_ped), AI(0));
        c2(N_SET_VEHICLE_GRAVITY, AI(ghost_bike_veh), AI(1));
        if (!t_veh_godmode)
            c9(N_SET_ENTITY_PROOFS, AI(ghost_bike_veh), AI(0), AI(0),
               AI(0), AI(0), AI(0), AI(0), AI(0), AI(0));
        c1(N_STOP_ENTITY_FIRE, AI(ghost_bike_veh));
        if (ghost_wallride)
            c6(N_SET_ENTITY_ROTATION, AI(ghost_bike_veh),
               AF(0.0f), AF(0.0f), AF(ghost_wall_yaw),
               AI(2), AI(0));
    }
    ghost_bike_veh = 0;
    ghost_wallride = 0;
    ghost_wall_collision_off = 0;
    ghost_wall_release_ticks = 0;
    ghost_wall_ped = 0;
    ghost_wall_miss = 0;
    ghost_wall_pitch = 0.0f;
    ghost_wall_speed = 0.0f;
    ghost_wall_angle = 0.0f;
}
static void ghost_flame_stop(void) {
    ghost_bike_stop();
    for (int i = 0; i < GHOST_ZAP_FX; i++) {
        if (ghost_zap_fx[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED,
               AI(ghost_zap_fx[i]), AI(0));
            ghost_zap_fx[i] = 0;
        }
        ghost_zap_age[i] = 0;
    }
    for (int i = 0; i < GHOST_SPARK_FX; i++) {
        if (ghost_spark_fx[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED, AI(ghost_spark_fx[i]), AI(0));
            ghost_spark_fx[i] = 0;
        }
        ghost_spark_age[i] = 0;
    }
    for (int i = 0; i < GHOST_CHAIN_FX; i++) {
        if (ghost_chain_fx[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED, AI(ghost_chain_fx[i]), AI(0));
            ghost_chain_fx[i] = 0;
        }
        ghost_chain_age[i] = 0;
    }
    for (int i = 0; i < GHOST_HEAD_FX; i++)
        for (int layer = 0; layer < 2; layer++) {
            ghost_flame_age[i][layer] = 0;
            ghost_flame_retry[i][layer] = 0;
            if (ghost_flame_fx[i][layer]) {
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(ghost_flame_fx[i][layer]), AI(0));
                ghost_flame_fx[i][layer] = 0;
            }
        }
    if (ghost_flame_ped &&
        c1(N_DOES_ENTITY_EXIST, AI(ghost_flame_ped))) {
        c1(N_REMOVE_PARTICLE_FX_FROM_ENTITY, AI(ghost_flame_ped));
        ghost_proofs(ghost_flame_ped, 0, 1);
    }
    ghost_flame_ped = 0;
    ghost_wind_tilt = 0.0f;
    ghost_wind_applied = -999.0f;
}

/* v335 ghost bike: only the daemon, only Mode Ghost Rider
   ON, only while the player drives it. Lava sparks trail
   the rear wheel, exhaust flames while throttle is held
   (INPUT_VEH_ACCELERATE 71), bike is fire/explosion proof,
   and wall ride climbs a wall/building face: a LOS shape
   test ahead must hit a near-vertical surface while moving
   with throttle, then gravity off + upward velocity along
   the wall. No hit / no throttle = gravity restored.
   Bike pitch is NOT forced (rotation sign unproven on this
   engine; flipping the bike would be worse). */
/* v341 small math (nostdlib, own code) */
static float ghost_sqrt(float v) {
    if (v <= 0.0f) return 0.0f;
    float g = v > 1.0f ? v : 1.0f;
    for (int i = 0; i < 12; i++) g = 0.5f * (g + v / g);
    return g;
}
static float ghost_sin(float x) {
    /* v401 anti hang layar hitam: x inf/NaN dari probe
       bikin while di bawah tidak pernah selesai dan
       script thread macet di loading hitam. */
    if (x != x) return 0.0f;
    if (x > 100.0f || x < -100.0f) return 0.0f;
    while (x > 3.1415927f) x -= 6.2831853f;
    while (x < -3.1415927f) x += 6.2831853f;
    float x2 = x * x;
    return x * (1.0f - x2 * (0.1666667f -
           x2 * (0.0083333f - x2 * 0.0001984f)));
}
static float ghost_cos(float x) {
    return ghost_sin(x + 1.5707963f);
}
/* LOS probe returning hit point + surface normal.
   Vector3 outs are padded: floats at +0/+8/+16. */
static int ghost_wall_probe(float x1, float y1, float z1,
                            float x2, float y2, float z2,
                            int veh, float *hx, float *hy,
                            float *hz, float *nx, float *ny,
                            float *nz) {
    u64 a[9] = { AF(x1), AF(y1), AF(z1), AF(x2), AF(y2),
                 AF(z2), AI(1), AI(veh), AI(0) };
    calln(N_START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE,
          9, a);
    int handle = res_i();
    if (!handle) return 0;
    int hit = 0, ent_hit = 0;
    unsigned char endc[24], norm[24];
    for (int i = 0; i < 24; i++) endc[i] = norm[i] = 0;
    void *outs[4] = { &hit, endc, norm, &ent_hit };
    u64 ga[5] = { AI(handle), AS(&hit), AS(endc), AS(norm),
                  AS(&ent_hit) };
    calln_outs(N_GET_SHAPE_TEST_RESULT, 5, ga, outs, 4);
    if (!hit) return 0;
    *hx = *(float *)(endc + 0);
    *hy = *(float *)(endc + 8);
    *hz = *(float *)(endc + 16);
    *nx = *(float *)(norm + 0);
    *ny = *(float *)(norm + 8);
    *nz = *(float *)(norm + 16);
    return 1;
}

/* v354 (user 21 Dec 2026 11:06 WIB, video): NOS
   flame sprayed UP like a fire, and a quad-exhaust car
   (2 holes left + 2 right at the rear) must show flame
   at ALL its holes, spraying backward, plus smoke.
   Cause of "up" in v353: the flame was attached with
   START_PARTICLE_FX_LOOPED_ON_ENTITY_BONE, so the
   rotX 90 was in BONE space. An exhaust bone's local
   axes are not the vehicle's axes, so rotX 90 in bone
   space does not point at the vehicle's rear -- the
   jet came out along the bone axis, upward like a
   fire (video: one orange column rising at the rear
   corner). v353 also had only 2 slots, so holes 3-4
   of a quad exhaust never lit.
   Fix: read EVERY exhaust bone this vehicle has
   (exhaust, exhaust_1..exhaust_4, exhaust_l/r),
   convert each hole to an entity-local offset, and
   spawn ON_ENTITY in ENTITY space with rotX 100:
   entity -Y is the rear, so the jet sprays backward
   horizontal, tilted 10 degrees down to cancel the
   flame particles' natural rise -- never up.
   Duplicate names for the same hole (exhaust +
   exhaust_1 at one spot on some models) are deduped
   by position so one hole gets one flame. */
static int exhaust_bone_local(int veh, const char *name,
                              float *ox, float *oy,
                              float *oz) {
    int bone = c2(N_GET_ENTITY_BONE_INDEX_BY_NAME,
                  AI(veh), AS(name));
    if (bone < 0) return 0;
    c2(N_GET_WORLD_POSITION_OF_ENTITY_BONE,
       AI(veh), AI(bone));
    float wx = *(float *)(result_buf + 0);
    float wy = *(float *)(result_buf + 8);
    float wz = *(float *)(result_buf + 0x10);
    if (wx == 0.0f && wy == 0.0f && wz == 0.0f)
        return 0;
    u64 v[4] = { AI(veh), AF(wx), AF(wy), AF(wz) };
    calln(N_GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,
          4, v);
    float lx = *(float *)(result_buf + 0);
    float ly = *(float *)(result_buf + 8);
    float lz = *(float *)(result_buf + 0x10);
    /* the bone IS a hole of this vehicle, trust it;
       only reject a bogus read (NaN / far outside) */
    if (lx != lx || ly != ly || lz != lz) return 0;
    if (lx < -1.80f || lx > 1.80f) return 0;
    if (ly < -6.00f || ly > 1.20f) return 0;
    if (lz < -1.10f || lz > 1.00f) return 0;
    /* base just outside the lip, spray goes back */
    *ox = lx; *oy = ly - 0.08f; *oz = lz;
    return 1;
}
#define EXHAUST_MAX 4
static int exhaust_holes(int veh, float pos[EXHAUST_MAX][3]) {
    static const char *names[] = {
        "exhaust", "exhaust_1", "exhaust_2",
        "exhaust_3", "exhaust_4",
        "exhaust_l", "exhaust_r"
    };
    int n = 0;
    for (int i = 0; i < 7 && n < EXHAUST_MAX; i++) {
        float x, y, z;
        if (!exhaust_bone_local(veh, names[i], &x, &y, &z))
            continue;
        int dup = 0;
        for (int j = 0; j < n; j++) {
            float dx = x - pos[j][0];
            float dy = y - pos[j][1];
            float dz = z - pos[j][2];
            if (dx * dx + dy * dy + dz * dz < 0.0036f)
                dup = 1;    /* same hole, other name */
        }
        if (dup) continue;
        pos[n][0] = x; pos[n][1] = y; pos[n][2] = z;
        n++;
    }
    return n;
}
/* first exhaust bone index (blue spark position) */
static int exhaust_bone_index(int veh, int slot) {
    static const char *names[] = {
        "exhaust", "exhaust_1", "exhaust_2",
        "exhaust_3", "exhaust_4"
    };
    (void)slot;
    for (int i = 0; i < 5; i++) {
        int bone = c2(N_GET_ENTITY_BONE_INDEX_BY_NAME,
                      AI(veh), AS(names[i]));
        if (bone >= 0) return bone;
    }
    return -2;
}

/* v400 wall ride sesuai brief user 21 Dec 2026 18:09-18:10
   WIB + brief_muse_ai_motor_tembok: menghadap tembok jarak
   dekat, tahan GAS + ANALOG KE BAWAH (tarik belakang),
   roda depan naik otomatis, motor jump lalu nempel jalan
   di tembok seperti aspal, atas ke bawah turun nempel,
   lepas kontrol kembali normal, jangan terbang.
   Sebab v399 tidak jalan (video + kode): input analog
   bawah TIDAK dibaca sama sekali; entry hanya
   throttle + speed > 3 + hadap tembok head_on > 0,45,
   jadi dari pelan/dekat tembok sambil analog bawah motor
   cuma wheelie/jump belakang lalu nabrak, dan pendekatan
   miring/sejajar tembok (video) tidak pernah engage.
   Rotasi lama Euler (pitch,0,yaw,order 2) juga belum
   pernah terbukti tandanya di HP. */
/* INPUT_VEH_MOVE_UD = 60 (analog bawah positif),
   INPUT_VEH_MOVE_UP_ONLY = 61, DOWN_ONLY = 62. */
static float ghost_lean_input(void) {
    c2(N_GET_CONTROL_NORMAL, AI(0), AI(60));
    float a = res_f();
    c2(N_GET_CONTROL_NORMAL, AI(2), AI(60));
    float b = res_f();
    float v = (b > a || -b > a) && (b * b > a * a) ? b : a;
    if (c2(N_IS_CONTROL_PRESSED, AI(0), AI(62)) ||
        c2(N_IS_CONTROL_PRESSED, AI(2), AI(62)))
        return 1.0f;
    if (c2(N_IS_CONTROL_PRESSED, AI(0), AI(61)) ||
        c2(N_IS_CONTROL_PRESSED, AI(2), AI(61)))
        return -1.0f;
    return v;
}
static float ghost_atan_deg(float x) {
    /* atan approx, |x| <= 1, hasil derajat */
    float x2 = x * x;
    return x * (57.28810f - x2 * (18.92642f -
           x2 * (10.32108f - x2 * (4.87787f -
           x2 * 1.19384f))));
}
static float ghost_atan2_deg(float y, float x) {
    if (x > 0.001f) return ghost_atan_deg(y / x);
    if (x < -0.001f) {
        float r = ghost_atan_deg(y / x);
        return y >= 0.0f ? r + 180.0f : r - 180.0f;
    }
    if (y > 0.001f) return 90.0f;
    if (y < -0.001f) return -90.0f;
    return 0.0f;
}
/* Rotasi motor dari basis permukaan tembok, bukan Euler:
   forward F = arah jalan di bidang tembok (pitch 0 =
   menghadap tembok, pitch 87 = naik tegak, angle =
   belok menyamping di tembok), up U = normal tembok
   saat tegak (bawah motor nempel tembok), right
   R = F x U. Quaternion dari matriks kolom R,F,U. */
static void ghost_wall_set_rotation(int veh) {
    float prad = ghost_wall_pitch * 0.0174533f;
    float arad = ghost_wall_angle * 0.0174533f;
    float pf = ghost_cos(prad), pu = ghost_sin(prad);
    float ca = ghost_cos(arad), sa = ghost_sin(arad);
    float nx = ghost_wall_nx, ny = ghost_wall_ny;
    float tx = -ny, ty = nx;
    /* F0 = -n*pf + z*pu, U = n*pu + z*pf, R0 = t */
    float f0x = -nx * pf, f0y = -ny * pf, f0z = pu;
    float ux = nx * pu, uy = ny * pu, uz = pf;
    float fx = f0x * ca + tx * sa;
    float fy = f0y * ca + ty * sa;
    float fz = f0z * ca;
    float rx = tx * ca - f0x * sa;
    float ry = ty * ca - f0y * sa;
    float rz = -f0z * sa;
    /* matriks kolom R,F,U -> quaternion (x,y,z,w) */
    float m00 = rx, m01 = fx, m02 = ux;
    float m10 = ry, m11 = fy, m12 = uy;
    float m20 = rz, m21 = fz, m22 = uz;
    float tr = m00 + m11 + m22;
    float qx, qy, qz, qw;
    if (tr > 0.0f) {
        float sq = ghost_sqrt(tr + 1.0f) * 2.0f;
        qw = 0.25f * sq;
        qx = (m21 - m12) / sq;
        qy = (m02 - m20) / sq;
        qz = (m10 - m01) / sq;
    } else if (m00 > m11 && m00 > m22) {
        float sq = ghost_sqrt(1.0f + m00 - m11 - m22) * 2.0f;
        qw = (m21 - m12) / sq;
        qx = 0.25f * sq;
        qy = (m01 + m10) / sq;
        qz = (m02 + m20) / sq;
    } else if (m11 > m22) {
        float sq = ghost_sqrt(1.0f + m11 - m00 - m22) * 2.0f;
        qw = (m02 - m20) / sq;
        qx = (m01 + m10) / sq;
        qy = 0.25f * sq;
        qz = (m12 + m21) / sq;
    } else {
        float sq = ghost_sqrt(1.0f + m22 - m00 - m11) * 2.0f;
        qw = (m10 - m01) / sq;
        qx = (m02 + m20) / sq;
        qy = (m12 + m21) / sq;
        qz = 0.25f * sq;
    }
    /* v401 quaternion NaN/nol jangan dikirim: matriks
       entity rusak = render hitam. Normalisasi, kalau
       panjangnya tidak waras lewati tick ini. */
    {
        float ql = ghost_sqrt(qx * qx + qy * qy +
                              qz * qz + qw * qw);
        if (ql != ql || ql < 0.5f || ql > 2.0f) return;
        qx /= ql; qy /= ql; qz /= ql; qw /= ql;
    }
    c5(N_SET_ENTITY_QUATERNION, AI(veh), AF(qx), AF(qy),
       AF(qz), AF(qw));
}
/* heading GTA dari arah horizontal: 0 = +Y, fx=-sin, fy=cos */
static float ghost_wall_heading(void) {
    float arad = ghost_wall_angle * 0.0174533f;
    float ca = ghost_cos(arad), sa = ghost_sin(arad);
    float dx = -ghost_wall_nx * ca + (-ghost_wall_ny) * sa;
    float dy = -ghost_wall_ny * ca + ghost_wall_nx * sa;
    return ghost_atan2_deg(-dx, dy);
}
static void tick_ghost_bike(int ped) {
    if (!ped || !c1(N_DOES_ENTITY_EXIST, AI(ped)) ||
        c2(N_IS_PED_DEAD_OR_DYING, AI(ped), AI(1)) ||
        c2(N_IS_ENTITY_DEAD, AI(ped), AI(0))) {
        if (ghost_bike_veh) {
            ghost_bike_stop();
            LOGI("ghost bike stopped: ped dead/loading");
        }
        ghost_bike_cooldown = 180;
        return;
    }
    if (ghost_bike_cooldown > 0) {
        ghost_bike_cooldown--;
        return;
    }
    int veh = cur_vehicle(ped);
    if (!ghost_daemon_hash)
        ghost_daemon_hash = (u32)c1(N_GET_HASH_KEY, AS("daemon"));
    /* v367: motor apapun yang dinaiki saat Mode Ghost
       Rider aktif adalah motor Ghost Rider (dulu hanya
       daemon persis, motor lain nabrak tembok biasa) */
    int seat_ok = veh &&
        c3(N_GET_PED_IN_VEHICLE_SEAT, AI(veh), AI(-1), AI(0)) == ped;
    int bike_ok = veh &&
        c1(N_IS_THIS_MODEL_A_BIKE,
           AI(c1(N_GET_ENTITY_MODEL, AI(veh))));
    int on_bike = veh && ghost_mode_on && seat_ok && bike_ok;
    if (!on_bike) {
        if (veh && ghost_mode_on && (tick_count % 300) == 0)
            LOGI("ghost bike off veh=%d seat=%d bike=%d",
                 veh, seat_ok, bike_ok);
        ghost_wall_stuck = 0;
        if (ghost_bike_veh) ghost_bike_stop();
        return;
    }
    if (ghost_bike_veh && ghost_bike_veh != veh) ghost_bike_stop();
    int new_bike = ghost_bike_veh != veh;
    ghost_bike_veh = veh;
    if (new_bike || tick_count % 30 == 0) {
        if (!t_veh_godmode)
            c9(N_SET_ENTITY_PROOFS, AI(veh), AI(0), AI(1), AI(1),
               AI(0), AI(0), AI(0), AI(0), AI(0));
        /* v340: extinguish only on a new bike; every-30-
           tick STOP_ENTITY_FIRE snuffed the exhaust/lava
           fx rhythmically, same blink as the head flame */
        if (new_bike) c1(N_STOP_ENTITY_FIRE, AI(veh));
    }
    int throttle = c2(N_IS_CONTROL_PRESSED, AI(0), AI(71)) ||
                   c2(N_IS_CONTROL_PRESSED, AI(2), AI(71));
    c1(N_GET_ENTITY_SPEED, AI(veh));
    float speed = res_f();
    /* bike fx slots: 0 exhaust flame (throttle only),
       1 rear cinder lava, 2 rear sparks, 3 rear smoke */
    /* v356: daemon exhaust is a SMALL torch flame low
       at the rear hole, never the flamethrower jet */
    static const char *bfx[GHOST_BIKE_FX] = {
        "ent_amb_torch_fire", "ent_amb_fbi_cinder",
        "ent_dst_elec_fire_sp", "ent_amb_fbi_smoulder_sm",
        /* v344 wall tire friction sparks, front + rear */
        "ent_dst_elec_fire_sp", "ent_amb_fbi_cinder"
    };
    static const float boff[GHOST_BIKE_FX][3] = {
        { 0.18f, -1.02f, -0.25f }, { 0.0f, -0.78f, 0.22f },
        { 0.0f, -0.70f, 0.30f }, { 0.0f, -0.85f, 0.35f },
        { 0.0f, 0.78f, -0.42f }, { 0.0f, -0.78f, -0.42f }
    };
    /* v342: exhaust flame small like NOS (was 0.55, a big
       blob); lava sparks unchanged */
    static const float bscl[GHOST_BIKE_FX] = {
        0.30f, 0.70f, 0.30f, 0.35f, 0.45f, 0.65f
    };
    if (!c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core"))) {
        c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core"));
    } else {
        for (int i = 0; i < GHOST_BIKE_FX; i++) {
            int want = ghost_flame_scale() <= 0.0f ? 0
                       : i == 0 ? (throttle && speed > 1.0f)
                       : i == 5 ? ((ghost_wallride &&
                                   (ghost_wall_speed > 2.0f ||
                                    ghost_wall_speed < -2.0f)) ||
                                   speed > 3.0f)
                       : i == 4 ? (ghost_wallride &&
                                   (ghost_wall_speed > 2.0f ||
                                    ghost_wall_speed < -2.0f))
                       : 1;
            if (ghost_bike_fx[i] &&
                !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                    AI(ghost_bike_fx[i])))
                ghost_bike_fx[i] = 0;
            if (!want && ghost_bike_fx[i]) {
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(ghost_bike_fx[i]), AI(0));
                ghost_bike_fx[i] = 0;
            }
            /* v354: re-aim the exhaust flame at the
               daemon's real exhaust hole every 6 ticks
               in ENTITY space, rotX 100 = backward
               horizontal; v353 bone-space rotX sprayed
               up along the bone axis */
            if (i == 0 && want && ghost_bike_fx[i] &&
                (tick_count % 6) == 0) {
                float hp[EXHAUST_MAX][3];
                float ax = boff[0][0], ay = boff[0][1];
                float az = boff[0][2];
                if (exhaust_holes(veh, hp) > 0) {
                    ax = hp[0][0]; ay = hp[0][1];
                    az = hp[0][2];
                }
                u64 ov[7] = { AI(ghost_bike_fx[i]),
                              AF(ax), AF(ay), AF(az),
                              AF(100.0f), AF(0.0f), AF(0.0f) };
                calln(N_SET_PARTICLE_FX_LOOPED_OFFSETS, 7, ov);
            }
            if (want && !ghost_bike_fx[i]) {
                c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
                /* v351 slot 0 at the daemon's real exhaust
                   bone tip, low, blowing backward; lava
                   slots keep their offsets and rise */
                float fx = boff[i][0], fy = boff[i][1];
                float fz = boff[i][2];
                if (i == 0) {
                    /* v354 daemon hole pos, entity space */
                    float hp[EXHAUST_MAX][3];
                    if (exhaust_holes(veh, hp) > 0) {
                        fx = hp[0][0]; fy = hp[0][1];
                        fz = hp[0][2];
                    }
                }
                {
                    u64 v[12] = { AS(bfx[i]), AI(veh),
                                  AF(fx), AF(fy), AF(fz),
                                  AF(i == 0 ? 100.0f : -90.0f),
                                  AF(0.0f), AF(0.0f),
                                  AF(bscl[i] * ghost_flame_scale()),
                                  AI(0), AI(0), AI(0) };
                    calln(N_START_PARTICLE_FX_LOOPED_ON_ENTITY,
                          12, v);
                }
                ghost_bike_fx[i] = res_i();
            }
        }
    }
    /* v349 small orange glow at exhaust/rear wheel,
       reflects on road; exhaust flame stays small like
       NOS, low, blowing backward (rotX 100), not up */
    {
        float bx, by, bz;
        ped_pos(veh, &bx, &by, &bz);
        if (ghost_flame_scale() > 0.0f) {
            u64 bl[8] = { AF(bx), AF(by), AF(bz + 0.25f),
                          AI(255), AI(115), AI(30),
                          AF(3.0f),
                          AF((throttle ? 4.5f : 3.0f) *
                             ghost_flame_scale()) };
            calln(N_DRAW_LIGHT_WITH_RANGE, 8, bl);
        }
    }
    /* v341 wall ride, user 21 Dec 2026 10:00 WIB: the
       wheels must roll on the building like on asphalt,
       not fly. v335 was gravity off + upward velocity
       with the bike still level, so it floated up the
       face. Now the bike is stuck to the surface:
       - entry: forward LOS probe hits a near-vertical
         face with throttle + speed; wall normal and
         heading are stored.
       - every tick a probe through the bike into the
         wall finds the surface point + normal; velocity
         is only along the wall plane (climb direction)
         plus a small press toward/away from the surface
         holding the wheels at ride height, so there is
         no free-flight component.
       - pitch eases up to the wall (nose up the face,
         both wheels on the surface), yaw follows the
         steer angle in the wall plane: steering turns
         the climb direction sideways along the wall,
         brake reverses down the wall, throttle speed
         is the climb speed.
       - SET_VEHICLE_FORWARD_SPEED with the climb speed
         every tick so the wheels roll like driving on
         asphalt, instead of hanging still in the air.
       - roof/edge: the into-wall probe misses, after a
         short grace the bike detaches level with forward
         velocity onto the roof; descending to the ground
         detaches level too. Gravity restored on detach.
       Pitch sign / yaw coupling on this engine are NOT
       phone-proven yet (rotation was never forced before
       v341); if the nose pitches into the wall instead
       of up it, that is the one sign to flip. */
    {
        float px, py, pz;
        ped_pos(veh, &px, &py, &pz);
        int brake = c2(N_IS_CONTROL_PRESSED, AI(0), AI(72)) ||
                    c2(N_IS_CONTROL_PRESSED, AI(2), AI(72));
        /* v400 input brief: gas + analog bawah. lean > 0 =
           analog ditarik ke bawah/belakang. */
        float lean = ghost_lean_input();
        int lean_down = lean > 0.35f;
        int lean_up = lean < -0.35f;
        if (!ghost_wallride &&
            (throttle || lean_down || speed > 2.5f)) {
            c1(N_GET_ENTITY_FORWARD_VECTOR, AI(veh));
            float fx = *(float *)(result_buf + 0);
            float fy = *(float *)(result_buf + 8);
            float fl = ghost_sqrt(fx * fx + fy * fy);
            if (fl > 0.1f) {
                fx /= fl; fy /= fl;
                float hx, hy, hz, nx, ny, nz;
                float engage_max = 1.2f + speed * 0.08f;
                if (engage_max < 1.6f) engage_max = 1.6f;
                if (engage_max > 3.4f) engage_max = 3.4f;
                /* probe depan dua tinggi: tembok rendah
                   (video) kena probe rendah, gedung
                   tinggi kena probe atas */
                int hit = 0;
                float dist_along = 0.0f, head_on = 0.0f;
                for (int hi = 0; hi < 2 && !hit; hi++) {
                    float pz2 = pz + (hi == 0 ? 0.35f : 1.0f);
                    float reach = lean_down ? 4.2f
                                            : engage_max + 1.4f;
                    if (ghost_wall_probe(px + fx * 0.2f,
                                         py + fy * 0.2f, pz2,
                                         px + fx * reach,
                                         py + fy * reach, pz2,
                                         veh, &hx, &hy, &hz,
                                         &nx, &ny, &nz) &&
                        nz > -0.35f && nz < 0.35f) {
                        float nl = ghost_sqrt(nx * nx +
                                              ny * ny);
                        if (nl > 0.01f) {
                            dist_along = (hx - px) * fx +
                                         (hy - py) * fy;
                            head_on = -(fx * nx + fy * ny) / nl;
                            hit = 1;
                        }
                    }
                }
                int engage = 0;
                int engage_reason = 1;   /* 1 probe 2 nyangkut */
                if (hit && dist_along > 0.15f &&
                    dist_along < 3.0f && head_on > 0.35f)
                    engage = 1;   /* dekat tembok gas/analog/
                                     kencang: loncat naik */
                if (hit && speed > 3.0f &&
                    dist_along > 0.15f &&
                    dist_along < engage_max &&
                    head_on > 0.35f)
                    engage = 1;   /* jalan kencang ke tembok */
                if (!engage && lean_down) {
                    /* video: motor sejajar/miring di samping
                       tembok sambil analog bawah. Probe
                       kanan lalu kiri; tembok di samping
                       tetap engage, motor belok nempel. */
                    float rx = fy, ry = -fx;
                    for (int si = 0; si < 2 && !engage; si++) {
                        float sx = si == 0 ? rx : -rx;
                        float sy = si == 0 ? ry : -ry;
                        if (ghost_wall_probe(
                                px + sx * 0.2f, py + sy * 0.2f,
                                pz + 0.5f,
                                px + sx * 2.8f, py + sy * 2.8f,
                                pz + 0.5f, veh,
                                &hx, &hy, &hz,
                                &nx, &ny, &nz) &&
                            nz > -0.35f && nz < 0.35f) {
                            float nl = ghost_sqrt(nx * nx +
                                                  ny * ny);
                            float sd = (hx - px) * sx +
                                       (hy - py) * sy;
                            if (nl > 0.01f && sd > 0.3f &&
                                sd < 1.6f) {
                                dist_along = sd;
                                head_on = -(fx * nx +
                                            fy * ny) / nl;
                                hit = 1;
                                engage = 1;
                            }
                        }
                    }
                }
                if (!engage && throttle && lean_down &&
                    speed < 2.5f &&
                    c1(N_HAS_ENTITY_COLLIDED_WITH_ANYTHING,
                       AI(veh))) {
                    /* probe meleset tapi motor terbukti
                       nyangkut di sesuatu sambil gas+analog
                       bawah: itu tembok di depan, engage
                       normal dari arah hadap motor */
                    if (++ghost_wall_stuck >= 10) {
                        nx = -fx; ny = -fy;
                        dist_along = 1.0f;
                        head_on = 1.0f;
                        hit = 1;
                        engage = 1;
                        engage_reason = 2;
                    }
                } else if (!throttle || !lean_down ||
                           speed >= 2.5f) {
                    ghost_wall_stuck = 0;
                }
                if (engage) {
                    ghost_wall_stuck = 0;
                    float nl = ghost_sqrt(nx * nx + ny * ny);
                    ghost_wall_nx = nx / nl;
                    ghost_wall_ny = ny / nl;
                    c1(N_GET_ENTITY_HEADING, AI(veh));
                    ghost_wall_yaw = res_f();
                    /* v401 loncat: roda depan langsung
                       naik, bukan pitch dari datar */
                    ghost_wall_pitch = 35.0f;
                    /* angle awal dari arah hadap sekarang
                       supaya tidak snap yaw: f diurai ke
                       -n (ke tembok) dan t (menyamping),
                       lalu angle melurus ke 0 saat pitch
                       naik = roda depan naik belok nempel */
                    {
                        float tx = -ghost_wall_ny;
                        float ty = ghost_wall_nx;
                        float ca0 = -(fx * ghost_wall_nx +
                                      fy * ghost_wall_ny);
                        float sa0 = fx * tx + fy * ty;
                        ghost_wall_angle =
                            ghost_atan2_deg(sa0, ca0);
                        if (ghost_wall_angle > 85.0f)
                            ghost_wall_angle = 85.0f;
                        if (ghost_wall_angle < -85.0f)
                            ghost_wall_angle = -85.0f;
                    }
                    ghost_wall_speed = speed * 0.8f;
                    if (ghost_wall_speed < 10.0f)
                        ghost_wall_speed = 10.0f;
                    if (ghost_wall_speed > 20.0f)
                        ghost_wall_speed = 20.0f;
                    ghost_wallride = 1;
                    ghost_wall_miss = 0;
                    ghost_wall_release_ticks = 0;
                    ghost_wall_ped = ped;
                    /* collision + gravitasi mati sekarang,
                       rider tidak jatuh dari motor */
                    c3(N_SET_ENTITY_COLLISION, AI(veh),
                       AI(0), AI(0));
                    ghost_wall_collision_off = 1;
                    c2(N_SET_VEHICLE_GRAVITY, AI(veh), AI(0));
                    c2(N_SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE,
                       AI(ped), AI(1));
                    LOGI("ghost wallride engage alasan=%d "
                         "gas=%d lean=%.2f speed=%.1f "
                         "dist=%.2f head=%.2f angle=%.0f",
                         engage_reason, throttle,
                         (double)lean, (double)speed,
                         (double)dist_along, (double)head_on,
                         (double)ghost_wall_angle);
                } else if ((throttle || lean_down) &&
                           (tick_count % 60) == 0) {
                    /* diagnosis: gas/analog bawah tapi
                       belum engage, nilai aslinya di log */
                    LOGI("ghost wallride coba gas=%d "
                         "lean=%.2f speed=%.1f hit=%d "
                         "dist=%.2f head=%.2f nyangkut=%d",
                         throttle, (double)lean,
                         (double)speed, hit,
                         (double)dist_along, (double)head_on,
                         ghost_wall_stuck);
                }
            }
        }
        if (ghost_wallride) {
            float hx, hy, hz, nx, ny, nz;
            int on_wall = ghost_wall_probe(
                px + ghost_wall_nx * 3.0f,
                py + ghost_wall_ny * 3.0f, pz,
                px - ghost_wall_nx * 1.5f,
                py - ghost_wall_ny * 1.5f, pz,
                veh, &hx, &hy, &hz, &nx, &ny, &nz) &&
                nz > -0.35f && nz < 0.35f;
            /* v344 ride height: origin 0.40 m off the face
               puts both tire contact patches ON the wall
               at pitch 87 (v341 held 0.55 m by spring only,
               a visible air gap). */
            float dist = 0.40f;
            if (on_wall) {
                float nl = ghost_sqrt(nx * nx + ny * ny);
                if (nl > 0.01f) {
                    /* follow corners / curved faces gently */
                    ghost_wall_nx += (nx / nl - ghost_wall_nx) * 0.3f;
                    ghost_wall_ny += (ny / nl - ghost_wall_ny) * 0.3f;
                    nl = ghost_sqrt(ghost_wall_nx * ghost_wall_nx +
                                    ghost_wall_ny * ghost_wall_ny);
                    if (nl > 0.01f) {
                        ghost_wall_nx /= nl;
                        ghost_wall_ny /= nl;
                    }
                }
                dist = (px - hx) * ghost_wall_nx +
                       (py - hy) * ghost_wall_ny;
                if (dist > 2.8f) {
                    /* surface receded (corner / lip): do
                       not snap across open air; v367 batas
                       naik karena entry sekarang 2.6 m */
                    on_wall = 0;
                    ghost_wall_miss++;
                } else {
                    ghost_wall_miss = 0;
                }
            } else {
                ghost_wall_miss++;
            }
            /* ground below while reversing down = detach */
            int at_ground = 0;
            if (ghost_wall_speed < -0.5f) {
                float gx, gy, gz, gnx, gny, gnz;
                if (ghost_wall_probe(px, py, pz + 0.5f,
                                     px, py, pz - 3.0f, veh,
                                     &gx, &gy, &gz,
                                     &gnx, &gny, &gnz) &&
                    gnz > 0.7f)
                    at_ground = 1;
            }
            /* v400 lepas kontrol (gas + analog + rem
               semua lepas) saat sudah nempel = kembali
               normal, tidak stuck di tembok */
            int release_detach = 0;
            if (ghost_wall_pitch > 80.0f && !throttle &&
                !lean_down && !brake && !lean_up) {
                if (++ghost_wall_release_ticks > 20)
                    release_detach = 1;
            } else {
                ghost_wall_release_ticks = 0;
            }
            int inside_wall = on_wall && dist <= -0.35f &&
                              ghost_wall_pitch > 20.0f;
            if (ghost_wall_miss > 8 || at_ground ||
                release_detach || inside_wall) {
                /* roof lip / edge / back on the ground:
                   level out, gravity back, carry forward
                   onto the roof instead of dropping */
                float fwd = ghost_wall_speed * 0.5f;
                if (fwd < 0.0f) fwd = 0.0f;
                if (!at_ground && !release_detach &&
                    !inside_wall && fwd < 6.0f) fwd = 6.0f;
                if (release_detach || inside_wall)
                    fwd = 0.0f;
                c6(N_SET_ENTITY_ROTATION, AI(veh), AF(0.0f),
                   AF(0.0f), AF(ghost_wall_heading()),
                   AI(2), AI(0));
                /* v399 collision balik saat lepas dinding */
                if (ghost_wall_collision_off)
                    c3(N_SET_ENTITY_COLLISION, AI(veh),
                       AI(1), AI(1));
                ghost_wall_collision_off = 0;
                if (ghost_wall_ped && !t_seatbelt &&
                    c1(N_DOES_ENTITY_EXIST,
                       AI(ghost_wall_ped)))
                    c2(N_SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE,
                       AI(ghost_wall_ped), AI(0));
                ghost_wall_ped = 0;
                ghost_wall_release_ticks = 0;
                LOGI("ghost wallride lepas miss=%d tanah=%d "
                     "rilis=%d dalam=%d",
                     ghost_wall_miss, at_ground,
                     release_detach, inside_wall);
                c2(N_SET_VEHICLE_GRAVITY, AI(veh), AI(1));
                /* rilis: menjauh pelan dari tembok lalu
                   jatuh biasa; atap: maju ke atap;
                   tanah: level jalan normal */
                c4(N_SET_ENTITY_VELOCITY, AI(veh),
                   AF(release_detach || inside_wall
                          ? ghost_wall_nx * 2.5f
                          : -ghost_wall_nx * fwd),
                   AF(release_detach || inside_wall
                          ? ghost_wall_ny * 2.5f
                          : -ghost_wall_ny * fwd),
                   AF(at_ground || release_detach ||
                      inside_wall ? 0.0f : 1.0f));
                ghost_wallride = 0;
                ghost_wall_miss = 0;
                ghost_wall_pitch = 0.0f;
                ghost_wall_speed = 0.0f;
                ghost_wall_angle = 0.0f;
            } else {
                /* steer in the wall plane */
                c2(N_GET_CONTROL_NORMAL, AI(0), AI(59));
                float steer = res_f();
                if (c2(N_IS_CONTROL_PRESSED, AI(0), AI(63)) ||
                    c2(N_IS_CONTROL_PRESSED, AI(2), AI(63)))
                    steer -= 1.0f;
                if (c2(N_IS_CONTROL_PRESSED, AI(0), AI(64)) ||
                    c2(N_IS_CONTROL_PRESSED, AI(2), AI(64)))
                    steer += 1.0f;
                if (steer < -1.0f) steer = -1.0f;
                if (steer > 1.0f) steer = 1.0f;
                ghost_wall_angle += steer * 1.2f;
                /* v400 tanpa steer saat roda depan naik:
                   angle melurus ke atas tembok pelan-pelan
                   (entry miring/sejajar belok nempel) */
                if (steer > -0.1f && steer < 0.1f &&
                    ghost_wall_pitch < 87.0f) {
                    if (ghost_wall_angle > 2.0f)
                        ghost_wall_angle -= 2.0f;
                    else if (ghost_wall_angle < -2.0f)
                        ghost_wall_angle += 2.0f;
                    else
                        ghost_wall_angle = 0.0f;
                }
                if (ghost_wall_angle < -85.0f)
                    ghost_wall_angle = -85.0f;
                if (ghost_wall_angle > 85.0f)
                    ghost_wall_angle = 85.0f;
                /* v400 naik: gas + analog bawah; turun
                   nempel tembok: rem atau analog atas */
                if (throttle) ghost_wall_speed += 0.25f;
                if (lean_down) ghost_wall_speed += 0.20f;
                if (brake) ghost_wall_speed -= 0.35f;
                if (lean_up) ghost_wall_speed -= 0.30f;
                if (!throttle && !lean_down && !brake &&
                    !lean_up) {
                    if (ghost_wall_speed > 0.0f) {
                        ghost_wall_speed -= 0.10f;
                        if (ghost_wall_speed < 0.0f)
                            ghost_wall_speed = 0.0f;
                    } else if (ghost_wall_speed < 0.0f) {
                        ghost_wall_speed += 0.10f;
                        if (ghost_wall_speed > 0.0f)
                            ghost_wall_speed = 0.0f;
                    }
                }
                if (ghost_wall_speed > 24.0f)
                    ghost_wall_speed = 24.0f;
                if (ghost_wall_speed < -10.0f)
                    ghost_wall_speed = -10.0f;
                /* v399 pitch ikut frame time: 300
                   derajat/detik di fps berapa pun (lama
                   8/frame = cuma 240/detik di 30 fps,
                   motor keburu nabrak sebelum tegak) */
                if (ghost_wall_pitch < 87.0f) {
                    c0(N_GET_FRAME_TIME);
                    float dt = res_f();
                    if (dt < 0.008f) dt = 0.008f;
                    if (dt > 0.040f) dt = 0.040f;
                    ghost_wall_pitch += 300.0f * dt;
                    if (ghost_wall_pitch > 87.0f)
                        ghost_wall_pitch = 87.0f;
                }
                /* v400 rotasi quaternion basis tembok:
                   bawah motor nempel tembok, roda depan
                   naik mengikuti pitch, bukan Euler yang
                   tandanya belum terbukti */
                ghost_wall_set_rotation(veh);
                /* v344 HARD contact, every tick: position
                   is corrected along the wall normal so the
                   origin sits exactly at ride height off
                   the probed surface point -- both tires
                   touch the wall, no air gap, no spring lag.
                   Velocity is tangent to the wall ONLY
                   (normal component exactly zero): gravity
                   effectively rotated 90 degrees, the wall
                   is the road. Correction is clamped per
                   tick so a probe jump cannot teleport. */
                if (on_wall) {
                    /* v399 ride dist ikut pitch: datar
                       ban depan ~1,15 m di depan origin,
                       tegak patch ban ~0,50 m dari origin.
                       Koreksi HANYA mendorong keluar bila
                       terlalu dekat (anti-tembus, kuat);
                       menarik masuk hanya sesudah pitch
                       >80 dan pelan. Lama target tetap
                       0,40 menarik motor menembus dinding
                       selama transisi = nabrak. */
                    float prad0 = ghost_wall_pitch *
                                  0.0174533f;
                    float ride = 0.50f +
                        0.65f * ghost_cos(prad0);
                    float corr = ride - dist;
                    if (corr > 0.0f) {
                        if (corr > 0.50f) corr = 0.50f;
                    } else if (ghost_wall_pitch > 80.0f) {
                        if (corr < -0.08f) corr = -0.08f;
                    } else {
                        corr = 0.0f;
                    }
                    if (corr != 0.0f)
                        c8(N_SET_ENTITY_COORDS, AI(veh),
                           AF(px + ghost_wall_nx * corr),
                           AF(py + ghost_wall_ny * corr),
                           AF(pz),
                           AI(0), AI(0), AI(0), AI(1));
                }
                float rad = ghost_wall_angle * 0.0174533f;
                float ca = ghost_cos(rad), sa = ghost_sin(rad);
                float tx = -ghost_wall_ny, ty = ghost_wall_nx;
                /* v367 velocity berputar mengikuti pitch:
                   awal maju ke tembok, makin tegak makin
                   naik; speed negatif (rem) = turun tembok
                   nempel seperti film, bukan jatuh/terbang */
                float prad = ghost_wall_pitch * 0.0174533f;
                float pf = ghost_cos(prad);
                float pu = ghost_sin(prad);
                if (ghost_wall_speed < 0.0f) pf = 0.0f;
                /* v399 komponen ke dinding: selama transisi
                   ikut pitch, tapi berhenti mendorong
                   begitu sudah di ride distance (clamp
                   posisi yang menahan, bukan tabrakan);
                   sesudah tegak tekan pelan ke permukaan
                   biar ban nempel, menjauh bila terlalu
                   dekat. */
                /* v402 approach control di semua pitch:
                   masuk tembok hanya secepat jarak ke
                   ride, melambat berhenti di ride, tidak
                   pernah menyeberang muka tembok. Lama
                   vn=pf*speed + SET_VEHICLE_FORWARD_SPEED
                   menimpa velocity mendorong motor masuk
                   tembok selama pitch naik = nabrak. */
                float ride2 = 0.50f + 0.65f * pf;
                float vn_into = 0.0f;
                if (on_wall) {
                    vn_into = (dist - ride2) * 4.0f;
                    if (vn_into > 3.5f) vn_into = 3.5f;
                    if (vn_into < -2.5f) vn_into = -2.5f;
                }
                c2(N_SET_VEHICLE_GRAVITY, AI(veh), AI(0));
                c4(N_SET_ENTITY_VELOCITY, AI(veh),
                   AF(tx * sa * ghost_wall_speed -
                      ghost_wall_nx * vn_into),
                   AF(ty * sa * ghost_wall_speed -
                      ghost_wall_ny * vn_into),
                   AF(ca * pu * ghost_wall_speed));
                /* v402 SET_VEHICLE_FORWARD_SPEED dihapus:
                   dia menimpa velocity di atas jadi
                   forward*speed masuk tembok */
            }
        } else if (tick_count % 30 == 0) {
            c2(N_SET_VEHICLE_GRAVITY, AI(veh), AI(1));
        }
    }
}

/* v343 (user 21 Dec 2026 10:08 WIB): NOS on OTHER
   vehicles (cars / other bikes) imitates the Ghost
   Rider exhaust: a SMALL rainbow flame at the exhaust
   while the NOS button is held, off on release. Java
   onNosTouch sends nativeMenyooNav 60 (press) / 61
   (release); the Arkael NOS mechanic itself (ext:vehnos
   to libshv_ext) is unchanged. Two small ent_sht_flame
   slots (dual exhaust on cars, one on bikes) at the
   model rear from GET_MODEL_DIMENSIONS, scale 0.20 like
   the v342 ghost exhaust, colour cycled through a
   rainbow palette with SET_PARTICLE_FX_LOOPED_COLOUR.
   The daemon in Mode Ghost Rider keeps its own ghost
   exhaust and is excluded here, so no double flame. */
#define NOS_FX 4
static void nos_hook_clear(void);
static int nos_fx[NOS_FX];
static int nos_smoke[NOS_FX];
static int nos_core[NOS_FX];   /* v388 percikan nitrous knalpot */
static int nos_fx_veh;
static int nos_fx_colour;
static int nos_logged;
/* v397 percikan sesudah lepas NOS (user 21 Dec 2026
   17:27 WIB: percikan api setelah nos hilang).
   v390 percikan itu sisa partikel looped yang mati
   sendiri sesudah STOP; sesudah skala torch turun
   0,30 -> 0,20 dan awan diperbesar (v393-v396) sisa
   itu tidak kelihatan lagi. Sekarang eksplisit:
   posisi lubang terakhir disimpan tiap tick, saat
   Nos dilepas burst cinder + elec fire non-looped
   di tiap lubang knalpot, jadi percikan selalu ada
   dan tidak tergantung sisa looped. */
static float nos_last_holes[NOS_FX][3];
static int nos_last_nh;
static void nos_release_sparks(int veh) {
    if (!veh || !nos_last_nh) return;
    if (!c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core")))
        return;
    for (int i = 0; i < nos_last_nh && i < NOS_FX; i++) {
        c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS,
           AI(veh), AF(nos_last_holes[i][0]),
           AF(nos_last_holes[i][1] - 0.10f),
           AF(nos_last_holes[i][2]));
        float wx = *(float *)(result_buf + 0);
        float wy = *(float *)(result_buf + 8);
        float wz = *(float *)(result_buf + 0x10);
        c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
        u64 v[11] = { AS("ent_amb_fbi_cinder"),
                      AF(wx), AF(wy), AF(wz),
                      AF(100.0f), AF(0.0f), AF(0.0f),
                      AF(0.90f), AI(0), AI(0), AI(0) };
        calln(N_START_PARTICLE_FX_NON_LOOPED_AT_COORD,
              11, v);
        c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
        u64 w[11] = { AS("ent_dst_elec_fire_sp"),
                      AF(wx), AF(wy), AF(wz),
                      AF(100.0f), AF(0.0f), AF(0.0f),
                      AF(0.45f), AI(0), AI(0), AI(0) };
        calln(N_START_PARTICLE_FX_NON_LOOPED_AT_COORD,
              11, w);
    }
    LOGI("nos release sparks holes=%d", nos_last_nh);
}
static void nos_flame_stop(void) {
    nos_hook_clear();
    for (int i = 0; i < NOS_FX; i++) {
        if (nos_fx[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED, AI(nos_fx[i]), AI(0));
            nos_fx[i] = 0;
        }
        if (nos_smoke[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED,
               AI(nos_smoke[i]), AI(0));
            nos_smoke[i] = 0;
        }
        if (nos_core[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED,
               AI(nos_core[i]), AI(0));
            nos_core[i] = 0;
        }
    }
    nos_fx_veh = 0;
}

/* v396 warna NOS bikin sendiri (user 21 Dec 2026
   17:21 WIB: bikin sendiri warnanya). Audit v395:
   SET_PARTICLE_FX_LOOPED_COLOUR hanya MENGALIKAN warna
   asli efek, api torch oranye dikali biru tidak jadi
   biru; awan smoulder yang bisa ditint terbukti tidak
   terlihat (v388/v391). Mod PC Nitro For All Vehicle
   (gta5-mods, ScriptHookVDotNet, level nitro + flamed
   PTFX) dicek: DLL PC tidak jalan di Android, tidak
   ada kode warna yang bisa dipakai. Jalur nyata:
   hook ptxu_Colour::UpdatePoint, metode hook dari
   D4 Trainer 2.5.1 (GPL-3.0, credit di BUILD_NOTES),
   kode di bawah ditulis sendiri untuk Arkael.
   Offset diverifikasi dari engine Arkael sendiri
   (libgtav_173.so + libgtav.so lokal): vtable
   _ZTVN4rage11ptxu_ColourE slot 15 = UpdatePoint,
   dan hash map script PTFX dari disassembly
   CommandUpdatePtFxColour (buckets/numBuckets,
   key 0x10000000+handle, node key+0 val+8 next+0x10,
   instance di val+0x20). Profil hanya dipakai bila
   slot vtable di memori persis base+UpdatePoint
   profil itu; tidak cocok = hook tidak dipasang,
   warna jatuh ke tint v395, game tetap jalan.
   Tiap lapisan NOS (inti/tengah/ekor tiap lubang)
   didaftarkan instance + warna paletnya sendiri,
   jadi campuran benar-benar tiga warna bersamaan.
   Saat hook aktif SET_COLOUR dikirim putih netral
   supaya warna asli tidak dikalikan hancur dulu. */
extern int mprotect(void *addr, u64 len, int prot);
extern long sysconf(int name);
#define NOS_HOOK_MAX 12
static volatile u64 nos_hook_inst[NOS_HOOK_MAX];
static volatile u32 nos_hook_rgb[NOS_HOOK_MAX];
static volatile int nos_hook_active;
static int nos_hook_state;   /* 0 belum, 1 aktif, -1 gagal */
static u64 nos_buckets_off, nos_numbuckets_off;
typedef void (*ptxu_update_fn)(void *self, void *params);
static ptxu_update_fn nos_orig_update;
static u32 nos_recolour(u32 orig, u32 rgb) {
    u32 a = (orig >> 24) & 0xffu;
    if (!a) return orig;
    u32 r0 = (orig >> 16) & 0xffu;
    u32 g0 = (orig >> 8) & 0xffu;
    u32 b0 = orig & 0xffu;
    u32 lum = r0 > g0 ? r0 : g0;
    if (b0 > lum) lum = b0;
    if (!lum) return orig;
    /* angkat midtone supaya warna pilihan jelas,
       alpha dan terang-gelap api asli dipertahankan */
    if (lum < 210u) lum += (210u - lum) >> 1;
    u32 nr = (lum * ((rgb >> 16) & 0xffu) + 127u) / 255u;
    u32 ng = (lum * ((rgb >> 8) & 0xffu) + 127u) / 255u;
    u32 nb = (lum * (rgb & 0xffu) + 127u) / 255u;
    if (nr > 255u) nr = 255u;
    if (ng > 255u) ng = 255u;
    if (nb > 255u) nb = 255u;
    return (a << 24) | (nr << 16) | (ng << 8) | nb;
}
static void nos_ptxu_hook(void *self, void *params) {
    if (nos_orig_update) nos_orig_update(self, params);
    if (!nos_hook_active || !params) return;
    u64 inst = *(u64 *)params;
    if (!inst) return;
    for (int i = 0; i < NOS_HOOK_MAX; i++) {
        if (nos_hook_inst[i] != inst) continue;
        char *sb = *(char **)((char *)params + 0x10);
        if (!sb) return;
        u32 *col = (u32 *)(sb + 0xe0);
        *col = nos_recolour(*col, nos_hook_rgb[i]);
        return;
    }
}
static int nos_patch_slot(u64 slot, u64 fn) {
    long ps = sysconf(39);   /* _SC_PAGESIZE, bionic */
    if (ps < 4096 || ps > 65536) ps = 4096;
    u64 page = slot & ~(u64)(ps - 1);
    if (mprotect((void *)page, (u64)ps, 1 | 2) != 0)
        return 0;
    *(volatile u64 *)slot = fn;
    mprotect((void *)page, (u64)ps, 1);
    return *(volatile u64 *)slot == fn;
}
static int nos_install_hook(void) {
    if (nos_hook_state) return nos_hook_state > 0;
    if (!engine_base) return 0;
    /* {vtable, UpdatePoint, buckets, numBuckets}
       1.73 lalu 1.61, diverifikasi slot15 di memori */
    static const u64 prof[2][4] = {
        { 0x31b9090UL, 0x2b70170UL,
          0x407a648UL, 0x407a650UL },
        { 0x31973f8UL, 0x2b4f8b8UL,
          0x4045808UL, 0x4045810UL }
    };
    for (int i = 0; i < 2; i++) {
        u64 slot = engine_base + prof[i][0] + 15 * 8;
        if (*(volatile u64 *)slot !=
            engine_base + prof[i][1])
            continue;
        nos_orig_update =
            (ptxu_update_fn)(engine_base + prof[i][1]);
        nos_buckets_off = prof[i][2];
        nos_numbuckets_off = prof[i][3];
        if (!nos_patch_slot(slot, (u64)nos_ptxu_hook)) {
            nos_orig_update = 0;
            nos_hook_state = -1;
            LOGW("nos colour hook patch gagal profil %d", i);
            return 0;
        }
        nos_hook_state = 1;
        LOGI("nos colour hook aktif profil %d", i);
        return 1;
    }
    nos_hook_state = -1;
    LOGW("nos colour hook tidak cocok engine ini");
    return 0;
}
static u64 nos_resolve_inst(int handle) {
    if (!engine_base || handle <= 0 ||
        !nos_buckets_off)
        return 0;
    u16 num = *(volatile u16 *)(engine_base +
                                nos_numbuckets_off);
    if (!num || num > 8192) return 0;
    u64 *buckets = *(u64 *volatile *)(engine_base +
                                      nos_buckets_off);
    if (!buckets) return 0;
    u64 key = 0x10000000ULL + (u64)(u32)handle;
    char *node = (char *)buckets[key % num];
    for (int guard = 0; node && guard < 64; guard++) {
        if (*(u64 *)node == key) {
            char *val = *(char **)(node + 8);
            if (!val) return 0;
            return *(u64 *)(val + 0x20);
        }
        node = *(char **)(node + 0x10);
    }
    return 0;
}
static void nos_hook_register(int idx, int handle,
                              const float rgb[3]) {
    if (idx < 0 || idx >= NOS_HOOK_MAX || !handle)
        return;
    u32 packed =
        ((u32)(rgb[0] * 255.0f) << 16) |
        ((u32)(rgb[1] * 255.0f) << 8) |
        (u32)(rgb[2] * 255.0f);
    nos_hook_rgb[idx] = packed;
    u64 inst = nos_resolve_inst(handle);
    if (inst) nos_hook_inst[idx] = inst;
}
static void nos_hook_clear(void) {
    nos_hook_active = 0;
    for (int i = 0; i < NOS_HOOK_MAX; i++)
        nos_hook_inst[i] = 0;
}
/* hook aktif = putih netral, hook gagal = tint v395 */
static void nos_set_colour(int handle,
                           const float rgb[3]) {
    if (nos_hook_state > 0)
        c5(N_SET_PARTICLE_FX_LOOPED_COLOUR, AI(handle),
           AF(1.0f), AF(1.0f), AF(1.0f), AI(0));
    else
        c5(N_SET_PARTICLE_FX_LOOPED_COLOUR, AI(handle),
           AF(rgb[0]), AF(rgb[1]), AF(rgb[2]), AI(0));
}
static void tick_nos_flame(int ped) {
    /* v393 anti-FC: ped/kendaraan basi sesudah
       despawn/respawn/loading tidak disentuh */
    if (!ped || !c1(N_DOES_ENTITY_EXIST, AI(ped))) {
        if (nos_fx_veh) nos_flame_stop();
        nos_logged = 0;
        return;
    }
    int veh = cur_vehicle(ped);
    if (veh && !c1(N_DOES_ENTITY_EXIST, AI(veh)))
        veh = 0;
    if (!ghost_daemon_hash)
        ghost_daemon_hash = (u32)c1(N_GET_HASH_KEY, AS("daemon"));
    /* v389 asset PTFX dimuat duluan saat supir di
       kendaraan, jadi api langsung keluar saat Nos
       ditekan (cek asset sebelum dipakai) */
    if (veh && !c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core")))
        c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core"));
    int want = nos_pressed && veh &&
        c3(N_GET_PED_IN_VEHICLE_SEAT, AI(veh), AI(-1), AI(0)) == ped &&
        !(ghost_mode_on &&
          (u32)c1(N_GET_ENTITY_MODEL, AI(veh)) == ghost_daemon_hash);
    if (!want) {
        if (nos_fx_veh) {
            /* v388 lepas tombol Nos = dorongan mati */
            c2(N_SET_VEHICLE_BOOST_ACTIVE,
               AI(nos_fx_veh), AI(0));
            /* v397 percikan api sesudah lepas, eksplisit */
            nos_release_sparks(nos_fx_veh);
            nos_flame_stop();
        }
        nos_logged = 0;
        return;
    }
    if (nos_fx_veh && nos_fx_veh != veh) {
        c2(N_SET_VEHICLE_BOOST_ACTIVE,
           AI(nos_fx_veh), AI(0));
        nos_release_sparks(nos_fx_veh);
        nos_flame_stop();
    }
    nos_fx_veh = veh;
    /* v388 Nitrous Boost: tombol Nos ditahan supir =
       mobil dapat dorongan kecepatan (native boost
       game, sama jalur Race Boost Menyoo). */
    c2(N_SET_VEHICLE_BOOST_ACTIVE, AI(veh), AI(1));
    nos_install_hook();
    nos_hook_active = nos_hook_state > 0;
    if (!c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core"))) {
        c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core"));
        return;
    }
    int model = c1(N_GET_ENTITY_MODEL, AI(veh));
    int bike = c1(N_IS_THIS_MODEL_A_BIKE, AI(model));
    unsigned char mn[24], mx[24];
    for (int i = 0; i < 24; i++) mn[i] = mx[i] = 0;
    {
        void *outs[2] = { mn, mx };
        u64 ga[3] = { AI(model), AS(mn), AS(mx) };
        calln_outs(N_GET_MODEL_DIMENSIONS, 3, ga, outs, 2);
    }
    float minx = *(float *)(mn + 0), miny = *(float *)(mn + 8);
    float minz = *(float *)(mn + 16);
    float maxx = *(float *)(mx + 0);
    float rear_y = miny + 0.02f;
    if (rear_y > -0.6f) rear_y = bike ? -1.0f : -2.1f;
    /* v351 fallback only when the vehicle has no usable
       exhaust bone: LOW at the rear, below the origin
       (minz is the model bottom; v350 clamped z above
       the origin = trunk height, the reported bug).
       Blows backward (rotX 90 = -Y local), never up. */
    float ez = minz + 0.18f;
    if (ez < -0.55f) ez = -0.55f;
    if (ez > -0.12f) ez = -0.12f;
    float half_w = maxx > -minx ? maxx : -minx;
    float ex = half_w * 0.62f;
    if (ex < 0.28f) ex = 0.28f;
    if (ex > 0.68f) ex = 0.68f;
    /* v351 colour automatic by itself, not red only:
       blue/cyan/purple/pink/green/gold cycling, second
       exhaust offset in the cycle */
    /* v356 reference pictures: pink / purple / blue /
       red coloured smoke cloud, automatic cycling */
    /* v388 api nitrous PC: ungu/pink/oranye saja */
    /* v394 warna dari menu Opsi Kendaraan baris Warna
       NOS; preset 0 = palet v393 persis. */
    const float (*palette)[3] = NOS_COL_PAL[
        nos_colour >= 0 && nos_colour < NOS_COL_COUNT
            ? nos_colour : 0];
    /* v395 restart handle saat warna diganti (pola
       v386): handle lama dibuang, spawn ulang di tick
       ini juga lahir dengan warna preset baru. */
    if (nos_colour_dirty ||
        nos_colour_applied != nos_colour) {
        nos_colour_dirty = 0;
        nos_colour_applied = nos_colour;
        nos_flame_stop();
        nos_fx_veh = veh;
        LOGI("nos colour restart %d", nos_colour);
    }
    /* v390 warna NYAMPUR bersamaan, tidak diganti
       satu-satu lagi: palette[0] ungu ekor asap,
       palette[1] pink awan belakang api,
       palette[2] oranye inti api mulut knalpot */
    /* v354: flame + thin smoke at EVERY exhaust hole
       of this vehicle (quad = 2 left + 2 right, all
       four lit), entity-space rotX 100 spraying
       backward horizontal, never up. No bone at all:
       one low rear fallback hole. */
    float holes[EXHAUST_MAX][3];
    int nh = exhaust_holes(veh, holes);
    if (!nos_logged) {
        nos_logged = 1;
        LOGI("nos fx veh=%d holes=%d core=1", veh, nh);
    }
    if (nh == 0) {
        nh = 1;
        holes[0][0] = bike ? 0.16f : -ex;
        holes[0][1] = rear_y;
        holes[0][2] = ez;
    }
    /* v397 simpan lubang untuk percikan saat lepas */
    nos_last_nh = nh < NOS_FX ? nh : NOS_FX;
    for (int i = 0; i < nos_last_nh; i++) {
        nos_last_holes[i][0] = holes[i][0];
        nos_last_holes[i][1] = holes[i][1];
        nos_last_holes[i][2] = holes[i][2];
    }
    for (int i = 0; i < NOS_FX; i++) {
        int slot_want = i < nh;
        float ox = slot_want ? holes[i][0] : 0.0f;
        float oy = slot_want ? holes[i][1] : 0.0f;
        float oz = slot_want ? holes[i][2] : 0.0f;
        if (nos_fx[i] &&
            !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST, AI(nos_fx[i])))
            nos_fx[i] = 0;
        if (nos_smoke[i] &&
            !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                AI(nos_smoke[i])))
            nos_smoke[i] = 0;
        if (nos_core[i] &&
            !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                AI(nos_core[i])))
            nos_core[i] = 0;
        if (!slot_want) {
            if (nos_fx[i]) {
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(nos_fx[i]), AI(0));
                nos_fx[i] = 0;
            }
            if (nos_smoke[i]) {
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(nos_smoke[i]), AI(0));
                nos_smoke[i] = 0;
            }
            if (nos_core[i]) {
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(nos_core[i]), AI(0));
                nos_core[i] = 0;
            }
            continue;
        }
        if (!nos_fx[i]) {
            /* v356 (user 21 Dec 2026 11:19 WIB, reference
               pictures): NOS is a SHORT coloured smoke
               cloud spraying back-and-down out of the
               exhaust hole -- pink/purple/red puffs --
               NOT a fire column up. The flamethrower jet
               effect is removed from NOS entirely; the
               cloud sits just behind and below the lip. */
            c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
            /* v389 kode sama api knalpot Ghost Rider
               (tick_ghost_bike slot 0, terbukti tampil):
               ent_amb_torch_fire skala 0,30 di lubang
               knalpot asli, rotX 100 menyembur belakang.
               Jangan rubah-rubah. */
            u64 v[12] = { AS("ent_amb_torch_fire"),
                          AI(veh),
                          AF(ox), AF(oy), AF(oz),
                          AF(100.0f), AF(0.0f), AF(0.0f),
                          /* v397 pendek seperti gambar:
                             0,20 masih garis panjang saat
                             mobil jalan, turun ke 0,14 */
                          AF(0.14f), AI(0), AI(0), AI(0) };
            calln(N_START_PARTICLE_FX_LOOPED_ON_ENTITY,
                  12, v);
            nos_fx[i] = res_i();
            if (nos_fx[i]) {
                nos_set_colour(nos_fx[i], palette[2]);
                nos_hook_register(i * 3 + 2, nos_fx[i],
                                  palette[2]);
            }
        }
        if (!nos_smoke[i]) {
            /* v390 ekor asap UNGU tipis di belakang,
               nyampur dengan pink + oranye bersamaan */
            c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
            u64 v[12] = { AS("ent_amb_fbi_smoulder_sm"),
                          AI(veh),
                          AF(ox), AF(oy - 0.18f),
                          AF(oz - 0.02f),
                          AF(100.0f), AF(0.0f), AF(0.0f),
                          AF(1.15f), AI(0), AI(0), AI(0) };
            calln(N_START_PARTICLE_FX_LOOPED_ON_ENTITY,
                  12, v);
            nos_smoke[i] = res_i();
            if (nos_smoke[i]) {
                c2(N_SET_PARTICLE_FX_LOOPED_ALPHA,
                   AI(nos_smoke[i]), AF(0.95f));
                nos_set_colour(nos_smoke[i], palette[0]);
                nos_hook_register(i * 3, nos_smoke[i],
                                  palette[0]);
            }
        }
        if (!nos_core[i]) {
            /* v390 awan PINK nempel belakang inti api,
               tumpang tindih ungu + oranye = nyampur */
            c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
            u64 v[12] = { AS("ent_amb_fbi_smoulder_sm"),
                          AI(veh),
                          AF(ox), AF(oy - 0.05f),
                          AF(oz - 0.01f),
                          AF(100.0f), AF(0.0f), AF(0.0f),
                          AF(1.10f), AI(0), AI(0), AI(0) };
            calln(N_START_PARTICLE_FX_LOOPED_ON_ENTITY,
                  12, v);
            nos_core[i] = res_i();
            if (nos_core[i]) {
                c2(N_SET_PARTICLE_FX_LOOPED_ALPHA,
                   AI(nos_core[i]), AF(1.00f));
                nos_set_colour(nos_core[i], palette[1]);
                nos_hook_register(i * 3 + 1, nos_core[i],
                                  palette[1]);
            }
        }
        /* v390 tiga warna tetap bersamaan tiap tick,
           tidak bergilir: oranye inti, pink tengah,
           ungu ekor -- nyampur seperti gambar */
        if (nos_fx[i]) {
            nos_set_colour(nos_fx[i], palette[2]);
            nos_hook_register(i * 3 + 2, nos_fx[i],
                              palette[2]);
        }
        if (nos_core[i]) {
            nos_set_colour(nos_core[i], palette[1]);
            nos_hook_register(i * 3 + 1, nos_core[i],
                              palette[1]);
        }
        if (nos_smoke[i]) {
            nos_set_colour(nos_smoke[i], palette[0]);
            nos_hook_register(i * 3, nos_smoke[i],
                              palette[0]);
        }
        /* keep every jet aimed backward out of its
           own hole, horizontal, never up */
        if ((tick_count % 6) == 0) {
            if (nos_fx[i]) {
                u64 ov[7] = { AI(nos_fx[i]), AF(ox),
                              AF(oy), AF(oz),
                              AF(100.0f), AF(0.0f),
                              AF(0.0f) };
                calln(N_SET_PARTICLE_FX_LOOPED_OFFSETS,
                      7, ov);
            }
            if (nos_smoke[i]) {
                u64 ov[7] = { AI(nos_smoke[i]), AF(ox),
                              AF(oy - 0.18f),
                              AF(oz - 0.02f),
                              AF(100.0f), AF(0.0f),
                              AF(0.0f) };
                calln(N_SET_PARTICLE_FX_LOOPED_OFFSETS,
                      7, ov);
            }
            if (nos_core[i]) {
                u64 ov[7] = { AI(nos_core[i]), AF(ox),
                              AF(oy - 0.05f),
                              AF(oz - 0.01f),
                              AF(100.0f), AF(0.0f),
                              AF(0.0f) };
                calln(N_SET_PARTICLE_FX_LOOPED_OFFSETS,
                      7, ov);
            }
        }
    }
}
/* v345 blue vehicle sparks (user 21 Dec 2026 10:20-10:21
   WIB): electric-like sparks ON the vehicle, menu toggle
   in Vehicle Options, any car/bike (not only Ghost
   Rider), colour changes automatically by itself, and
   sparks sit at the wheels/exhaust while driving -- not
   random in the air. Slots: rear-left wheel, rear-right
   wheel, front-left wheel, front-right wheel (bike: rear
   + front centre + exhaust). Only while moving. */
static void blue_spark_stop(void) {
    for (int i = 0; i < 4; i++) {
        if (blue_spark_fx[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED, AI(blue_spark_fx[i]),
               AI(0));
            blue_spark_fx[i] = 0;
        }
    }
    blue_spark_veh = 0;
}
static void tick_blue_spark(int ped) {
    if (!t_blue_spark) {
        if (blue_spark_veh) blue_spark_stop();
        return;
    }
    int veh = cur_vehicle(ped);
    if (!veh) {
        if (blue_spark_veh) blue_spark_stop();
        return;
    }
    if (blue_spark_veh && blue_spark_veh != veh)
        blue_spark_stop();
    blue_spark_veh = veh;
    c1(N_GET_ENTITY_SPEED, AI(veh));
    float spd = res_f();
    if (spd < 2.0f) {           /* only while driving */
        for (int i = 0; i < 4; i++)
            if (blue_spark_fx[i]) {
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(blue_spark_fx[i]), AI(0));
                blue_spark_fx[i] = 0;
            }
        return;
    }
    if (!c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core"))) {
        c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core"));
        return;
    }
    int model = c1(N_GET_ENTITY_MODEL, AI(veh));
    int bike = c1(N_IS_THIS_MODEL_A_BIKE, AI(model));
    unsigned char mn[24], mx[24];
    for (int i = 0; i < 24; i++) mn[i] = mx[i] = 0;
    {
        void *outs[2] = { mn, mx };
        u64 ga[3] = { AI(model), AS(mn), AS(mx) };
        calln_outs(N_GET_MODEL_DIMENSIONS, 3, ga, outs, 2);
    }
    float minx = *(float *)(mn + 0), miny = *(float *)(mn + 8);
    float minz = *(float *)(mn + 16);
    float maxx = *(float *)(mx + 0), maxy = *(float *)(mx + 8);
    float half_w = maxx > -minx ? maxx : -minx;
    if (half_w < 0.2f || half_w > 1.6f) half_w = bike ? 0.18f : 0.85f;
    float rear_y = miny + 0.45f;
    if (rear_y > -0.5f) rear_y = bike ? -0.85f : -1.45f;
    float front_y = maxy - 0.45f;
    if (front_y < 0.5f) front_y = bike ? 0.85f : 1.45f;
    /* v351 wheel contact / exhaust LOW below the origin
       (minz = model bottom), same trunk-height bug */
    float wz = minz + 0.12f;
    if (wz < -0.60f) wz = -0.60f;
    if (wz > -0.10f) wz = -0.10f;
    float off[4][3] = {
        { -half_w, rear_y, wz },
        { half_w, rear_y, wz },
        { -half_w, front_y, wz },
        { half_w, front_y, wz }
    };
    if (bike) {
        off[0][0] = 0.0f; off[0][1] = rear_y;
        off[1][0] = 0.16f; off[1][1] = miny + 0.10f;
        off[1][2] = wz + 0.10f;         /* exhaust */
        /* v353: spark on this bike's exhaust bone
           (spawn branch below), offset is fallback */
        off[2][0] = 0.0f; off[2][1] = front_y;
        off[3][0] = 0.0f; off[3][1] = rear_y;
        off[3][2] = wz + 0.15f;
    }
    /* colour changes automatically by itself */
    static const float palette[6][3] = {
        { 0.20f, 0.55f, 1.00f },  /* blue */
        { 0.10f, 0.90f, 1.00f },  /* cyan */
        { 0.55f, 0.25f, 1.00f },  /* purple */
        { 1.00f, 0.25f, 0.80f },  /* pink */
        { 0.20f, 1.00f, 0.55f },  /* green */
        { 1.00f, 0.80f, 0.15f }   /* gold */
    };
    if ((tick_count % 12) == 0)
        blue_spark_colour = (blue_spark_colour + 1) % 6;
    for (int i = 0; i < 4; i++) {
        if (blue_spark_fx[i] &&
            !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                AI(blue_spark_fx[i])))
            blue_spark_fx[i] = 0;
        if (!blue_spark_fx[i]) {
            c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
            int ebone = (bike && i == 1)
                ? exhaust_bone_index(veh, 0) : -2;
            if (ebone >= 0) {
                u64 v[13] = { AS("ent_dst_elec_fire_sp"),
                              AI(veh),
                              AF(0.0f), AF(-0.05f), AF(0.0f),
                              AF(0.0f), AF(0.0f), AF(0.0f),
                              AI(ebone), AF(0.45f),
                              AI(0), AI(0), AI(0) };
                calln(N_START_PARTICLE_FX_LOOPED_ON_ENTITY_BONE,
                      13, v);
            } else {
                u64 v[12] = { AS("ent_dst_elec_fire_sp"),
                              AI(veh),
                              AF(off[i][0]), AF(off[i][1]),
                              AF(off[i][2]),
                              AF(0.0f), AF(0.0f), AF(0.0f),
                              AF(0.45f), AI(0), AI(0), AI(0) };
                calln(N_START_PARTICLE_FX_LOOPED_ON_ENTITY,
                      12, v);
            }
            blue_spark_fx[i] = res_i();
        }
        if (blue_spark_fx[i]) {
            const float *col =
                palette[(blue_spark_colour + i) % 6];
            c5(N_SET_PARTICLE_FX_LOOPED_COLOUR,
               AI(blue_spark_fx[i]), AF(col[0]), AF(col[1]),
               AF(col[2]), AI(0));
        }
    }
}
static void tick_ghost_flame(int ped) {
    if (!ghost_flame_on) return;
    /* v332 (user 21 Dec 2026 08:50 WIB: fell off a building
       on the Ghost Rider bike, long black loading screen).
       Proven from the v331 code: this tick had NO dead/
       dying check, so through death + wasted + respawn
       loading it kept running on the dead ped every tick:
       7 DOES_PARTICLE_FX_LOOPED_EXIST checks, every handle
       the engine killed for loading respawned the same
       tick, a failed spawn (handle 0) retried the next
       tick, and every spawn wrote a LOGI line -- up to
       7 PTFX spawns + 7 log lines per tick competing with
       respawn streaming. Fix: ped dead/dying or gone =
       stop clean (fx stopped/removed, proofs restored)
       and spawn nothing for a 180-tick cooldown covering
       the loading; the dead check runs before the
       cooldown counts down, so a longer load re-arms it.
       Mode stays ON, so the flame returns by itself on
       the respawned ped after the cooldown. */
    if (!ped || !c1(N_DOES_ENTITY_EXIST, AI(ped)) ||
        c2(N_IS_PED_DEAD_OR_DYING, AI(ped), AI(1)) ||
        c2(N_IS_ENTITY_DEAD, AI(ped), AI(0))) {
        if (ghost_flame_ped) {
            ghost_flame_stop();
            LOGI("ghostrid flame stopped: ped dead/loading");
        }
        ghost_flame_cooldown = 180;
        return;
    }
    if (ghost_flame_cooldown > 0) {
        ghost_flame_cooldown--;
        return;
    }
    if (ghost_flame_ped && ghost_flame_ped != ped)
        ghost_flame_stop();
    if (ghost_size_dirty) {
        ghost_size_dirty = 0;
        for (int i = 0; i < GHOST_HEAD_FX; i++)
            for (int layer = 0; layer < 2; layer++) {
                if (ghost_flame_fx[i][layer])
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_flame_fx[i][layer]), AI(0));
                ghost_flame_fx[i][layer] = 0;
                ghost_flame_age[i][layer] = 0;
                ghost_flame_retry[i][layer] = 0;
            }
        for (int i = 0; i < GHOST_SPARK_FX; i++) {
            if (ghost_spark_fx[i])
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(ghost_spark_fx[i]), AI(0));
            ghost_spark_fx[i] = 0;
            ghost_spark_age[i] = 0;
        }
        for (int i = 0; i < GHOST_ZAP_FX; i++) {
            if (ghost_zap_fx[i])
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(ghost_zap_fx[i]), AI(0));
            ghost_zap_fx[i] = 0;
            ghost_zap_age[i] = 0;
        }
        for (int i = 0; i < GHOST_CHAIN_FX; i++) {
            if (ghost_chain_fx[i])
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(ghost_chain_fx[i]), AI(0));
            ghost_chain_fx[i] = 0;
            ghost_chain_age[i] = 0;
        }
        for (int i = 0; i < GHOST_BIKE_FX; i++) {
            if (ghost_bike_fx[i])
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(ghost_bike_fx[i]), AI(0));
            ghost_bike_fx[i] = 0;
        }
        LOGI("ghost flame size applied %d", ghost_flame_size);
    }
    int new_ped = ghost_flame_ped != ped;
    ghost_flame_ped = ped;
    /* v340: layer 1 phase delay armed here, before the
       asset-loaded early return, so a late-loading asset
       cannot collapse both layers onto the same tick */
    if (new_ped)
        for (int i = 0; i < GHOST_HEAD_FX; i++)
            ghost_flame_retry[i][1] = 75 + (i % 3) * 10;
    /* anti-panas: fireproof before the first flame starts,
       then re-assert + extinguish on the D4 30-frame cadence
       so the head flame can never ignite him */
    if (new_ped || tick_count % 30 == 0)
        ghost_proofs(ped, 1, new_ped);
    if (!c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core"))) {
        c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core"));
        return;
    }
    /* v329: read the JulioNIB GhostRiderV v1.2.2.1 file the
       user supplied. Its script GhostRider.net.ndll is
       obfuscated (control-flow flattened, encrypted strings:
       the #US heap holds only 40 strings, no effect name or
       numeric parameter is readable), so the exact asset /
       offset / scale cannot be read from the file and is NOT
       guessed here. What IS readable in the metadata:
       togglePowers, a flames field, the TFXSpawnType enum
       (startOnEntity / startOnPedBone / startOnEntityBone /
       triggerOnPedBone ...), GetBoneIndex/GetBoneCoord and
       IsExplosionProof/IsCollisionProof setters. The blog /
       README flow: Ctrl+G toggle powers, flames on head.
       So the original spawns the head flame ON THE PED BONE
       (startOnPedBone), not as an entity-local ring.
       v327/v328 entity ring made straight pillars behind the
       skull (user video 08:11 WIB). v326 bone flame jetted
       sideways because rotation was zero: ent_sht_flame emits
       along its local +Z, and the head bone +Z points
       horizontal (face direction), while bone +Y runs up the
       neck to the skull. Rotating the effect -90 degrees
       about X maps its +Z onto bone +Y, so the flame rises
       along the skull like the mod pictures. Four small
       bone flames (centre, both sides, back of skull) wrap
       the head; face stays visible. Proofs unchanged. */
    /* v331 (user 21 Dec 2026 08:37 WIB): flame must burn
       continuously while Mode Ghost Rider is ON, with fire
       sparks raining/flying from the head like the mod
       picture. Slots 0-3 keep the v329 bone flame shape
       unchanged. Slots 4-6 are core-asset sparks/embers/
       smoke on the same head bone: ent_amb_fbi_cinder
       (falling cinders), ent_dst_elec_fire_sp (fire
       sparks), ent_amb_fbi_smoulder_sm (smoke wisp).
       Every tick each handle is checked with
       DOES_PARTICLE_FX_LOOPED_EXIST (v330 only checked
       every 30 ticks) and a dead handle respawns the same
       tick. Each slot also refreshes on a staggered age
       limit (stop+respawn same tick, one slot at a time)
       so a looped effect that faded while its handle
       still exists cannot leave the head flameless; the
       other slots keep burning during the refresh.
       Stops only on mode OFF / skin change / original,
       via ghost_flame_stop. */
    /* v345 (user 21 Dec 2026 10:19 WIB, screenshot vs
       original picture): head flame was a coarse orange
       column stuck on top, with BLUE electric sparks
       (ent_dst_elec_fire_sp) in half-skull mode. Original:
       glowing yellow-white full skull, flame wrapping the
       whole skull (jaw, cheekbones, eye sockets) flowing
       up in soft tongues, orange-yellow grading to red,
       small embers, light reflecting on jacket/chain, no
       blue lightning, no hair/skin in full mode.
       Fix within engine PTFX limits: 10 small flame
       emitters wrapped around the skull (jaw, cheeks,
       sides, back, crown) instead of 4 bigger ones, so
       the flame hugs the skull and flows up short; blue
       elec sparks REMOVED from the head, replaced with
       orange cinder embers; per-slot colour tint yellow
       core -> orange -> red-orange outer; alpha softened.
       A flickering orange point light at the head bone
       (DRAW_LIGHT_WITH_RANGE, verified .symtab) makes the
       skull glow and throws light on jacket/spikes/chain.
       Honest limit: engine PTFX sprites cannot match the
       PC picture exactly; this is the closest wrap. */
    /* v353 (audit-api-kepala-v352 + user video
       28o9K6gZfkE Spirit Of Vengeance + "suara masih
       besar kaya angin, sangat kecil aja seperti suara
       NOS, kebesaran bikin lag"): ONE sounded emitter
       only -- slot 3 back-centre ent_sht_flame small
       0.26, like the NOS flame the user calls tiny.
       Every other slot is silent ent_amb_fbi_cinder
       embers wrapping jaw/cheeks/sides/crown, tinted
       pale-yellow core to orange, so the skull glows
       and burns short like the video crown, with no
       stacked fire sound ducking music and no lag
       from 6-20 sounded emitters. Side slots back ON
       (v348 killed them for sound = column), spread
       x +-0.07..0.10, one layer; slot 3 twin layer is
       silent cinder covering its renewal. */
    /* v355 (user 21 Dec 2026 11:11 WIB, screenshot:
       giant flame column detached beside the head up to
       the sky, "api apa? dari tadi sama aja", head must
       look BURNING, not a jet): ent_sht_flame REMOVED
       from the head entirely. It is a flamethrower JET:
       even scale 0.26 its stream is metres long, so one
       slot alone made the detached sky column while the
       silent cinder wrap was invisible. Head now burns
       with ent_amb_torch_fire (core asset, verified in
       the GTA V core PTFX dump: small ambient torch
       flame that rises short and hugs its origin, like
       a head on fire) wrapped jaw/cheeks/sides/back/
       crown at small scale, plus silent cinder embers
       and thin smoke. No jet, no sounded flamethrower
       loop on the head: sound tiny/silent, no lag. */
    static const char *fx_name[GHOST_HEAD_FX] = {
        "ent_amb_torch_fire", "ent_amb_torch_fire",
        "ent_amb_torch_fire", "ent_amb_torch_fire",
        "ent_amb_torch_fire", "ent_amb_torch_fire",
        "ent_amb_torch_fire", "ent_amb_fbi_cinder",
        "ent_amb_fbi_cinder", "ent_amb_torch_fire",
        "ent_amb_fbi_cinder", "ent_amb_fbi_cinder",
        "ent_amb_fbi_cinder", "ent_amb_fbi_smoulder_sm",
        /* v357 front wrap: jaw/cheeks/forehead/crown-front
           + falling cinder, whole skull covered */
        "ent_amb_torch_fire", "ent_amb_torch_fire",
        "ent_amb_torch_fire", "ent_amb_torch_fire",
        "ent_amb_torch_fire", "ent_amb_fbi_cinder"
    };
    /* v342 (user 21 Dec 2026 10:07 WIB, phone screenshot
       vs mod picture): flame was a long pillar in front of
       / above the head; the original burns BEHIND the
       skull, covering it, short, face visible. Bone +Z
       points out of the face, so emitters move to
       negative z (behind the skull) and scales shrink
       so the flame hugs the skull instead of towering.
       Wind tilt still blows it further back on the bike. */
    /* v348 (user 21 Dec 2026 10:32 WIB, phone screenshot):
       flame still in FRONT of the head, original burns
       BEHIND the skull; and the fire sound is too loud,
       music goes small. Phone evidence beats the v342
       axis guess: negative bone z put the emitters on
       the face side and the wind term (oz - back) blew
       the column further forward over the face. Behind
       the skull is POSITIVE bone z here, wind adds +z.
       Sound/lag (user 10:33 WIB: fire sound makes lag,
       like a cooking song): ent_sht_flame carries a
       looping fire sound per emitter; v345 ran 10 flame
       slots x 2 layers = 20 sounded emitters stacked at
       the camera (D4 Ghost Rider runs ONE head flame),
       ducking radio/music and loading the audio/PTFX
       budget. Keep only 3 flame slots (centre, back,
       crown) x 2 layers = 6, larger so the wrap still
       covers the skull, 1 cinder + 1 smoke slot. Total
       head handles 28 -> 10. Renewal 90 -> 150 ticks so
       emitters re-trigger sound far less often. Bike
       lava elec/cinder scales cut too. */
    /* v355 offsets pulled tight onto the skull
       (z 0.04..0.12, was up to 0.18 detached beside
       the head): jaw, cheeks, sides, back, crown */
    static const float off[GHOST_HEAD_FX][3] = {
        { 0.0f, -0.13f, 0.09f },
        { -0.09f, -0.10f, 0.07f },
        { 0.09f, -0.10f, 0.07f },
        { 0.0f, -0.04f, 0.12f },
        { -0.08f, -0.02f, 0.08f },
        { 0.08f, -0.02f, 0.08f },
        { 0.0f, -0.15f, 0.05f },
        { -0.10f, -0.06f, 0.04f },
        { 0.10f, -0.06f, 0.04f },
        { 0.0f, 0.01f, 0.08f },
        { 0.0f, -0.05f, 0.10f },
        { -0.06f, 0.0f, 0.08f },
        { 0.06f, 0.0f, 0.08f },
        { 0.0f, -0.02f, 0.11f },
        /* v357 front of skull (negative z = face side):
           front jaw, front cheeks, forehead, crown-front;
           small + low so face stays visible, flame wraps
           the WHOLE head not only beside/behind */
        { 0.0f, -0.16f, -0.07f },
        { -0.09f, -0.08f, -0.06f },
        { 0.09f, -0.08f, -0.06f },
        { 0.0f, 0.02f, -0.07f },
        { 0.0f, 0.05f, -0.02f },
        { 0.0f, -0.10f, 0.02f }
    };
    /* v349 film flame: thick dense base, tongues widen.
       Same 3 sounded flame slots as v348 (sound/lag cut
       kept); scale up so sprites merge into one body of
       fire instead of a thin dotted pixel column. */
    /* v353 short, skull height: sounded centre 0.26
       (was 0.50 x2 = giant column), silent wrap
       0.26-0.34, embers small */
    /* v355 torch flames small, skull height only */
    static const float scl[GHOST_HEAD_FX] = {
        0.30f, 0.24f, 0.24f, 0.34f, 0.22f, 0.22f, 0.26f,
        0.20f, 0.20f, 0.28f, 0.20f, 0.18f, 0.18f, 0.16f,
        0.22f, 0.20f, 0.20f, 0.20f, 0.24f, 0.26f
    };
    static const float fx_col[GHOST_HEAD_FX][3] = {
        { 1.0f, 0.85f, 0.42f }, { 1.0f, 0.62f, 0.16f },
        { 1.0f, 0.62f, 0.16f }, { 1.0f, 0.90f, 0.55f },
        { 1.0f, 0.35f, 0.05f }, { 1.0f, 0.35f, 0.05f },
        { 1.0f, 0.65f, 0.18f }, { 1.0f, 0.45f, 0.08f },
        { 1.0f, 0.45f, 0.08f }, { 1.0f, 0.32f, 0.04f },
        { 1.0f, 0.50f, 0.10f }, { 1.0f, 0.45f, 0.08f },
        { 1.0f, 0.45f, 0.08f }, { 0.28f, 0.20f, 0.16f },
        { 1.0f, 0.70f, 0.25f }, { 1.0f, 0.55f, 0.12f },
        { 1.0f, 0.55f, 0.12f }, { 1.0f, 0.80f, 0.38f },
        { 1.0f, 0.40f, 0.06f }, { 1.0f, 0.50f, 0.10f }
    };
    /* v340 (user phone test 21 Dec 2026 09:56 WIB: flame
       still on-off-on-off, must burn continuously). Root
       causes proven from the v339 code:
       1. All 9 slots spawned the same tick on a fresh ped
          and the v332 budget allowed only ONE respawn per
          tick, so when the short-lived looped emitters
          expired together the head refilled over 9 ticks
          and visibly blinked every cycle.
       2. SET_PARTICLE_FX_LOOPED_OFFSETS re-aimed every
          handle every tick, even on foot with tilt 0,
          resetting the emitters constantly.
       3. ghost_proofs re-asserted STOP_ENTITY_FIRE every
          30 ticks, snuffing the attached flame on a
          rhythm (fixed above: extinguish on activation
          and stop only).
       Fix: two overlapping layers per slot. Layer 1 starts
       half a renewal period after layer 0; each layer
       renews proactively at its own staggered age
       (90+(i%3)*12 ticks) by stop+respawn the same tick
       while its twin keeps burning, so renewal is never
       visible. A handle the engine kills respawns the
       same tick, ALL of them, no 1/tick budget (the v332
       death/loading cooldown still guards loading).
       Failed spawn retries after 10 ticks, not 60.
       Wind tilt is computed before spawning so a fresh
       handle is born at the current tilt, and offsets
       are only re-pushed when the tilt changed by more
       than 0.25 degrees. Shape (bone 31086, rotX -90,
       offsets on the skull, lava sparks) unchanged;
       layer 1 is offset a touch and scaled 0.85 so the
       overlap wraps the skull instead of doubling one
       emitter. */
    {
        int veh = cur_vehicle(ped);
        float spd = 0.0f;
        if (veh) {
            c1(N_GET_ENTITY_SPEED, AI(veh));
            spd = res_f();
        }
        float target = 0.0f;
        if (spd > 3.0f) {
            /* v367 goyangan api terlalu panjang menyamping
               (user 12:24 WIB): tilt maks 70 -> 38 derajat */
            target = (spd - 3.0f) * 1.6f;
            if (target > 38.0f) target = 38.0f;
        }
        ghost_wind_tilt += (target - ghost_wind_tilt) * 0.08f;
        if (ghost_wind_tilt < 0.05f && target == 0.0f)
            ghost_wind_tilt = 0.0f;
    }
    /* v355 user 11:12 WIB: flame must COVER the head,
       not above it, not beside it, and follow the head
       when it moves/shakes. All slots spawn ON_PED_BONE
       31086 (head bone) so they move with the head;
       wind only leans the short torch flames back a
       little, origin stays glued to the skull (back
       factor halved, was detaching behind the head). */
    float back = ghost_wind_tilt * 0.0008f; /* v367 pendek */
    float gscale = ghost_flame_scale();   /* v362 */
    int spawned = 0;
    for (int i = 0; i < GHOST_HEAD_FX; i++) {
        /* v353 all wrap slots on, staggered renewal;
           back-centre slot 3 renews rarely (240) */
        int period = (i == 3 ? 240 : 150) + (i % 3) * 20;
        for (int layer = 0; layer < (i == 3 ? 2 : 1); layer++) {
            if (ghost_flame_fx[i][layer] &&
                !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                    AI(ghost_flame_fx[i][layer]))) {
                ghost_flame_fx[i][layer] = 0;
                ghost_flame_age[i][layer] = 0;
            }
            if (ghost_flame_fx[i][layer]) {
                ghost_flame_age[i][layer]++;
                if (ghost_flame_age[i][layer] >= period) {
                    /* proactive renewal, twin layer covers */
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_flame_fx[i][layer]), AI(0));
                    ghost_flame_fx[i][layer] = 0;
                    ghost_flame_age[i][layer] = 0;
                }
            }
            if (!ghost_flame_fx[i][layer] && gscale > 0.0f) {
                if (ghost_flame_retry[i][layer] > 0) {
                    ghost_flame_retry[i][layer]--;
                    continue;
                }
                c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
                float ox = off[i][0] +
                    (layer ? (i & 1 ? -0.02f : 0.02f) : 0.0f);
                float oz = off[i][2] +
                    back * (i >= 10 ? 1.4f : 1.0f) +
                    (layer ? 0.04f : 0.0f);
                u64 v[13] = { AS(fx_name[i]), AI(ped),
                              AF(ox), AF(off[i][1]), AF(oz),
                              AF(-90.0f - ghost_wind_tilt),
                              AF(0.0f), AF(0.0f),
                              AI(31086),
                              AF(scl[i] * (layer ? 0.80f : 1.0f) * gscale), /* v386 api menyatu, bukan titik lampu */
                              AI(0), AI(0), AI(0) };
                calln(N_START_PARTICLE_FX_LOOPED_ON_PED_BONE,
                      13, v);
                ghost_flame_fx[i][layer] = res_i();
                if (ghost_flame_fx[i][layer]) {
                    /* v357 colour choice: palette x slot
                       brightness, smoke slot stays smoky */
                    float cr = fx_col[i][0], cg = fx_col[i][1],
                          cb = fx_col[i][2];
                    if (ghost_flame_colour > 0 && i != 13) {
                        /* v386 warna menu persis, steady */
                        cr = GHOST_COL_PAL[ghost_flame_colour][0];
                        cg = GHOST_COL_PAL[ghost_flame_colour][1];
                        cb = GHOST_COL_PAL[ghost_flame_colour][2];
                    }
                    c5(N_SET_PARTICLE_FX_LOOPED_COLOUR,
                       AI(ghost_flame_fx[i][layer]),
                       AF(cr), AF(cg), AF(cb), AI(0));
                    c2(N_SET_PARTICLE_FX_LOOPED_ALPHA,
                       AI(ghost_flame_fx[i][layer]),
                       AF(i == 13 ? 0.45f :
                          (i >= 14 && i <= 17) ? 0.85f :
                          i < 10 ? 1.0f : 0.90f));
                }
                ghost_flame_age[i][layer] = 0;
                spawned++;
                if (!ghost_flame_fx[i][layer])
                    ghost_flame_retry[i][layer] = 10;
            }
        }
    }
    if (new_ped && spawned)
        LOGI("ghostrid head flame on ped=%d slots=%d",
             ped, spawned);
    /* v337 wind: flame blows backwards on the bike, max
       55 degrees at ~28 m/s, smoothed. v340: offsets are
       pushed only when the tilt actually moved (>0.25
       degrees since last push), never reset every tick. */
    {
        float d = ghost_wind_tilt - ghost_wind_applied;
        if (d < 0.0f) d = -d;
        if (d > 0.25f) {
            for (int i = 0; i < GHOST_HEAD_FX; i++)
                for (int layer = 0; layer < 2; layer++) {
                    if (!ghost_flame_fx[i][layer]) continue;
                    float ox = off[i][0] +
                        (layer ? (i & 1 ? -0.02f : 0.02f) : 0.0f);
                    float oz = off[i][2] +
                        back * (i >= 10 ? 1.4f : 1.0f) +
                        (layer ? 0.04f : 0.0f);
                    u64 v[7] = { AI(ghost_flame_fx[i][layer]),
                                 AF(ox), AF(off[i][1]), AF(oz),
                                 AF(-90.0f - ghost_wind_tilt),
                                 AF(0.0f), AF(0.0f) };
                    calln(N_SET_PARTICLE_FX_LOOPED_OFFSETS, 7, v);
                }
            ghost_wind_applied = ghost_wind_tilt;
        }
    }
    /* v365: sengatan listrik di baju Ghost Rider --
       jaket/dada + kedua tangan, satu warna ikut
       Warna Api, bukan warna-warni kaya lampu.
       Runs before ghost_colour_dirty is consumed
       below so a menu colour change recolours the
       live zap handles the same tick. */
    {
        /* v367 efeknya di baju bukan di bawah, kakinya
           juga percikan (user 12:22 WIB): slot dada di
           jaket (y dinaikkan, tidak menggantung di
           bawah), tangan, dan kedua kaki (bone kaki
           14201/52301, pola kPedBones D4) */
        static const int zbone[GHOST_ZAP_FX] = {
            24818, 24818, 24818, 24818, 24818, 24818,
            57005, 18905,   /* chest x6, R hand, L hand */
            14201, 52301    /* L foot, R foot */
        };
        static const float zoff[GHOST_ZAP_FX][3] = {
            { 0.0f, 0.12f, -0.06f }, { -0.20f, 0.16f, 0.0f },
            { 0.20f, 0.16f, 0.0f },  { 0.0f, 0.08f, 0.14f },
            { -0.14f, 0.0f, 0.08f },
            { 0.14f, 0.0f, 0.08f },
            { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.06f, 0.0f }, { 0.0f, 0.06f, 0.0f }
        };
        static const float zscl[GHOST_ZAP_FX] = {
            0.42f, 0.34f, 0.34f, 0.38f, 0.30f, 0.30f,
            0.42f, 0.42f, 0.34f, 0.34f
        };
        const float *zcol =
            GHOST_COL_PAL[ghost_flame_colour];
        if (auto_fx_dirty_ghost) {
            auto_fx_dirty_ghost = 0;
            for (int i = 0; i < GHOST_ZAP_FX; i++) {
                if (ghost_zap_fx[i])
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_zap_fx[i]), AI(0));
                ghost_zap_fx[i] = 0;
                ghost_zap_age[i] = 0;
            }
        }
        for (int i = 0; i < GHOST_ZAP_FX; i++) {
            if (ghost_zap_fx[i] &&
                !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                    AI(ghost_zap_fx[i]))) {
                ghost_zap_fx[i] = 0;
                ghost_zap_age[i] = 0;
            }
            if (gscale <= 0.0f) {
                if (ghost_zap_fx[i]) {
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_zap_fx[i]), AI(0));
                    ghost_zap_fx[i] = 0;
                }
                ghost_zap_age[i] = 0;
                continue;
            }
            if (ghost_zap_fx[i]) {
                ghost_zap_age[i]++;
                if (ghost_zap_age[i] >= 100 + i * 15) {
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_zap_fx[i]), AI(0));
                    ghost_zap_fx[i] = 0;
                    ghost_zap_age[i] = 0;
                }
            }
            if (!ghost_zap_fx[i]) {
                c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
                u64 v[13] = { AS(auto_fx_name(i)),
                              AI(ped),
                              AF(zoff[i][0]), AF(zoff[i][1]),
                              AF(zoff[i][2]),
                              AF(0.0f), AF(0.0f), AF(0.0f),
                              AI(zbone[i]),
                              AF(zscl[i] * gscale *
                                 auto_fx_scale_mul(i)),
                              AI(0), AI(0), AI(0) };
                calln(N_START_PARTICLE_FX_LOOPED_ON_PED_BONE,
                      13, v);
                ghost_zap_fx[i] = res_i();
                if (ghost_zap_fx[i]) {
                    c2(N_SET_PARTICLE_FX_LOOPED_ALPHA,
                       AI(ghost_zap_fx[i]),
                       AF(auto_fx_alpha(i)));
                    c5(N_SET_PARTICLE_FX_LOOPED_COLOUR,
                       AI(ghost_zap_fx[i]),
                       AF(zcol[0]), AF(zcol[1]),
                       AF(zcol[2]), AI(0));
                }
                ghost_zap_age[i] = 0;
            } else if (ghost_colour_dirty) {
                c5(N_SET_PARTICLE_FX_LOOPED_COLOUR,
                   AI(ghost_zap_fx[i]),
                   AF(zcol[0]), AF(zcol[1]),
                   AF(zcol[2]), AI(0));
            }
        }
    }
    /* v386 warna api kepala bukan lampu: ganti warna di
       menu = restart handle kepala + percikan jatuh,
       lahir langsung dengan warna baru (handle lama
       kuning bawaan torch tidak ditint setengah).
       Sesudah itu warna menu diterapkan ulang TIAP tick
       steady satu warna, tidak kedap-kedip dan tidak
       balik kuning. Oranye (0) = gradasi api asli. */
    if (ghost_colour_dirty) {
        ghost_colour_dirty = 0;
        for (int i = 0; i < GHOST_HEAD_FX; i++)
            for (int layer = 0; layer < 2; layer++) {
                if (ghost_flame_fx[i][layer])
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_flame_fx[i][layer]), AI(0));
                ghost_flame_fx[i][layer] = 0;
                ghost_flame_age[i][layer] = 0;
                ghost_flame_retry[i][layer] = 0;
            }
        for (int i = 0; i < GHOST_SPARK_FX; i++) {
            if (ghost_spark_fx[i])
                c2(N_STOP_PARTICLE_FX_LOOPED,
                   AI(ghost_spark_fx[i]), AI(0));
            ghost_spark_fx[i] = 0;
            ghost_spark_age[i] = 0;
        }
        LOGI("ghost flame colour restart %d",
             ghost_flame_colour);
    }
    if (ghost_flame_colour > 0) {
        const float *gc = GHOST_COL_PAL[ghost_flame_colour];
        for (int i = 0; i < GHOST_HEAD_FX; i++) {
            if (i == 13) continue;   /* asap tetap asap */
            for (int layer = 0; layer < 2; layer++)
                if (ghost_flame_fx[i][layer])
                    c5(N_SET_PARTICLE_FX_LOOPED_COLOUR,
                       AI(ghost_flame_fx[i][layer]),
                       AF(gc[0]), AF(gc[1]), AF(gc[2]),
                       AI(0));
        }
    }
    /* v357 percikan api jatuh pas jalan: extra falling
       cinders from the head only while moving on foot or
       on the bike; stopped clean when still */
    {
        int veh2 = cur_vehicle(ped);
        float spd2 = 0.0f;
        c1(N_GET_ENTITY_SPEED, AI(veh2 ? veh2 : ped));
        spd2 = res_f();
        /* v367 efek api jatuh ke bawah nyala terus
           selama kepala nyala (user 12:24 WIB: Ghost
           Rider belum ada efek api jatuh ke bawah),
           bukan hanya pas jalan */
        int moving = gscale > 0.0f;
        (void)spd2;
        static const float sox[GHOST_SPARK_FX] =
            { -0.08f, 0.08f, -0.04f, 0.04f, -0.12f, 0.12f };
        for (int i = 0; i < GHOST_SPARK_FX; i++) {
            if (ghost_spark_fx[i] &&
                !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                    AI(ghost_spark_fx[i]))) {
                ghost_spark_fx[i] = 0;
                ghost_spark_age[i] = 0;
            }
            if (!moving) {
                if (ghost_spark_fx[i]) {
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_spark_fx[i]), AI(0));
                    ghost_spark_fx[i] = 0;
                }
                ghost_spark_age[i] = 0;
                continue;
            }
            if (ghost_spark_fx[i]) {
                ghost_spark_age[i]++;
                if (ghost_spark_age[i] >= 90 + i * 15) {
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_spark_fx[i]), AI(0));
                    ghost_spark_fx[i] = 0;
                    ghost_spark_age[i] = 0;
                }
            }
            if (!ghost_spark_fx[i]) {
                c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
                int smoke_slot = auto_fx_type == 2 ||
                    (auto_fx_type == 4 && i == 1);
                u64 v[13] = { AS(smoke_slot
                                  ? "ent_amb_fbi_smoulder_sm"
                                  : "ent_amb_fbi_cinder"),
                              AI(ped),
                              AF(sox[i]), AF(-0.06f),
                              AF(0.06f + back * 2.2f),
                              AF(-90.0f - ghost_wind_tilt),
                              AF(0.0f), AF(0.0f), AI(31086),
                              AF(0.34f * gscale), AI(0), AI(0), AI(0) };
                calln(N_START_PARTICLE_FX_LOOPED_ON_PED_BONE,
                      13, v);
                ghost_spark_fx[i] = res_i();
                if (ghost_spark_fx[i]) {
                    float cr = 1.0f, cg = 0.50f, cb = 0.10f;
                    if (ghost_flame_colour > 0) {
                        cr = GHOST_COL_PAL[ghost_flame_colour][0];
                        cg = GHOST_COL_PAL[ghost_flame_colour][1];
                        cb = GHOST_COL_PAL[ghost_flame_colour][2];
                    }
                    c5(N_SET_PARTICLE_FX_LOOPED_COLOUR,
                       AI(ghost_spark_fx[i]),
                       AF(cr), AF(cg), AF(cb), AI(0));
                    c2(N_SET_PARTICLE_FX_LOOPED_ALPHA,
                       AI(ghost_spark_fx[i]),
                       AF(smoke_slot ? 0.42f : 0.95f));
                }
                ghost_spark_age[i] = 0;
            }
        }
    }
    /* v366: steady soft point light at the skull (the
       v345 flicker read as a blinking lamp, user 12:12
       WIB); no sin flicker anywhere in auto effects */
    {
        u64 bv[5] = { AI(ped), AI(31086),
                      AF(0.0f), AF(0.0f), AF(0.0f) };
        calln(N_GET_PED_BONE_COORDS, 5, bv);
        float hx = *(float *)(result_buf + 0);
        float hy = *(float *)(result_buf + 8);
        float hz = *(float *)(result_buf + 0x10);
        float inten = 5.5f * gscale;   /* steady, no flicker */
        int lr = 255, lg = 168, lb = 74;
        if (ghost_flame_colour > 0) {
            lr = (int)(GHOST_COL_PAL[ghost_flame_colour][0] * 255.0f);
            lg = (int)(GHOST_COL_PAL[ghost_flame_colour][1] * 255.0f);
            lb = (int)(GHOST_COL_PAL[ghost_flame_colour][2] * 255.0f);
        }
        if (gscale > 0.0f) {   /* v362 Mati: no head glow */
            u64 lv[8] = { AF(hx), AF(hy), AF(hz + 0.05f),
                          AI(lr), AI(lg), AI(lb),
                          AF(4.0f), AF(inten) };
            calln(N_DRAW_LIGHT_WITH_RANGE, 8, lv);
            /* v349 low bounce light: jacket/chain/shoulders/road */
            u64 lv2[8] = { AF(hx), AF(hy), AF(hz - 0.45f),
                           AI(lr), AI(lg / 2), AI(lb / 2),
                           AF(3.5f), AF(inten * 0.35f) };
            calln(N_DRAW_LIGHT_WITH_RANGE, 8, lv2);
        }
    }
    /* v367 rantai nyala pas kepala nyala, nyala besi
       panas bukan nyala lampu (user 12:25 WIB): cinder
       oranye-merah kecil menempel diagonal dada tempat
       rantai, steady, tanpa point light. Mati hanya
       bila Ukuran Api Mati / mode OFF. */
    {
        static const float coff[GHOST_CHAIN_FX][3] = {
            { -0.16f, 0.18f, 0.15f }, { -0.05f, 0.08f, 0.16f },
            { 0.06f, -0.02f, 0.15f }, { 0.16f, -0.12f, 0.13f }
        };
        for (int i = 0; i < GHOST_CHAIN_FX; i++) {
            if (ghost_chain_fx[i] &&
                !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                    AI(ghost_chain_fx[i]))) {
                ghost_chain_fx[i] = 0;
                ghost_chain_age[i] = 0;
            }
            if (gscale <= 0.0f) {
                if (ghost_chain_fx[i]) {
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_chain_fx[i]), AI(0));
                    ghost_chain_fx[i] = 0;
                }
                ghost_chain_age[i] = 0;
                continue;
            }
            if (ghost_chain_fx[i]) {
                ghost_chain_age[i]++;
                if (ghost_chain_age[i] >= 120 + i * 20) {
                    c2(N_STOP_PARTICLE_FX_LOOPED,
                       AI(ghost_chain_fx[i]), AI(0));
                    ghost_chain_fx[i] = 0;
                    ghost_chain_age[i] = 0;
                }
            }
            if (!ghost_chain_fx[i]) {
                c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
                u64 v[13] = { AS("ent_amb_fbi_cinder"),
                              AI(ped),
                              AF(coff[i][0]), AF(coff[i][1]),
                              AF(coff[i][2]),
                              AF(0.0f), AF(0.0f), AF(0.0f),
                              AI(24818),
                              AF(0.20f * gscale),
                              AI(0), AI(0), AI(0) };
                calln(N_START_PARTICLE_FX_LOOPED_ON_PED_BONE,
                      13, v);
                ghost_chain_fx[i] = res_i();
                if (ghost_chain_fx[i]) {
                    /* besi panas: oranye terang ke merah */
                    c5(N_SET_PARTICLE_FX_LOOPED_COLOUR,
                       AI(ghost_chain_fx[i]),
                       AF(1.0f), AF(0.32f), AF(0.05f), AI(0));
                    c2(N_SET_PARTICLE_FX_LOOPED_ALPHA,
                       AI(ghost_chain_fx[i]), AF(0.95f));
                }
                ghost_chain_age[i] = 0;
            }
        }
    }
    tick_ghost_bike(ped);
}
/* v364 efek skin sengatan listrik (user 21 Dec 2026
   11:53 WIB screenshot Phantom Blade biru: bukan efek
   warna-warni gitu, efek percikan seperti sengatan
   kaya Ghost Rider khusus Phantom Blade; skin normal
   efek di tangan ada sengatan pas mukul; perbaiki
   biar gak warna-warni jelek; ganti manual warnanya
   untuk Phantom Blade, banyak fitur efek dan warna).
   v359 rotating rainbow cinder removed entirely.
   Phantom Blade (skin name has "phantom"): electric
   zap ent_dst_elec_fire_sp (core asset, same effect
   as the vehicle blue sparks v345) on body + hands,
   ONE colour picked by hand (Warna Efek Phantom,
   default Biru cyan like the screenshot) and a mode
   picked by hand (Mode Efek Phantom: Sengatan /
   Tangan Saja / Badan Saja / Ledakan Sengatan /
   Mati). Normal add-on skin: no body effect at all,
   only an electric zap on both hands for a moment
   when punching (melee controls 140/141/142 or
   unarmed attack 24). Ghost Rider untouched.
   Silent, no jet ent_sht_flame, light. */
#define SKIN_BODY_FX 6
#define SKIN_FALL_FX 4
#define SKIN_HAND_FX 2
static int skin_body_fx[SKIN_BODY_FX];
static int skin_body_age[SKIN_BODY_FX];
static int skin_fall_fx[SKIN_FALL_FX];
static int skin_fall_age[SKIN_FALL_FX];
static int skin_hand_fx[SKIN_HAND_FX];
static int skin_hand_ticks;
static int skin_fx_ped;
static char skin_fx_name[64];
static int skin_fx_last_ammo = -1;
static u32 skin_fx_last_weapon;
static int skin_fx_shot_ticks;
static void skin_fx_stop_arr(int *fx, int *age, int n) {
    for (int i = 0; i < n; i++) {
        if (fx[i]) {
            c2(N_STOP_PARTICLE_FX_LOOPED, AI(fx[i]), AI(0));
            fx[i] = 0;
        }
        if (age) age[i] = 0;
    }
}
static void skin_effect_stop(void) {
    skin_fx_stop_arr(skin_body_fx, skin_body_age,
                     SKIN_BODY_FX);
    skin_fx_stop_arr(skin_fall_fx, skin_fall_age,
                     SKIN_FALL_FX);
    skin_fx_stop_arr(skin_hand_fx, 0, SKIN_HAND_FX);
    skin_hand_ticks = 0;
    skin_fx_ped = 0;
    skin_fx_name[0] = 0;
    skin_fx_last_ammo = -1;
    skin_fx_last_weapon = 0;
    skin_fx_shot_ticks = 0;
}
static int skin_name_has(const char *name, const char *word) {
    int n = 0; while (name[n]) n++;
    int w = 0; while (word[w]) w++;
    for (int i = 0; i + w <= n; i++) {
        int ok = 1;
        for (int j = 0; j < w; j++) {
            char a = name[i + j];
            if (a >= 'A' && a <= 'Z') a = (char)(a + 32);
            if (a != word[j]) { ok = 0; break; }
        }
        if (ok) return 1;
    }
    return 0;
}
/* one auto-effect slot on a ped bone, manual colour;
   v366 effect kind from Jenis Efek Otomatis (sengatan /
   percikan api / asap / api kecil / campuran) */
static void skin_zap_slot(int ped, int *fx, int *age,
                          int bone, float ox, float oy,
                          float oz, float scale,
                          const float *col, int recolour,
                          int life, int slot) {
    if (*fx && !c1(N_DOES_PARTICLE_FX_LOOPED_EXIST,
                   AI(*fx))) {
        *fx = 0;
        if (age) *age = 0;
    }
    if (*fx && age) {
        (*age)++;
        if (*age >= life) {
            c2(N_STOP_PARTICLE_FX_LOOPED, AI(*fx), AI(0));
            *fx = 0;
            *age = 0;
        }
    }
    if (!*fx) {
        c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
        u64 v[13] = { AS(auto_fx_name(slot)), AI(ped),
                      AF(ox), AF(oy), AF(oz),
                      AF(0.0f), AF(0.0f), AF(0.0f),
                      AI(bone),
                      AF(scale * auto_fx_scale_mul(slot)),
                      AI(0), AI(0), AI(0) };
        calln(N_START_PARTICLE_FX_LOOPED_ON_PED_BONE,
              13, v);
        *fx = res_i();
        if (*fx)
            c2(N_SET_PARTICLE_FX_LOOPED_ALPHA, AI(*fx),
               AF(auto_fx_alpha(slot)));
        if (age) *age = 0;
        recolour = 1;
    }
    if (*fx && recolour)
        c5(N_SET_PARTICLE_FX_LOOPED_COLOUR, AI(*fx),
           AF(col[0]), AF(col[1]), AF(col[2]), AI(0));
}
static void tick_skin_effect(int ped) {
    /* v367 efek otomatis nyala terus kecuali dimatikan
       sendiri (user 12:21 WIB: efek otomatisnya tidak
       aktif terus harus diaktifkan; harusnya nyala terus
       kecuali saya matikan sendiri). Default ON +
       tersimpan skineffect=; gate custom_skin_applied
       dihapus karena flag itu ke-reset note_current_
       model/loading padahal skin masih dipakai, efek
       ikut mati dan harus diaktifkan ulang. Nama skin
       tersimpan cukup: balik karakter ori mengosongkan
       current_skin_name di finish_pending. Mati/loading:
       handle berhenti bersih, tick berikut sesudah
       respawn want tetap 1 jadi respawn sendiri. */
    int want = t_skin_effect &&
               current_skin_name[0] &&
               !s_eq(current_skin_name, "ghostrid") &&
               !ghost_flame_on;
    if (!want || !ped ||
        !c1(N_DOES_ENTITY_EXIST, AI(ped)) ||
        c2(N_IS_PED_DEAD_OR_DYING, AI(ped), AI(1)) ||
        c2(N_IS_ENTITY_DEAD, AI(ped), AI(0))) {
        if (skin_fx_ped) skin_effect_stop();
        return;
    }
    if (skin_fx_ped && (skin_fx_ped != ped ||
                        !s_eq(skin_fx_name, current_skin_name)))
        skin_effect_stop();
    int new_skin = skin_fx_ped != ped;
    skin_fx_ped = ped;
    s_copy(skin_fx_name, sizeof skin_fx_name,
           current_skin_name);
    if (!c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core"))) {
        c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core"));
        return;
    }
    if (auto_fx_dirty_skin) {
        auto_fx_dirty_skin = 0;
        skin_fx_stop_arr(skin_body_fx, skin_body_age,
                         SKIN_BODY_FX);
        skin_fx_stop_arr(skin_fall_fx, skin_fall_age,
                         SKIN_FALL_FX);
        skin_fx_stop_arr(skin_hand_fx, 0, SKIN_HAND_FX);
    }
    int phantom = skin_name_has(current_skin_name,
                                "phantom");
    /* ONE manual colour, never rotating by itself */
    const float *col = PHANTOM_COL_PAL[phantom_colour];
    int recolour = phantom_dirty;
    phantom_dirty = 0;
    /* punch: melee light/heavy/alternate, or unarmed
       attack; shooting tracked for Phantom burst */
    int weapon = 0;
    {
        u64 a[2] = { AI(ped), AS(&weapon) };
        calln_out(N_GET_CURRENT_PED_WEAPON, 2, a, &weapon);
    }
    int punching =
        c2(N_IS_CONTROL_JUST_PRESSED, AI(0), AI(140)) ||
        c2(N_IS_CONTROL_JUST_PRESSED, AI(2), AI(140)) ||
        c2(N_IS_CONTROL_JUST_PRESSED, AI(0), AI(141)) ||
        c2(N_IS_CONTROL_JUST_PRESSED, AI(2), AI(141)) ||
        c2(N_IS_CONTROL_JUST_PRESSED, AI(0), AI(142)) ||
        c2(N_IS_CONTROL_JUST_PRESSED, AI(2), AI(142)) ||
        ((u32)weapon == 0xA2719263u &&
         (c2(N_IS_CONTROL_JUST_PRESSED, AI(0), AI(24)) ||
          c2(N_IS_CONTROL_JUST_PRESSED, AI(2), AI(24))));
    if (punching) skin_hand_ticks = 20;
    if (weapon && (u32)weapon == skin_fx_last_weapon) {
        int ammo = c2(N_GET_AMMO_IN_PED_WEAPON, AI(ped),
                      AI(weapon));
        if (skin_fx_last_ammo >= 0 &&
            ammo < skin_fx_last_ammo)
            skin_fx_shot_ticks = 24;
        skin_fx_last_ammo = ammo;
    } else {
        skin_fx_last_weapon = (u32)weapon;
        skin_fx_last_ammo = weapon
            ? c2(N_GET_AMMO_IN_PED_WEAPON, AI(ped),
                 AI(weapon))
            : -1;
    }
    if (skin_fx_shot_ticks > 0) skin_fx_shot_ticks--;
    if (skin_hand_ticks > 0) skin_hand_ticks--;
    int veh = cur_vehicle(ped);
    c1(N_GET_ENTITY_SPEED, AI(veh ? veh : ped));
    int moving = res_f() > 1.2f;
    if (!phantom) {
        /* v367 skin normal pun efek otomatis nyala terus
           di baju + tangan + kaki (user 12:21-12:22 WIB:
           nyala terus kecuali dimatikan sendiri; efeknya
           di baju bukan di bawah, kakinya juga percikan),
           bukan hanya tangan pas mukul. Pas mukul/nembak
           tangan membesar. Campuran tanpa flame. */
        static const float nboff[SKIN_BODY_FX][3] = {
            { 0.0f, 0.12f, -0.06f }, { -0.20f, 0.16f, 0.0f },
            { 0.20f, 0.16f, 0.0f },  { 0.0f, 0.08f, 0.14f },
            { -0.14f, 0.0f, 0.08f },
            { 0.14f, 0.0f, 0.08f }
        };
        static const float nbscl[SKIN_BODY_FX] = {
            0.40f, 0.32f, 0.32f, 0.36f, 0.30f, 0.30f
        };
        for (int i = 0; i < SKIN_BODY_FX; i++)
            skin_zap_slot(ped, &skin_body_fx[i],
                          &skin_body_age[i], 24818,
                          nboff[i][0], nboff[i][1],
                          nboff[i][2], nbscl[i],
                          col, recolour, 100 + i * 15, i);
        {
            static const int hbone[SKIN_HAND_FX] = {
                57005, 18905   /* R hand, L hand */
            };
            float hs = 0.38f +
                (skin_hand_ticks > 0 ||
                 skin_fx_shot_ticks > 0 ? 0.18f : 0.0f);
            for (int i = 0; i < SKIN_HAND_FX; i++)
                skin_zap_slot(ped, &skin_hand_fx[i], 0,
                              hbone[i], 0.0f, 0.0f, 0.0f,
                              hs, col, recolour, 0, i + 2);
        }
        {
            /* kaki percikan: bone kaki kiri/kanan */
            static const int lbone[SKIN_FALL_FX] = {
                14201, 52301, 14201, 52301
            };
            static const float loff[SKIN_FALL_FX][3] = {
                { 0.0f, 0.06f, 0.0f }, { 0.0f, 0.06f, 0.0f },
                { 0.06f, 0.18f, 0.0f }, { -0.06f, 0.18f, 0.0f }
            };
            for (int i = 0; i < SKIN_FALL_FX; i++)
                skin_zap_slot(ped, &skin_fall_fx[i],
                              &skin_fall_age[i], lbone[i],
                              loff[i][0], loff[i][1],
                              loff[i][2], 0.34f,
                              col, recolour, 80 + i * 15, i + 1);
        }
        if (new_skin)
            LOGI("skin auto fx always %s ped=%d",
                 current_skin_name, ped);
        return;
    }
    /* Phantom Blade: mode picked by hand */
    int mode = phantom_mode;
    int want_body = mode == 0 || mode == 2 || mode == 3;
    int want_hands = mode == 0 || mode == 1 || mode == 3;
    int big = mode == 3;
    float bs = big ? 1.5f : 1.0f;
    if (want_body) {
        /* v367 di baju bukan di bawah: slot bawah
           dinaikkan ke jaket/pinggang baju */
        static const float boff[SKIN_BODY_FX][3] = {
            { 0.0f, 0.12f, -0.06f }, { -0.20f, 0.16f, 0.0f },
            { 0.20f, 0.16f, 0.0f },  { 0.0f, 0.08f, 0.14f },
            { -0.14f, 0.0f, 0.08f },
            { 0.14f, 0.0f, 0.08f }
        };
        static const float bscl[SKIN_BODY_FX] = {
            0.42f, 0.34f, 0.34f, 0.38f, 0.30f, 0.30f
        };
        for (int i = 0; i < SKIN_BODY_FX; i++)
            skin_zap_slot(ped, &skin_body_fx[i],
                          &skin_body_age[i], 24818,
                          boff[i][0], boff[i][1],
                          boff[i][2], bscl[i] * bs,
                          col, recolour, 100 + i * 15, i);
    } else
        skin_fx_stop_arr(skin_body_fx, skin_body_age,
                         SKIN_BODY_FX);
    if (want_hands) {
        static const int hbone[SKIN_HAND_FX] = {
            57005, 18905
        };
        float hs = (big ? 0.60f : 0.42f) +
            (skin_hand_ticks > 0 ||
             skin_fx_shot_ticks > 0 ? 0.18f : 0.0f);
        for (int i = 0; i < SKIN_HAND_FX; i++)
            skin_zap_slot(ped, &skin_hand_fx[i], 0,
                          hbone[i], 0.0f, 0.0f, 0.0f,
                          hs, col, recolour, 0, i + 2);
    } else
        skin_fx_stop_arr(skin_hand_fx, 0, SKIN_HAND_FX);
    /* v367 kaki percikan nyala terus (bukan hanya pas
       jalan/mukul/nembak, bukan menggantung di bawah
       dada): bone kaki kiri/kanan, selama mode bukan
       Mati dan Efek Skin Otomatis ON */
    (void)moving;
    if (mode != 4) {
        static const int lbone[SKIN_FALL_FX] = {
            14201, 52301, 14201, 52301
        };
        static const float loff[SKIN_FALL_FX][3] = {
            { 0.0f, 0.06f, 0.0f }, { 0.0f, 0.06f, 0.0f },
            { 0.06f, 0.18f, 0.0f }, { -0.06f, 0.18f, 0.0f }
        };
        for (int i = 0; i < SKIN_FALL_FX; i++)
            skin_zap_slot(ped, &skin_fall_fx[i],
                          &skin_fall_age[i], lbone[i],
                          loff[i][0], loff[i][1],
                          loff[i][2], (big ? 0.48f : 0.36f),
                          col, recolour, 80 + i * 15, i + 1);
    } else
        skin_fx_stop_arr(skin_fall_fx, skin_fall_age,
                         SKIN_FALL_FX);
    /* v366: electric glow point light removed -- it
       blinked like a lamp (user 12:12 WIB); the
       particles themselves carry the effect */
    if (new_skin)
        LOGI("phantom zap %s ped=%d col=%d mode=%d",
             current_skin_name, ped, phantom_colour,
             phantom_mode);
}

/* v360 Jadi Supir Taksi + Jadi Polisi + Efek Darah
   Muncrat (user 21 Dec 2026 11:34 WIB, screenshot darah
   muncrat: tambah Menyoo jadi supir taksi dan jadi
   polisi dan efek ketembak gitu, kalo kena bom muncrat
   darahnya nyembur siapapun orangnya player maupun NPC).
   Own code. Blood PTFX names from the core asset dump
   (blood_mist, bang_blood, blood_exit, blood_stab,
   trail_splash_blood), non-looped bursts only, light.
   Damage is detected from health drop + the engine's
   HAS_ENTITY_BEEN_DAMAGED_BY_WEAPON flag for the player
   and nearby NPCs, so gunshot and bomb both splatter. */
static float ground_z(float x, float y, float z, float fallback);
static float taxi_fabs(float v) { return v < 0.0f ? -v : v; }
static float dist2_xy(float ax, float ay, float bx, float by) {
    float dx = ax - bx, dy = ay - by;
    return dx * dx + dy * dy;
}
/* ---- blood v370 (user 21 Dec 2026 13:01 WIB: belum
   aktif ini muncratnya, screenshot NPC mati genangan
   kecil; referensi: muncrat besar, genangan luas di
   jalan, badan berlumuran, harusnya gini).
   Penyebab v360-v369 tidak aktif di NPC:
   1. GET_PED_NEARBY_PEDS buffer di-nol-kan semua,
      padahal elemen pertama sizeAndPeds adalah
      kapasitas array; nearby[0]=0 membuat engine
      menulis 0 NPC, jadi yang dipantau cuma player.
   2. NPC pertama kali terlihat sudah mati/kena
      tembak langsung dicatat hp-nya tanpa burst.
   3. Asset core belum loaded / budget PTFX v363
      habis oleh efek lain: burst hilang diam-diam,
      cooldown + hp tetap diperbarui, tidak retry.
   4. Skala kecil, cuma dada: tidak seperti referensi.
   Fix: kapasitas buffer benar + baca dari indeks 1,
   first-seen mati/tertembak langsung muncrat besar,
   pending retry sampai asset loaded dan budget
   cukup, darah diprioritaskan sebelum efek skin/
   Ghost Rider, skala besar dada+kepala+kaki,
   genangan luas 3 titik + gelombang genangan
   menyebar sesudah mati/bom. Default ON, blood=
   tersimpan di cfg. */
#define BLOOD_TRACK 32
static int blood_id[BLOOD_TRACK];
static int blood_hp[BLOOD_TRACK];
static int blood_cd[BLOOD_TRACK];
static int blood_pend[BLOOD_TRACK];  /* 0 none 1 small 2 big */
static int blood_wave[BLOOD_TRACK];  /* gelombang genangan sisa */
static int blood_wave_t[BLOOD_TRACK];
static int blood_asset_ready(void) {
    if (c1(N_HAS_NAMED_PTFX_ASSET_LOADED, AS("core")))
        return 1;
    c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core"));
    return 0;
}
static void blood_fx_bone(int ped, const char *fx, int bone,
                          float scale, float rotz) {
    c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
    u64 v[13] = { AS(fx), AI(ped), AF(0.0f), AF(0.05f),
                  AF(0.0f), AF(0.0f), AF(0.0f), AF(rotz),
                  AI(bone), AF(scale), AI(0), AI(0), AI(0) };
    calln(N_START_PARTICLE_FX_NON_LOOPED_ON_PED_BONE, 13, v);
}
static void blood_fx_ground(int ped, float dx, float dy,
                            float scale) {
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    float gz = ground_z(x + dx, y + dy, z + 1.0f, z - 1.0f);
    c1(N_USE_PARTICLE_FX_ASSET, AS("core"));
    u64 g[11] = { AS("trail_splash_blood"),
                  AF(x + dx), AF(y + dy), AF(gz + 0.05f),
                  AF(0.0f), AF(0.0f), AF(0.0f),
                  AF(scale), AI(0), AI(0), AI(0) };
    calln(N_START_PARTICLE_FX_NON_LOOPED_AT_COORD, 11, g);
}
/* fx count: small 4, big 9 (budget PTFX 14/tick v363) */
static int blood_burst(int ped, int big) {
    if (!blood_asset_ready()) return 0;
    c1(N_SET_PARTICLE_FX_BLOOD_SCALE, AF(big ? 3.0f : 2.0f));
    if (big) {
        /* badan berlumuran seperti referensi: dada,
           kepala, kedua kaki muncrat bersamaan */
        blood_fx_bone(ped, "bang_blood", 24818, 3.2f, 0.0f);
        blood_fx_bone(ped, "blood_mist", 24818, 3.0f, 70.0f);
        blood_fx_bone(ped, "blood_exit", 24818, 3.0f, -70.0f);
        blood_fx_bone(ped, "blood_mist", 31086, 2.6f, 0.0f);
        blood_fx_bone(ped, "blood_mist", 14201, 2.0f, 40.0f);
        blood_fx_bone(ped, "blood_mist", 52301, 2.0f, -40.0f);
        /* genangan luas di jalan, 3 titik */
        blood_fx_ground(ped, 0.0f, 0.0f, 3.4f);
        blood_fx_ground(ped, 0.8f, 0.4f, 2.6f);
        blood_fx_ground(ped, -0.8f, -0.4f, 2.6f);
    } else {
        /* kena pukul/tembak ringan: tetap jelas */
        blood_fx_bone(ped, "blood_mist", 24818, 2.0f, 0.0f);
        blood_fx_bone(ped, "blood_exit", 24818, 2.0f, 70.0f);
        blood_fx_bone(ped, "blood_stab", 24818, 1.8f, -70.0f);
        blood_fx_ground(ped, 0.0f, 0.0f, 1.8f);
    }
    LOGI("blood burst ped=%d big=%d", ped, big);
    return 1;
}
static int blood_pool_wave(int ped) {
    if (!blood_asset_ready()) return 0;
    c1(N_SET_PARTICLE_FX_BLOOD_SCALE, AF(3.0f));
    blood_fx_ground(ped, 0.0f, 0.0f, 3.6f);
    blood_fx_ground(ped, 1.1f, -0.5f, 2.8f);
    blood_fx_ground(ped, -1.1f, 0.5f, 2.8f);
    return 1;
}
static void blood_check_one(int ped, int *fx_used) {
    if (!ped || !c1(N_DOES_ENTITY_EXIST, AI(ped))) return;
    int hp = c1(N_GET_ENTITY_HEALTH, AI(ped));
    int slot = -1, free_slot = -1;
    for (int i = 0; i < BLOOD_TRACK; i++) {
        if (blood_id[i] == ped) { slot = i; break; }
        if (!blood_id[i] && free_slot < 0) free_slot = i;
    }
    if (slot < 0) {
        if (free_slot < 0) return;
        slot = free_slot;
        blood_id[slot] = ped;
        blood_hp[slot] = hp;
        blood_cd[slot] = 0;
        blood_pend[slot] = 0;
        blood_wave[slot] = 0;
        blood_wave_t[slot] = 0;
        /* v370: pertama terlihat sudah mati/tertembak
           (screenshot user) langsung muncrat besar,
           jangan cuma dicatat. */
        int shot0 = c3(N_HAS_ENTITY_BEEN_DAMAGED_BY_WEAPON,
                       AI(ped), AI(0), AI(0));
        if (hp <= 0 || c2(N_IS_ENTITY_DEAD, AI(ped), AI(0)))
            blood_pend[slot] = 2;
        else if (shot0)
            blood_pend[slot] = 1;
        c1(N_CLEAR_ENTITY_LAST_WEAPON_DAMAGE, AI(ped));
    } else {
        if (blood_cd[slot] > 0) blood_cd[slot] -= 3;
        int drop = blood_hp[slot] - hp;
        int shot = c3(N_HAS_ENTITY_BEEN_DAMAGED_BY_WEAPON,
                      AI(ped), AI(0), AI(0));
        if ((drop >= 1 || shot) && blood_cd[slot] <= 0) {
            int big = (drop >= 20 || hp <= 0 ||
                       c2(N_IS_ENTITY_DEAD, AI(ped), AI(0)));
            if ((big ? 2 : 1) > blood_pend[slot])
                blood_pend[slot] = big ? 2 : 1;
            blood_cd[slot] = 12;
        }
        if (drop != 0 || shot)
            c1(N_CLEAR_ENTITY_LAST_WEAPON_DAMAGE, AI(ped));
        blood_hp[slot] = hp;
    }
    /* pending: retry tiap scan sampai asset loaded
       dan budget PTFX tick ini cukup, tidak hilang */
    if (blood_pend[slot]) {
        int big = blood_pend[slot] == 2;
        int need = big ? 9 : 4;
        if (*fx_used + need <= 14 &&
            blood_burst(ped, big)) {
            *fx_used += need;
            blood_pend[slot] = 0;
            if (big) {
                blood_wave[slot] = 2;
                blood_wave_t[slot] = 25;
            }
        }
    } else if (blood_wave[slot] > 0) {
        blood_wave_t[slot] -= 3;
        if (blood_wave_t[slot] <= 0 && *fx_used + 3 <= 14 &&
            blood_pool_wave(ped)) {
            *fx_used += 3;
            blood_wave[slot]--;
            blood_wave_t[slot] = 35;
        }
    }
}
static void tick_blood(int ped) {
    if (!t_blood) return;
    if (tick_count % 3 != 0) return;
    blood_asset_ready();   /* preload core terus */
    int fx_used = 0;
    blood_check_one(ped, &fx_used);
    /* v370 FIX UTAMA: elemen pertama sizeAndPeds =
       kapasitas. Dulu buffer di-nol-kan (kapasitas 0)
       sehingga NPC tidak pernah terdaftar. Hasil
       engine ditulis mulai indeks 1. */
    static int nearby[32];
    for (int i = 0; i < 32; i++) nearby[i] = 0;
    nearby[0] = 32;
    u64 args[3] = { AI(ped), AS(nearby), AI(-1) };
    calln_out(N_GET_PED_NEARBY_PEDS, 3, args, nearby);
    int count = res_i();
    if (count > 31) count = 31;
    for (int i = 1; i <= count; i++)
        if (nearby[i] && nearby[i] != ped)
            blood_check_one(nearby[i], &fx_used);
    /* prune gone peds so slots recycle */
    for (int i = 0; i < BLOOD_TRACK; i++)
        if (blood_id[i] &&
            !c1(N_DOES_ENTITY_EXIST, AI(blood_id[i]))) {
            blood_id[i] = 0;
            blood_hp[i] = 0;
            blood_cd[i] = 0;
            blood_pend[i] = 0;
            blood_wave[i] = 0;
            blood_wave_t[i] = 0;
        }
}
/* ---- taxi driver ---- */
enum { TAXI_IDLE, TAXI_ENTER, TAXI_DRIVE, TAXI_LEAVE };
static int taxi_stage, taxi_passenger, taxi_blip;
static int taxi_timer, taxi_cooldown, taxi_fare;
static float taxi_dest_x, taxi_dest_y, taxi_dest_z;
static const struct teleport_spot TAXI_DESTS[] = {
    {"Vespucci Beach", -1200.0f, -1500.0f, 5.0f},
    {"Los Santos Airport", -1037.0f, -2737.0f, 20.0f},
    {"Maze Bank", -75.0f, -818.0f, 32.0f},
    {"Vinewood", 300.0f, 180.0f, 103.0f},
    {"Del Perro Pier", -1850.0f, -1230.0f, 13.0f},
    {"Mirror Park", 1140.0f, -650.0f, 57.0f},
    {"Sandy Shores", 1847.0f, 3672.0f, 33.0f},
    {"Paleto Bay", -448.0f, 6019.0f, 32.0f}
};
static void taxi_clear_blip(void) {
    if (taxi_blip) {
        int b = taxi_blip;
        u64 a[1] = { AS(&b) };
        calln_out(N_REMOVE_BLIP, 1, a, &b);
        taxi_blip = 0;
    }
}
static void taxi_stop(int release_passenger) {
    taxi_clear_blip();
    if (taxi_passenger &&
        c1(N_DOES_ENTITY_EXIST, AI(taxi_passenger))) {
        if (release_passenger) release_ped(taxi_passenger);
    }
    taxi_passenger = 0;
    taxi_stage = TAXI_IDLE;
    taxi_timer = 0;
}
static void tick_taxi(int ped) {
    if (!t_taxi) return;
    int veh = cur_vehicle(ped);
    if (!veh) return;               /* waiting for the taxi */
    if (taxi_stage == TAXI_IDLE) {
        if (taxi_cooldown > 0) { taxi_cooldown--; return; }
        float x, y, z;
        c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS, AI(veh),
           AF(3.0f), AF(2.0f), AF(0.0f));
        x = *(float *)(result_buf + 0);
        y = *(float *)(result_buf + 8);
        z = *(float *)(result_buf + 0x10);
        int pass = c3(N_CREATE_RANDOM_PED, AF(x), AF(y), AF(z));
        if (!pass || !c1(N_DOES_ENTITY_EXIST, AI(pass))) {
            taxi_cooldown = 300;
            return;
        }
        c2(N_SET_ENTITY_AS_MISSION_ENTITY, AI(pass), AI(1));
        c2(N_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, AI(pass),
           AI(1));
        u64 v[7] = { AI(pass), AI(veh), AI(-1), AI(2),
                     AF(1.0f), AI(1), AI(0) };
        calln(N_TASK_ENTER_VEHICLE, 7, v);
        taxi_passenger = pass;
        taxi_stage = TAXI_ENTER;
        taxi_timer = 3600;
        snprintf(status_line, sizeof status_line,
                 "Taksi: penumpang naik...");
        LOGI("taxi passenger %d enter veh=%d", pass, veh);
        return;
    }
    if (!taxi_passenger ||
        !c1(N_DOES_ENTITY_EXIST, AI(taxi_passenger)) ||
        c2(N_IS_ENTITY_DEAD, AI(taxi_passenger), AI(0))) {
        taxi_stop(0);
        taxi_cooldown = 600;
        snprintf(status_line, sizeof status_line,
                 "Taksi: penumpang batal");
        return;
    }
    if (taxi_timer > 0) taxi_timer--;
    if (taxi_stage == TAXI_ENTER) {
        if (cur_vehicle(taxi_passenger) == veh) {
            float x, y, z;
            ped_pos(ped, &x, &y, &z);
            int di = (int)((tick_count / 60) %
                     (long)(sizeof TAXI_DESTS /
                            sizeof TAXI_DESTS[0]));
            /* pick a destination that is not already here */
            for (int k = 0; k < 8; k++) {
                int j = (di + k) % 8;
                if (dist2_xy(x, y, TAXI_DESTS[j].x,
                             TAXI_DESTS[j].y) > 40000.0f) {
                    di = j;
                    break;
                }
            }
            taxi_dest_x = TAXI_DESTS[di].x;
            taxi_dest_y = TAXI_DESTS[di].y;
            taxi_dest_z = TAXI_DESTS[di].z;
            float man = taxi_fabs(taxi_dest_x - x) +
                        taxi_fabs(taxi_dest_y - y);
            taxi_fare = 20 + (int)(man / 25.0f);
            if (taxi_fare > 300) taxi_fare = 300;
            c2(N_SET_NEW_WAYPOINT, AF(taxi_dest_x),
               AF(taxi_dest_y));
            taxi_blip = c3(N_ADD_BLIP_FOR_COORD,
                           AF(taxi_dest_x), AF(taxi_dest_y),
                           AF(taxi_dest_z));
            if (taxi_blip)
                c2(N_SET_BLIP_ROUTE, AI(taxi_blip), AI(1));
            taxi_stage = TAXI_DRIVE;
            taxi_timer = 60 * 60 * 20;
            snprintf(status_line, sizeof status_line,
                     "Taksi: antar ke %s ($%d)",
                     TAXI_DESTS[di].name, taxi_fare);
            LOGI("taxi drive dest=%s fare=%d",
                 TAXI_DESTS[di].name, taxi_fare);
        } else if (taxi_timer == 0) {
            taxi_stop(1);
            taxi_cooldown = 300;
        }
        return;
    }
    if (taxi_stage == TAXI_DRIVE) {
        if (cur_vehicle(taxi_passenger) != veh) {
            taxi_stop(1);
            taxi_cooldown = 600;
            snprintf(status_line, sizeof status_line,
                     "Taksi: penumpang turun");
            return;
        }
        float x, y, z;
        ped_pos(ped, &x, &y, &z);
        c1(N_GET_ENTITY_SPEED, AI(veh));
        if (dist2_xy(x, y, taxi_dest_x, taxi_dest_y) < 144.0f &&
            res_f() < 2.0f) {
            int money = c1(N_GET_PED_MONEY, AI(ped));
            c2(N_SET_PED_MONEY, AI(ped),
               AI(money + taxi_fare));
            taxi_clear_blip();
            c3(N_TASK_LEAVE_VEHICLE, AI(taxi_passenger),
               AI(veh), AI(0));
            taxi_stage = TAXI_LEAVE;
            taxi_timer = 900;
            snprintf(status_line, sizeof status_line,
                     "Taksi: sampai, bayaran $%d", taxi_fare);
            LOGI("taxi arrived fare=%d money=%d",
                 taxi_fare, money + taxi_fare);
        }
        return;
    }
    if (taxi_stage == TAXI_LEAVE) {
        if (cur_vehicle(taxi_passenger) != veh ||
            taxi_timer == 0) {
            taxi_stop(1);
            taxi_cooldown = 600;
        }
    }
}
/* ---- police ---- */
enum { POLICE_IDLE, POLICE_MODEL, POLICE_CAR, POLICE_ON };
static int police_stage;
static void tick_police(int ped, int player) {
    if (!t_police) return;
    /* other cops leave a fellow officer alone */
    c1(N_CLEAR_PLAYER_WANTED_LEVEL, AI(player));
    c3(N_SET_PLAYER_WANTED_LEVEL, AI(player), AI(0), AI(0));
    c2(N_SET_POLICE_IGNORE_PLAYER, AI(player), AI(1));
    c2(N_SET_PED_AS_COP, AI(ped), AI(1));
    if (police_stage == POLICE_MODEL) {
        if (s_eq(current_skin_name, "s_m_y_cop_01")) {
            police_stage = POLICE_CAR;
        } else if (pend_kind == PEND_NONE) {
            note_current_model(ped);
            start_pending(PEND_PLAYER_MODEL, "s_m_y_cop_01");
        }
        return;
    }
    if (police_stage == POLICE_CAR) {
        if (pend_kind == PEND_NONE) {
            start_pending(PEND_VEHICLE, "police");
            police_stage = POLICE_ON;
            /* service pistol */
            u32 hash = (u32)c1(N_GET_HASH_KEY,
                               AS("WEAPON_COMBATPISTOL"));
            if (hash)
                c5(N_GIVE_WEAPON_TO_PED, AI(ped), AI(hash),
                   AI(250), AI(0), AI(1));
        }
        return;
    }
    if (police_stage == POLICE_ON) {
        int veh = cur_vehicle(ped);
        if (veh) c2(N_SET_VEHICLE_SIREN, AI(veh), AI(1));
    }
}
static void police_off(int ped, int player) {
    police_stage = POLICE_IDLE;
    c2(N_SET_PED_AS_COP, AI(ped), AI(0));
    if (!t_never_wanted) {
        c2(N_SET_POLICE_IGNORE_PLAYER, AI(player), AI(0));
        c1(N_SET_MAX_WANTED_LEVEL, AI(5));
    }
    int veh = cur_vehicle(ped);
    if (veh) c2(N_SET_VEHICLE_SIREN, AI(veh), AI(0));
    /* back to the original character */
    if (s_eq(current_skin_name, "s_m_y_cop_01"))
        start_pending(PEND_PLAYER_MODEL,
                      ORIGINAL_MODELS[original_auto_index()]);
}
static void finish_pending(int ped, int player) {
    int kind = pend_kind;
    u32 hash = pend_hash;
    pend_kind = PEND_NONE;
    if (kind == PEND_PLAYER_MODEL) {
        /* v346: skin change / back-to-original never leaves
           the person (or vehicle) invisible. */
        clear_invisibility(ped);
        c2(N_SET_PLAYER_MODEL, AI(player), AI(hash));
        {
            int fresh0 = c0(N_PLAYER_PED_ID);
            if (fresh0) {
                c3(N_SET_ENTITY_VISIBLE, AI(fresh0), AI(1), AI(0));
                last_seen_ped = fresh0;
            }
        }
        if (protagonist_index(hash) >= 0) {
            safe_ped_model = hash;
            custom_skin_applied = 0;
            skin_fix_frames = 0;
            current_skin_name[0] = 0;
            ghost_mode_on = 0;
            ghost_flame_on = 0;
            ghost_flame_stop();
        } else {
            custom_skin_applied = 1;
            /* any skin change: Ghost Rider mode off, normal
               mode first; flame+proofs cleaned by stop */
            ghost_mode_on = 0;
            ghost_flame_on = 0;
            ghost_flame_stop();
            s_copy(current_skin_name,
                   sizeof current_skin_name, pend_name);
            int fresh = c0(N_PLAYER_PED_ID);
            apply_skin_components(fresh, pend_name);
            /* re-apply for a few frames on the then-current ped
               in case the new ped/components stream in late */
            s_copy(skin_fix_name, sizeof skin_fix_name, pend_name);
            skin_fix_frames = 10;
            LOGI("skin components auto %s oldped=%d freshped=%d",
                 pend_name, ped, fresh);
        }
        c1(N_SET_MODEL_AS_NO_LONGER_NEEDED, AI(hash));
        snprintf(status_line, sizeof status_line, L(S_ST_SKIN), pend_name);
        LOGI("player model set %s", pend_name);
        return;
    }
    /* spawn in front of the player; random batches spread on a
       grid in front (old Arkael spawn flow, staged) */
    float fx, fy, fz, heading;
    float ox = 0.0f, oy = kind == PEND_VEHICLE ? 6.0f : 2.5f;
    if (kind == PEND_RANDOM_VEHICLE) {
        int i = pend_spawn_veh_done;
        ox = (float)(i % 3 - 1) * 6.0f;
        oy = 8.0f + (float)(i / 3) * 7.0f;
    } else if (kind == PEND_RANDOM_PED) {
        int i = pend_spawn_npc_done;
        ox = (float)(i % 5 - 2) * 2.0f;
        oy = 5.0f + (float)(i / 5) * 2.0f;
    } else if (kind == PEND_BODYGUARD) {
        int slot = bg_free_slot();
        if (slot >= 0) {
            ox = BG_FORM_X[slot];
            oy = BG_FORM_Y[slot];
        }
    }
    c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS, AI(ped),
       AF(ox), AF(oy), AF(0.0f));
    fx = *(float *)(result_buf + 0);
    fy = *(float *)(result_buf + 8);
    fz = *(float *)(result_buf + 0x10);
    c1(N_GET_ENTITY_HEADING, AI(ped));
    heading = res_f();
    if (kind == PEND_VEHICLE || kind == PEND_RANDOM_VEHICLE) {
        /* v313 (user/community 22:47 WIB): seated spawn while in
           a vehicle used to spawn 6 m in front of the ped, so
           the player was thrown out and the car rolled. D4
           type-6 flow instead: spawn at the current vehicle's
           position + heading, zero velocity, seat driver,
           verify seat, delete old vehicle only if the player
           was its driver. On foot keeps the old in-front spawn. */
        int old_veh = kind == PEND_VEHICLE ? cur_vehicle(ped) : 0;
        int was_driver = old_veh &&
            c3(N_GET_PED_IN_VEHICLE_SEAT, AI(old_veh), AI(-1), AI(0)) == ped;
        if (spawn_plan_at_old(old_veh)) {
            c2(N_GET_ENTITY_COORDS, AI(old_veh), AI(1));
            fx = *(float *)(result_buf + 0);
            fy = *(float *)(result_buf + 8);
            fz = *(float *)(result_buf + 0x10) + 0.15f;
            c1(N_GET_ENTITY_HEADING, AI(old_veh));
            heading = res_f();
            c3(N_REQUEST_COLLISION_AT_COORD, AF(fx), AF(fy), AF(fz));
        }
        int veh = c8(N_CREATE_VEHICLE, AI(hash), AF(fx), AF(fy), AF(fz),
                     AF(heading), AI(0), AI(0), AI(0));
        if (veh && c1(N_DOES_ENTITY_EXIST, AI(veh))) {
            c2(N_SET_ENTITY_HEADING, AI(veh), AF(heading));
            c2(N_SET_VEHICLE_ON_GROUND_PROPERLY, AI(veh), AF(5.0f));
            c4(N_SET_ENTITY_VELOCITY, AI(veh),
               AF(0.0f), AF(0.0f), AF(0.0f));
            c2(N_SET_VEHICLE_FORWARD_SPEED, AI(veh), AF(0.0f));
            if (kind == PEND_VEHICLE) {
                c2(N_SET_ENTITY_AS_MISSION_ENTITY, AI(veh), AI(1));
                c4(N_SET_VEHICLE_ENGINE_ON, AI(veh), AI(1), AI(1), AI(0));
                c3(N_SET_PED_INTO_VEHICLE, AI(ped), AI(veh), AI(-1));
                if (c3(N_GET_PED_IN_VEHICLE_SEAT, AI(veh), AI(-1), AI(0)) != ped) {
                    /* one immediate retry; settle frames below
                       keep re-seating instead of giving up */
                    c3(N_SET_PED_INTO_VEHICLE, AI(ped), AI(veh), AI(-1));
                    LOGW("spawn seat retry veh=%d", veh);
                }
                spawn_settle_veh = veh;
                spawn_settle_frames = 30;
                if (spawn_plan_delete_old(old_veh, was_driver) &&
                    old_veh != veh &&
                    c1(N_DOES_ENTITY_EXIST, AI(old_veh))) {
                    int del = old_veh;
                    c2(N_SET_ENTITY_AS_MISSION_ENTITY, AI(del), AI(1));
                    u64 dargs[1] = {AS(&del)};
                    calln_out(N_DELETE_ENTITY, 1, dargs, &del);
                    if (last_hidden_veh == old_veh) last_hidden_veh = 0;
                    LOGI("spawn replaced old vehicle id=%d", old_veh);
                }
                snprintf(status_line, sizeof status_line, L(S_ST_SPAWN), pend_name);
            } else {
                release_vehicle(veh);
                pend_spawn_veh_done++;
                snprintf(status_line, sizeof status_line,
                         L(S_ST_SPAWNED_VEH_FMT), pend_spawn_veh_done);
            }
            LOGI("vehicle spawned %s id=%d", pend_name, veh);
        } else {
            if (kind == PEND_RANDOM_VEHICLE) pend_spawn_veh_done++;
            snprintf(status_line, sizeof status_line, L(S_ST_SPAWN_FAIL), pend_name);
            LOGW("vehicle spawn failed %s id=%d", pend_name, veh);
        }
    } else if (kind == PEND_PED || kind == PEND_RANDOM_PED ||
               kind == PEND_BODYGUARD) {
        float spawn_heading = kind == PEND_BODYGUARD
            ? heading : heading + 180.0f;
        int spawned = c8(N_CREATE_PED, AI(4), AI(hash), AF(fx), AF(fy), AF(fz),
                         AF(spawn_heading), AI(0), AI(0));
        if (spawned && c1(N_DOES_ENTITY_EXIST, AI(spawned))) {
            if (kind == PEND_RANDOM_PED) {
                c3(N_TASK_WANDER_STANDARD, AI(spawned), AF(10.0f), AI(10));
                release_ped(spawned);
                pend_spawn_npc_done++;
                snprintf(status_line, sizeof status_line,
                         L(S_ST_SPAWNED_NPC_FMT), pend_spawn_npc_done);
            } else if (kind == PEND_BODYGUARD) {
                int slot = bg_free_slot();
                if (slot < 0) {
                    release_ped(spawned);
                    snprintf(status_line, sizeof status_line,
                             L(S_ST_BG_FULL), BG_MAX);
                } else {
                    bg_configure(slot, spawned, ped, player);
                    snprintf(status_line, sizeof status_line,
                             L(S_ST_BG_SPAWNED_FMT),
                             bg_count_active());
                }
            } else {
                c2(N_SET_ENTITY_AS_MISSION_ENTITY, AI(spawned), AI(1));
                snprintf(status_line, sizeof status_line, L(S_ST_SPAWN_PED), pend_name);
            }
            LOGI("ped spawned %s id=%d", pend_name, spawned);
        } else {
            if (kind == PEND_RANDOM_PED) pend_spawn_npc_done++;
            snprintf(status_line, sizeof status_line, L(S_ST_SPAWN_PED_FAIL), pend_name);
            LOGW("ped spawn failed %s id=%d", pend_name, spawned);
        }
    }
    c1(N_SET_MODEL_AS_NO_LONGER_NEEDED, AI(hash));
}

static void tick_pending(int ped, int player) {
    if (pend_kind == PEND_NONE) return;
    if (c1(N_HAS_MODEL_LOADED, AI(pend_hash))) {
        finish_pending(ped, player);
        return;
    }
    c1(N_REQUEST_MODEL, AI(pend_hash));
    if (++pend_ticks > 900) {          /* ~15 s at 60 fps */
        LOGW("model load timeout %s", pend_name);
        snprintf(status_line, sizeof status_line, L(S_ST_MODEL_TIMEOUT), pend_name);
        pend_kind = PEND_NONE;
    }
}


/* ---- v309 density + random spawn (old Arkael flow, own code) ---- */
static int clamp_density_tenths(int v) {
    if (v < 0) return 0;
    if (v > DENSITY_MAX_TENTHS) return DENSITY_MAX_TENTHS;
    return v;
}
static int *density_slot(int idx) {
    if (idx == 6) return &dens_ped_tenths;
    if (idx == 7) return &dens_veh_tenths;
    return &dens_trf_tenths;
}
static int density_label_id(int idx) {
    if (idx == 6) return S_M_PEDDENS;
    if (idx == 7) return S_M_VEHDENS;
    return S_M_TRFDENS;
}
/* left/right on a density row: step 50% (0.5x), clamp 0..500%.
   Pure clamp above is host-tested. */
static void adjust_density(int idx, int dir) {
    int *slot = density_slot(idx);
    *slot = clamp_density_tenths(*slot + dir * 5);
    snprintf(status_line, sizeof status_line, L(S_ST_DENSITY_FMT),
             L(density_label_id(idx)), *slot * 10);
    theme_save();   /* v403 nilai tersimpan */
    LOGI("density idx=%d tenths=%d", idx, *slot);
}
static unsigned spawn_rand(void) {
    spawn_rng = spawn_rng * 1664525u + 1013904223u;
    return spawn_rng >> 16;
}
/* Old Arkael random pools (audit v309), own lists. */
static const char *RANDOM_PED_POOL[] = {
    "a_m_m_business_01", "a_m_y_hipster_01", "a_f_y_hipster_01",
    "a_m_y_skater_01", "a_f_y_bevhills_01", "a_m_m_bevhills_01",
    "a_m_y_downtown_01", "a_f_y_fitness_01", "a_m_m_tourist_01",
    "a_f_y_tourist_01", "a_m_y_beach_01", "a_f_m_downtown_01",
    "a_m_y_vinewood_01", "a_f_y_vinewood_01", "a_m_y_runner_01",
    "a_m_m_farmer_01", "a_m_m_soucent_01", "a_f_m_soucent_01",
    "a_m_y_stwhi_01", "a_m_y_genstreet_01", "s_m_y_cop_01",
    "s_m_y_construct_01", "a_m_m_eastsa_01", "a_f_y_eastsa_01"
};
#define RANDOM_PED_POOL_COUNT \
    (int)(sizeof RANDOM_PED_POOL / sizeof RANDOM_PED_POOL[0])
static const char *RANDOM_VEH_POOL[] = {
    "adder", "zentorno", "t20", "osiris", "entityxf", "infernus",
    "turismor", "bullet", "vacca", "cheetah", "banshee", "comet2",
    "coquette", "elegy2", "feltzer2", "jester", "massacro", "ninef",
    "sultan", "kuruma", "dominator", "gauntlet", "buffalo", "vigero",
    "sabregt", "ruiner", "futo", "issi2", "panto", "blista", "oracle",
    "tailgater", "baller", "sandking", "dubsta", "bati", "akuma",
    "police"
};
#define RANDOM_VEH_POOL_COUNT \
    (int)(sizeof RANDOM_VEH_POOL / sizeof RANDOM_VEH_POOL[0])

/* Staged batch spawn like the old app: NPC direct max 12 per
   command here via CREATE_RANDOM_PED (fallback pool model),
   vehicles one model-load at a time. Called every tick. */
static void tick_spawn_queues(int ped) {
    if (pend_spawn_npc_left > 0 && pend_kind == PEND_NONE) {
        int batch = pend_spawn_npc_left > 4 ? 4 : pend_spawn_npc_left;
        for (int n = 0; n < batch; n++) {
            int i = pend_spawn_npc_done;
            float ox = (float)(i % 5 - 2) * 2.0f;
            float oy = 5.0f + (float)(i / 5) * 2.0f;
            c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS, AI(ped),
               AF(ox), AF(oy), AF(0.0f));
            float fx = *(float *)(result_buf + 0);
            float fy = *(float *)(result_buf + 8);
            float fz = *(float *)(result_buf + 0x10);
            int spawned = c3(N_CREATE_RANDOM_PED, AF(fx), AF(fy), AF(fz));
            pend_spawn_npc_left--;
            if (spawned && c1(N_DOES_ENTITY_EXIST, AI(spawned))) {
                c3(N_TASK_WANDER_STANDARD, AI(spawned), AF(10.0f), AI(10));
                release_ped(spawned);
                pend_spawn_npc_done++;
                snprintf(status_line, sizeof status_line,
                         L(S_ST_SPAWNED_NPC_FMT), pend_spawn_npc_done);
                LOGI("random npc spawned id=%d done=%d left=%d",
                     spawned, pend_spawn_npc_done, pend_spawn_npc_left);
            } else {
                /* fallback: one pool model through pending flow */
                const char *m = RANDOM_PED_POOL[
                    spawn_rand() % RANDOM_PED_POOL_COUNT];
                LOGW("create_random_ped failed, fallback %s", m);
                start_pending(PEND_RANDOM_PED, m);
                break;
            }
        }
    }
    if (pend_spawn_veh_left > 0 && pend_kind == PEND_NONE) {
        const char *m = RANDOM_VEH_POOL[
            spawn_rand() % RANDOM_VEH_POOL_COUNT];
        pend_spawn_veh_left--;
        start_pending(PEND_RANDOM_VEHICLE, m);
    }
}

/* v311 name tables (D4 order) */
static const char *WEATHER_NAMES[13] = {
    "ExtraSunny", "Clear", "Clouds", "Smog", "Foggy", "Overcast",
    "Rain", "Thunder", "Clearing", "Snow", "Blizzard", "Xmas",
    "Halloween"
};
static const char *WEATHER_NATIVE[13] = {
    "EXTRASUNNY", "CLEAR", "CLOUDS", "SMOG", "FOGGY", "OVERCAST",
    "RAIN", "THUNDER", "CLEARING", "SNOW", "BLIZZARD", "XMAS",
    "HALLOWEEN"
};
static const char *CLOUD_NAMES[13] = {
    "Default", "Altostratus", "Cirrus", "Clear 01", "Cloudy 01",
    "Contrails", "Horizon", "Nimbus", "Puffs", "Rain", "Snowy 01",
    "Stormy 01", "Wispy"
};
static const char *CLOUD_NATIVE[13] = {
    "", "altostratus", "cirrus", "clear 01", "cloudy 01",
    "contrails", "horizon", "nimbus", "puffs", "rain", "snowy 01",
    "stormy 01", "wispy"
};
static const char *GRAVITY_NAMES[4] = {
    "Normal", "Low", "Lower (Moon)", "Zero"
};
static const char *CAM_MODE_NAMES[4] = {
    "Near", "Mid", "Far", "First Person"
};


/* ---------------- wardrobe (v319, STT flow, own code) ----------------
   STT Player Options > Wardrobe > Default/Random outfit,
   Components, Props (audit-menyoo-stt-tampilan-v295.md);
   D4 wardrobe is 12 components + texture + 5 props + prop
   texture. Values are read back from the natives on entry and
   after every change, counts come from
   GET_NUMBER_OF_PED_*_VARIATIONS of the CURRENT model, so an
   add-on model with no variations clamps to 0 and never asks
   the engine for an out-of-range drawable. Prop drawable -1
   means no prop worn (left from 0 removes it, CLEAR_PED_PROP). */
#define WARD_COMP_COUNT 12
#define WARD_PROP_COUNT 5
static const int WARD_PROP_IDS[WARD_PROP_COUNT] = { 0, 1, 2, 6, 7 };
static const char *WARD_COMP_NAMES_EN[WARD_COMP_COUNT] = {
    "Head", "Mask", "Hair", "Torso", "Legs", "Bag",
    "Shoes", "Accessory", "Undershirt", "Armor", "Decals", "Top"
};
static const char *WARD_COMP_NAMES_ID[WARD_COMP_COUNT] = {
    "Kepala", "Topeng", "Rambut", "Badan", "Kaki", "Tas",
    "Sepatu", "Aksesori", "Kaos Dalam", "Armor", "Stiker", "Atasan"
};
static const char *WARD_PROP_NAMES_EN[WARD_PROP_COUNT] = {
    "Hat", "Glasses", "Ear", "Watch", "Bracelet"
};
static const char *WARD_PROP_NAMES_ID[WARD_PROP_COUNT] = {
    "Topi", "Kacamata", "Telinga", "Jam Tangan", "Gelang"
};
static int ward_comp_draw[WARD_COMP_COUNT];
static int ward_comp_tex[WARD_COMP_COUNT];
static int ward_comp_ndraw[WARD_COMP_COUNT];
static int ward_comp_ntex[WARD_COMP_COUNT];
static int ward_prop_draw[WARD_PROP_COUNT];
static int ward_prop_tex[WARD_PROP_COUNT];
static int ward_prop_ndraw[WARD_PROP_COUNT];
static int ward_prop_ntex[WARD_PROP_COUNT];
static const char *ward_comp_name(int i) {
    return ensure_lang() == 1 ? WARD_COMP_NAMES_ID[i]
                              : WARD_COMP_NAMES_EN[i];
}
static const char *ward_prop_name(int i) {
    return ensure_lang() == 1 ? WARD_PROP_NAMES_ID[i]
                              : WARD_PROP_NAMES_EN[i];
}
/* wrap value into [lo,hi]; empty range (count<=0) pins to lo */
static int ward_wrap(int v, int lo, int hi) {
    if (hi < lo) return lo;
    int n = hi - lo + 1;
    v = (v - lo) % n;
    if (v < 0) v += n;
    return lo + v;
}
static void ward_refresh(int ped) {
    for (int i = 0; i < WARD_COMP_COUNT; i++) {
        ward_comp_ndraw[i] =
            c2(N_GET_NUMBER_OF_PED_DRAWABLE_VARIATIONS, AI(ped), AI(i));
        if (ward_comp_ndraw[i] < 0) ward_comp_ndraw[i] = 0;
        ward_comp_draw[i] =
            c2(N_GET_PED_DRAWABLE_VARIATION, AI(ped), AI(i));
        ward_comp_draw[i] = ward_comp_ndraw[i] > 0
            ? clamp_range(ward_comp_draw[i], 0, ward_comp_ndraw[i] - 1)
            : 0;
        ward_comp_ntex[i] = ward_comp_ndraw[i] > 0
            ? c3(N_GET_NUMBER_OF_PED_TEXTURE_VARIATIONS, AI(ped),
                 AI(i), AI(ward_comp_draw[i]))
            : 0;
        if (ward_comp_ntex[i] < 0) ward_comp_ntex[i] = 0;
        ward_comp_tex[i] =
            c2(N_GET_PED_TEXTURE_VARIATION, AI(ped), AI(i));
        ward_comp_tex[i] = ward_comp_ntex[i] > 0
            ? clamp_range(ward_comp_tex[i], 0, ward_comp_ntex[i] - 1)
            : 0;
    }
    for (int i = 0; i < WARD_PROP_COUNT; i++) {
        int id = WARD_PROP_IDS[i];
        ward_prop_ndraw[i] =
            c2(N_GET_NUMBER_OF_PED_PROP_DRAWABLE_VARIATIONS,
               AI(ped), AI(id));
        if (ward_prop_ndraw[i] < 0) ward_prop_ndraw[i] = 0;
        ward_prop_draw[i] = c2(N_GET_PED_PROP_INDEX, AI(ped), AI(id));
        if (ward_prop_draw[i] < 0 || ward_prop_ndraw[i] <= 0)
            ward_prop_draw[i] = -1;
        else if (ward_prop_draw[i] >= ward_prop_ndraw[i])
            ward_prop_draw[i] = ward_prop_ndraw[i] - 1;
        ward_prop_ntex[i] = ward_prop_draw[i] >= 0
            ? c3(N_GET_NUMBER_OF_PED_PROP_TEXTURE_VARIATIONS,
                 AI(ped), AI(id), AI(ward_prop_draw[i]))
            : 0;
        if (ward_prop_ntex[i] < 0) ward_prop_ntex[i] = 0;
        ward_prop_tex[i] =
            c2(N_GET_PED_PROP_TEXTURE_INDEX, AI(ped), AI(id));
        ward_prop_tex[i] = ward_prop_ntex[i] > 0
            ? clamp_range(ward_prop_tex[i], 0, ward_prop_ntex[i] - 1)
            : 0;
    }
}
static void ward_apply_comp(int ped, int i) {
    if (ward_comp_ndraw[i] <= 0) return;
    c5(N_SET_PED_COMPONENT_VARIATION, AI(ped), AI(i),
       AI(ward_comp_draw[i]), AI(ward_comp_tex[i]), AI(0));
}
static void ward_apply_prop(int ped, int i) {
    if (ward_prop_draw[i] < 0) {
        c2(N_CLEAR_PED_PROP, AI(ped), AI(WARD_PROP_IDS[i]));
        return;
    }
    c5(N_SET_PED_PROP_INDEX, AI(ped), AI(WARD_PROP_IDS[i]),
       AI(ward_prop_draw[i]), AI(ward_prop_tex[i]), AI(1));
}
/* dir step on a component/prop row; row even=drawable odd=texture */
static void ward_adjust(int ped, int is_prop, int row, int dir) {
    ward_refresh(ped);
    if (!is_prop) {
        int i = row / 2;
        if (i < 0 || i >= WARD_COMP_COUNT) return;
        if (ward_comp_ndraw[i] <= 0) {
            snprintf(status_line, sizeof status_line, "%s: 0/0",
                     ward_comp_name(i));
            return;
        }
        if ((row & 1) == 0) {
            ward_comp_draw[i] = ward_wrap(ward_comp_draw[i] + dir,
                                          0, ward_comp_ndraw[i] - 1);
            ward_comp_tex[i] = 0;
        } else if (ward_comp_ntex[i] > 0) {
            ward_comp_tex[i] = ward_wrap(ward_comp_tex[i] + dir,
                                         0, ward_comp_ntex[i] - 1);
        }
        ward_apply_comp(ped, i);
        ward_refresh(ped);
        snprintf(status_line, sizeof status_line, "%s: %d/%d %s %d/%d",
                 ward_comp_name(i), ward_comp_draw[i] + 1,
                 ward_comp_ndraw[i], L(S_WD_TEXTURE),
                 ward_comp_ntex[i] > 0 ? ward_comp_tex[i] + 1 : 0,
                 ward_comp_ntex[i]);
        return;
    }
    int i = row / 2;
    if (i < 0 || i >= WARD_PROP_COUNT) return;
    if ((row & 1) == 0) {
        /* -1 (none) .. ndraw-1, so left from 0 removes the prop */
        ward_prop_draw[i] = ward_wrap(ward_prop_draw[i] + dir, -1,
                                      ward_prop_ndraw[i] - 1);
        ward_prop_tex[i] = 0;
        ward_apply_prop(ped, i);
    } else {
        if (ward_prop_draw[i] < 0 || ward_prop_ntex[i] <= 0) {
            snprintf(status_line, sizeof status_line, "%s: -",
                     ward_prop_name(i));
            return;
        }
        ward_prop_tex[i] = ward_wrap(ward_prop_tex[i] + dir,
                                     0, ward_prop_ntex[i] - 1);
        ward_apply_prop(ped, i);
    }
    ward_refresh(ped);
    if (ward_prop_draw[i] < 0)
        snprintf(status_line, sizeof status_line, "%s: -",
                 ward_prop_name(i));
    else
        snprintf(status_line, sizeof status_line, "%s: %d/%d %s %d/%d",
                 ward_prop_name(i), ward_prop_draw[i] + 1,
                 ward_prop_ndraw[i], L(S_WD_TEXTURE),
                 ward_prop_ntex[i] > 0 ? ward_prop_tex[i] + 1 : 0,
                 ward_prop_ntex[i]);
}

/* ---- v320 headlight + underglow colours ----
   Neon presets = old Arkael v206 full-saturation values;
   index 0 = off. Xenon colour names = 13 indices 0..12. */
#define NEON_PRESET_COUNT 7
static const int NEON_RGB[NEON_PRESET_COUNT][3] = {
    {0, 0, 0},          /* off */
    {255, 0, 255},      /* ungu */
    {0, 140, 255},      /* biru */
    {0, 255, 120},      /* hijau */
    {255, 0, 200},      /* pink */
    {255, 0, 0},        /* merah */
    {255, 255, 255}     /* putih */
};
static const int NEON_NAME_IDS[NEON_PRESET_COUNT] = {
    S_NEON_OFF, S_NEON_PURPLE, S_NEON_BLUE, S_NEON_GREEN,
    S_NEON_PINK, S_NEON_RED, S_NEON_WHITE
};
#define XENON_COLOR_COUNT 13
static const char *XENON_COLOR_NAMES[XENON_COLOR_COUNT] = {
    "White", "Blue", "Electric Blue", "Mint Green",
    "Lime Green", "Yellow", "Golden Shower", "Orange",
    "Red", "Pony Pink", "Hot Pink", "Purple", "Blacklight"
};
static int neon_idx;            /* 0 = off */
static int xenon_color_idx = -1; /* -1 = not set from menu */
static unsigned lamp_rng = 0x2545f491u;
static unsigned lamp_rand(void) {
    lamp_rng = lamp_rng * 1664525u + 1013904223u;
    return lamp_rng >> 16;
}
/* pure: random xenon index in 0..12, never equal to current
   when current is valid, so every tap visibly changes */
static int xenon_random_index(int cur, unsigned r) {
    int idx = (int)(r % XENON_COLOR_COUNT);
    if (idx == cur) idx = (idx + 1) % XENON_COLOR_COUNT;
    return idx;
}
static void apply_neon(int veh) {
    c2(N_SET_VEHICLE_MOD_KIT, AI(veh), AI(0));
    if (neon_idx == 0) {
        for (int i = 0; i < 4; i++)
            c3(N_SET_VEHICLE_NEON_ENABLED, AI(veh), AI(i), AI(0));
    } else {
        /* old v206 order: enable 4 sides, then colour */
        for (int i = 0; i < 4; i++)
            c3(N_SET_VEHICLE_NEON_ENABLED, AI(veh), AI(i), AI(1));
        c4(N_SET_VEHICLE_NEON_COLOUR, AI(veh),
           AI(NEON_RGB[neon_idx][0]), AI(NEON_RGB[neon_idx][1]),
           AI(NEON_RGB[neon_idx][2]));
    }
    snprintf(status_line, sizeof status_line, "%s: %s",
             L(S_V_NEON), L(NEON_NAME_IDS[neon_idx]));
    LOGI("neon idx=%d veh=%d", neon_idx, veh);
}
static void apply_random_headlight(int veh) {
    int cur = c1(N_GET_VEHICLE_XENON_LIGHT_COLOR_INDEX, AI(veh));
    if (cur < 0 || cur >= XENON_COLOR_COUNT) cur = xenon_color_idx;
    xenon_color_idx = xenon_random_index(cur, lamp_rand());
    c2(N_SET_VEHICLE_MOD_KIT, AI(veh), AI(0));
    c3(N_TOGGLE_VEHICLE_MOD, AI(veh), AI(22), AI(1)); /* xenon */
    t_xenon = 1;
    c2(N_SET_VEHICLE_XENON_LIGHT_COLOR_INDEX, AI(veh),
       AI(xenon_color_idx));
    snprintf(status_line, sizeof status_line, "%s: %s",
             L(S_V_LAMP_RANDOM),
             XENON_COLOR_NAMES[xenon_color_idx]);
    LOGI("xenon colour idx=%d veh=%d", xenon_color_idx, veh);
}

/* ---------------- menu items ---------------- */
static int item_count(int cat) {
    switch (cat) {
    case -1: return CAT_COUNT;
    case CAT_PLAYER: return 17; /* v366 +Jenis Efek Otomatis */
    case CAT_WARDROBE: return 4;
    case CAT_WARD_COMP: return WARD_COMP_COUNT * 2;
    case CAT_WARD_PROP: return WARD_PROP_COUNT * 2;
    case CAT_ORIGINAL: return 4;
    case CAT_VEHICLE: return 17;            /* +lampu v320 +percikan biru v345 +warna NOS v394 */
    case CAT_ADDON_CARS:
        return addon_veh_count > 0 ? addon_veh_count + 2 : 1;
    case CAT_WEAPON: return 16;
    case CAT_TELEPORT: return 1 + TELEPORT_COUNT + 5;
    case CAT_WEATHER: return 8;
    case CAT_TIME: return 8;
    case CAT_MISC: return 34; /* v360 +taksi/polisi/darah */
    case CAT_FUEL: return 3;
    case CAT_SPEEDO: return 4;
    case CAT_GRAPHICS: return 4;
    case CAT_BENNY: return 5;
    case CAT_ANIMATIONS: return 5;
    case CAT_BODYGUARDS: return 4 + PED_COUNT;
    case CAT_ADDON_PEDS: return addon_count > 0 ? addon_count : 1;
    case CAT_SETTINGS: return 9; /* v386 HUD GTA 6 dihapus */
    case CAT_VEH_SPAWNER: return 5; /* add-on + 4 categories */
    case CAT_VCAT_CAR: case CAT_VCAT_BIKE:
    case CAT_VCAT_PLANE: case CAT_VCAT_BOAT:
        return VCAT_COUNTS[cat - CAT_VCAT_CAR];
    case CAT_ADDON_VEHS:
        return addon_veh_count > 0 ? addon_veh_count + 2 : 1;
    case CAT_WEAPON_SELECT: return WEAPON_COUNT;
    }
    return 0;
}
static const char *onoff(int v) { return v ? "ON" : "OFF"; }
static int item_is_submenu(int cat, int idx) {
    if (cat == -1) return idx != CAT_SAVE_LOG;
    if (cat == CAT_PLAYER && idx >= 7 && idx <= 9) return 1;
    if (cat == CAT_WARDROBE && idx >= 2) return 1;
    if (cat == CAT_VEHICLE && idx == 1) return 1;    /* Vehicle Spawner */
    if (cat == CAT_VEH_SPAWNER) return 1; /* add-on + categories */
    if (cat == CAT_WEAPON && idx == 15) return 1;  /* Select Weapon */
    return 0;
}
static void item_label(int cat, int idx, char *buf, u64 cap) {
    buf[0] = 0;
    if (cat == -1) { s_copy(buf, cap, L(CAT_NAME_IDS[idx])); return; }
    switch (cat) {
    case CAT_PLAYER: {
        static const int items[17] = {
            S_P_INVINC, S_P_NEVER, S_P_HEAL, S_P_ARMOUR,
            S_P_FAST, S_P_JUMP, S_P_INVIS, S_ADDON_PEDS,
            S_P_WARDROBE, S_P_ORIGINAL, S_P_GHOSTMODE,
            S_P_GHOSTCOLOR, S_P_GHOSTSIZE, S_P_SKINEFFECT,
            S_P_PHANTOMCOLOR, S_P_PHANTOMMODE, S_P_AUTOFXTYPE
        };
        if (idx == 11)
            snprintf(buf, cap, "%s: %s", L(S_P_GHOSTCOLOR),
                     GHOST_COL_NAMES[ghost_flame_colour]);
        else if (idx == 12)
            snprintf(buf, cap, "%s: %s", L(S_P_GHOSTSIZE),
                     GHOST_SIZE_NAMES[ghost_flame_size]);
        else if (idx == 14)
            snprintf(buf, cap, "%s: %s",
                     L(S_P_PHANTOMCOLOR),
                     PHANTOM_COL_NAMES[phantom_colour]);
        else if (idx == 15)
            snprintf(buf, cap, "%s: %s",
                     L(S_P_PHANTOMMODE),
                     PHANTOM_MODE_NAMES[phantom_mode]);
        else if (idx == 16)
            snprintf(buf, cap, "%s: %s",
                     L(S_P_AUTOFXTYPE),
                     AUTO_FX_NAMES[auto_fx_type]);
        else
            s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_VEHICLE: {
        /* exact video order, lampu rows appended (v320) */
        static const int items[13] = {
            S_V_FIXWASH, S_VEH_SPAWNER, S_V_INVINC, S_P_INVIS,
            S_V_AUTOREPAIR, S_V_AUTOFLIP, S_V_SEATBELT, S_V_BOOST,
            S_V_SLIDY, S_V_NOGRAV, S_V_ENGON, S_V_ENGOFF, S_V_DELETE
        };
        if (idx < 13) s_copy(buf, cap, L(items[idx]));
        else if (idx == 13) {
            if (xenon_color_idx >= 0)
                snprintf(buf, cap, "%s: %s", L(S_V_LAMP_RANDOM),
                         XENON_COLOR_NAMES[xenon_color_idx]);
            else
                s_copy(buf, cap, L(S_V_LAMP_RANDOM));
        } else if (idx == 14)
            snprintf(buf, cap, "%s: %s", L(S_V_NEON),
                     L(NEON_NAME_IDS[neon_idx]));
        else if (idx == 15)
            s_copy(buf, cap, L(S_V_BLUESPARK));
        else
            snprintf(buf, cap, "%s: %s", L(S_V_NOSCOLOR),
                     NOS_COL_NAMES[nos_colour >= 0 &&
                         nos_colour < NOS_COL_COUNT
                             ? nos_colour : 0]);
        return;
    }
    case CAT_ADDON_CARS:
    case CAT_ADDON_VEHS:
        if (addon_veh_count <= 0) s_copy(buf, cap, L(S_ADDON_EMPTY));
        else if (idx == 0) s_copy(buf, cap, L(S_SORT_NAME));
        else if (idx == 1) s_copy(buf, cap, L(S_SORT_NEWEST));
        else s_copy(buf, cap, addon_vehs[idx - 2]);
        return;
    case CAT_VEH_SPAWNER:
        if (idx == 0)
            snprintf(buf, cap, L(S_ADDON_VEHS_FMT), addon_veh_count);
        else
            s_copy(buf, cap,
                   L(S_VCAT_CAR + VCAT_BY_ROW[idx] - CAT_VCAT_CAR));
        return;
    case CAT_VCAT_CAR: case CAT_VCAT_BIKE:
    case CAT_VCAT_PLANE: case CAT_VCAT_BOAT:
        snprintf(buf, cap, "%s",
                 VCAT_MODELS[cat - CAT_VCAT_CAR][idx]);
        return;
    case CAT_WEAPON: {
        static const int items[16] = {
            S_W_GIVEALL, S_W_INFAMMO, S_W_REMOVE, S_W_MAXAMMO,
            S_W_ATTACH, S_W_PARACHUTE, S_W_INFCLIP, S_W_INFRES,
            S_W_EXPMELEE, S_W_EXPAMMO, S_W_FIREAMMO, S_W_DAMAGE,
            S_W_ONEHIT, S_W_BULLETTIME, S_W_TINT, S_W_SELECT
        };
        if (idx == 11)
            snprintf(buf, cap, "%s: %.1fx", L(items[idx]),
                     weapon_damage_tenths / 10.0);
        else if (idx == 14)
            snprintf(buf, cap, "%s: %d", L(items[idx]), weapon_tint);
        else
            s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_WEAPON_SELECT:
        snprintf(buf, cap, "%s", WEAPONS[idx] + 7); /* strip WEAPON_ */
        return;
    case CAT_TELEPORT: {
        static const int extra[5] = {
            S_TP_FORWARD, S_TP_UP50, S_TP_OBJECTIVE,
            S_TP_WPHERE, S_TP_GROUND
        };
        if (idx == 0) s_copy(buf, cap, L(S_TP_WAYPOINT));
        else if (idx <= TELEPORT_COUNT)
            snprintf(buf, cap, "%s", TELEPORTS[idx - 1].name);
        else s_copy(buf, cap, L(extra[idx - 1 - TELEPORT_COUNT]));
        return;
    }
    case CAT_WEATHER:
        if (idx == 0)
            snprintf(buf, cap, "%s: %s", L(S_WE_TYPE),
                     WEATHER_NAMES[weather_idx]);
        else if (idx == 1)
            snprintf(buf, cap, "%s: %s", L(S_WE_CLOUD),
                     CLOUD_NAMES[cloud_idx]);
        else if (idx == 2) s_copy(buf, cap, L(S_WE_SNOWGROUND));
        else if (idx == 3)
            snprintf(buf, cap, "%s: %.1f", L(S_WE_WIND),
                     wind_half / 2.0);
        else if (idx == 4)
            snprintf(buf, cap, "%s: %.2f", L(S_WE_WAVES),
                     waves_quarter / 4.0);
        else if (idx == 5)
            snprintf(buf, cap, "%s: %.1f", L(S_WE_PUDDLES),
                     puddles_tenths / 10.0);
        else if (idx == 6)
            snprintf(buf, cap, "%s: %s", L(S_WE_GRAVITY),
                     GRAVITY_NAMES[gravity_idx]);
        else s_copy(buf, cap, L(S_WE_RESET));
        return;
    case CAT_TIME: {
        static const int items[4] = { S_T_MORNING, S_T_NOON, S_T_EVENING, S_T_MIDNIGHT };
        if (idx < 4) s_copy(buf, cap, L(items[idx]));
        else if (idx == 4)
            snprintf(buf, cap, "%s: %02d", L(S_T_HOUR),
                     c0(N_GET_CLOCK_HOURS));
        else if (idx == 5)
            snprintf(buf, cap, "%s: %02d", L(S_T_MINUTE),
                     c0(N_GET_CLOCK_MINUTES));
        else if (idx == 6) s_copy(buf, cap, L(S_T_PAUSE));
        else
            snprintf(buf, cap, "%s: %.1fx", L(S_T_SLOWMO),
                     slowmo_tenths / 10.0);
        return;
    }
    case CAT_BODYGUARDS:
        if (idx == 0)
            snprintf(buf, cap, L(S_BG_ACTIVE_FMT),
                     bg_count_active(), BG_MAX);
        else if (idx == 1) s_copy(buf, cap, L(S_BG_GOD));
        else if (idx == 2)
            snprintf(buf, cap, "%s: %s", L(S_BG_WEAPON),
                     BG_WEAPON_NAMES[bg_weapon_idx]);
        else if (idx == 3) s_copy(buf, cap, L(S_BG_DISMISS));
        else snprintf(buf, cap, "%s", PED_MODELS[idx - 4]);
        return;
    case CAT_ORIGINAL:
        if (idx == 0)
            snprintf(buf, cap, "%s: %s", L(S_P_ORIGINAL),
                     ORIGINAL_NAMES[original_auto_index()]);
        else
            snprintf(buf, cap, "%s", ORIGINAL_NAMES[idx - 1]);
        return;
    case CAT_WARDROBE: {
        static const int items[4] = { S_WD_RANDOM, S_WD_DEFAULT,
            S_WD_COMPONENTS, S_WD_PROPS };
        s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_WARD_COMP: {
        int i = idx / 2;
        if ((idx & 1) == 0)
            snprintf(buf, cap, "%s: %d/%d", ward_comp_name(i),
                     ward_comp_ndraw[i] > 0 ? ward_comp_draw[i] + 1 : 0,
                     ward_comp_ndraw[i]);
        else
            snprintf(buf, cap, "%s %s: %d/%d", ward_comp_name(i),
                     L(S_WD_TEXTURE),
                     ward_comp_ntex[i] > 0 ? ward_comp_tex[i] + 1 : 0,
                     ward_comp_ntex[i]);
        return;
    }
    case CAT_WARD_PROP: {
        int i = idx / 2;
        if ((idx & 1) == 0) {
            if (ward_prop_draw[i] < 0)
                snprintf(buf, cap, "%s: -", ward_prop_name(i));
            else
                snprintf(buf, cap, "%s: %d/%d", ward_prop_name(i),
                         ward_prop_draw[i] + 1, ward_prop_ndraw[i]);
        } else
            snprintf(buf, cap, "%s %s: %d/%d", ward_prop_name(i),
                     L(S_WD_TEXTURE),
                     ward_prop_ntex[i] > 0 ? ward_prop_tex[i] + 1 : 0,
                     ward_prop_ntex[i]);
        return;
    }
    case CAT_ADDON_PEDS:
        if (addon_count > 0) s_copy(buf, cap, addon_peds[idx]);
        else s_copy(buf, cap, L(S_ADDON_EMPTY));
        return;
    case CAT_MISC: {
        static const int items[6] = { S_M_HIDEHUD, S_M_HIDERADAR,
            S_M_BLACKOUT, S_M_NOPEDS, S_M_NOTRAFFIC, S_M_HIDEHUDRADAR };
        if (idx < 6) { s_copy(buf, cap, L(items[idx])); return; }
        if (idx == 6)
            snprintf(buf, cap, "%s : %d%%", L(S_M_PEDDENS),
                     dens_ped_tenths * 10);
        else if (idx == 7)
            snprintf(buf, cap, "%s : %d%%", L(S_M_VEHDENS),
                     dens_veh_tenths * 10);
        else if (idx == 8)
            snprintf(buf, cap, "%s : %d%%", L(S_M_TRFDENS),
                     dens_trf_tenths * 10);
        else if (idx == 9)
            snprintf(buf, cap, L(S_M_SPAWNNPC_FMT), spawn_npc_count);
        else if (idx == 10)
            snprintf(buf, cap, L(S_M_SPAWNVEH_FMT), spawn_veh_count);
        else if (idx == 24)
            snprintf(buf, cap, "%s: %d", L(S_M_FAKEWANT), fake_wanted);
        else if (idx == 27)
            snprintf(buf, cap, "%s: %s", L(S_M_CAMMODE),
                     CAM_MODE_NAMES[cam_mode_idx]);
        else if (idx == 31) s_copy(buf, cap, L(S_M_TAXI));
        else if (idx == 32) s_copy(buf, cap, L(S_M_POLICE));
        else if (idx == 33) s_copy(buf, cap, L(S_M_BLOOD));
        else {
            static const int world[20] = {
                S_WLD_KILL, S_WLD_EXPVEH, S_WLD_JUMPVEH, S_WLD_CLEAR,
                S_WLD_FIREWORK, S_WLD_METEOR, S_WLD_EMP, S_WLD_RIOT,
                S_WLD_FWLOOP, S_WLD_METLOOP, S_WLD_JUMPLOOP,
                S_M_RADIO, S_M_BIGMAP, S_M_FAKEWANT, S_M_COORDS,
                S_M_FPS, S_M_CAMMODE, S_M_TOPDOWN, S_M_CINEMATIC,
                S_M_NOSHAKE
            };
            s_copy(buf, cap, L(world[idx - 11]));
        }
        return;
    }
    case CAT_FUEL: {
        static const int items[3] = { S_F_FILL, S_F_CHECK, S_F_REPAIRENG };
        s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_SPEEDO: {
        static const int items[4] = { S_SP_SHOW, S_SP_SAVE, S_SP_BRING, S_SP_SIT };
        s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_GRAPHICS: {
        static const int items[4] = { S_G_MBP, S_G_MBV, S_G_CLEAR, S_G_SHOWHUD };
        s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_BENNY: {
        static const int items[5] = { S_V_FIXWASH, S_B_MAX, S_B_TURBO, S_B_XENON, S_B_TELEPORT };
        s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_ANIMATIONS: {
        static const int items[5] = { S_A_YOGA, S_A_GUARD, S_A_PICNIC, S_A_SMOKING, S_A_STOP };
        s_copy(buf, cap, L(items[idx]));
        return;
    }
    case CAT_SETTINGS:
        if (idx == 0) snprintf(buf, cap, L(S_SET_MENU_FMT), menu_open ? "ON" : "OFF");
        else if (idx == 1) s_copy(buf, cap, L(S_SET_TOUCH));
        else if (idx == 2) s_copy(buf, cap, L(S_SET_RESET));
        else if (idx == 3) s_copy(buf, cap, L(S_SET_CLOSE));
        else if (idx == 4)
            snprintf(buf, cap, "%s: %s", L(S_SET_THEME),
                     THEME_NAMES[ensure_lang()][theme_idx]);
        else if (idx == 5) s_copy(buf, cap, L(S_SET_NOSBTN));
        else if (idx == 6) s_copy(buf, cap, L(S_SET_KILLCAM));
        else if (idx == 7) s_copy(buf, cap, L(S_SET_CRASHCAM));
        else s_copy(buf, cap, "Arkael GTA 5 v1.2.0 build 409");
        return;
    }
}

/* ---------------- actions ---------------- */
static int cur_vehicle(int ped) {
    if (!c2(N_IS_PED_IN_ANY_VEHICLE, AI(ped), AI(0))) return 0;
    int veh = c2(N_GET_VEHICLE_PED_IS_IN, AI(ped), AI(0));
    return (veh && c1(N_DOES_ENTITY_EXIST, AI(veh))) ? veh : 0;
}
/* v358 Sabuk Pengaman, alur D4 ext_seatbelt_sync persis:
   lama cuma SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE=1, itu hanya
   anti jatuh dari motor; mental dari mobil saat nabrak adalah
   fly-thru-windscreen (config flag 32) + ragdoll collision,
   yang tidak pernah dimatikan, jadi tetap terlempar.
   ON: flag 32=0, knocked=1, dragged=0, stay-jacked=1, dan
   selama di kendaraan ragdoll collision/can/from-impact=0.
   Keluar kendaraan normal tetap bisa (tidak ada lock pintu /
   task leave diblokir); ragdoll dipulihkan begitu di luar
   kendaraan atau toggle OFF / Reset All. */
static void seatbelt_restore_ragdoll(int ped) {
    if (!seatbelt_blocked_ragdoll) return;
    c2(N_SET_PED_RAGDOLL_ON_COLLISION, AI(ped), AI(1));
    c2(N_SET_PED_CAN_RAGDOLL, AI(ped), AI(1));
    c2(N_SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT, AI(ped), AI(1));
    seatbelt_blocked_ragdoll = 0;
}
static void seatbelt_apply(int ped, int on) {
    if (on) {
        c3(N_SET_PED_CONFIG_FLAG, AI(ped), AI(32), AI(0));
        c2(N_SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE, AI(ped), AI(1));
        c2(N_SET_PED_CAN_BE_DRAGGED_OUT, AI(ped), AI(0));
        c2(N_SET_PED_STAY_IN_VEHICLE_WHEN_JACKED, AI(ped), AI(1));
        if (c2(N_IS_PED_IN_ANY_VEHICLE, AI(ped), AI(0))) {
            c2(N_SET_PED_RAGDOLL_ON_COLLISION, AI(ped), AI(0));
            c2(N_SET_PED_CAN_RAGDOLL, AI(ped), AI(0));
            c2(N_SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT,
               AI(ped), AI(0));
            seatbelt_blocked_ragdoll = 1;
        } else {
            seatbelt_restore_ragdoll(ped);
        }
    } else {
        c3(N_SET_PED_CONFIG_FLAG, AI(ped), AI(32), AI(1));
        c2(N_SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE, AI(ped), AI(0));
        c2(N_SET_PED_CAN_BE_DRAGGED_OUT, AI(ped), AI(1));
        c2(N_SET_PED_STAY_IN_VEHICLE_WHEN_JACKED, AI(ped), AI(0));
        seatbelt_restore_ragdoll(ped);
    }
}
/* Restore the last vehicle Vehicle Invisibility hid, wherever the
   player is now. Safe when it no longer exists. */
static void restore_hidden_vehicle(void) {
    if (last_hidden_veh && c1(N_DOES_ENTITY_EXIST, AI(last_hidden_veh))) {
        c3(N_SET_ENTITY_VISIBLE, AI(last_hidden_veh), AI(1), AI(0));
        LOGI("vehicle invisibility restore veh=%d", last_hidden_veh);
    }
    last_hidden_veh = 0;
}
/* v346: turn both invisibility toggles OFF and show the ped
   and vehicle we hid, wherever they are now. Used on skin
   change, back-to-original, death and respawn. */
static void clear_invisibility(int ped) {
    if (t_invisible || t_veh_invisible || last_hidden_ped ||
        last_hidden_veh)
        LOGI("invisibility clear ped=%d hidden_ped=%d hidden_veh=%d",
             ped, last_hidden_ped, last_hidden_veh);
    t_invisible = 0;
    t_veh_invisible = 0;
    if (last_hidden_ped &&
        c1(N_DOES_ENTITY_EXIST, AI(last_hidden_ped)))
        c3(N_SET_ENTITY_VISIBLE, AI(last_hidden_ped), AI(1), AI(0));
    last_hidden_ped = 0;
    if (ped && c1(N_DOES_ENTITY_EXIST, AI(ped)))
        c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(1), AI(0));
    restore_hidden_vehicle();
    if (ped) {
        int veh = cur_vehicle(ped);
        if (veh) c3(N_SET_ENTITY_VISIBLE, AI(veh), AI(1), AI(0));
    }
}
static void give_all_weapons(int ped) {
    for (int i = 0; i < WEAPON_COUNT; i++) {
        u32 hash = (u32)c1(N_GET_HASH_KEY, AS(WEAPONS[i]));
        if (hash) c5(N_GIVE_WEAPON_TO_PED, AI(ped), AI(hash), AI(9999), AI(0), AI(0));
    }
    snprintf(status_line, sizeof status_line, L(S_ST_WEAPONS_GIVEN), WEAPON_COUNT);
    LOGI("give all weapons ped=%d count=%d", ped, WEAPON_COUNT);
}
static void teleport_to(int ped, float x, float y, float z, const char *name) {
    c3(N_REQUEST_COLLISION_AT_COORD, AF(x), AF(y), AF(z));
    int veh = cur_vehicle(ped);
    int target = veh ? veh : ped;
    c8(N_SET_ENTITY_COORDS, AI(target), AF(x), AF(y), AF(z),
       AI(0), AI(0), AI(0), AI(1));
    snprintf(status_line, sizeof status_line, L(S_ST_TELEPORT), name);
    LOGI("teleport %s -> %.1f %.1f %.1f target=%d", name, x, y, z, target);
}
static void teleport_waypoint(int ped) {
    int blip = c1(N_GET_FIRST_BLIP_INFO_ID, AI(8));   /* waypoint sprite */
    if (!blip || !c1(N_DOES_BLIP_EXIST, AI(blip))) {
        snprintf(status_line, sizeof status_line, "%s", L(S_ST_NO_WAYPOINT));
        LOGI("teleport waypoint: no blip");
        return;
    }
    c1(N_GET_BLIP_COORDS, AI(blip));
    float x = *(float *)(result_buf + 0);
    float y = *(float *)(result_buf + 8);
    float z = *(float *)(result_buf + 0x10);
    float ground = 0.0f;
    u64 args[6] = {AF(x), AF(y), AF(1000.0f), AS(&ground), AI(0), AI(0)};
    calln_out(N_GET_GROUND_Z_FOR_3D_COORD, 6, args, &ground);
    if (res_i() && ground > -100.0f) z = ground + 1.0f;
    else if (z < 1.0f) z = 50.0f;
    teleport_to(ped, x, y, z, "Waypoint");
}


/* ---------------- v311 D4-parity helpers (own code) ----------------
   Flows/values follow D4 Trainer 2.5.1 source (GPL-3.0-only)
   where the audit could read them (ext_* handlers); CLASS_B
   items (weather type, wind, waves, puddles, gravity, weapon
   damage/bullet-time values) are reconstructions with the
   standard natives verified in this engine, not D4 copies.
   See audit-d4-fitur-vs-arkael-v311.md for the split. */
static void apply_weather(void) {
    /* Falling snow (Snow/Blizzard/Xmas) is the weather type;
       D4's own handler is binary-only, so this uses the
       persist variant verified in this engine. */
    c1(N_SET_WEATHER_TYPE_NOW_PERSIST, AS(WEATHER_NATIVE[weather_idx]));
    snprintf(status_line, sizeof status_line, L(S_ST_WEATHER_FMT),
             WEATHER_NAMES[weather_idx]);
    LOGI("weather %s", WEATHER_NATIVE[weather_idx]);
}
static void apply_cloud(void) {
    if (cloud_idx == 0) c0(N_UNLOAD_ALL_CLOUD_HATS);
    else c2(N_LOAD_CLOUD_HAT, AS(CLOUD_NATIVE[cloud_idx]), AF(0.5f));
    snprintf(status_line, sizeof status_line, "%s: %s",
             L(S_WE_CLOUD), CLOUD_NAMES[cloud_idx]);
}
/* Ground snow: exact D4 ext_wth_snow order (audit section 2.1).
   ON: REQUEST_NAMED_PTFX_ASSET("core_snow") once, then
   FORCE_GROUND_SNOW_PASS_B3889(1) -> USE_SNOW_FOOT_VFX...(1) ->
   USE_SNOW_WHEEL_VFX...(1) -> SET_SNOW(1.0f), repeated every
   64 frames while ON (apply_toggles). OFF: same four with 0
   and SET_SNOW(-1.0f). All four natives exist in this engine
   under exactly these names (verified .symtab). */
static void apply_snow_ground(int on) {
    c1(N_FORCE_GROUND_SNOW_PASS_B3889, AI(on));
    c1(N_USE_SNOW_FOOT_VFX_WHEN_UNSHELTERED, AI(on));
    c1(N_USE_SNOW_WHEEL_VFX_WHEN_UNSHELTERED, AI(on));
    c1(N_SET_SNOW, AF(on ? 1.0f : -1.0f));
}
static void set_snow_ground(int on) {
    t_snow_ground = on;
    if (on) c1(N_REQUEST_NAMED_PTFX_ASSET, AS("core_snow"));
    apply_snow_ground(on);
    snprintf(status_line, sizeof status_line, "%s %s",
             L(S_WE_SNOWGROUND), onoff(on));
    LOGI("snow on ground %s", onoff(on));
}
static void apply_wind(void) {
    float v = wind_half / 2.0f;
    /* SET_WIND_SPEED clamps to 1..12 in this engine (wrapper
       fmin/fmax); SET_WIND writes the same global unclamped,
       so values below 1.0 go through SET_WIND. */
    if (v >= 1.0f) c1(N_SET_WIND_SPEED, AF(v));
    else c1(N_SET_WIND, AF(v));
    snprintf(status_line, sizeof status_line, "%s: %.1f",
             L(S_WE_WIND), (double)v);
}
static void apply_waves(void) {
    float v = waves_quarter / 4.0f;
    c1(N_WATER_OVERRIDE_SET_OCEANWAVEAMPLITUDE, AF(v));
    c1(N_WATER_OVERRIDE_SET_SHOREWAVEAMPLITUDE, AF(v));
    snprintf(status_line, sizeof status_line, "%s: %.2f",
             L(S_WE_WAVES), (double)v);
}
static void apply_puddles(void) {
    float v = puddles_tenths / 10.0f;
    c1(N_SET_RAIN, AF(v));
    snprintf(status_line, sizeof status_line, "%s: %.1f",
             L(S_WE_PUDDLES), (double)v);
}
static void apply_gravity(void) {
    c1(N_SET_GRAVITY_LEVEL, AI(gravity_idx));
    snprintf(status_line, sizeof status_line, "%s: %s",
             L(S_WE_GRAVITY), GRAVITY_NAMES[gravity_idx]);
}
static void reset_weather(void) {
    c0(N_CLEAR_WEATHER_TYPE_PERSIST);
    cloud_idx = 0;
    c0(N_UNLOAD_ALL_CLOUD_HATS);
    wind_half = 2; waves_quarter = 4; puddles_tenths = 0;
    gravity_idx = 0;
    apply_wind(); apply_waves(); apply_puddles(); apply_gravity();
    snprintf(status_line, sizeof status_line, "%s", L(S_WE_RESET));
    LOGI("weather reset");
}
static void ped_pos(int ped, float *x, float *y, float *z) {
    c2(N_GET_ENTITY_COORDS, AI(ped), AI(1));
    *x = *(float *)(result_buf + 0);
    *y = *(float *)(result_buf + 8);
    *z = *(float *)(result_buf + 0x10);
}
static float ground_z(float x, float y, float z, float fallback) {
    float gz = 0.0f;
    u64 args[6] = {AF(x), AF(y), AF(z), AS(&gz), AI(0), AI(0)};
    calln_out(N_GET_GROUND_Z_FOR_3D_COORD, 6, args, &gz);
    return (res_i() && gz > -190.0f) ? gz : fallback;
}
static void add_explosion(float x, float y, float z, int type,
                          float scale, float shake) {
    u64 v[9] = {AF(x), AF(y), AF(z), AI(type), AF(scale),
                AI(1), AI(0), AF(shake), AI(0)};
    calln(N_ADD_EXPLOSION, 9, v);
}
/* 16 fixed directions (no libm in this nostdlib build) */
static const float DIR16[16][2] = {
    {1,0},{0.924f,0.383f},{0.707f,0.707f},{0.383f,0.924f},
    {0,1},{-0.383f,0.924f},{-0.707f,0.707f},{-0.924f,0.383f},
    {-1,0},{-0.924f,-0.383f},{-0.707f,-0.707f},{-0.383f,-0.924f},
    {0,-1},{0.383f,-0.924f},{0.707f,-0.707f},{0.924f,-0.383f}
};
static void fireworks_burst(int ped) {
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    for (int i = 0; i < 6; i++) {
        const float *d = DIR16[(i * 3) & 15];
        float h = 22.0f + (i % 3) * 3.5f;   /* 22 / 25.5 / 29 */
        add_explosion(x + d[0] * 16.0f, y + d[1] * 16.0f, z + h,
                      38, 1.0f, 0.0f);
    }
    snprintf(status_line, sizeof status_line, "%s", L(S_WLD_FIREWORK));
}
static void meteor_strike(int ped) {
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    static const float radii[3] = {20.0f, 26.0f, 32.0f};
    for (int i = 0; i < 3; i++) {
        const float *d = DIR16[(i * 5 + 2) & 15];
        float ex = x + d[0] * radii[i], ey = y + d[1] * radii[i];
        float ez = ground_z(ex, ey, z + 60.0f, z);
        add_explosion(ex, ey, ez, 29, 2.0f, 0.75f);
    }
    snprintf(status_line, sizeof status_line, "%s", L(S_WLD_METEOR));
}
static int closest_vehicle_not_own(int ped, float radius) {
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    int own = cur_vehicle(ped);
    int veh = c6(N_GET_CLOSEST_VEHICLE, AF(x), AF(y), AF(z),
                 AF(radius), AI(0), AI(70));
    if (veh && veh != own && c1(N_DOES_ENTITY_EXIST, AI(veh)))
        return veh;
    if (!own) return 0;
    /* own vehicle is closest: probe offset centres so the
       action still finds another vehicle nearby */
    for (int i = 0; i < 4; i++) {
        const float *d = DIR16[i * 4];
        veh = c6(N_GET_CLOSEST_VEHICLE, AF(x + d[0] * 20.0f),
                 AF(y + d[1] * 20.0f), AF(z), AF(radius),
                 AI(0), AI(70));
        if (veh && veh != own && c1(N_DOES_ENTITY_EXIST, AI(veh)))
            return veh;
    }
    return 0;
}
static void bounce_vehicle(int veh, float force) {
    u64 v[14] = {AI(veh), AI(1), AF(0.0f), AF(0.0f), AF(force),
                 AF(0.0f), AF(0.0f), AF(0.0f), AI(0), AI(0),
                 AI(1), AI(1), AI(0), AI(1)};
    calln(N_APPLY_FORCE_TO_ENTITY, 14, v);
}
static void world_kill_enemies(int ped) {
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    int killed = 0;
    /* D4 walks the ped pool (radius 110, combat filter). This
       engine path uses GET_CLOSEST_PED repeatedly: each killed
       enemy drops out, the next closest is checked. A closest
       non-combat ped stops the scan (pool difference, noted). */
    for (int i = 0; i < 16; i++) {
        int out = 0;
        u64 args[10] = {AF(x), AF(y), AF(z), AF(110.0f), AI(1),
                        AI(0), AS(&out), AI(0), AI(0), AI(-1)};
        calln_out(N_GET_CLOSEST_PED, 10, args, &out);
        if (!res_i() || !out || out == ped) break;
        if (c2(N_IS_ENTITY_DEAD, AI(out), AI(0))) break;
        if (!c2(N_IS_PED_IN_COMBAT, AI(out), AI(ped))) break;
        c3(N_SET_ENTITY_HEALTH, AI(out), AI(0), AI(0));
        killed++;
    }
    if (killed)
        snprintf(status_line, sizeof status_line, "%s: %d",
                 L(S_WLD_KILL), killed);
    else
        snprintf(status_line, sizeof status_line, "%s",
                 L(S_ST_NONE_NEAR));
    LOGI("kill nearest enemies killed=%d", killed);
}
static void world_explode_vehicle(int ped) {
    int veh = closest_vehicle_not_own(ped, 95.0f);
    if (!veh) {
        snprintf(status_line, sizeof status_line, "%s",
                 L(S_ST_NONE_NEAR));
        return;
    }
    c3(N_EXPLODE_VEHICLE, AI(veh), AI(1), AI(0));
    snprintf(status_line, sizeof status_line, "%s", L(S_WLD_EXPVEH));
}
static void world_bounce_vehicle(int ped) {
    int veh = closest_vehicle_not_own(ped, 85.0f);
    if (!veh) {
        snprintf(status_line, sizeof status_line, "%s",
                 L(S_ST_NONE_NEAR));
        return;
    }
    bounce_vehicle(veh, 9.5f);
    snprintf(status_line, sizeof status_line, "%s", L(S_WLD_JUMPVEH));
}
static void world_clear_area(int ped) {
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    u64 v[11] = {AF(x), AF(y), AF(z), AF(120.0f), AI(0), AI(0),
                 AI(0), AI(0), AI(0), AI(0), AI(0)};
    calln(N_CLEAR_AREA_OF_VEHICLES, 11, v);
    c5(N_CLEAR_AREA_OF_PEDS, AF(x), AF(y), AF(z), AF(120.0f), AI(1));
    c5(N_CLEAR_AREA_OF_COPS, AF(x), AF(y), AF(z), AF(120.0f), AI(0));
    c5(N_CLEAR_AREA_OF_PROJECTILES, AF(x), AF(y), AF(z),
       AF(120.0f), AI(0));
    snprintf(status_line, sizeof status_line, "%s", L(S_WLD_CLEAR));
}
static u32 current_weapon(int ped) {
    u32 hash = 0;
    u64 args[3] = {AI(ped), AS(&hash), AI(0)};
    calln_out(N_GET_CURRENT_PED_WEAPON, 3, args, &hash);
    return hash;
}
static void weapon_max_ammo(int ped) {
    int done = 0;
    for (int i = 0; i < WEAPON_COUNT; i++) {
        u32 hash = (u32)c1(N_GET_HASH_KEY, AS(WEAPONS[i]));
        if (!hash || !c3(N_HAS_PED_GOT_WEAPON, AI(ped), AI(hash), AI(0)))
            continue;
        int max = 0;
        u64 args[3] = {AI(ped), AI(hash), AS(&max)};
        calln_out(N_GET_MAX_AMMO, 3, args, &max);
        if (max > 9999) max = 9999;
        if (max > 0) {
            c3(N_SET_PED_AMMO, AI(ped), AI(hash), AI(max));
            done++;
        }
    }
    snprintf(status_line, sizeof status_line, "%s: %d",
             L(S_W_MAXAMMO), done);
}
static const char *WEAPON_COMPONENTS[] = {
    "COMPONENT_AT_PI_SUPP", "COMPONENT_AT_AR_SUPP",
    "COMPONENT_AT_SR_SUPP", "COMPONENT_AT_PI_FLSH",
    "COMPONENT_AT_AR_FLSH", "COMPONENT_AT_AR_AFGRIP",
    "COMPONENT_AT_SCOPE_MEDIUM", "COMPONENT_AT_SCOPE_MACRO",
    "COMPONENT_AT_SCOPE_LARGE", "COMPONENT_PISTOL_CLIP_02",
    "COMPONENT_COMBATPISTOL_CLIP_02", "COMPONENT_APPISTOL_CLIP_02",
    "COMPONENT_MICROSMG_CLIP_02", "COMPONENT_SMG_CLIP_02",
    "COMPONENT_ASSAULTRIFLE_CLIP_02", "COMPONENT_CARBINERIFLE_CLIP_02",
    "COMPONENT_ADVANCEDRIFLE_CLIP_02", "COMPONENT_PUMPSHOTGUN_CLIP_02",
    "COMPONENT_SNIPERRIFLE_CLIP_02", "COMPONENT_MG_CLIP_02",
    "COMPONENT_COMBATMG_CLIP_02", "COMPONENT_HEAVYSNIPER_CLIP_02"
};
static void weapon_all_attachments(int ped) {
    u32 weapon = current_weapon(ped);
    if (!weapon || weapon == 0xA2719263u) {   /* unarmed */
        snprintf(status_line, sizeof status_line, "%s",
                 L(S_ST_NONE_NEAR));
        return;
    }
    int n = (int)(sizeof WEAPON_COMPONENTS /
                  sizeof WEAPON_COMPONENTS[0]);
    for (int i = 0; i < n; i++) {
        u32 comp = (u32)c1(N_GET_HASH_KEY, AS(WEAPON_COMPONENTS[i]));
        if (comp)
            c3(N_GIVE_WEAPON_COMPONENT_TO_PED, AI(ped),
               AI(weapon), AI(comp));
    }
    snprintf(status_line, sizeof status_line, "%s", L(S_W_ATTACH));
}
static void apply_weapon_damage(int player) {
    float v = t_onehit ? 100.0f : weapon_damage_tenths / 10.0f;
    c2(N_SET_PLAYER_WEAPON_DAMAGE_MODIFIER, AI(player), AF(v));
}

/* ---- v333 killcam + crashcam, v334 selectable in Menyoo
   Settings (default ON, persisted); originally automatic (user 21 Dec 2026
   09:02-09:06 WIB: "Bisa di tambah" / "Sekalian ya" /
   "Di tambah otomatis aja", no Menyoo toggle).
   Reference files read in full (audit-killcam-crashcam.md):
   community killcam_v3.so + crashcam_plugin.so are STT-host
   plugins (plugin_init/tick, native offsets of this same
   1.73 engine) with no licence/permission known, so NO
   binary/code is copied; the flow below is own code in
   this Menyoo native, always on.
   Killcam flow from the file: poll the player's target /
   free-aim entity, remember a living ped candidate; when
   that ped dies and GET_PED_SOURCE_OF_DEATH is the player
   ped, roll chance, then a scripted camera shot around
   the victim (DEFAULT_SCRIPTED_CAMERA, POINT_CAM_AT_ENTITY,
   DISABLE_AIM_CAM_THIS_UPDATE) with slow motion
   (duration_ms 2900, slow_scale 0.42, cooldown_ms 1200 in
   the supplied ini; chance uses the plugin default 35 --
   the ini chance=5 is 5 percent and would almost never
   show, which the user would read as gimmick).
   Crashcam flow from the file: watch vehicle speed; a
   hard speed drop with collision, or ejection (was in a
   vehicle, now ragdoll/falling), triggers slow motion
   0.5 + HAND_SHAKE gameplay-cam shake for ~450ms then a
   ramp back to normal, cooldown ~2.6s. No scripted cam,
   so it cannot fight the killcam/topdown cameras.
   Safety: both stop clean on death/loading (v332 lesson),
   pause menu, menu open, topdown/cinematic active; time
   scale always restored through apply_time_scale() so
   bullet-time/slow-motion toggles keep their own value. */
#define KC_DURATION_TICKS 174   /* 2900ms at 60fps */
#define KC_COOLDOWN_TICKS 72    /* 1200ms */
#define KC_CHANCE 35            /* plugin default percent */
#define CC_SLOW_TICKS 27        /* ~450ms */
#define CC_RAMP_TICKS 90
#define CC_COOLDOWN_TICKS 156   /* ~2.6s */
static int kc_candidate, kc_cam, kc_target, kc_ticks;
static int kc_cooldown, kc_preset;
static int cc_ticks, cc_cooldown, cc_was_veh;
static float cc_prev_speed;
static void kc_stop(void) {
    if (kc_cam) {
        if (c0(N_GET_RENDERING_CAM) == kc_cam)
            c6(N_RENDER_SCRIPT_CAMS, AI(0), AI(0), AI(0),
               AI(1), AI(0), AI(0));
        c2(N_SET_CAM_ACTIVE, AI(kc_cam), AI(0));
        c2(N_DESTROY_CAM, AI(kc_cam), AI(0));
        kc_cam = 0;
        apply_time_scale();
        LOGI("killcam restored");
    }
    kc_target = 0;
    kc_ticks = 0;
}
static void cc_stop(void) {
    if (cc_ticks > 0) apply_time_scale();
    cc_ticks = 0;
}
static void stop_kill_crash_cam(void) {
    kc_stop();
    cc_stop();
    kc_candidate = 0;
    cc_was_veh = 0;
    cc_prev_speed = 0.0f;
}
static int kc_start(int ped, int target) {
    if (!t_killcam) return 0;
    if (t_topdown || t_cinematic || menu_open) return 0;
    if (c0(N_GET_RENDERING_CAM) != -1 ||
        !c0(N_IS_GAMEPLAY_CAM_RENDERING)) return 0;
    int cam = c2(N_CREATE_CAM,
                 AS("DEFAULT_SCRIPTED_CAMERA"), AI(1));
    if (!cam) return 0;
    kc_cam = cam;
    kc_target = target;
    kc_ticks = KC_DURATION_TICKS;
    kc_cooldown = KC_COOLDOWN_TICKS;
    kc_preset = (kc_preset + 1) % 4;
    c2(N_SET_CAM_FOV, AI(cam), AF(50.0f));
    c5(N_POINT_CAM_AT_ENTITY, AI(cam), AI(target),
       AF(0.0f), AF(0.0f), AF(0.4f));
    c2(N_SET_CAM_ACTIVE, AI(cam), AI(1));
    c6(N_RENDER_SCRIPT_CAMS, AI(1), AI(0), AI(0),
       AI(1), AI(0), AI(0));
    c1(N_SET_TIME_SCALE, AF(0.42f));
    LOGI("killcam shot started target=%d preset=%d",
         target, kc_preset);
    (void)ped;
    return 1;
}
static void kc_tick_cam(int ped) {
    if (!kc_cam) return;
    if (c0(N_GET_RENDERING_CAM) != kc_cam) { kc_stop(); return; }
    c0(N_DISABLE_AIM_CAM_THIS_UPDATE);
    float px, py, pz, tx, ty, tz;
    ped_pos(ped, &px, &py, &pz);
    if (kc_target && c1(N_DOES_ENTITY_EXIST, AI(kc_target)))
        ped_pos(kc_target, &tx, &ty, &tz);
    else { tx = px; ty = py; tz = pz; }
    /* own shot: slow orbit offset around the victim, side
       and height from the preset, closing in over time */
    static const float SIDE[4] = {1.0f, -1.0f, 0.6f, -0.6f};
    static const float HIGH[4] = {1.2f, 0.7f, 2.2f, 1.6f};
    float prog = 1.0f - (float)kc_ticks / KC_DURATION_TICKS;
    float dx = tx - px, dy = ty - py;
    float len = dx * dx + dy * dy;
    float inv = len > 0.01f ? 1.0f / len : 0.0f;
    /* approx 1/sqrt via two Newton steps, no libm */
    if (inv > 0.0f) {
        float g = inv;
        for (int i = 0; i < 3; i++)
            g = g * (1.5f - 0.5f * len * g * g);
        inv = g;
    }
    float fx = dx * inv, fy = dy * inv;      /* forward */
    float dist = 4.6f - prog * 1.6f;
    float sway = (prog - 0.5f) * 2.4f * SIDE[kc_preset];
    float cx = tx - fx * dist - fy * sway * SIDE[kc_preset];
    float cy = ty - fy * dist + fx * sway * SIDE[kc_preset];
    c4(N_SET_CAM_COORD, AI(kc_cam), AF(cx), AF(cy),
       AF(tz + HIGH[kc_preset]));
    if (--kc_ticks <= 0) kc_stop();
}
static void tick_kill_crash_cam(int ped, int player) {
    if (kc_cooldown > 0) kc_cooldown--;
    if (cc_cooldown > 0) cc_cooldown--;
    /* death / loading / pause / menu: restore clean, spawn
       nothing (v332 loading lesson) */
    if (!ped || !c1(N_DOES_ENTITY_EXIST, AI(ped)) ||
        c2(N_IS_PED_DEAD_OR_DYING, AI(ped), AI(1)) ||
        c2(N_IS_ENTITY_DEAD, AI(ped), AI(0)) ||
        c0(N_IS_PAUSE_MENU_ACTIVE) || menu_open) {
        if (kc_cam || cc_ticks > 0) stop_kill_crash_cam();
        kc_candidate = 0;
        cc_was_veh = 0;
        cc_prev_speed = 0.0f;
        return;
    }
    if (!t_killcam && kc_cam) kc_stop();
    if (!t_crashcam && cc_ticks > 0) cc_stop();
    /* crashcam active: hold slow, then ramp back */
    if (cc_ticks > 0) {
        cc_ticks--;
        if (cc_ticks == CC_RAMP_TICKS)
            c1(N_SET_TIME_SCALE, AF(0.75f));
        else if (cc_ticks <= 0) {
            apply_time_scale();
            LOGI("crashcam restored");
        }
    }
    kc_tick_cam(ped);
    /* crashcam detection (own flow, file constants) */
    int veh = cur_vehicle(ped);
    float speed = 0.0f;
    if (veh) {
        c1(N_GET_ENTITY_SPEED, AI(veh));
        speed = res_f();
    }
    if (t_crashcam && !kc_cam && cc_ticks <= 0 && cc_cooldown <= 0 &&
        !t_topdown && !t_cinematic) {
        int hard_stop = veh && cc_was_veh == veh &&
            cc_prev_speed >= 14.0f &&
            speed < cc_prev_speed * 0.55f &&
            c1(N_HAS_ENTITY_COLLIDED_WITH_ANYTHING, AI(veh));
        int ejected = !veh && cc_was_veh &&
            cc_prev_speed >= 10.0f &&
            (c1(N_IS_PED_RAGDOLL, AI(ped)) ||
             c1(N_IS_PED_FALLING, AI(ped)));
        if (hard_stop || ejected) {
            cc_ticks = CC_SLOW_TICKS + CC_RAMP_TICKS;
            cc_cooldown = CC_COOLDOWN_TICKS;
            c1(N_SET_TIME_SCALE, AF(0.5f));
            c2(N_SHAKE_GAMEPLAY_CAM, AS("HAND_SHAKE"),
               AF(0.6f));
            LOGI("crashcam %s prev=%.1f now=%.1f",
                 ejected ? "EJECT" : "CRASH",
                 (double)cc_prev_speed, (double)speed);
        }
    }
    cc_was_veh = veh;
    cc_prev_speed = speed;
    /* killcam candidate tracking, poll every 2 ticks */
    if (!t_killcam) { kc_candidate = 0; return; }
    if (kc_cam || (tick_count & 1)) return;
    if (kc_candidate) {
        if (c2(N_IS_ENTITY_DEAD, AI(kc_candidate), AI(0))) {
            int src = c1(N_GET_PED_SOURCE_OF_DEATH,
                         AI(kc_candidate));
            int cand = kc_candidate;
            kc_candidate = 0;
            if (src == ped && kc_cooldown <= 0 &&
                cc_ticks <= 0) {
                int roll = c2(N_GET_RANDOM_INT_IN_RANGE,
                              AI(0), AI(100));
                if (roll < KC_CHANCE) kc_start(ped, cand);
            }
            return;
        } else if (!c1(N_DOES_ENTITY_EXIST,
                       AI(kc_candidate))) {
            kc_candidate = 0;
        }
    }
    int out = 0;
    u64 args[2] = {AI(player), AS(&out)};
    calln_out(N_GET_PLAYER_TARGET_ENTITY, 2, args, &out);
    if (!out) {
        out = 0;
        calln_out(N_GET_ENTITY_PLAYER_IS_FREE_AIMING_AT,
                  2, args, &out);
    }
    if (out && out != ped &&
        c1(N_DOES_ENTITY_EXIST, AI(out)) &&
        c1(N_IS_ENTITY_A_PED, AI(out)) &&
        !c2(N_IS_ENTITY_DEAD, AI(out), AI(0)) &&
        !bg_is_bodyguard(out))
        kc_candidate = out;
}

static void apply_time_scale(void) {
    float v = t_bullet_time ? 0.3f : slowmo_tenths / 10.0f;
    c1(N_SET_TIME_SCALE, AF(v));
}
static void apply_cam_mode(void) {
    int mode = cam_mode_idx == 3 ? 4 : cam_mode_idx;
    for (int ctx = 0; ctx < 8; ctx++)
        c2(N_SET_CAM_VIEW_MODE_FOR_CONTEXT, AI(ctx), AI(mode));
    c1(N_SET_FOLLOW_PED_CAM_VIEW_MODE, AI(mode));
    c1(N_SET_FOLLOW_VEHICLE_CAM_VIEW_MODE, AI(mode));
    snprintf(status_line, sizeof status_line, "%s: %s",
             L(S_M_CAMMODE), CAM_MODE_NAMES[cam_mode_idx]);
}
static void stop_topdown(void) {
    if (topdown_cam) {
        if (c0(N_GET_RENDERING_CAM) == topdown_cam)
            c6(N_RENDER_SCRIPT_CAMS, AI(0), AI(0), AI(0),
               AI(1), AI(0), AI(0));
        c2(N_SET_CAM_ACTIVE, AI(topdown_cam), AI(0));
        c2(N_DESTROY_CAM, AI(topdown_cam), AI(0));
        topdown_cam = 0;
    }
    t_topdown = 0;
}
static void start_topdown(int ped) {
    if (c0(N_GET_RENDERING_CAM) != -1 ||
        !c0(N_IS_GAMEPLAY_CAM_RENDERING)) {
        snprintf(status_line, sizeof status_line, "%s",
                 L(S_ST_NONE_NEAR));
        return;
    }
    int cam = c2(N_CREATE_CAM, AS("DEFAULT_SCRIPTED_CAMERA"), AI(1));
    if (!cam) {
        snprintf(status_line, sizeof status_line, "%s",
                 L(S_ST_NONE_NEAR));
        return;
    }
    topdown_cam = cam;
    topdown_grace = 0;
    topdown_h = cur_vehicle(ped) ? 46.0f : 34.0f;
    c2(N_SET_CAM_FOV, AI(cam), AF(55.0f));
    c2(N_SET_CAM_ACTIVE, AI(cam), AI(1));
    c6(N_RENDER_SCRIPT_CAMS, AI(1), AI(0), AI(0), AI(1), AI(0), AI(0));
    t_topdown = 1;
    snprintf(status_line, sizeof status_line, "%s ON",
             L(S_M_TOPDOWN));
}
static void tick_topdown(int ped) {
    if (!t_topdown || !topdown_cam) return;
    if (c0(N_GET_RENDERING_CAM) != topdown_cam) {
        if (++topdown_grace > 6) {   /* another cam took over */
            LOGI("topdown yield to other cam");
            stop_topdown();
        }
        return;
    }
    topdown_grace = 0;
    int veh = cur_vehicle(ped);
    float target = 34.0f;
    if (veh) {
        c1(N_GET_ENTITY_SPEED, AI(veh));
        float extra = res_f() * 0.4f;
        if (extra > 14.0f) extra = 14.0f;
        target = 46.0f + extra;
    }
    topdown_h += (target - topdown_h) * 0.12f;
    float x, y, z;
    ped_pos(ped, &x, &y, &z);
    c4(N_SET_CAM_COORD, AI(topdown_cam), AF(x), AF(y),
       AF(z + topdown_h));
    c5(N_SET_CAM_ROT, AI(topdown_cam), AF(-89.0f), AF(0.0f),
       AF(0.0f), AI(2));
}
static void set_cinematic(int on) {
    t_cinematic = on;
    if (on) {
        stop_topdown();
        c1(N_SET_CINEMATIC_BUTTON_ACTIVE, AI(1));
        c1(N_SET_CINEMATIC_MODE_ACTIVE, AI(1));
        c1(N_FORCE_CINEMATIC_RENDERING_THIS_UPDATE, AI(1));
    } else {
        c1(N_FORCE_CINEMATIC_RENDERING_THIS_UPDATE, AI(0));
        c1(N_SET_CINEMATIC_MODE_ACTIVE, AI(0));
        c1(N_SET_CINEMATIC_BUTTON_ACTIVE, AI(0));
    }
    snprintf(status_line, sizeof status_line, "%s %s",
             L(S_M_CINEMATIC), onoff(on));
}

static void enter_submenu(int cat) {
    if (stack_depth < 4) {
        stack_cat[stack_depth] = cur_cat;
        stack_sel[stack_depth] = sel;
        stack_depth++;
    }
    cur_cat = cat;
    sel = 0;
    visible_base = 0;
    scroll_base = 0;
    if (cat == CAT_ADDON_CARS || cat == CAT_ADDON_PEDS ||
        cat == CAT_VEH_SPAWNER || cat == CAT_ADDON_VEHS)
        load_addon_meta();               /* refresh on entry */
}
static void go_back(void) {
    pause_block_ticks = 30;   /* v361: back must not leak to pause/map */
    if (stack_depth > 0) {
        stack_depth--;
        cur_cat = stack_cat[stack_depth];
        sel = stack_sel[stack_depth];
    } else if (cur_cat >= 0) {
        sel = cur_cat < CAT_COUNT ? cur_cat : 0;
        cur_cat = -1;
    } else {
        menu_open = 0;
    }
    visible_base = 0;
    scroll_base = 0;
}

static void save_log_now(void) {
    char cwd[512];
    const char *root = getcwd(cwd, sizeof cwd);
    if (!root) root = ".";
    char path[768];
    snprintf(path, sizeof path, "%s/menyooStuff/arkael_menyoo_log.txt", root);
    void *f = fopen(path, "a");
    if (!f) {
        snprintf(path, sizeof path, "%s/arkael_menyoo_log.txt", root);
        f = fopen(path, "a");
    }
    if (!f) {
        snprintf(status_line, sizeof status_line, "%s", L(S_ST_SAVELOG_FAIL));
        LOGW("save log failed under %s", root);
        return;
    }
    fprintf(f, "tick=%ld status=%s god=%d wanted=%d vehgod=%d speedo=%d\n",
            tick_count, status_line, t_godmode, t_never_wanted,
            t_veh_godmode, t_speedo);
    fclose(f);
    snprintf(status_line, sizeof status_line, "%s", L(S_ST_LOG_SAVED));
    LOGI("save log -> %s", path);
}

static void activate(int ped, int player) {
    if (cur_cat == -1) {
        if (sel == CAT_SAVE_LOG) { save_log_now(); return; }
        enter_submenu(sel);              /* root index = category id */
        return;
    }
    int idx = sel;
    switch (cur_cat) {
    case CAT_PLAYER:
        if (idx == 0) {
            t_godmode = !t_godmode;
            if (!t_godmode) {
                c2(N_SET_PLAYER_INVINCIBLE, AI(player), AI(0));
                c2(N_SET_ENTITY_INVINCIBLE, AI(ped), AI(0));
                c9(N_SET_ENTITY_PROOFS, AI(ped), AI(0), AI(0), AI(0),
                   AI(0), AI(0), AI(0), AI(0), AI(0));
            }
            snprintf(status_line, sizeof status_line, "%s %s", L(S_P_INVINC), onoff(t_godmode));
        } else if (idx == 1) {
            t_never_wanted = !t_never_wanted;
            if (!t_never_wanted) {
                c2(N_SET_POLICE_IGNORE_PLAYER, AI(player), AI(0));
                c1(N_SET_MAX_WANTED_LEVEL, AI(5));
            }
            snprintf(status_line, sizeof status_line, "%s %s", L(S_P_NEVER), onoff(t_never_wanted));
        } else if (idx == 2) {
            int maxhp = c1(N_GET_ENTITY_MAX_HEALTH, AI(ped));
            if (maxhp < 100) maxhp = 200;
            c2(N_SET_ENTITY_HEALTH, AI(ped), AI(maxhp));
            c2(N_SET_PED_ARMOUR, AI(ped), AI(100));
            snprintf(status_line, sizeof status_line, "%s", L(S_P_HEAL));
        } else if (idx == 3) {
            c2(N_SET_PED_ARMOUR, AI(ped), AI(100));
            snprintf(status_line, sizeof status_line, "%s 100", L(S_P_ARMOUR));
        } else if (idx == 4) {
            t_fast_run = !t_fast_run;
            if (!t_fast_run)
                c2(N_SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER, AI(player), AF(1.0f));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_P_FAST), onoff(t_fast_run));
        } else if (idx == 5) {
            t_super_jump = !t_super_jump;
            snprintf(status_line, sizeof status_line, "%s %s", L(S_P_JUMP), onoff(t_super_jump));
        } else if (idx == 6) {
            t_invisible = !t_invisible;
            /* OFF always restores the ped we hid plus the
               current ped, ON hides it; apply_toggles also
               enforces both states every tick (v346) so
               toggle state and ped visibility cannot desync
               (vehicle entry, cutscene, respawn). */
            if (!t_invisible && last_hidden_ped &&
                last_hidden_ped != ped &&
                c1(N_DOES_ENTITY_EXIST, AI(last_hidden_ped)))
                c3(N_SET_ENTITY_VISIBLE, AI(last_hidden_ped),
                   AI(1), AI(0));
            c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(!t_invisible), AI(0));
            last_hidden_ped = t_invisible ? ped : 0;
            snprintf(status_line, sizeof status_line, "%s %s", L(S_P_INVIS), onoff(t_invisible));
        } else if (idx == 7) {
            enter_submenu(CAT_ADDON_PEDS);
            return;
        } else if (idx == 8) {
            ward_refresh(ped);
            enter_submenu(CAT_WARDROBE);
            return;
        } else if (idx == 9) {
            enter_submenu(CAT_ORIGINAL);
            return;
        } else if (idx == 10) {
            /* Mode Ghost Rider: only on the ghostrid skin.
               ON transforms, OFF back to human face+hair. */
            if (s_eq(current_skin_name, "ghostrid")) {
                /* v331 cycle: 0 human -> 1 half skull +
                   flame -> 2 full skull + flame -> 0 */
                ghost_mode_on = (ghost_mode_on + 1) % 3;
                apply_skin_components(ped, "ghostrid");
                ghost_flame_on = ghost_mode_on != 0;
                ghost_flame_cooldown = 0;
                if (!ghost_mode_on) ghost_flame_stop();
                /* v346: Ghost Rider human/half/full is visible
                   unless mode hantu is explicitly ON. */
                c3(N_SET_ENTITY_VISIBLE, AI(ped),
                   AI(!t_invisible), AI(0));
                if (!t_invisible) last_hidden_ped = 0;
                LOGI("ghost rider mode %d ped=%d",
                     ghost_mode_on, ped);
            } else {
                ghost_mode_on = 0;
                ghost_flame_on = 0;
            }
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_P_GHOSTMODE), onoff(ghost_mode_on));
        } else if (idx == 11) {
            /* v357 Warna Api Ghost Rider: cycle + save cfg,
               live handles recoloured next tick */
            ghost_flame_colour = (ghost_flame_colour + 1) % 7;
            ghost_colour_dirty = 1;
            theme_save();
            snprintf(status_line, sizeof status_line, "%s: %s",
                     L(S_P_GHOSTCOLOR),
                     GHOST_COL_NAMES[ghost_flame_colour]);
            LOGI("ghost flame colour %d", ghost_flame_colour);
        } else if (idx == 12) {
            /* v362 Ukuran Api Ghost Rider: Mati/Kecil/
               Sedang/Besar cycle + save cfg; live handles
               restart next tick at the new scale (or stop
               for Mati, skull stays) */
            ghost_flame_size = (ghost_flame_size + 1) % 4;
            ghost_size_dirty = 1;
            theme_save();
            snprintf(status_line, sizeof status_line, "%s: %s",
                     L(S_P_GHOSTSIZE),
                     GHOST_SIZE_NAMES[ghost_flame_size]);
            LOGI("ghost flame size %d", ghost_flame_size);
        } else if (idx == 13) {
            /* v359 Efek Skin Otomatis toggle, default ON */
            t_skin_effect = !t_skin_effect;
            if (!t_skin_effect) skin_effect_stop();
            theme_save();
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_P_SKINEFFECT), onoff(t_skin_effect));
            LOGI("skin effect %d", t_skin_effect);
        } else if (idx == 14) {
            phantom_colour = (phantom_colour + 1) % 7;
            phantom_dirty = 1;
            theme_save();
            snprintf(status_line, sizeof status_line,
                     "%s: %s", L(S_P_PHANTOMCOLOR),
                     PHANTOM_COL_NAMES[phantom_colour]);
            LOGI("phantom colour %d", phantom_colour);
        } else if (idx == 15) {
            phantom_mode = (phantom_mode + 1) % 5;
            phantom_dirty = 1;
            theme_save();
            snprintf(status_line, sizeof status_line,
                     "%s: %s", L(S_P_PHANTOMMODE),
                     PHANTOM_MODE_NAMES[phantom_mode]);
            LOGI("phantom mode %d", phantom_mode);
        } else if (idx == 16) {
            /* v366 Jenis Efek Otomatis: Sengatan /
               Percikan Api / Asap / Api Kecil / Campuran,
               live handles restart next tick */
            auto_fx_type = (auto_fx_type + 1) % 5;
            auto_fx_dirty_ghost = 1;
            auto_fx_dirty_skin = 1;
            theme_save();
            snprintf(status_line, sizeof status_line,
                     "%s: %s", L(S_P_AUTOFXTYPE),
                     AUTO_FX_NAMES[auto_fx_type]);
            LOGI("auto fx type %d", auto_fx_type);
        }
        break;
    case CAT_ORIGINAL: {
        int oi = idx == 0 ? original_auto_index() : idx - 1;
        if (oi < 0 || oi > 2) oi = 0;
        LOGI("back to original %s (auto=%d safe=%08x custom=%d)",
             ORIGINAL_NAMES[oi], idx == 0, safe_ped_model,
             custom_skin_applied);
        start_pending(PEND_PLAYER_MODEL, ORIGINAL_MODELS[oi]);
        break;
    }
    case CAT_WARDROBE:
        if (idx == 0) {
            c2(N_SET_PED_RANDOM_COMPONENT_VARIATION, AI(ped), AI(0));
            c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(!t_invisible), AI(0));
            ward_refresh(ped);
            snprintf(status_line, sizeof status_line, "%s",
                     L(S_WD_RANDOM));
            LOGI("wardrobe random outfit ped=%d", ped);
        } else if (idx == 1) {
            c1(N_SET_PED_DEFAULT_COMPONENT_VARIATION, AI(ped));
            c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(!t_invisible), AI(0));
            ward_refresh(ped);
            snprintf(status_line, sizeof status_line, "%s",
                     L(S_WD_DEFAULT));
            LOGI("wardrobe default outfit ped=%d", ped);
        } else if (idx == 2) {
            ward_refresh(ped);
            enter_submenu(CAT_WARD_COMP);
            return;
        } else if (idx == 3) {
            ward_refresh(ped);
            enter_submenu(CAT_WARD_PROP);
            return;
        }
        break;
    case CAT_WARD_COMP:
        ward_adjust(ped, 0, idx, 1);   /* tap cycles forward */
        break;
    case CAT_WARD_PROP:
        ward_adjust(ped, 1, idx, 1);
        break;
    case CAT_VEHICLE: {
        if (idx == 1) { enter_submenu(CAT_VEH_SPAWNER); return; }
        int veh = cur_vehicle(ped);
        /* toggles flip even on foot; apply_toggles applies them
           to whatever vehicle the player is in */
        if (idx == 2) {
            t_veh_godmode = !t_veh_godmode;
            if (!t_veh_godmode && veh) {
                c2(N_SET_ENTITY_INVINCIBLE, AI(veh), AI(0));
                c2(N_SET_VEHICLE_TYRES_CAN_BURST, AI(veh), AI(1));
                c9(N_SET_ENTITY_PROOFS, AI(veh), AI(0), AI(0), AI(0),
                   AI(0), AI(0), AI(0), AI(0), AI(0));
            }
            snprintf(status_line, sizeof status_line, "%s %s", L(S_V_INVINC), onoff(t_veh_godmode));
        } else if (idx == 3) {
            t_veh_invisible = !t_veh_invisible;
            if (!t_veh_invisible) {
                /* OFF restores the last hidden vehicle even on foot
                   (old code only restored the current vehicle, so
                   toggling off after exiting left it invisible),
                   plus the current vehicle if it is a different one. */
                restore_hidden_vehicle();
                if (veh)
                    c3(N_SET_ENTITY_VISIBLE, AI(veh), AI(1), AI(0));
            } else if (veh) {
                last_hidden_veh = veh;
            }
            snprintf(status_line, sizeof status_line, "%s %s", L(S_P_INVIS), onoff(t_veh_invisible));
        } else if (idx == 4) {
            t_veh_autorepair = !t_veh_autorepair;
            snprintf(status_line, sizeof status_line, "%s %s", L(S_V_AUTOREPAIR), onoff(t_veh_autorepair));
        } else if (idx == 5) {
            t_veh_autoflip = !t_veh_autoflip;
            snprintf(status_line, sizeof status_line, "%s %s", L(S_V_AUTOFLIP), onoff(t_veh_autoflip));
        } else if (idx == 6) {
            t_seatbelt = !t_seatbelt;
            seatbelt_apply(ped, t_seatbelt);
            snprintf(status_line, sizeof status_line, "%s %s", L(S_V_SEATBELT), onoff(t_seatbelt));
        } else if (idx == 7) {
            t_race_boost = !t_race_boost;
            if (!t_race_boost && veh)
                c2(N_SET_VEHICLE_BOOST_ACTIVE, AI(veh), AI(0));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_V_BOOST), onoff(t_race_boost));
        } else if (idx == 8) {
            t_slidy_tyres = !t_slidy_tyres;
            if (veh) c2(N_SET_VEHICLE_REDUCE_GRIP, AI(veh), AI(t_slidy_tyres));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_V_SLIDY), onoff(t_slidy_tyres));
        } else if (idx == 9) {
            t_no_gravity = !t_no_gravity;
            if (veh) c2(N_SET_VEHICLE_GRAVITY, AI(veh), AI(!t_no_gravity));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_V_NOGRAV), onoff(t_no_gravity));
        } else if (idx == 16) {          /* warna NOS v394 */
            nos_colour = (nos_colour + 1) % NOS_COL_COUNT;
            nos_colour_dirty = 1;
            theme_save();
            snprintf(status_line, sizeof status_line, "%s: %s",
                     L(S_V_NOSCOLOR), NOS_COL_NAMES[nos_colour]);
            LOGI("nos colour %d", nos_colour);
        } else if (idx == 15) {          /* blue sparks v345 */
            t_blue_spark = !t_blue_spark;
            if (!t_blue_spark) blue_spark_stop();
            theme_save();
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_V_BLUESPARK), onoff(t_blue_spark));
        } else if (!veh) {
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_NOT_IN_VEH));
        } else if (idx == 0) {           /* Fix & Wash */
            c1(N_SET_VEHICLE_FIXED, AI(veh));
            c2(N_SET_VEHICLE_ENGINE_HEALTH, AI(veh), AF(1000.0f));
            c2(N_SET_VEHICLE_BODY_HEALTH, AI(veh), AF(1000.0f));
            c2(N_SET_VEHICLE_PETROL_TANK_HEALTH, AI(veh), AF(1000.0f));
            c2(N_SET_VEHICLE_DIRT_LEVEL, AI(veh), AF(0.0f));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_VEH_REPAIRED));
        } else if (idx == 10) {
            c4(N_SET_VEHICLE_ENGINE_ON, AI(veh), AI(1), AI(1), AI(0));
            snprintf(status_line, sizeof status_line, "%s", L(S_V_ENGON));
        } else if (idx == 11) {
            c4(N_SET_VEHICLE_ENGINE_ON, AI(veh), AI(0), AI(1), AI(0));
            snprintf(status_line, sizeof status_line, "%s", L(S_V_ENGOFF));
        } else if (idx == 12) {          /* Delete Vehicle */
            int del = veh;
            /* DELETE_ENTITY takes Entity* (handler loads x0 from
               arg slot 0 and calls CommandDeleteEntity(int&)) */
            u64 args[1] = {AS(&del)};
            calln_out(N_DELETE_ENTITY, 1, args, &del);
            if (last_hidden_veh == veh) last_hidden_veh = 0;
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_VEH_DELETED));
            LOGI("delete vehicle id=%d", veh);
        } else if (idx == 13) {          /* random headlight */
            apply_random_headlight(veh);
        } else if (idx == 14) {          /* underglow cycle */
            neon_idx = cycle_wrap(neon_idx + 1, NEON_PRESET_COUNT);
            apply_neon(veh);
        }
        break;
    }
    case CAT_ADDON_CARS:
    case CAT_ADDON_VEHS:
        if (addon_veh_count > 0 && idx < 2) {
            addon_sort_mode = idx; /* 0 name, 1 newest installed */
            sort_addon_vehs();
            snprintf(status_line, sizeof status_line, "%s",
                     L(idx == 0 ? S_SORT_NAME : S_SORT_NEWEST));
            LOGI("addon vehs sort=%d count=%d", addon_sort_mode,
                 addon_veh_count);
        } else if (addon_veh_count > 0) {
            start_pending(PEND_VEHICLE, addon_vehs[idx - 2]); /* spawn + seated */
        }
        break;
    case CAT_VEH_SPAWNER:
        LOGI("spawner row=%d cat=%d", idx, VCAT_BY_ROW[idx]);
        enter_submenu(VCAT_BY_ROW[idx]);
        return;
    case CAT_VCAT_CAR: case CAT_VCAT_BIKE:
    case CAT_VCAT_PLANE: case CAT_VCAT_BOAT:
        start_pending(PEND_VEHICLE,
                      VCAT_MODELS[cur_cat - CAT_VCAT_CAR][idx]);
        break;
    case CAT_WEAPON:
        if (idx == 0) give_all_weapons(ped);
        else if (idx == 1) {
            t_inf_ammo = !t_inf_ammo;
            c2(N_SET_PED_INFINITE_AMMO_CLIP, AI(ped), AI(t_inf_ammo));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_W_INFAMMO), onoff(t_inf_ammo));
        } else if (idx == 2) {
            c2(N_REMOVE_ALL_PED_WEAPONS, AI(ped), AI(0));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_WEAPONS_REMOVED));
        } else if (idx == 3) weapon_max_ammo(ped);
        else if (idx == 4) weapon_all_attachments(ped);
        else if (idx == 5) {
            u32 hash = (u32)c1(N_GET_HASH_KEY, AS("WEAPON_PARACHUTE"));
            if (hash)
                c5(N_GIVE_WEAPON_TO_PED, AI(ped), AI(hash), AI(1),
                   AI(0), AI(0));
            snprintf(status_line, sizeof status_line, "%s",
                     L(S_W_PARACHUTE));
        } else if (idx == 6) {
            t_inf_clip = !t_inf_clip;
            c2(N_SET_PED_INFINITE_AMMO_CLIP, AI(ped), AI(t_inf_clip));
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_W_INFCLIP), onoff(t_inf_clip));
        } else if (idx == 7) {
            t_inf_reserve = !t_inf_reserve;
            if (!t_inf_reserve)
                for (int i = 0; i < WEAPON_COUNT; i++) {
                    u32 hash = (u32)c1(N_GET_HASH_KEY, AS(WEAPONS[i]));
                    if (hash)
                        c3(N_SET_PED_INFINITE_AMMO, AI(ped), AI(0),
                           AI(hash));
                }
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_W_INFRES), onoff(t_inf_reserve));
        } else if (idx == 8) {
            t_exp_melee = !t_exp_melee;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_W_EXPMELEE), onoff(t_exp_melee));
        } else if (idx == 9) {
            t_exp_ammo = !t_exp_ammo;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_W_EXPAMMO), onoff(t_exp_ammo));
        } else if (idx == 10) {
            t_fire_ammo = !t_fire_ammo;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_W_FIREAMMO), onoff(t_fire_ammo));
        } else if (idx == 11) {
            weapon_damage_tenths = 10;   /* tap = reset 1.0x */
            apply_weapon_damage(player);
            snprintf(status_line, sizeof status_line, "%s: 1.0x",
                     L(S_W_DAMAGE));
        } else if (idx == 12) {
            t_onehit = !t_onehit;
            apply_weapon_damage(player);
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_W_ONEHIT), onoff(t_onehit));
        } else if (idx == 13) {
            t_bullet_time = !t_bullet_time;
            apply_time_scale();
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_W_BULLETTIME), onoff(t_bullet_time));
        } else if (idx == 14) {
            weapon_tint = cycle_wrap(weapon_tint + 1, 8);
            u32 weapon = current_weapon(ped);
            if (weapon)
                c3(N_SET_PED_WEAPON_TINT_INDEX, AI(ped),
                   AI(weapon), AI(weapon_tint));
            snprintf(status_line, sizeof status_line, "%s: %d",
                     L(S_W_TINT), weapon_tint);
        } else if (idx == 15) {
            enter_submenu(CAT_WEAPON_SELECT);
            return;
        }
        break;
    case CAT_WEAPON_SELECT: {
        u32 hash = (u32)c1(N_GET_HASH_KEY, AS(WEAPONS[idx]));
        if (hash)
            c5(N_GIVE_WEAPON_TO_PED, AI(ped), AI(hash), AI(9999),
               AI(0), AI(1));
        snprintf(status_line, sizeof status_line, "%s",
                 WEAPONS[idx] + 7);
        break;
    }
    case CAT_TELEPORT:
        if (idx == 0) teleport_waypoint(ped);
        else if (idx <= TELEPORT_COUNT)
            teleport_to(ped, TELEPORTS[idx - 1].x, TELEPORTS[idx - 1].y,
                        TELEPORTS[idx - 1].z, TELEPORTS[idx - 1].name);
        else if (idx == 9) {          /* forward 5 m */
            int veh = cur_vehicle(ped);
            int target = veh ? veh : ped;
            float x, y, z;
            ped_pos(target, &x, &y, &z);
            c1(N_GET_ENTITY_FORWARD_VECTOR, AI(target));
            float fx = *(float *)(result_buf + 0);
            float fy = *(float *)(result_buf + 8);
            float fz = *(float *)(result_buf + 0x10);
            teleport_to(ped, x + fx * 5.0f, y + fy * 5.0f,
                        z + fz * 5.0f, L(S_TP_FORWARD));
        } else if (idx == 10) {       /* up 50 m */
            float x, y, z;
            ped_pos(ped, &x, &y, &z);
            teleport_to(ped, x, y, z + 50.0f, L(S_TP_UP50));
        } else if (idx == 11) {       /* mission objective blip */
            static const int sprites[6] = {1, 66, 38, 143, 309, 430};
            int done = 0;
            for (int s = 0; s < 6 && !done; s++) {
                int blip = c1(N_GET_FIRST_BLIP_INFO_ID, AI(sprites[s]));
                for (int n = 0; n < 16 && blip &&
                     c1(N_DOES_BLIP_EXIST, AI(blip)); n++) {
                    c1(N_GET_BLIP_COORDS, AI(blip));
                    float x = *(float *)(result_buf + 0);
                    float y = *(float *)(result_buf + 8);
                    float z = *(float *)(result_buf + 0x10);
                    if (x != 0.0f || y != 0.0f) {
                        if (z < 1.0f && z > -1.0f)
                            z = ground_z(x, y, 1000.0f, 50.0f) + 1.0f;
                        else z += 1.2f;
                        teleport_to(ped, x, y, z, L(S_TP_OBJECTIVE));
                        done = 1;
                        break;
                    }
                    blip = c1(N_GET_NEXT_BLIP_INFO_ID, AI(sprites[s]));
                }
            }
            if (!done)
                snprintf(status_line, sizeof status_line, "%s",
                         L(S_ST_NONE_NEAR));
        } else if (idx == 12) {       /* waypoint to player */
            float x, y, z;
            ped_pos(ped, &x, &y, &z);
            c2(N_SET_NEW_WAYPOINT, AF(x), AF(y));
            snprintf(status_line, sizeof status_line, "%s",
                     L(S_TP_WPHERE));
        } else {                      /* to ground */
            float x, y, z;
            ped_pos(ped, &x, &y, &z);
            float gz = ground_z(x, y, z + 200.0f, z);
            teleport_to(ped, x, y,
                        gz + (cur_vehicle(ped) ? 0.65f : 1.0f),
                        L(S_TP_GROUND));
        }
        break;
    case CAT_WEATHER:
        if (idx == 0) {
            weather_idx = cycle_wrap(weather_idx + 1, 13);
            apply_weather();
        } else if (idx == 1) {
            cloud_idx = cycle_wrap(cloud_idx + 1, 13);
            apply_cloud();
        } else if (idx == 2) {
            set_snow_ground(!t_snow_ground);
        } else if (idx == 3) {
            wind_half = wind_half >= 24 ? 0 : wind_half + 1;
            apply_wind();
        } else if (idx == 4) {
            waves_quarter = waves_quarter >= 40 ? 0 : waves_quarter + 1;
            apply_waves();
        } else if (idx == 5) {
            puddles_tenths = puddles_tenths >= 50 ? 0 : puddles_tenths + 1;
            apply_puddles();
        } else if (idx == 6) {
            gravity_idx = cycle_wrap(gravity_idx + 1, 4);
            apply_gravity();
        } else reset_weather();
        break;
    case CAT_TIME:
        if (idx < 4) {
            static const int hours[4] = {8, 12, 18, 0};
            c3(N_SET_CLOCK_TIME, AI(hours[idx]), AI(0), AI(0));
            snprintf(status_line, sizeof status_line,
                     L(S_ST_TIME_FMT), hours[idx]);
        } else if (idx == 4) {
            int h = cycle_wrap(c0(N_GET_CLOCK_HOURS) + 1, 24);
            c3(N_SET_CLOCK_TIME, AI(h), AI(c0(N_GET_CLOCK_MINUTES)),
               AI(0));
            snprintf(status_line, sizeof status_line, "%s: %02d",
                     L(S_T_HOUR), h);
        } else if (idx == 5) {
            int m = cycle_wrap(c0(N_GET_CLOCK_MINUTES) + 1, 60);
            c3(N_SET_CLOCK_TIME, AI(c0(N_GET_CLOCK_HOURS)), AI(m),
               AI(0));
            snprintf(status_line, sizeof status_line, "%s: %02d",
                     L(S_T_MINUTE), m);
        } else if (idx == 6) {
            t_pause_clock = !t_pause_clock;
            c1(N_PAUSE_CLOCK, AI(t_pause_clock));
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_T_PAUSE), onoff(t_pause_clock));
        } else {
            slowmo_tenths = slowmo_tenths <= 1 ? 10 : slowmo_tenths - 1;
            apply_time_scale();
            snprintf(status_line, sizeof status_line, "%s: %.1fx",
                     L(S_T_SLOWMO), slowmo_tenths / 10.0);
        }
        break;
    case CAT_BODYGUARDS:
        if (idx == 0) {
            bg_regroup(ped);
        } else if (idx == 1) {
            t_bg_god = !t_bg_god;
            for (int i = 0; i < BG_MAX; i++)
                if (bg_ids[i])
                    c2(N_SET_ENTITY_INVINCIBLE, AI(bg_ids[i]),
                       AI(t_bg_god));
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_BG_GOD), onoff(t_bg_god));
        } else if (idx == 2) {
            bg_weapon_idx = cycle_wrap(bg_weapon_idx + 1,
                                       BG_WEAPON_COUNT);
            for (int i = 0; i < BG_MAX; i++)
                if (bg_ids[i]) bg_equip_weapon(bg_ids[i]);
            snprintf(status_line, sizeof status_line, "%s: %s",
                     L(S_BG_WEAPON),
                     BG_WEAPON_NAMES[bg_weapon_idx]);
        } else if (idx == 3) {
            bg_dismiss_all();
        } else if (bg_free_slot() < 0) {
            snprintf(status_line, sizeof status_line,
                     L(S_ST_BG_FULL), BG_MAX);
        } else {
            start_pending(PEND_BODYGUARD, PED_MODELS[idx - 4]);
        }
        break;
    case CAT_ADDON_PEDS:
        if (addon_count > 0) {
            note_current_model(ped); /* save ori before changing */
            start_pending(PEND_PLAYER_MODEL, addon_peds[idx]);
        }
        break;
    case CAT_MISC:
        if (idx == 0) {
            t_hide_hud = !t_hide_hud;
            c1(N_DISPLAY_HUD, AI(!t_hide_hud));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_M_HIDEHUD), onoff(t_hide_hud));
        } else if (idx == 1) {
            t_hide_radar = !t_hide_radar;
            c1(N_DISPLAY_RADAR, AI(!t_hide_radar));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_M_HIDERADAR), onoff(t_hide_radar));
        } else if (idx == 2) {
            t_blackout = !t_blackout;
            c1(N_SET_ARTIFICIAL_LIGHTS_STATE,
               AI(t_blackout || t_emp));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_M_BLACKOUT), onoff(t_blackout));
        } else if (idx == 3) {
            t_no_peds = !t_no_peds;
            snprintf(status_line, sizeof status_line, "%s %s", L(S_M_NOPEDS), onoff(t_no_peds));
        } else if (idx == 4) {
            t_no_traffic = !t_no_traffic;
            snprintf(status_line, sizeof status_line, "%s %s", L(S_M_NOTRAFFIC), onoff(t_no_traffic));
        } else if (idx == 5) {
            /* exact old Arkael Hide HUD & Radar flow */
            t_hide_hud_radar = !t_hide_hud_radar;
            if (!t_hide_hud_radar) {
                c1(N_DISPLAY_HUD, AI(1));
                c1(N_DISPLAY_RADAR, AI(1));
            }
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_M_HIDEHUDRADAR), onoff(t_hide_hud_radar));
        } else if (idx >= 6 && idx <= 8) {
            /* tap cycles +50%, wraps past 500% back to 0%;
               left/right adjusts without wrap */
            int *slot = density_slot(idx);
            *slot = *slot >= DENSITY_MAX_TENTHS ? 0 : *slot + 5;
            snprintf(status_line, sizeof status_line,
                     L(S_ST_DENSITY_FMT), L(density_label_id(idx)),
                     *slot * 10);
            theme_save();   /* v403 nilai tersimpan */
            LOGI("density tap idx=%d tenths=%d", idx, *slot);
        } else if (idx == 9) {
            pend_spawn_npc_done = 0;
            pend_spawn_npc_left = spawn_npc_count;
            snprintf(status_line, sizeof status_line,
                     L(S_M_SPAWNNPC_FMT), spawn_npc_count);
            LOGI("spawn random npc queue=%d", spawn_npc_count);
        } else if (idx == 10) {
            pend_spawn_veh_done = 0;
            pend_spawn_veh_left = spawn_veh_count;
            snprintf(status_line, sizeof status_line,
                     L(S_M_SPAWNVEH_FMT), spawn_veh_count);
            LOGI("spawn random vehicle queue=%d", spawn_veh_count);
        } else if (idx == 11) world_kill_enemies(ped);
        else if (idx == 12) world_explode_vehicle(ped);
        else if (idx == 13) world_bounce_vehicle(ped);
        else if (idx == 14) world_clear_area(ped);
        else if (idx == 15) fireworks_burst(ped);
        else if (idx == 16) meteor_strike(ped);
        else if (idx == 17) {
            t_emp = !t_emp;
            c1(N_SET_ARTIFICIAL_LIGHTS_STATE,
               AI(t_emp || t_blackout));
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_WLD_EMP), onoff(t_emp));
        } else if (idx == 18) {
            t_riot = !t_riot;
            c1(N_SET_RIOT_MODE_ENABLED, AI(t_riot));
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_WLD_RIOT), onoff(t_riot));
        } else if (idx == 19) {
            t_fw_loop = !t_fw_loop;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_WLD_FWLOOP), onoff(t_fw_loop));
        } else if (idx == 20) {
            t_met_loop = !t_met_loop;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_WLD_METLOOP), onoff(t_met_loop));
        } else if (idx == 21) {
            t_jump_loop = !t_jump_loop;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_WLD_JUMPLOOP), onoff(t_jump_loop));
        } else if (idx == 22) {
            t_radio = !t_radio;
            c1(N_SET_MOBILE_RADIO_ENABLED_DURING_GAMEPLAY,
               AI(t_radio));
            c1(N_SET_MOBILE_PHONE_RADIO_STATE, AI(t_radio));
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_M_RADIO), onoff(t_radio));
        } else if (idx == 23) {
            t_bigmap = !t_bigmap;
            c2(N_SET_BIGMAP_ACTIVE, AI(t_bigmap), AI(0));
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_M_BIGMAP), onoff(t_bigmap));
        } else if (idx == 24) {
            fake_wanted = cycle_wrap(fake_wanted + 1, 7);
            c1(N_SET_FAKE_WANTED_LEVEL, AI(fake_wanted));
            snprintf(status_line, sizeof status_line, "%s: %d",
                     L(S_M_FAKEWANT), fake_wanted);
        } else if (idx == 25) {
            t_coords = !t_coords;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_M_COORDS), onoff(t_coords));
        } else if (idx == 26) {
            t_fps = !t_fps;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_M_FPS), onoff(t_fps));
        } else if (idx == 27) {
            cam_mode_idx = cycle_wrap(cam_mode_idx + 1, 4);
            apply_cam_mode();
        } else if (idx == 28) {
            if (t_topdown) {
                stop_topdown();
                snprintf(status_line, sizeof status_line, "%s OFF",
                         L(S_M_TOPDOWN));
            } else start_topdown(ped);
        } else if (idx == 29) {
            set_cinematic(!t_cinematic);
        } else if (idx == 30) {
            t_noshake = !t_noshake;
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_M_NOSHAKE), onoff(t_noshake));
        } else if (idx == 31) {
            /* v360 Jadi Supir Taksi */
            t_taxi = !t_taxi;
            if (t_taxi) {
                taxi_stage = TAXI_IDLE;
                taxi_cooldown = 0;
                if (!cur_vehicle(ped))
                    start_pending(PEND_VEHICLE, "taxi");
                snprintf(status_line, sizeof status_line,
                         "%s ON", L(S_M_TAXI));
            } else {
                taxi_stop(1);
                snprintf(status_line, sizeof status_line,
                         "%s OFF", L(S_M_TAXI));
            }
            LOGI("taxi mode %d", t_taxi);
        } else if (idx == 32) {
            /* v360 Jadi Polisi */
            t_police = !t_police;
            if (t_police) {
                police_stage = POLICE_MODEL;
                snprintf(status_line, sizeof status_line,
                         "%s ON", L(S_M_POLICE));
            } else {
                police_off(ped, player);
                snprintf(status_line, sizeof status_line,
                         "%s OFF", L(S_M_POLICE));
            }
            LOGI("police mode %d", t_police);
        } else if (idx == 33) {
            /* v360 Efek Darah Muncrat */
            t_blood = !t_blood;
            theme_save();   /* v370 blood= tersimpan */
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_M_BLOOD), onoff(t_blood));
            LOGI("blood effect %d", t_blood);
        }
        break;
    case CAT_FUEL: {
        int veh = cur_vehicle(ped);
        if (!veh) {
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_NOT_IN_VEH));
        } else if (idx == 0) {
            c2(N_SET_VEHICLE_PETROL_TANK_HEALTH, AI(veh), AF(1000.0f));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_TANK_FULL));
        } else if (idx == 1) {
            c1(N_GET_VEHICLE_PETROL_TANK_HEALTH, AI(veh));
            snprintf(status_line, sizeof status_line,
                     L(S_ST_TANK_HEALTH), (double)res_f());
        } else {
            c2(N_SET_VEHICLE_ENGINE_HEALTH, AI(veh), AF(1000.0f));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_ENGINE_REPAIRED));
        }
        break;
    }
    case CAT_SPEEDO:
        if (idx == 0) {
            t_speedo = !t_speedo;
            snprintf(status_line, sizeof status_line, "%s %s", L(S_SP_SHOW), onoff(t_speedo));
        } else if (idx == 1) {
            int veh = cur_vehicle(ped);
            if (veh) {
                personal_veh = veh;
                c2(N_SET_ENTITY_AS_MISSION_ENTITY, AI(veh), AI(1));
                snprintf(status_line, sizeof status_line, "%s", L(S_ST_PERSONAL_SAVED));
            } else {
                snprintf(status_line, sizeof status_line, "%s", L(S_ST_NOT_IN_VEH));
            }
        } else if (!personal_veh ||
                   !c1(N_DOES_ENTITY_EXIST, AI(personal_veh))) {
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_NO_PERSONAL));
            personal_veh = 0;
        } else if (idx == 2) {
            c4(N_GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS, AI(ped),
               AF(0.0f), AF(6.0f), AF(0.0f));
            float fx = *(float *)(result_buf + 0);
            float fy = *(float *)(result_buf + 8);
            float fz = *(float *)(result_buf + 0x10);
            c1(N_GET_ENTITY_HEADING, AI(ped));
            float heading = res_f();
            c8(N_SET_ENTITY_COORDS, AI(personal_veh), AF(fx), AF(fy),
               AF(fz), AI(0), AI(0), AI(0), AI(1));
            c2(N_SET_ENTITY_HEADING, AI(personal_veh), AF(heading));
            c1(N_SET_VEHICLE_ON_GROUND_PROPERLY, AI(personal_veh));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_PERSONAL_ARRIVED));
        } else {
            c3(N_SET_PED_INTO_VEHICLE, AI(ped), AI(personal_veh), AI(-1));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_PERSONAL_SIT));
        }
        break;
    case CAT_GRAPHICS:
        if (idx == 0) {
            t_motion_blur = !t_motion_blur;
            c2(N_SET_PED_MOTION_BLUR, AI(ped), AI(t_motion_blur));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_G_MBP), onoff(t_motion_blur));
        } else if (idx == 1) {
            int veh = cur_vehicle(ped);
            t_veh_motion_blur = !t_veh_motion_blur;
            if (veh) c2(N_SET_ENTITY_MOTION_BLUR, AI(veh), AI(t_veh_motion_blur));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_G_MBV), onoff(t_veh_motion_blur));
        } else if (idx == 2) {
            c0(N_CLEAR_TIMECYCLE_MODIFIER);
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_TIMECYCLE_CLEARED));
        } else {
            t_hide_hud = t_hide_radar = t_hide_hud_radar = 0;
            c1(N_DISPLAY_HUD, AI(1));
            c1(N_DISPLAY_RADAR, AI(1));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_HUD_SHOWN));
        }
        break;
    case CAT_BENNY: {
        if (idx == 4) {
            teleport_to(ped, -205.0f, -1304.0f, 31.0f, "Benny's");
            break;
        }
        int veh = cur_vehicle(ped);
        if (!veh) {
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_NOT_IN_VEH));
        } else if (idx == 0) {
            c1(N_SET_VEHICLE_FIXED, AI(veh));
            c2(N_SET_VEHICLE_DIRT_LEVEL, AI(veh), AF(0.0f));
            snprintf(status_line, sizeof status_line, "%s", L(S_V_FIXWASH));
        } else if (idx == 1) {
            c2(N_SET_VEHICLE_MOD_KIT, AI(veh), AI(0));
            for (int mod = 0; mod < 50; mod++) {
                int num = c2(N_GET_NUM_VEHICLE_MODS, AI(veh), AI(mod));
                if (num > 0)
                    c4(N_SET_VEHICLE_MOD, AI(veh), AI(mod), AI(num - 1), AI(0));
            }
            c3(N_TOGGLE_VEHICLE_MOD, AI(veh), AI(18), AI(1));  /* turbo */
            c3(N_TOGGLE_VEHICLE_MOD, AI(veh), AI(22), AI(1));  /* xenon */
            t_turbo = t_xenon = 1;
            snprintf(status_line, sizeof status_line, "%s", L(S_B_MAX));
        } else if (idx == 2) {
            t_turbo = !t_turbo;
            c2(N_SET_VEHICLE_MOD_KIT, AI(veh), AI(0));
            c3(N_TOGGLE_VEHICLE_MOD, AI(veh), AI(18), AI(t_turbo));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_B_TURBO), onoff(t_turbo));
        } else {
            t_xenon = !t_xenon;
            c2(N_SET_VEHICLE_MOD_KIT, AI(veh), AI(0));
            c3(N_TOGGLE_VEHICLE_MOD, AI(veh), AI(22), AI(t_xenon));
            snprintf(status_line, sizeof status_line, "%s %s", L(S_B_XENON), onoff(t_xenon));
        }
        break;
    }
    case CAT_ANIMATIONS: {
        static const char *scenarios[4] = {
            "WORLD_HUMAN_YOGA", "WORLD_HUMAN_GUARD_STAND",
            "WORLD_HUMAN_PICNIC", "WORLD_HUMAN_SMOKING"
        };
        if (idx < 4) {
            c4(N_TASK_START_SCENARIO_IN_PLACE, AI(ped),
               AS(scenarios[idx]), AI(0), AI(1));
            static const int anim_labels[4] = {
                S_A_YOGA, S_A_GUARD, S_A_PICNIC, S_A_SMOKING
            };
            snprintf(status_line, sizeof status_line, L(S_ST_ANIM_FMT),
                     L(anim_labels[idx]));
        } else {
            c1(N_CLEAR_PED_TASKS, AI(ped));
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_ANIM_STOPPED));
        }
        break;
    }
    case CAT_SETTINGS:
        if (idx == 0) {                  /* Menu: ON -> close */
            menu_open = 0;
            pause_block_ticks = 30;      /* v361 */
            cur_cat = -1;
            sel = 0;
            stack_depth = 0;
            visible_base = 0;
            scroll_base = 0;
        } else if (idx == 1) {           /* touch hint row */
            snprintf(status_line, sizeof status_line, "%s",
                     L(S_SET_TOUCH));
        } else if (idx == 2) {
            int veh = cur_vehicle(ped);
            t_godmode = t_never_wanted = t_fast_run = t_super_jump =
            t_invisible = t_inf_ammo = t_veh_godmode = t_veh_invisible =
            t_veh_autorepair = t_veh_autoflip = t_seatbelt =
            t_race_boost = t_slidy_tyres = t_no_gravity = 0;
            t_hide_hud = t_hide_radar = t_blackout = t_no_peds =
            t_no_traffic = t_speedo = t_motion_blur =
            t_veh_motion_blur = t_turbo = t_xenon =
            t_hide_hud_radar = 0;
            if (t_snow_ground) set_snow_ground(0);
            t_emp = t_riot = t_fw_loop = t_met_loop = t_jump_loop = 0;
            t_radio = t_bigmap = t_coords = t_fps = t_noshake = 0;
            if (t_taxi) { t_taxi = 0; taxi_stop(1); }
            if (t_police) { t_police = 0; police_off(ped, player); }
            fake_wanted = 0;
            stop_topdown();
            stop_kill_crash_cam();
            if (t_cinematic) set_cinematic(0);
            t_inf_clip = t_inf_reserve = 0;
            t_exp_melee = t_exp_ammo = t_fire_ammo = 0;
            weapon_damage_tenths = 10;
            t_onehit = t_bullet_time = 0;
            t_pause_clock = 0;
            slowmo_tenths = 10;
            c1(N_SET_RIOT_MODE_ENABLED, AI(0));
            c1(N_SET_MOBILE_RADIO_ENABLED_DURING_GAMEPLAY, AI(0));
            c1(N_SET_MOBILE_PHONE_RADIO_STATE, AI(0));
            c2(N_SET_BIGMAP_ACTIVE, AI(0), AI(0));
            c1(N_SET_FAKE_WANTED_LEVEL, AI(0));
            c1(N_PAUSE_CLOCK, AI(0));
            c1(N_SET_TIME_SCALE, AF(1.0f));
            c2(N_SET_PLAYER_WEAPON_DAMAGE_MODIFIER, AI(player),
               AF(1.0f));
            c0(N_UNLOAD_ALL_CLOUD_HATS);
            cloud_idx = 0;
            dens_ped_tenths = dens_veh_tenths = dens_trf_tenths = 10;
            theme_save();   /* v403 reset density tersimpan */
            t_bg_god = 0;
            bg_dismiss_all();
            pend_spawn_npc_left = pend_spawn_veh_left = 0;
            c1(N_DISPLAY_HUD, AI(1));
            c1(N_DISPLAY_RADAR, AI(1));
            c1(N_SET_ARTIFICIAL_LIGHTS_STATE, AI(0));
            c2(N_SET_PED_MOTION_BLUR, AI(ped), AI(0));
            c2(N_SET_PLAYER_INVINCIBLE, AI(player), AI(0));
            c2(N_SET_ENTITY_INVINCIBLE, AI(ped), AI(0));
            c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(1), AI(0));
            last_hidden_ped = 0;
            c2(N_SET_PED_INFINITE_AMMO_CLIP, AI(ped), AI(0));
            seatbelt_apply(ped, 0);
            c9(N_SET_ENTITY_PROOFS, AI(ped), AI(0), AI(0), AI(0),
               AI(0), AI(0), AI(0), AI(0), AI(0));
            c2(N_SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER, AI(player),
               AF(1.0f));
            c2(N_SET_POLICE_IGNORE_PLAYER, AI(player), AI(0));
            c1(N_SET_MAX_WANTED_LEVEL, AI(5));
            if (last_motion_veh &&
                c1(N_DOES_ENTITY_EXIST, AI(last_motion_veh)))
                c2(N_SET_ENTITY_MOTION_BLUR, AI(last_motion_veh), AI(0));
            last_motion_veh = 0;
            restore_hidden_vehicle();
            if (veh) {
                c3(N_SET_ENTITY_VISIBLE, AI(veh), AI(1), AI(0));
                c2(N_SET_VEHICLE_GRAVITY, AI(veh), AI(1));
                c2(N_SET_VEHICLE_REDUCE_GRIP, AI(veh), AI(0));
                c2(N_SET_VEHICLE_BOOST_ACTIVE, AI(veh), AI(0));
                c2(N_SET_ENTITY_INVINCIBLE, AI(veh), AI(0));
                c2(N_SET_VEHICLE_TYRES_CAN_BURST, AI(veh), AI(1));
                c9(N_SET_ENTITY_PROOFS, AI(veh), AI(0), AI(0), AI(0),
                   AI(0), AI(0), AI(0), AI(0), AI(0));
                c2(N_SET_ENTITY_MOTION_BLUR, AI(veh), AI(0));
                c2(N_SET_VEHICLE_MOD_KIT, AI(veh), AI(0));
                c3(N_TOGGLE_VEHICLE_MOD, AI(veh), AI(18), AI(0));
                c3(N_TOGGLE_VEHICLE_MOD, AI(veh), AI(22), AI(0));
                for (int i = 0; i < 4; i++)
                    c3(N_SET_VEHICLE_NEON_ENABLED, AI(veh),
                       AI(i), AI(0));
            }
            neon_idx = 0;
            xenon_color_idx = -1;
            snprintf(status_line, sizeof status_line, "%s", L(S_ST_ALL_RESET));
        } else if (idx == 4) {
            theme_idx = cycle_wrap(theme_idx + 1, THEME_COUNT);
            theme_save();
            snprintf(status_line, sizeof status_line, "%s: %s",
                     L(S_SET_THEME),
                     THEME_NAMES[ensure_lang()][theme_idx]);
        } else if (idx == 5) {
            t_nos_button = !t_nos_button;
            theme_save();   /* same cfg: theme + nosbtn */
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_SET_NOSBTN), onoff(t_nos_button));
        } else if (idx == 6) {
            t_killcam = !t_killcam;
            if (!t_killcam) { kc_stop(); kc_candidate = 0; }
            theme_save();   /* same cfg */
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_SET_KILLCAM), onoff(t_killcam));
        } else if (idx == 7) {
            t_crashcam = !t_crashcam;
            if (!t_crashcam) cc_stop();
            theme_save();   /* same cfg */
            snprintf(status_line, sizeof status_line, "%s %s",
                     L(S_SET_CRASHCAM), onoff(t_crashcam));
        } else if (idx == 8) {
            snprintf(status_line, sizeof status_line, "%s",
                     "Arkael GTA 5 v1.2.0 build 409");
        } else if (idx == 3) {
            menu_open = 0;
            pause_block_ticks = 30;      /* v361 */
            cur_cat = -1;
            sel = 0;
            stack_depth = 0;
            visible_base = 0;
            scroll_base = 0;
        }
        break;
    }
    LOGI("activate cat=%d idx=%d status=%s", cur_cat, idx, status_line);
}

/* toggles re-applied every tick while active (STT flow) */
static float fabsf_(float v) { return v < 0.0f ? -v : v; }
static void apply_toggles(int ped, int player) {
    /* v346: a new ped handle (respawn, protagonist switch)
       or death clears mode hantu: the respawned person and
       vehicle are visible, toggles show OFF in the menu. */
    if (last_seen_ped && ped != last_seen_ped)
        clear_invisibility(ped);
    last_seen_ped = ped;
    if ((t_invisible || t_veh_invisible) &&
        (c2(N_IS_PED_DEAD_OR_DYING, AI(ped), AI(1)) ||
         c2(N_IS_ENTITY_DEAD, AI(ped), AI(0))))
        clear_invisibility(ped);
    if (t_hide_hud) c1(N_DISPLAY_HUD, AI(0));
    if (t_hide_radar) c1(N_DISPLAY_RADAR, AI(0));
    if (t_hide_hud_radar) {
        c1(N_DISPLAY_HUD, AI(0));
        c1(N_DISPLAY_RADAR, AI(0));
        c0(N_HIDE_HUD_AND_RADAR_THIS_FRAME);
        c0(N_HIDE_HELP_TEXT_THIS_FRAME);
    }
    if (t_blackout || t_emp)
        c1(N_SET_ARTIFICIAL_LIGHTS_STATE, AI(1));
    /* v311 loops, D4 cadences: snow 64f, fireworks/meteor 35f,
       bounce 25f, bigmap 30f */
    if (t_snow_ground && (tick_count % 64) == 0)
        apply_snow_ground(1);
    if ((t_fw_loop || t_met_loop) && (tick_count % 35) == 0) {
        float x, y, z;
        ped_pos(ped, &x, &y, &z);
        const float *d = DIR16[(tick_count / 35) & 15];
        if (t_fw_loop)
            add_explosion(x + d[0] * 18.0f, y + d[1] * 18.0f,
                          z + 24.0f, 38, 1.0f, 0.0f);
        if (t_met_loop) {
            float ex = x + d[0] * 32.0f, ey = y + d[1] * 32.0f;
            add_explosion(ex, ey, ground_z(ex, ey, z + 50.0f, z),
                          29, 2.0f, 0.8f);
        }
    }
    if (t_jump_loop && (tick_count % 25) == 0) {
        int veh = closest_vehicle_not_own(ped, 60.0f);
        if (veh) bounce_vehicle(veh, 7.5f);
    }
    if (t_bigmap && !t_hide_radar && !t_hide_hud_radar &&
        (tick_count % 30) == 0)
        c2(N_SET_BIGMAP_ACTIVE, AI(1), AI(0));
    if (t_exp_melee) c1(N_SET_EXPLOSIVE_MELEE_THIS_FRAME, AI(player));
    if (t_exp_ammo) c1(N_SET_EXPLOSIVE_AMMO_THIS_FRAME, AI(player));
    if (t_fire_ammo) c1(N_SET_FIRE_AMMO_THIS_FRAME, AI(player));
    if (t_onehit)
        c2(N_SET_PLAYER_WEAPON_DAMAGE_MODIFIER, AI(player),
           AF(100.0f));
    else if (weapon_damage_tenths != 10 && (tick_count % 60) == 0)
        apply_weapon_damage(player);
    if (t_inf_clip && (tick_count % 60) == 0)
        c2(N_SET_PED_INFINITE_AMMO_CLIP, AI(ped), AI(1));
    if (t_inf_reserve && (tick_count % 60) == 0)
        for (int i = 0; i < WEAPON_COUNT; i++) {
            u32 hash = (u32)c1(N_GET_HASH_KEY, AS(WEAPONS[i]));
            if (hash)
                c3(N_SET_PED_INFINITE_AMMO, AI(ped), AI(1), AI(hash));
        }
    if (t_cinematic) {
        c1(N_FORCE_CINEMATIC_RENDERING_THIS_UPDATE, AI(1));
        if ((tick_count % 30) == 0) {
            c1(N_SET_CINEMATIC_BUTTON_ACTIVE, AI(1));
            c1(N_SET_CINEMATIC_MODE_ACTIVE, AI(1));
        }
    }
    if (t_noshake) {
        c1(N_STOP_GAMEPLAY_CAM_SHAKING, AI(1));
        c1(N_SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE, AF(0.0f));
    }
    tick_topdown(ped);
    /* Density (v309 nilai, v403 perilaku APK lama):
       No Peds/No Traffic menang 0. Kendaraan dan Lalu
       Lintas TIDAK saling menimpa lagi (lama comb=
       trf!=1?trf:veh, baris Kendaraan diabaikan diam-
       diam): Lalu Lintas = kendaraan jalan
       (SET_VEHICLE_DENSITY), Kendaraan = acak+parkir
       (SET_RANDOM + SET_PARKED). v404 persis lama:
       ambient range HANYA 0 saat 0% (<=0.05), selain
       itu tidak disentuh; v403 ambient=nilai (500% =
       range 5x) membuat pejalan kaki spawn jauh dari
       pemain. Multiplier diterapkan dulu, populate
       sesudahnya dan diulang 4x tiap 30 tick seperti
       dispatch slider lama yang berulang, bukan sekali
       sebelum multiplier aktif. */
    {
        static int prev_ped_t = -1, prev_veh_t = -1,
                   prev_trf_t = -1;
        static int populate_left = 0;
        static long populate_next = 0;
        int ped_t = t_no_peds ? 0 : dens_ped_tenths;
        int veh_t = t_no_traffic ? 0 : dens_veh_tenths;
        int trf_t = t_no_traffic ? 0 : dens_trf_tenths;
        float ped_d = ped_t / 10.0f;
        float veh_d = veh_t / 10.0f;
        float trf_d = trf_t / 10.0f;
        if (ped_t != prev_ped_t || veh_t != prev_veh_t ||
            trf_t != prev_trf_t) {
            int do_clear_ped = ped_t == 0 && prev_ped_t != 0;
            int do_clear_veh = veh_t == 0 && trf_t == 0 &&
                !(prev_veh_t == 0 && prev_trf_t == 0);
            int do_populate =
                (ped_t >= 18 && ped_t != prev_ped_t) ||
                (veh_t >= 18 && veh_t != prev_veh_t) ||
                (trf_t >= 18 && trf_t != prev_trf_t) ||
                (prev_ped_t == 0 && ped_t >= 10) ||
                (prev_veh_t == 0 && prev_trf_t == 0 &&
                 (veh_t >= 10 || trf_t >= 10));
            if (do_clear_ped || do_clear_veh) {
                float cx, cy, cz;
                ped_pos(ped, &cx, &cy, &cz);
                if (do_clear_veh) {
                    u64 cv[11] = {AF(cx), AF(cy), AF(cz),
                        AF(120.0f), AI(0), AI(0), AI(0),
                        AI(0), AI(0), AI(0), AI(0)};
                    calln(N_CLEAR_AREA_OF_VEHICLES, 11, cv);
                }
                if (do_clear_ped)
                    c5(N_CLEAR_AREA_OF_PEDS, AF(cx), AF(cy),
                       AF(cz), AF(120.0f), AI(1));
            }
            if (do_populate) {
                populate_left = 4;
                populate_next = tick_count;
            }
            {
                static const int dens_natives[8] = {
                    N_SET_PED_DENSITY_MULTIPLIER_THIS_FRAME,
                    N_SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME,
                    N_SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
                    N_SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
                    N_SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
                    N_POPULATE_NOW,
                    N_SET_AMBIENT_PED_RANGE_MULTIPLIER_THIS_FRAME,
                    N_SET_AMBIENT_VEHICLE_RANGE_MULTIPLIER_THIS_FRAME
                };
                int found = 0;
                for (int di = 0; di < 8; di++)
                    if (handlers[dens_natives[di]]) found++;
                LOGI("density apply ped=%d veh=%d trf=%d "
                     "natives=%d/8 clear_ped=%d clear_veh=%d "
                     "populate=%d",
                     ped_t, veh_t, trf_t, found,
                     do_clear_ped, do_clear_veh, do_populate);
            }
            {
                float vmax_d = veh_d > trf_d ? veh_d : trf_d;
                int ped_budget = ped_t == 10 ? 2 :
                    ped_d <= 0.05f ? 0 : ped_d < 0.75f ? 1 :
                    ped_d <= 1.25f ? 2 : 3;
                int veh_budget =
                    (veh_t == 10 && trf_t == 10) ? 2 :
                    vmax_d <= 0.05f ? 0 : vmax_d < 0.75f ? 1 :
                    vmax_d <= 1.25f ? 2 : 3;
                c1(N_SET_PED_POPULATION_BUDGET, AI(ped_budget));
                c1(N_SET_VEHICLE_POPULATION_BUDGET,
                   AI(veh_budget));
                c1(N_SET_REDUCE_PED_MODEL_BUDGET,
                   AI(ped_d > 1.25f ? 0 : 1));
                c1(N_SET_REDUCE_VEHICLE_MODEL_BUDGET,
                   AI(vmax_d > 1.25f ? 0 : 1));
                LOGI("density budget ped=%d veh=%d "
                     "ped_t=%d veh_t=%d trf_t=%d",
                     ped_budget, veh_budget,
                     ped_t, veh_t, trf_t);
            }
            prev_ped_t = ped_t;
            prev_veh_t = veh_t;
            prev_trf_t = trf_t;
        }
        if (ped_d != 1.0f) {
            c1(N_SET_PED_DENSITY_MULTIPLIER_THIS_FRAME, AF(ped_d));
            c1(N_SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME,
               AF(ped_d));
            if (ped_t == 0)
                c1(N_SET_AMBIENT_PED_RANGE_MULTIPLIER_THIS_FRAME,
                   AF(0.0f));
        }
        if (trf_d != 1.0f) {
            c1(N_SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
               AF(trf_d));
            if (trf_t == 0)
                c1(N_SET_AMBIENT_VEHICLE_RANGE_MULTIPLIER_THIS_FRAME,
                   AF(0.0f));
        }
        if (veh_d != 1.0f) {
            c1(N_SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
               AF(veh_d));
            c1(N_SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME,
               AF(veh_d));
        }
        if (populate_left > 0 && tick_count >= populate_next) {
            c0(N_POPULATE_NOW);
            populate_left--;
            populate_next = tick_count + 30;
            LOGI("density populate left=%d ped=%d veh=%d trf=%d",
                 populate_left, ped_t, veh_t, trf_t);
        }
        if (ped_t >= 18 && (tick_count % 120) == 0) {
            int nearby[32];
            for (int i = 0; i < 32; i++) nearby[i] = 0;
            nearby[0] = 32;
            u64 nb_args[3] = { AI(ped), AS(nearby), AI(-1) };
            calln_out(N_GET_PED_NEARBY_PEDS, 3, nb_args, nearby);
            LOGI("density peds_nearby=%d ped=%d",
                 res_i(), ped_t);
        }
    }
    if (t_godmode) {
        c2(N_SET_PLAYER_INVINCIBLE, AI(player), AI(1));
        c2(N_SET_ENTITY_INVINCIBLE, AI(ped), AI(1));
        c9(N_SET_ENTITY_PROOFS, AI(ped), AI(1), AI(1), AI(1), AI(1),
           AI(1), AI(1), AI(1), AI(1));
    }
    if (t_never_wanted) {
        c1(N_CLEAR_PLAYER_WANTED_LEVEL, AI(player));
        c3(N_SET_PLAYER_WANTED_LEVEL, AI(player), AI(0), AI(0));
        c2(N_SET_POLICE_IGNORE_PLAYER, AI(player), AI(1));
        c1(N_SET_MAX_WANTED_LEVEL, AI(0));
    }
    if (t_fast_run) {
        c2(N_SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER, AI(player), AF(1.49f));
        c1(N_RESTORE_PLAYER_STAMINA, AI(player));
    }
    if (t_super_jump) c1(N_SET_SUPER_JUMP_THIS_FRAME, AI(player));
    if (t_invisible) {
        c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(0), AI(0));
        last_hidden_ped = ped;
    } else if (last_hidden_ped || (tick_count % 30) == 0) {
        /* v346 non-hantu: person stays visible. Periodic
           enforce catches an invisible flag inherited across
           respawn/model change within 30 ticks. */
        if (last_hidden_ped && last_hidden_ped != ped &&
            c1(N_DOES_ENTITY_EXIST, AI(last_hidden_ped)))
            c3(N_SET_ENTITY_VISIBLE, AI(last_hidden_ped),
               AI(1), AI(0));
        if (!c2(N_IS_PED_DEAD_OR_DYING, AI(ped), AI(1)))
            c3(N_SET_ENTITY_VISIBLE, AI(ped), AI(1), AI(0));
        last_hidden_ped = 0;
    }
    if (t_inf_ammo && (tick_count % 60) == 0) {
        c2(N_SET_PED_INFINITE_AMMO_CLIP, AI(ped), AI(1));
        for (int i = 0; i < WEAPON_COUNT; i++) {
            u32 hash = (u32)c1(N_GET_HASH_KEY, AS(WEAPONS[i]));
            if (hash) c3(N_SET_PED_INFINITE_AMMO, AI(ped), AI(1), AI(hash));
        }
    }
    if (t_seatbelt)
        seatbelt_apply(ped, 1);
    if (!t_veh_invisible && (tick_count % 30) == 0) {
        int v0 = cur_vehicle(ped);
        if (v0) c3(N_SET_ENTITY_VISIBLE, AI(v0), AI(1), AI(0));
        if (last_hidden_veh) restore_hidden_vehicle();
    }
    if (!(t_veh_godmode || t_veh_invisible || t_veh_autorepair ||
          t_veh_autoflip || t_race_boost || t_slidy_tyres ||
          t_no_gravity || last_hidden_veh || t_veh_motion_blur ||
          last_motion_veh))
        return;
    int veh = cur_vehicle(ped);
    /* Left (or switched from) the hidden vehicle: restore it right
       away, even while the toggle is still ON; re-entering hides it
       again via the loop below. */
    if (last_hidden_veh && last_hidden_veh != veh)
        restore_hidden_vehicle();
    /* Vehicle motion blur follows the current vehicle; the old
       one is cleared even if the toggle was flipped on foot. */
    if (last_motion_veh && last_motion_veh != veh) {
        if (c1(N_DOES_ENTITY_EXIST, AI(last_motion_veh)))
            c2(N_SET_ENTITY_MOTION_BLUR, AI(last_motion_veh), AI(0));
        last_motion_veh = 0;
    }
    if (!veh) return;
    if (t_veh_motion_blur) {
        c2(N_SET_ENTITY_MOTION_BLUR, AI(veh), AI(1));
        last_motion_veh = veh;
    } else if (last_motion_veh == veh) {
        c2(N_SET_ENTITY_MOTION_BLUR, AI(veh), AI(0));
        last_motion_veh = 0;
    }
    if (t_veh_godmode) {
        c2(N_SET_ENTITY_INVINCIBLE, AI(veh), AI(1));
        c2(N_SET_VEHICLE_TYRES_CAN_BURST, AI(veh), AI(0));
        c9(N_SET_ENTITY_PROOFS, AI(veh), AI(1), AI(1), AI(1), AI(1),
           AI(1), AI(1), AI(1), AI(1));
    }
    if (t_veh_invisible) {
        c3(N_SET_ENTITY_VISIBLE, AI(veh), AI(0), AI(0));
        last_hidden_veh = veh;
    }
    if (t_veh_autorepair) {
        c2(N_SET_VEHICLE_ENGINE_HEALTH, AI(veh), AF(1000.0f));
        c2(N_SET_VEHICLE_BODY_HEALTH, AI(veh), AF(1000.0f));
        c2(N_SET_VEHICLE_PETROL_TANK_HEALTH, AI(veh), AF(1000.0f));
        if ((tick_count % 60) == 0) c1(N_SET_VEHICLE_FIXED, AI(veh));
    }
    if (t_veh_autoflip) {
        c2(N_GET_ENTITY_ROTATION, AI(veh), AI(2));
        float pitch = *(float *)(result_buf + 0);
        float roll = *(float *)(result_buf + 8);
        float yaw = *(float *)(result_buf + 0x10);
        if (fabsf_(pitch) > 60.0f || fabsf_(roll) > 60.0f) {
            c6(N_SET_ENTITY_ROTATION, AI(veh), AF(0.0f), AF(0.0f),
               AF(yaw), AI(2), AI(0));
            c1(N_SET_VEHICLE_ON_GROUND_PROPERLY, AI(veh));
        }
    }
    if (t_race_boost) {
        /* control 86 = INPUT_VEH_HORN */
        int horn = c2(N_IS_CONTROL_PRESSED, AI(2), AI(86));
        c2(N_SET_VEHICLE_BOOST_ACTIVE, AI(veh), AI(horn != 0));
    }
    if (t_slidy_tyres)
        c2(N_SET_VEHICLE_REDUCE_GRIP, AI(veh), AI(1));
    if (t_no_gravity)
        c2(N_SET_VEHICLE_GRAVITY, AI(veh), AI(0));
}

/* ---------------- drawing: STT Menyoo look, own code ----------------
   Geometry/colours/fonts are the STT Menyoo defaults proven in
   audit-menyoo-stt-tampilan-v295.md (touch layout): centre
   L_x=0.34, top L_top=0.06, scale L_s=1.2, width 0.2*L_s,
   header 0.083*L_s teal 42,166,185,250, body black 0,0,0,180,
   rows 0.035*L_s, max 14 visible, selected highlight
   255,62,0,211, title font 7, option font 4, break font 1,
   subtitle/count font 0. No STT code/binary/assets copied;
   sprites are the game's own CommonMenu/mprankbadge textures. */
static void draw_rect(float x, float y, float w, float h,
                      int r, int g, int b, int a) {
    u64 v[8] = {AF(x), AF(y), AF(w), AF(h), AI(r), AI(g), AI(b), AI(a)};
    calln(N_DRAW_RECT, 8, v);
}
/* align: 0 left, 1 centre, 2 right (right edge at x) */
static void draw_text2c(const char *text, float x, float y, float scale,
                        int font, int align, int r, int g, int b) {
    c1(N_SET_TEXT_FONT, AI(font));
    c2(N_SET_TEXT_SCALE, AF(0.0f), AF(scale));
    c4(N_SET_TEXT_COLOUR, AI(r), AI(g), AI(b), AI(255));
    c0(N_SET_TEXT_OUTLINE);
    if (align == 1) c1(N_SET_TEXT_CENTRE, AI(1));
    if (align == 2) {
        c1(N_SET_TEXT_RIGHT_JUSTIFY, AI(1));
        c2(N_SET_TEXT_WRAP, AF(0.0f), AF(x));
    }
    c1(N_BEGIN_TEXT_COMMAND_DISPLAY_TEXT, AS("STRING"));
    c1(N_ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME, AS(text));
    c2(N_END_TEXT_COMMAND_DISPLAY_TEXT, AF(x), AF(y));
}
static void draw_text2(const char *text, float x, float y, float scale,
                       int font, int align) {
    draw_text2c(text, x, y, scale, font, align, 255, 255, 255);
}
static void draw_sprite(const char *dict, const char *tex,
                        float x, float y, float w, float h,
                        int r, int g, int b, int a) {
    if (!c1(N_HAS_STREAMED_TEXTURE_DICT_LOADED, AS(dict))) {
        c2(N_REQUEST_STREAMED_TEXTURE_DICT, AS(dict), AI(0));
        return;
    }
    u64 v[11] = {AS(dict), AS(tex), AF(x), AF(y), AF(w), AF(h),
                 AF(0.0f), AI(r), AI(g), AI(b), AI(a)};
    calln(N_DRAW_SPRITE, 11, v);
}
/* toggle state for globe badge: -1 not a toggle, else 0/1 */
static int item_toggle_state(int cat, int idx) {
    if (cat == CAT_PLAYER) {
        if (idx == 0) return t_godmode;
        if (idx == 1) return t_never_wanted;
        if (idx == 4) return t_fast_run;
        if (idx == 5) return t_super_jump;
        if (idx == 6) return t_invisible;
        if (idx == 10) return ghost_mode_on != 0;
        if (idx == 12) return ghost_flame_size != 0;
        if (idx == 13) return t_skin_effect;
        if (idx == 15) return phantom_mode != 4;
    }
    if (cat == CAT_WEAPON) {
        if (idx == 1) return t_inf_ammo;
        if (idx == 6) return t_inf_clip;
        if (idx == 7) return t_inf_reserve;
        if (idx == 8) return t_exp_melee;
        if (idx == 9) return t_exp_ammo;
        if (idx == 10) return t_fire_ammo;
        if (idx == 11) return weapon_damage_tenths != 10;
        if (idx == 12) return t_onehit;
        if (idx == 13) return t_bullet_time;
    }
    if (cat == CAT_WEATHER && idx == 2) return t_snow_ground;
    if (cat == CAT_TIME) {
        if (idx == 6) return t_pause_clock;
        if (idx == 7) return slowmo_tenths != 10;
    }
    if (cat == CAT_MISC) {
        if (idx == 0) return t_hide_hud;
        if (idx == 1) return t_hide_radar;
        if (idx == 2) return t_blackout;
        if (idx == 3) return t_no_peds;
        if (idx == 4) return t_no_traffic;
        if (idx == 5) return t_hide_hud_radar;
        if (idx == 6) return dens_ped_tenths != 10;
        if (idx == 7) return dens_veh_tenths != 10;
        if (idx == 8) return dens_trf_tenths != 10;
        if (idx == 17) return t_emp;
        if (idx == 18) return t_riot;
        if (idx == 19) return t_fw_loop;
        if (idx == 20) return t_met_loop;
        if (idx == 21) return t_jump_loop;
        if (idx == 22) return t_radio;
        if (idx == 23) return t_bigmap;
        if (idx == 24) return fake_wanted != 0;
        if (idx == 25) return t_coords;
        if (idx == 26) return t_fps;
        if (idx == 28) return t_topdown;
        if (idx == 29) return t_cinematic;
        if (idx == 30) return t_noshake;
        if (idx == 31) return t_taxi;
        if (idx == 32) return t_police;
        if (idx == 33) return t_blood;
    }
    if (cat == CAT_SETTINGS && idx == 5) return t_nos_button;
    if (cat == CAT_SETTINGS && idx == 6) return t_killcam;
    if (cat == CAT_SETTINGS && idx == 7) return t_crashcam;
    if (cat == CAT_BODYGUARDS && idx == 0)
        return bg_count_active() > 0;
    if (cat == CAT_BODYGUARDS && idx == 1) return t_bg_god;
    if (cat == CAT_SPEEDO && idx == 0) return t_speedo;
    if (cat == CAT_GRAPHICS) {
        if (idx == 0) return t_motion_blur;
        if (idx == 1) return t_veh_motion_blur;
    }
    if (cat == CAT_BENNY) {
        if (idx == 2) return t_turbo;
        if (idx == 3) return t_xenon;
    }
    if (cat == CAT_VEHICLE) {
        if (idx == 2) return t_veh_godmode;
        if (idx == 3) return t_veh_invisible;
        if (idx == 4) return t_veh_autorepair;
        if (idx == 5) return t_veh_autoflip;
        if (idx == 6) return t_seatbelt;
        if (idx == 7) return t_race_boost;
        if (idx == 8) return t_slidy_tyres;
        if (idx == 9) return t_no_gravity;
        if (idx == 13) return xenon_color_idx >= 0;
        if (idx == 14) return neon_idx != 0;
        if (idx == 15) return t_blue_spark;
        if (idx == 16) return 1;   /* warna NOS selalu aktif */
    }
    return -1;
}
static void play_nav_sound(const char *name) {
    u64 v[4] = {AI(-1), AS(name),
                AS("HUD_FRONTEND_DEFAULT_SOUNDSET"), AI(0)};
    calln(N_PLAY_SOUND_FRONTEND, 4, v);
}

/* Default position only (cx 0.34 / top 0.06); live position is the
   menu_pos_milli state written by Java header drag (v299). */
#define L_S   1.2f
#define MENU_W  (0.2f * L_S)
#define ROW_H   (0.035f * L_S)
#define HEAD_H  (0.083f * L_S)
#define FOOT_H  (0.0345f * L_S)
#define VISIBLE_ROWS 14

/* STT scroll window (option_base, constants 8/6/15 in audit
   v295): the window only moves when the cursor passes row 8
   going down or row 6 going up, so the list glides instead of
   pinning the cursor to the bottom and jumping. Pure function
   of (base, sel, count) so the host test can drive it. */
static int scroll_window(int base, int sel_, int count) {
    if (count <= VISIBLE_ROWS) return 0;
    if (sel_ < 0) sel_ = 0;
    if (sel_ >= count) sel_ = count - 1;
    if (base < 0) base = 0;
    if (base > count - VISIBLE_ROWS) base = count - VISIBLE_ROWS;
    if (sel_ < base) base = sel_;
    else if (sel_ > base + VISIBLE_ROWS - 1)
        base = sel_ - VISIBLE_ROWS + 1;
    else if (sel_ - base > 8 && base + VISIBLE_ROWS < count)
        base = sel_ - 8;
    else if (sel_ - base < 6 && base > 0)
        base = sel_ - 6;
    if (base < 0) base = 0;
    if (base > count - VISIBLE_ROWS) base = count - VISIBLE_ROWS;
    return base;
}

/* v368 HUD GTA VI sesuai repo asli (user 21 Dec 2026
   12:36 WIB: HUD GTA6 buatan sendiri rusak, cek file
   GitHub sesuaikan aplikasi, map bisa di bawah, HUD
   aneh senjata tidak seperti GTA6). Repo dibaca ulang
   21 Dec 2026: Geckomacabre/GTA-VI-Inspired-HUD
   commit 6b1132aa v2.8.2. Asli repo: 3D minimap
   bawah-kiri (ViMinimap.asi PC + dlcpacks vihud),
   wanted stars + wanted box + police lights tepi
   layar + police arrow, radio wheel logo stasiun +
   On Demand, crosshair kill marks (shotgun bracket,
   rifle dot-ring), WASTED abu lalu merah di hitam
   (2.8.2), wallet/BuckMe kanan-atas, waypoint teal
   rute pink, stamina ring minimap. Art FBICat/
   Rockstar personal-use: TIDAK ada file repo disalin,
   own-code native, layout/warna mengikuti repo.
   Yang dibuang dari v347-v367 karena aneh di
   screenshot user: kotak hitam besar, label "Vi",
   jam, box WANTED, box ammo. Sekarang minimal
   seperti repo: bar ramping tanpa kotak, bintang
   saja + police lights tepi, nama senjata + ammo
   tanpa kotak, cash kanan-atas, radio wheel
   lingkaran tanpa panel kotak.
   MAP BAWAH JUJUR: tidak bisa di engine Android ini.
   SET_MINIMAP_COMPONENT_POSITION tidak ada di
   .symtab libgtav_173 (audit v308/v347, dicek ulang
   audit v310: native itu FiveM), SET_MINIMAP_
   COMPONENT hanya pewarna, radar bukan komponen HUD
   (HIDE_HUD_COMPONENT tidak memindahkannya), dan
   ViMinimap.asi/dlcpack x64 PC tidak jalan Android.
   Radar stok tetap posisi engine (kiri-atas di HP
   user); tidak digambar map palsu di bawah.
   Credit: Geckomacabre (fork, link di BUILD_NOTES),
   FBICat, moddims, Grand Figma Kit VI CC BY 4.0. */
/* v409 smooth scroll: posisi gambar meluncur ke target
   (scroll_base/sel) dengan ease per frame. */
static float anim_base_f, anim_sel_f;
static int anim_cat = -999, anim_init;
static void draw_menu(void) {
    int count = item_count(cur_cat);
    if (count <= 0) return;
    if (sel >= count) sel = count - 1;
    if (sel < 0) sel = 0;
    int rows = count < VISIBLE_ROWS ? count : VISIBLE_ROWS;
    scroll_base = scroll_window(scroll_base, sel, count);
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
    float anim_frac = anim_base_f - (float)anim_first;
    int pos = __atomic_load_n(&menu_pos_milli, __ATOMIC_ACQUIRE);
    float mx = (pos / 1000) / 1000.0f;
    float mtop = (pos % 1000) / 1000.0f;
    float left = mx - MENU_W * 0.5f;
    float right = mx + MENU_W * 0.5f;
    const struct theme_def *th = &THEMES[clamp_theme(theme_idx)];
    const char *title = cur_cat < 0 ? "Arkael Trainer" : cat_title(cur_cat);
    /* body: black transparent */
    float body_top = mtop + HEAD_H;
    float body_h = ROW_H * rows;
    draw_rect(mx, body_top + body_h * 0.5f, MENU_W, body_h,
              0, 0, 0, 180);
    /* highlight meluncur mengikuti anim_sel_f */
    draw_rect(mx, body_top +
              (anim_sel_f - anim_base_f) * ROW_H + ROW_H * 0.5f,
              MENU_W, ROW_H, th->lr, th->lg, th->lb, 211);
    for (int i = 0; i <= rows; i++) {
        int idx = anim_first + i;
        if (idx < 0 || idx >= count) continue;
        float y = body_top + ROW_H * i - anim_frac * ROW_H;
        char label[160];
        item_label(cur_cat, idx, label, 128);
        if (item_is_submenu(cur_cat, idx)) {
            /* submenu suffix: blue arrow, STT style */
            int j = 0;
            while (label[j]) j++;
            const char *suf = "  ~b~>";
            for (int k = 0; suf[k] && j < 150; k++) label[j++] = suf[k];
            label[j] = 0;
        }
        int tg = item_toggle_state(cur_cat, idx);
        int value_row = (cur_cat == CAT_MISC &&
                         ((idx >= 6 && idx <= 8) || idx == 24)) ||
                        (cur_cat == CAT_WEAPON && idx == 11) ||
                        (cur_cat == CAT_TIME && idx == 7);
        if (tg >= 0 && !value_row) {
            /* Toggle state as plain text on the row, not only the
               small globe badge: ON/OFF must be unmissable. */
            int j = 0;
            while (label[j]) j++;
            const char *suf = tg ? " : ON" : " : OFF";
            for (int k = 0; suf[k] && j < 150; k++) label[j++] = suf[k];
            label[j] = 0;
        }
        /* Toggle ON is bright green (user 20 Dec 21:11, STT
           panel look), OFF dim; other rows stay white. The
           orange selection highlight stays behind the text. */
        if (tg > 0)
            draw_text2c(label, mx - 0.094f * L_S, y + 0.004f * L_S,
                        0.40f * L_S, 4, 0, 60, 255, 90);
        else if (tg == 0)
            draw_text2c(label, mx - 0.094f * L_S, y + 0.004f * L_S,
                        0.40f * L_S, 4, 0, 170, 170, 170);
        else
            draw_text2(label, mx - 0.094f * L_S, y + 0.004f * L_S,
                       0.40f * L_S, 4, 0);
        if (tg >= 0)
            draw_sprite("mprankbadge", "rankglobe_21x21_colour",
                        right - 0.016f * L_S, y + ROW_H * 0.5f,
                        0.022f * L_S, 0.03f * L_S,
                        tg ? 60 : 90, tg ? 255 : 90, tg ? 90 : 90,
                        tg ? 255 : 160);
    }
    /* header: theme titlebox, centred title font 7 + subtitle */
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
    /* footer: titlebox again, count right, arrows if scrollable */
    float foot_top = body_top + body_h;
    draw_rect(mx, foot_top + 0.0011f * L_S * 0.5f, MENU_W,
              0.0011f * L_S, th->hr, th->hg, th->hb, 250);
    draw_rect(mx, foot_top + FOOT_H * 0.5f, MENU_W, FOOT_H,
              th->hr, th->hg, th->hb, 250);
    if (count > VISIBLE_ROWS)
        draw_sprite("CommonMenu", "shop_arrows_upanddown",
                    mx, foot_top + FOOT_H * 0.5f,
                    0.0125f * L_S, 0.022f * L_S,
                    th->tr, th->tg, th->tb, 255);
    char cnt[32];
    snprintf(cnt, sizeof cnt, "%d / %d", sel + 1, count);
    draw_text2c(cnt, right - 0.006f * L_S,
                foot_top + 0.006f * L_S, 0.26f * L_S, 0, 2,
                th->tr, th->tg, th->tb);
    (void)left;
}

/* ---------------- input ---------------- */
/* actions (Java contract): 0 toggle, 1 up, 2 down, 3 left,
   4 right, 5 select, 6 back, 10..23 tap visible row 0..13,
   30 tap header (back), 31 drag up (sel+5), 32 drag down (sel-5),
   40 open, 41 close (explicit, idempotent; 0 kept for old Java),
   1000000+cxMilli*1000+topMilli = menu position state (v299,
   synchronous in the JNI producer, never queued),
   2100000+langId = system language state (v301, synchronous,
   never queued; langId clamped 0..12, see localization block) */
/* Open/close only: no ped/player/natives needed, so this is safe
   to run before resolve_done / ped exists (tap during loading). */
static void apply_toggle_action(int action) {
    int target = action == 0 ? !menu_open : action == 40;
    if (target && !menu_open) {
        cur_cat = -1;
        sel = 0;
        stack_depth = 0;
        visible_base = 0;
        scroll_base = 0;
    }
    if (!target && menu_open) pause_block_ticks = 30;  /* v361 */
    menu_open = target;
    LOGI("menu %s (action %d)", menu_open ? "open" : "closed", action);
}

/* Left/right on v311 value/cycle rows. Returns 1 when the row
   consumed the direction (so paging does not also happen). */
static int adjust_value(int dir, int ped, int player) {
    if (cur_cat == CAT_WEATHER) {
        if (sel == 0) {
            weather_idx = cycle_wrap(weather_idx + dir, 13);
            apply_weather(); return 1;
        }
        if (sel == 1) {
            cloud_idx = cycle_wrap(cloud_idx + dir, 13);
            apply_cloud(); return 1;
        }
        if (sel == 3) {
            wind_half = clamp_range(wind_half + dir, 0, 24);
            apply_wind(); return 1;
        }
        if (sel == 4) {
            waves_quarter = clamp_range(waves_quarter + dir, 0, 40);
            apply_waves(); return 1;
        }
        if (sel == 5) {
            puddles_tenths = clamp_range(puddles_tenths + dir, 0, 50);
            apply_puddles(); return 1;
        }
        if (sel == 6) {
            gravity_idx = cycle_wrap(gravity_idx + dir, 4);
            apply_gravity(); return 1;
        }
    }
    if (cur_cat == CAT_MISC && sel == 24) {
        fake_wanted = clamp_range(fake_wanted + dir, 0, 6);
        c1(N_SET_FAKE_WANTED_LEVEL, AI(fake_wanted));
        snprintf(status_line, sizeof status_line, "%s: %d",
                 L(S_M_FAKEWANT), fake_wanted);
        return 1;
    }
    if (cur_cat == CAT_MISC && sel == 27) {
        cam_mode_idx = cycle_wrap(cam_mode_idx + dir, 4);
        apply_cam_mode(); return 1;
    }
    if (cur_cat == CAT_WEAPON && sel == 11) {
        weapon_damage_tenths = clamp_range(
            weapon_damage_tenths + dir * 5, 1, 1000);
        apply_weapon_damage(player);
        snprintf(status_line, sizeof status_line, "%s: %.1fx",
                 L(S_W_DAMAGE), weapon_damage_tenths / 10.0);
        return 1;
    }
    if (cur_cat == CAT_WEAPON && sel == 14) {
        weapon_tint = cycle_wrap(weapon_tint + dir, 8);
        u32 weapon = current_weapon(ped);
        if (weapon)
            c3(N_SET_PED_WEAPON_TINT_INDEX, AI(ped),
               AI(weapon), AI(weapon_tint));
        snprintf(status_line, sizeof status_line, "%s: %d",
                 L(S_W_TINT), weapon_tint);
        return 1;
    }
    if (cur_cat == CAT_TIME && sel == 4) {
        int h = cycle_wrap(c0(N_GET_CLOCK_HOURS) + dir, 24);
        c3(N_SET_CLOCK_TIME, AI(h), AI(c0(N_GET_CLOCK_MINUTES)), AI(0));
        snprintf(status_line, sizeof status_line, "%s: %02d",
                 L(S_T_HOUR), h);
        return 1;
    }
    if (cur_cat == CAT_TIME && sel == 5) {
        int m = cycle_wrap(c0(N_GET_CLOCK_MINUTES) + dir, 60);
        c3(N_SET_CLOCK_TIME, AI(c0(N_GET_CLOCK_HOURS)), AI(m), AI(0));
        snprintf(status_line, sizeof status_line, "%s: %02d",
                 L(S_T_MINUTE), m);
        return 1;
    }
    if (cur_cat == CAT_TIME && sel == 7) {
        slowmo_tenths = clamp_range(slowmo_tenths + dir, 1, 10);
        apply_time_scale();
        snprintf(status_line, sizeof status_line, "%s: %.1fx",
                 L(S_T_SLOWMO), slowmo_tenths / 10.0);
        return 1;
    }
    if (cur_cat == CAT_BODYGUARDS && sel == 2) {
        bg_weapon_idx = cycle_wrap(bg_weapon_idx + dir,
                                   BG_WEAPON_COUNT);
        for (int i = 0; i < BG_MAX; i++)
            if (bg_ids[i]) bg_equip_weapon(bg_ids[i]);
        snprintf(status_line, sizeof status_line, "%s: %s",
                 L(S_BG_WEAPON), BG_WEAPON_NAMES[bg_weapon_idx]);
        return 1;
    }
    if (cur_cat == CAT_VEHICLE && sel == 13) {
        int veh = cur_vehicle(ped);
        if (!veh)
            snprintf(status_line, sizeof status_line, "%s",
                     L(S_ST_NOT_IN_VEH));
        else
            apply_random_headlight(veh);
        return 1;
    }
    if (cur_cat == CAT_VEHICLE && sel == 16) {
        nos_colour = cycle_wrap(nos_colour + dir,
                                NOS_COL_COUNT);
        nos_colour_dirty = 1;
        theme_save();
        snprintf(status_line, sizeof status_line, "%s: %s",
                 L(S_V_NOSCOLOR), NOS_COL_NAMES[nos_colour]);
        return 1;
    }
    if (cur_cat == CAT_VEHICLE && sel == 14) {
        int veh = cur_vehicle(ped);
        if (!veh)
            snprintf(status_line, sizeof status_line, "%s",
                     L(S_ST_NOT_IN_VEH));
        else {
            neon_idx = cycle_wrap(neon_idx + dir,
                                  NEON_PRESET_COUNT);
            apply_neon(veh);
        }
        return 1;
    }
    if (cur_cat == CAT_WARD_COMP) {
        ward_adjust(ped, 0, sel, dir);
        return 1;
    }
    if (cur_cat == CAT_WARD_PROP) {
        ward_adjust(ped, 1, sel, dir);
        return 1;
    }
    if (cur_cat == CAT_SETTINGS && sel == 4) {
        theme_idx = cycle_wrap(theme_idx + dir, THEME_COUNT);
        theme_save();
        snprintf(status_line, sizeof status_line, "%s: %s",
                 L(S_SET_THEME),
                 THEME_NAMES[ensure_lang()][theme_idx]);
        return 1;
    }
    (void)ped; (void)player;
    return 0;
}

static void handle_action(int action, int ped, int player) {
    if (action == 0 || action == 40 || action == 41) {
        apply_toggle_action(action);
        return;
    }
    if (!menu_open) return;
    int count = item_count(cur_cat);
    if (count <= 0) return;
    if (sel >= count) sel = count - 1;
    if (sel < 0) sel = 0;
    if (action >= 10 && action <= 23) {          /* tap visible row */
        int idx = visible_base + (action - 10);
        if (idx < 0 || idx >= count) return;
        sel = idx;
        play_nav_sound("SELECT");
        activate(ped, player);
        return;
    }
    switch (action) {
    case 1: sel = (sel - 1 + count) % count;
            play_nav_sound("NAV_UP_DOWN"); break;
    case 2: sel = (sel + 1) % count;
            play_nav_sound("NAV_UP_DOWN"); break;
    case 3:
        if (adjust_value(-1, ped, player)) {
            play_nav_sound("NAV_LEFT_RIGHT");
        } else if (cur_cat == CAT_MISC && sel >= 6 && sel <= 8) {
            adjust_density(sel, -1);
            play_nav_sound("NAV_LEFT_RIGHT");
        } else if (cur_cat == CAT_MISC && sel == 9) {
            if (spawn_npc_count > 1) spawn_npc_count--;
            play_nav_sound("NAV_LEFT_RIGHT");
        } else if (cur_cat == CAT_MISC && sel == 10) {
            if (spawn_veh_count > 1) spawn_veh_count--;
            play_nav_sound("NAV_LEFT_RIGHT");
        } else sel = sel - 5 < 0 ? 0 : sel - 5;
        break;
    case 4:
        if (adjust_value(1, ped, player)) {
            play_nav_sound("NAV_LEFT_RIGHT");
        } else if (cur_cat == CAT_MISC && sel >= 6 && sel <= 8) {
            adjust_density(sel, 1);
            play_nav_sound("NAV_LEFT_RIGHT");
        } else if (cur_cat == CAT_MISC && sel == 9) {
            if (spawn_npc_count < 50) spawn_npc_count++;
            play_nav_sound("NAV_LEFT_RIGHT");
        } else if (cur_cat == CAT_MISC && sel == 10) {
            if (spawn_veh_count < 30) spawn_veh_count++;
            play_nav_sound("NAV_LEFT_RIGHT");
        } else sel = sel + 5 >= count ? count - 1 : sel + 5;
        break;
    case 5: play_nav_sound("SELECT"); activate(ped, player); break;
    case 6:  /* back */
    case 30: /* tap header = back */
        go_back();
        break;
    case 31: sel = sel + 5 >= count ? count - 1 : sel + 5; break;
    case 32: sel = sel - 5 < 0 ? 0 : sel - 5; break;
    }
}

/* v316: while the menu is open the nav buttons are disabled
   for the game (below), so nav must also read the disabled
   variants (Menyoo PC pattern); OR with the normal read so
   the frame the menu opens/closes is never lost. */
static int control_pressed(int control) {
    return c2(N_IS_CONTROL_JUST_PRESSED, AI(2), AI(control)) != 0 ||
           c2(N_IS_DISABLED_CONTROL_JUST_PRESSED, AI(2),
              AI(control)) != 0;
}
static int control_held(int control) {
    return c2(N_IS_CONTROL_PRESSED, AI(2), AI(control)) != 0 ||
           c2(N_IS_DISABLED_CONTROL_PRESSED, AI(2),
              AI(control)) != 0;
}
/* Controls blocked for the game while the menu is open.
   Nav buttons themselves: cellphone D-pad/select/cancel
   172-177, frontend D-pad/accept/cancel/LB/RB 187-190,
   201, 202, 205, 206. Game actions on those buttons and
   the sticks/triggers, so character/vehicle/camera stay
   still while navigating: next-camera/look 0-6, weapon
   wheel/next/prev 12-17, character wheel 19, sprint/jump/
   enter/attack/aim/look-behind/phone/special 21-29, move
   axes 30-35, duck/weapon/pickup/cover/reload/talk/
   detonate/context/weapon-special/dive/drop/grenade
   36-38, 44-58, vehicle move/special/guns/aim/attack/
   accel/brake/duck/headlight/exit/handbrake/hotwire/
   look-behind/cin-cam/radio 59-86, fly throttle/yaw
   87-90, passenger aim/attack 91-92, veh weapon/roof/
   jump/shuffle 99-104, fly roll/pitch/undercarriage
   107-113, fly attack/weapon/target/vertical 114-120,
   sub turn/pitch/throttle 123-136, melee 140-143,
   weapon select 157-165, frontend axes/sticks 195-198,
   209-210. Pause 199/200 blocked too since v361 (back
   leaked to the pause/map menu, community 11:37 WIB).
   DISABLE_CONTROL_ACTION is per-frame, so this runs every
   tick the menu is open and stops the tick it closes;
   ENABLE_CONTROL_ACTION is never needed. Pad groups 0
   (player), 1 and 2 (frontend, the group nav reads use
   in this port) are blocked. v317 (community report
   23:50 WIB: D-pad up in Menyoo also opened the in-game
   phone; STT pad-mode pattern, credit STT/HO NG, own
   code): STT libmenyo2 menyoo_tick disables its
   k_disable table of 66 controls on pad group 0 every
   tick the menu is open, then frontend 187-202 on group
   2, before nav reads IS_DISABLED_CONTROL_PRESSED.
   Its table includes INPUT_PHONE 27 and the full
   cellphone row 172-181 (option/scroll 178-181) plus
   20, 194, 203, 204, 237, 238, 257, 263, 264, which
   v316 missed; those are added here. STT also disables
   pause 199/200 on group 2; v361 does the same on all
   groups while the menu is open, plus a 30-tick grace
   after back/close (pause_block_ticks). Pause with the
   menu closed and grace expired stays fully normal. */
static const int MENU_DISABLED_CONTROLS[] = {
    0, 1, 2, 3, 4, 5, 6, 12, 20, 13, 14, 15, 16, 17, 19,
    21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33,
    34, 35, 36, 37, 38, 44, 45, 46, 47, 48, 49, 50, 51,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64,
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77,
    78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90,
    91, 92, 99, 100, 101, 102, 103, 104, 107, 108, 109,
    110, 111, 112, 113, 114, 115, 116, 117, 118, 119,
    120, 123, 124, 125, 126, 127, 128, 129, 130, 131,
    132, 133, 134, 135, 136, 140, 141, 142, 143, 157,
    158, 159, 160, 161, 162, 163, 164, 165, 172, 173,
    174, 175, 176, 177, 178, 179, 180, 181, 187, 188,
    189, 190, 194, 195, 196, 197, 198, 199, 200, 201,
    202, 203,
    204, 205, 206, 209, 210, 218, 219, 220, 221, 237,
    238, 257, 263, 264
};
#define MENU_DISABLED_COUNT \
    ((int)(sizeof MENU_DISABLED_CONTROLS / \
           sizeof MENU_DISABLED_CONTROLS[0]))
static void disable_menu_controls(void) {
    for (int pad = 0; pad < 3; pad++) {
        for (int i = 0; i < MENU_DISABLED_COUNT; i++)
            c3(N_DISABLE_CONTROL_ACTION, AI(pad),
               AI(MENU_DISABLED_CONTROLS[i]), AI(1));
    }
}
/* v361: block only pause/map (199 INPUT_FRONTEND_PAUSE,
   200 INPUT_FRONTEND_PAUSE_ALTERNATE) on every pad group,
   and close a pause menu that still slipped through, so a
   back press can never land on the map tab. Called while
   the menu is open (via the table above) and during the
   30-tick grace after back/close. Never called with the
   menu closed and grace expired: normal pause untouched. */
static void block_pause_map(void) {
    for (int pad = 0; pad < 3; pad++) {
        c3(N_DISABLE_CONTROL_ACTION, AI(pad), AI(199), AI(1));
        c3(N_DISABLE_CONTROL_ACTION, AI(pad), AI(200), AI(1));
    }
    if (c0(N_IS_PAUSE_MENU_ACTIVE))
        c1(N_SET_PAUSE_MENU_ACTIVE, AI(0));
}
/* Gamepad hold-repeat (v308): first press acts at once, holding
   repeats after ~21 frames then every ~5 frames (about
   350 ms / 90 ms at 60 fps), so a long add-on list glides
   instead of needing repeated taps. Direction ids pair the
   cellphone D-pad (172-175) with the frontend D-pad
   (188/187/189/190); either one counts, never both. */
struct pad_dir { int action; int id_a; int id_b; int held_since; int last_fire; };
static struct pad_dir pad_dirs[4] = {
    {1, 172, 188, -1, -1},   /* up */
    {2, 173, 187, -1, -1},   /* down */
    {3, 174, 189, -1, -1},   /* left */
    {4, 175, 190, -1, -1}    /* right */
};
static int pad_dir_fires(struct pad_dir *d, int frame) {
    int just = control_pressed(d->id_a) || control_pressed(d->id_b);
    int held = control_held(d->id_a) || control_held(d->id_b);
    if (!held && !just) { d->held_since = -1; d->last_fire = -1; return 0; }
    if (just || d->held_since < 0) {
        d->held_since = frame;
        d->last_fire = frame;
        return 1;
    }
    if (frame - d->held_since >= 21 && frame - d->last_fire >= 5) {
        d->last_fire = frame;
        return 1;
    }
    return 0;
}
/* v316 STT pad mode: analog sticks navigate the menu only.
   Axis value from whichever candidate id carries the stick
   in this port (script 218-221, frontend 195-198, move/
   look 30/31/1/2), disabled variant first because the
   axes are blocked for the game while the menu is open
   (GET_*_CONTROL_NORMAL verified .symtab 0x16c207c /
   0x16c26c4, 2 args, float result). */
static float axis_value(const int *ids, int n) {
    float best = 0.0f;
    for (int i = 0; i < n; i++) {
        c2(N_GET_DISABLED_CONTROL_NORMAL, AI(2), AI(ids[i]));
        float v = res_f();
        if (v > 1.0f) v = 1.0f;
        if (v < -1.0f) v = -1.0f;
        if (v * v > best * best) best = v;
        c2(N_GET_CONTROL_NORMAL, AI(2), AI(ids[i]));
        v = res_f();
        if (v > 1.0f) v = 1.0f;
        if (v < -1.0f) v = -1.0f;
        if (v * v > best * best) best = v;
    }
    return best;
}
/* Direction bitmask from both sticks: bit0 up, bit1 down,
   bit2 left, bit3 right. Dominant axis per stick past the
   0.55 threshold, so a diagonal never fires two actions. */
static int analog_dir_mask(void) {
    static const int lx[] = {218, 195, 30};
    static const int ly[] = {219, 196, 31};
    static const int rx[] = {220, 197, 1};
    static const int ry[] = {221, 198, 2};
    int mask = 0;
    for (int stick = 0; stick < 2; stick++) {
        float x = axis_value(stick ? rx : lx, 3);
        float y = axis_value(stick ? ry : ly, 3);
        float ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
        if (ay >= ax && ay > 0.55f) mask |= y < 0 ? 1 : 2;
        else if (ax > ay && ax > 0.55f) mask |= x < 0 ? 4 : 8;
    }
    return mask;
}
static int analog_held_since[4] = {-1, -1, -1, -1};
static int analog_last_fire[4] = {-1, -1, -1, -1};
static int analog_dir_fires(int dir, int active, int frame) {
    if (!active) {
        analog_held_since[dir] = -1;
        analog_last_fire[dir] = -1;
        return 0;
    }
    if (analog_held_since[dir] < 0) {
        analog_held_since[dir] = frame;
        analog_last_fire[dir] = frame;
        return 1;
    }
    if (frame - analog_held_since[dir] >= 21 &&
        frame - analog_last_fire[dir] >= 5) {
        analog_last_fire[dir] = frame;
        return 1;
    }
    return 0;
}

/* ---------------- exports ---------------- */
/* Java nav bridge: queue the action, menyoo_tick consumes in
   order (tap sequences are not lost). Actions: 0 toggle, 1 up,
   2 down, 3 left, 4 right, 5 select, 6 back, 10..23 tap visible
   row 0..13, 30 tap header (back), 31 drag up, 32 drag down,
   40 open, 41 close. Position state (1000000+cxMilli*1000+topMilli)
   and language state (2100000+langId) are handled synchronously
   below and never enter the queue. */
/* v313: Java NOS poll reads this instead of the Bridge socket.
   bit0 toggle enabled, bit1 player is driver (seat -1). */
int Java_com_openiv_gtavloader_BhaiMenuService_nativeNosState(
        void *env, void *clazz) {
    (void)env; (void)clazz;
    return __atomic_load_n(&nos_state, __ATOMIC_ACQUIRE);
}
void Java_com_openiv_gtavloader_BhaiMenuService_nativeMenyooNav(
        void *env, void *clazz, int action) {
    (void)env; (void)clazz;
    if (action == 60 || action == 61) {
        /* v343 NOS button press/release from Java */
        __atomic_store_n(&nos_pressed, action == 60,
                         __ATOMIC_RELEASE);
        return;
    }
    if (action >= 2100000 && action < 2200000) {
        set_lang(action - 2100000);   /* clamps + logs menyoo lang=<id> */
        return;
    }
    if (action >= 1000000 && action <= 2001000) {
        int cx = (action - 1000000) / 1000;
        int top = (action - 1000000) % 1000;
        if (cx < 125) cx = 125;
        if (cx > 875) cx = 875;
        if (top < 5) top = 5;
        if (top > 266) top = 266;
        __atomic_store_n(&menu_pos_milli, cx * 1000 + top,
                         __ATOMIC_RELEASE);
        return;
    }
    if (!((action >= 0 && action <= 6) ||
          (action >= 10 && action <= 23) ||
          action == 30 || action == 31 || action == 32 ||
          action == 40 || action == 41))
        return;
    if (action == 0 || action == 40 || action == 41) {
        static volatile int toggle_logged;
        if (!__atomic_exchange_n(&toggle_logged, 1, __ATOMIC_SEQ_CST))
            LOGI("toggle received at JNI door (action %d)", action);
    }
    unsigned head = __atomic_load_n(&nav_head, __ATOMIC_ACQUIRE);
    unsigned tail = __atomic_load_n(&nav_tail, __ATOMIC_ACQUIRE);
    if (head - tail >= NAV_Q_SIZE) return;   /* full: drop newest */
    nav_q[head & (NAV_Q_SIZE - 1)] = action;
    __atomic_store_n(&nav_head, head + 1, __ATOMIC_RELEASE);
}

/* Drain queued toggle/open/close (0/40/41) BEFORE resolve_done /
   ped checks, so a logo tap during loading is never held hostage
   until gameplay. Peek first: stop at the first non-toggle
   action, which stays queued for the normal tick path. */
static void drain_toggle_actions(void) {
    for (;;) {
        unsigned tail = __atomic_load_n(&nav_tail, __ATOMIC_ACQUIRE);
        unsigned head = __atomic_load_n(&nav_head, __ATOMIC_ACQUIRE);
        if (tail == head) break;
        int action = nav_q[tail & (NAV_Q_SIZE - 1)];
        if (action != 0 && action != 40 && action != 41) break;
        __atomic_store_n(&nav_tail, tail + 1, __ATOMIC_RELEASE);
        apply_toggle_action(action);
    }
}

void menyoo_tick(void) {
    /* Reentrancy guard: calling PLAYER_PED_ID below re-enters the
       libskin hook, which calls menyoo_tick again. */
    if (__atomic_exchange_n(&in_tick, 1, __ATOMIC_SEQ_CST)) return;
    ensure_lang();   /* Java langId if sent, else locale fallback */
    drain_toggle_actions();
    if (!resolve_done) {
        /* resolve once; retry at most every ~600 ticks on failure */
        if (!resolve_tried || ++resolve_tried > 600) {
            resolve_tried = 1;
            resolve_handlers();
        }
        if (!resolve_done) {
            __atomic_store_n(&in_tick, 0, __ATOMIC_SEQ_CST);
            return;
        }
    }
    /* PLAYER_PED_ID may fire many times per frame; run once. */
    int frame = c0(N_GET_FRAME_COUNT);
    if (frame != 0 && frame == last_frame) {
        __atomic_store_n(&in_tick, 0, __ATOMIC_SEQ_CST);
        return;
    }
    last_frame = frame;
    tick_count++;

    int ped = c0(N_PLAYER_PED_ID);       /* re-enters hook: guarded */
    int player = c0(N_PLAYER_ID);
    if (!ped || !c1(N_DOES_ENTITY_EXIST, AI(ped))) {   /* v363 */
        __atomic_store_n(&in_tick, 0, __ATOMIC_SEQ_CST);
        return;
    }
    if (tick_count == 1)
        LOGI("menyoo_tick live (flow STT/HO NG, code Arkael) ped=%d player=%d natives=%d/%d",
             ped, player, handlers_found, N_COUNT);

    /* v313: NOS button only for the driver. Seat -1 must hold
       the player ped; passenger (taxi), other seats and on foot
       all clear bit1. Same native + arg shape D4 uses
       (veh, -1, 0); handler verified in engine .symtab. */
    {
        int veh = cur_vehicle(ped);
        int driver = veh &&
            c3(N_GET_PED_IN_VEHICLE_SEAT, AI(veh), AI(-1), AI(0)) == ped;
        __atomic_store_n(&nos_state,
                         (t_nos_button ? 1 : 0) | (driver ? 2 : 0),
                         __ATOMIC_RELEASE);
    }

    /* v316: menu open = game controls blocked this frame,
       before nav reads (nav reads the disabled variants).
       did_disable avoids a second pass after the combo. */
    int did_disable = 0;
    if (menu_open) { disable_menu_controls(); did_disable = 1; }
    else if (pause_block_ticks > 0) {
        block_pause_map();          /* v361 back/close grace */
        pause_block_ticks--;
    }
    /* queued Java nav actions first (in order), then game controls */
    for (;;) {
        unsigned tail = __atomic_load_n(&nav_tail, __ATOMIC_ACQUIRE);
        unsigned head = __atomic_load_n(&nav_head, __ATOMIC_ACQUIRE);
        if (tail == head) break;
        int action = nav_q[tail & (NAV_Q_SIZE - 1)];
        __atomic_store_n(&nav_tail, tail + 1, __ATOMIC_RELEASE);
        handle_action(action, ped, player);
    }
    /* RB (206) + D-pad Left opens/closes, STT flow; the left
       press that toggles must not also page the list. */
    int combo = control_held(206) &&
                (control_pressed(174) || control_pressed(189));
    if (combo) {
        handle_action(0, ped, player);
        pad_dirs[2].held_since = -1;
        pad_dirs[2].last_fire = -1;
    } else if (menu_open) {
        for (int i = 0; i < 4; i++)
            if (pad_dir_fires(&pad_dirs[i], frame))
                handle_action(pad_dirs[i].action, ped, player);
        /* STT pad mode: sticks move only the selection */
        int amask = analog_dir_mask();
        for (int i = 0; i < 4; i++)
            if (analog_dir_fires(i, (amask >> i) & 1, frame))
                handle_action(pad_dirs[i].action, ped, player);
        if (control_pressed(201)) handle_action(5, ped, player);
        if (control_pressed(202)) handle_action(6, ped, player);
    } else {
        for (int i = 0; i < 4; i++) {
            pad_dirs[i].held_since = -1;
            pad_dirs[i].last_fire = -1;
            analog_held_since[i] = -1;
            analog_last_fire[i] = -1;
        }
    }

    /* Menu just opened this tick (combo or logo): block the
       game from this frame on, not only from the next. */
    if (menu_open && !did_disable) disable_menu_controls();
    /* v361: back/close happened this very tick (menu was open
       at frame start, now closed): keep pause/map blocked
       this frame too; the grace counter runs from next tick. */
    else if (!menu_open && pause_block_ticks > 0)
        block_pause_map();
    /* v361: while the menu is open a pause menu that slipped
       through anyway (e.g. opened before the menu) is closed. */
    if (menu_open && c0(N_IS_PAUSE_MENU_ACTIVE))
        c1(N_SET_PAUSE_MENU_ACTIVE, AI(0));
    if (tick_count % 30 == 1) note_current_model(ped);
    apply_toggles(ped, player);
    if (skin_fix_frames > 0) {
        apply_skin_components(ped, skin_fix_name);
        skin_fix_frames--;
    }
    tick_blood(ped);   /* v370 prioritas budget PTFX */
    tick_ghost_flame(ped);
    tick_skin_effect(ped);
    tick_taxi(ped);
    tick_police(ped, player);
    tick_nos_flame(ped);
    tick_blue_spark(ped);
    tick_kill_crash_cam(ped, player);
    tick_pending(ped, player);
    tick_spawn_queues(ped);
    tick_bodyguards(ped, player);
    /* v313 spawn settle: keep the spawned vehicle still and
       the player in the driver seat for 30 frames. */
    if (spawn_settle_frames > 0) {
        spawn_settle_frames--;
        int sv = spawn_settle_veh;
        if (sv && c1(N_DOES_ENTITY_EXIST, AI(sv))) {
            if (spawn_settle_frames > 15 &&
                c3(N_GET_PED_IN_VEHICLE_SEAT, AI(sv), AI(-1), AI(0)) != ped)
                c3(N_SET_PED_INTO_VEHICLE, AI(ped), AI(sv), AI(-1));
            c4(N_SET_ENTITY_VELOCITY, AI(sv),
               AF(0.0f), AF(0.0f), AF(0.0f));
            c2(N_SET_VEHICLE_FORWARD_SPEED, AI(sv), AF(0.0f));
        } else {
            spawn_settle_frames = 0;
            spawn_settle_veh = 0;
        }
        if (spawn_settle_frames == 0) spawn_settle_veh = 0;
    }
    /* v389 tulisan Press Nos dihapus (user 16:25) */
    if (t_speedo) {
        int veh = cur_vehicle(ped);
        if (veh) {
            c1(N_GET_ENTITY_SPEED, AI(veh));
            char spd[32];
            snprintf(spd, sizeof spd, "%.0f km/h",
                     (double)(res_f() * 3.6f));
            draw_text2(spd, 0.92f, 0.88f, 0.55f, 4, 2);
        }
    }
    if (t_fps) {
        c0(N_GET_FRAME_TIME);
        float ft = res_f();
        int fps = ft > 0.0001f ? (int)(1.0f / ft + 0.5f) : 0;
        char buf[32];
        snprintf(buf, sizeof buf, "%d FPS", fps);
        draw_text2(buf, 0.02f, 0.02f, 0.45f, 4, 0);
    }
    if (t_coords) {
        float x, y, z;
        ped_pos(ped, &x, &y, &z);
        c1(N_GET_ENTITY_HEADING, AI(ped));
        char buf[96];
        snprintf(buf, sizeof buf, "X %.1f Y %.1f Z %.1f H %.0f",
                 (double)x, (double)y, (double)z, (double)res_f());
        draw_text2(buf, 0.02f, t_fps ? 0.055f : 0.02f, 0.40f, 4, 0);
    }
    if (menu_open) draw_menu();
    /* v312: theme cfg read AFTER draw so a slow/blocked fopen
       can never hold back the first menu frame. */
    theme_load_once();
    __atomic_store_n(&in_tick, 0, __ATOMIC_SEQ_CST);
}
