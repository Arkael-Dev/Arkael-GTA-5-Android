"""zipalign for APKs (pure Python).

Rewrites a ZIP/APK so uncompressed entries (native .so) start at a 4096-byte
boundary and all other entries at a 4-byte boundary, as Android requires
for native-library extraction (INSTALL_FAILED_INVALID_APK otherwise).

Usage:
    python tools/zipalign.py input.apk output.apk
"""

import struct
import sys
import zipfile


def main():
    src, dst = sys.argv[1], sys.argv[2]
    # Simpler robust implementation: use zipfile to write, with manual alignment
    # by inserting padding via the `extra` field using ZipInfo.
    zin = zipfile.ZipFile(src, "r")
    infos = zin.infolist()
    datas = {info.filename: zin.read(info.filename) for info in infos}
    zin.close()

    # Build the zip manually with alignment.
    import zlib

    out = bytearray()
    central = []
    for info in infos:
        is_so = info.filename.endswith(".so")
        compress = info.compress_type
        data = datas[info.filename]
        if compress == zipfile.ZIP_STORED:
            payload = data
        else:
            co = zlib.compressobj(9, zlib.DEFLATED, -15)
            payload = co.compress(data) + co.flush()
        align = 4096 if is_so else 4
        name_b = info.filename.encode("utf-8")
        # header size without extra
        base_header = 30 + len(name_b)
        data_start = len(out) + base_header
        pad = (-data_start) % align
        extra = b"\x00" * pad
        dos_time = (info.date_time[3] << 11) | (info.date_time[4] << 5) | (info.date_time[5] // 2)
        dos_date = ((info.date_time[0] - 1980) << 9) | (info.date_time[1] << 5) | info.date_time[2]
        crc = zlib.crc32(data) & 0xFFFFFFFF
        local_offset = len(out)
        header = struct.pack(
            "<IHHHHHIIIHH",
            0x04034B50, 20, 0x0800, compress, dos_time, dos_date,
            crc, len(payload), len(data), len(name_b), len(extra),
        )
        out += header + name_b + extra + payload
        central.append((info, local_offset, crc, len(payload), len(data), compress, dos_time, dos_date, name_b, extra))
    cd_start = len(out)
    for (info, local_offset, crc, csize, usize, compress, dos_time, dos_date, name_b, extra) in central:
        cd = struct.pack(
            "<IHHHHHHIIIHHHHHII",
            0x02014B50, 20, 20, 0x0800, compress, dos_time, dos_date,
            crc, csize, usize, len(name_b), len(extra), 0, 0, 0, 0, local_offset,
        )
        out += cd + name_b + extra
    cd_size = len(out) - cd_start
    eocd = struct.pack(
        "<IHHHHIIH", 0x06054B50, 0, 0, len(central), len(central), cd_size, cd_start, 0,
    )
    out += eocd
    open(dst, "wb").write(bytes(out))
    print(f"zipaligned {src} -> {dst} ({len(out)} bytes, {len(central)} entries)")
    # Verify alignment of .so
    with zipfile.ZipFile(dst, "r") as z:
        for info in z.infolist():
            if info.filename.endswith(".so"):
                print(f"  {info.filename}: header_offset={info.header_offset} (mod 4096 = {info.header_offset % 4096})")


if __name__ == "__main__":
    main()
