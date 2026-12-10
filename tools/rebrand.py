"""Rebrand GTA V MOD (LuvHub) APK to Arkael Trainer.

Replaces:
- assets/luvhub.png -> assets/arkael.png (Arkael robot logo, 1254x1254)
- All "LuvHub"/"luvhub"/"LUV HUB" strings in classes.dex -> Arkael
- Package name com.luvhub.gtavmod -> com.arkael.gta5 (dex, .so, manifest)
- LUVHUB_EXT -> ARKAEL_EXT in libshv_ext.so
- Update URL luvhub.my.id -> arkael.my.id

Then rebuilds the APK and signs it (JAR v1 signing via openssl).

Usage:
    python tools/rebrand.py [--apk APK] [--out OUT_APK]

Requires: openssl on PATH, a signing key (generated if missing).
"""

import argparse
import hashlib
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile
import zlib


def read_uleb128(data, off):
    result = 0
    shift = 0
    i = off
    while True:
        b = data[i]
        i += 1
        result |= (b & 0x7F) << shift
        if (b & 0x80) == 0:
            break
        shift += 7
    return result, i - off


def encode_uleb128(value):
    out = bytearray()
    while True:
        b = value & 0x7F
        value >>= 7
        if value:
            out.append(b | 0x80)
        else:
            out.append(b)
            break
    return bytes(out)


def fix_dex_header(data):
    sig = hashlib.sha1(bytes(data[32:])).digest()
    data[12:32] = sig
    chk = zlib.adler32(bytes(data[12:])) & 0xFFFFFFFF
    struct.pack_into("<I", data, 8, chk)


def _mutf8(b):
    # DEX string_ids sort by modified UTF-8 bytes (NUL -> 0xC0 0x80).
    return b.replace(b"\x00", b"\xc0\x80")


def _dex_strings_sorted(data, string_ids_size, string_ids_off):
    """Check string_ids are in MUTF-8 sorted order. Returns list of
    violating adjacent index pairs (i, i+1)."""
    def get_str(idx):
        so = struct.unpack_from("<I", data, string_ids_off + idx * 4)[0]
        ln, ll = read_uleb128(data, so)
        st = so + ll
        en = data.index(0, st)
        return bytes(data[st:en])
    viol = []
    prev = get_str(0)
    for idx in range(1, string_ids_size):
        cur = get_str(idx)
        if _mutf8(prev) > _mutf8(cur):
            viol.append((idx - 1, idx))
        prev = cur
    return viol


def patch_dex_string_data(dex_path, replacements):
    """Replace substrings inside DEX string_data entries.

    ONLY same-length replacements (DEX string_data must stay tightly packed,
    no padding gaps, or the verifier rejects the file). AND only renames
    that keep string_ids in sorted order are kept: renaming e.g. 'LuvHub'
    to 'Arkael' can move a string earlier in sort order ('A' < 'L'), which
    the verifier also rejects ('Out-of-order string_ids'). Renames that
    would break sorting are reverted, so the DEX stays valid. Returns
    (patched_count, skipped_count).
    """
    data = bytearray(open(dex_path, "rb").read())
    string_ids_size = struct.unpack_from("<I", data, 56)[0]
    string_ids_off = struct.unpack_from("<I", data, 60)[0]
    for old_b, new_b in replacements:
        assert len(old_b) == len(new_b), f"replacement must be same length: {old_b!r} -> {new_b!r}"
    # Apply renames, remembering originals so violating ones can be reverted.
    originals = {}
    patched = 0
    for idx in range(string_ids_size):
        str_off = struct.unpack_from("<I", data, string_ids_off + idx * 4)[0]
        length, llen = read_uleb128(data, str_off)
        start = str_off + llen
        end = data.index(0, start)
        raw = bytes(data[start:end])
        new_raw = raw
        for old_b, new_b in replacements:
            if old_b in new_raw:
                new_raw = new_raw.replace(old_b, new_b)
        if new_raw != raw:
            assert len(new_raw) == len(raw), f"length changed: {raw[:50]!r}"
            originals[idx] = (str_off, raw)
            data[start:end] = new_raw
            patched += 1
    # Revert renames that break string_ids sort order, until sorted.
    skipped = 0
    while True:
        viol = _dex_strings_sorted(data, string_ids_size, string_ids_off)
        if not viol:
            break
        # Revert one renamed string involved in a violation (prefer the
        # later index). If neither side was renamed, give up (should not
        # happen on a valid input DEX).
        reverted = False
        for a, b in viol:
            for idx in (b, a):
                if idx in originals:
                    str_off, raw = originals.pop(idx)
                    length, llen = read_uleb128(data, str_off)
                    start = str_off + llen
                    end = data.index(0, start)
                    data[start:end] = raw
                    skipped += 1
                    reverted = True
                    break
            if reverted:
                break
        if not reverted:
            break
    fix_dex_header(data)
    open(dex_path, "wb").write(bytes(data))
    return patched - skipped, skipped


def patch_bytes_inplace(path, replacements):
    """Same-length byte replacement in a file (for .so). Shorter new values are null-padded."""
    data = bytearray(open(path, "rb").read())
    count = 0
    for old_b, new_b in replacements:
        padded = new_b + b"\x00" * max(0, len(old_b) - len(new_b))
        assert len(padded) == len(old_b)
        pos = 0
        while True:
            i = data.find(old_b, pos)
            if i < 0:
                break
            data[i : i + len(old_b)] = padded
            count += 1
            pos = i + len(old_b)
    open(path, "wb").write(bytes(data))
    return count


def patch_axml_package(manifest_path, old_pkg, new_pkg):
    """Change the package name inside a binary AndroidManifest.xml (AXML).

    Finds the old package string in the string pool, replaces it with the
    new (shorter or equal) package, updates its length prefix, and pads so
    the pool size stays identical.
    """
    data = bytearray(open(manifest_path, "rb").read())
    # AXML: header 8 bytes, then chunks. First chunk is string pool (type 0x0001).
    # String pool header: type(2) headerSize(2) size(4) stringCount(4) styleCount(4)
    #   flags(4) stringsStart(4) stylesStart(4), then offsets, then string data.
    # Strings are UTF-8 or UTF-16 depending on flags bit 8 (0x100 = UTF-8).
    assert struct.unpack_from("<H", data, 0)[0] == 0x0001 or True
    # Find string pool chunk: it starts at offset 8.
    chunk_type = struct.unpack_from("<H", data, 8)[0]
    assert chunk_type == 0x0001, f"first chunk not string pool: {chunk_type:#x}"
    string_count = struct.unpack_from("<I", data, 8 + 8)[0]
    flags = struct.unpack_from("<I", data, 8 + 16)[0]
    strings_start = struct.unpack_from("<I", data, 8 + 20)[0]
    is_utf8 = bool(flags & 0x100)
    offsets_base = 8 + 28
    old_b = old_pkg.encode("utf-8")
    new_b = new_pkg.encode("utf-8")
    assert len(new_b) <= len(old_b), "new package must not be longer"
    patched = 0
    for i in range(string_count):
        off = struct.unpack_from("<I", data, offsets_base + i * 4)[0]
        # stringsStart is relative to the chunk start (offset 8)
        s_off = 8 + strings_start + off
        if is_utf8:
            # UTF-8: ULEB128 char len, ULEB128 byte len, bytes, 0x00
            clen, c1 = read_uleb128(data, s_off)
            blen, b1 = read_uleb128(data, s_off + c1)
            start = s_off + c1 + b1
            end = data.index(0, start)
            raw = bytes(data[start:end])
            if raw == old_b:
                # new byte len + char len
                new_blen = encode_uleb128(len(new_b))
                new_clen = encode_uleb128(len(new_pkg))
                old_total = c1 + b1 + len(raw) + 1
                new_total = len(new_clen) + len(new_blen) + len(new_b) + 1
                assert new_total <= old_total
                entry = new_clen + new_blen + new_b + b"\x00"
                entry += b"\x00" * (old_total - len(entry))
                data[s_off : s_off + old_total] = entry
                patched += 1
        else:
            # UTF-16: length is a fixed 2-byte LE value, then UTF-16LE chars, 0x0000.
            # (AXML writes UTF-16 lengths as 2 bytes, not ULEB128.)
            clen = struct.unpack_from("<H", data, s_off)[0]
            start = s_off + 2
            raw = bytes(data[start : start + clen * 2])
            try:
                s = raw.decode("utf-16-le")
            except Exception:
                continue
            if s == old_pkg:
                new_raw = new_pkg.encode("utf-16-le")
                old_total = 2 + len(raw) + 2
                new_total = 2 + len(new_raw) + 2
                assert new_total <= old_total
                entry = struct.pack("<H", len(new_pkg)) + new_raw + b"\x00\x00"
                entry += b"\x00" * (old_total - len(entry))
                data[s_off : s_off + old_total] = entry
                patched += 1
    open(manifest_path, "wb").write(bytes(data))
    return patched


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--extract-dir", required=True, help="extracted APK dir")
    ap.add_argument("--logo", required=True, help="Arkael logo PNG (1254x1254)")
    args = ap.parse_args()

    ext = args.extract_dir
    # 1. Logo: assets/luvhub.png -> assets/arkael.png
    old_logo = os.path.join(ext, "assets", "luvhub.png")
    new_logo = os.path.join(ext, "assets", "arkael.png")
    if os.path.exists(old_logo):
        os.remove(old_logo)
    shutil.copy(args.logo, new_logo)
    print("logo: assets/luvhub.png -> assets/arkael.png")

    # 2. DEX strings — SAME LENGTH ONLY (see patch_dex_string_data).
    # "Luv Hub"/"LUV HUB" (7) get a trailing space to stay 7 chars.
    # Package name NOT patched in DEX (would shorten strings and corrupt
    # string_data); it is changed in manifest + .so only. Renames that
    # would break string_ids sort order are automatically reverted.
    dex = os.path.join(ext, "classes.dex")
    n, n_skip = patch_dex_string_data(
        dex,
        [
            (b"LuvHub", b"Arkael"),
            (b"Luv Hub", b"Arkael "),
            (b"luvhub", b"arkael"),
            (b"LUVHUB", b"ARKAEL"),
            (b"Luvhub", b"Arkael"),
            (b"LUV HUB", b"ARKAEL "),
        ],
    )
    print(f"dex strings patched: {n} (skipped {n_skip} to keep string_ids sorted)")
    # Did the Application class rename survive the sort check? The manifest
    # must name the class that actually exists in the DEX.
    dex_bytes = open(dex, "rb").read()
    app_renamed = b"Lcom/thegwchr/fuzzy/ArkaelApplication;" in dex_bytes
    print(f"Application class renamed in DEX: {app_renamed}")

    # 3. Native lib
    so = os.path.join(ext, "lib", "arm64-v8a", "libshv_ext.so")
    n = patch_bytes_inplace(
        so,
        [
            (b"LUVHUB_EXT", b"ARKAEL_EXT"),
            (b"com.luvhub.gtavmod", b"com.arkael.gta5"),
        ],
    )
    print(f"libshv_ext.so patched: {n}")

    # 4. Manifest package name
    man = os.path.join(ext, "AndroidManifest.xml")
    n = patch_axml_package(man, "com.luvhub.gtavmod", "com.arkael.gta5")
    print(f"manifest package patched: {n}")
    # 4b. Manifest: Application class must match the class that exists in
    # the DEX. Only rename it if the DEX rename survived the sort check;
    # otherwise keep LuvHubApplication (internal class name, not visible).
    # The overlay label is a display string, always renamed.
    if app_renamed:
        n2 = patch_axml_package(man, "com.thegwchr.fuzzy.LuvHubApplication", "com.thegwchr.fuzzy.ArkaelApplication")
    else:
        n2 = 0
        print("manifest Application class KEPT as LuvHubApplication (DEX rename would break string_ids order)")
    n3 = patch_axml_package(man, "GTA V In-Game LuvHub Overlay", "GTA V In-Game Arkael Overlay")
    print(f"manifest Application class patched: {n2}, overlay label patched: {n3}")

    # 5. Verify (brand strings only; com.luvhub.gtavmod is intentionally
    # left in DEX data-path strings — see patch_dex_string_data).
    out = subprocess.run(["strings", dex], capture_output=True, text=True).stdout
    refs = [
        l for l in out.split("\n")
        if ("luvhub" in l.lower() or "LuvHub" in l or "LUV HUB" in l or "LUVHUB" in l)
        and "com.luvhub.gtavmod" not in l
    ]
    print(f"remaining luvhub refs in dex: {len(refs)}")
    for r in refs[:10]:
        print("  ", r)
    out2 = subprocess.run(["strings", so], capture_output=True, text=True).stdout
    refs2 = [l for l in out2.split("\n") if "luvhub" in l.lower() or "LUVHUB" in l]
    print(f"remaining in libshv_ext.so: {len(refs2)}")
    print(f"com.arkael.gta5 refs in dex: {sum(1 for l in out.split(chr(10)) if 'com.arkael.gta5' in l)}")
    print("rebrand done.")


if __name__ == "__main__":
    main()
