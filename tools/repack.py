import os, zipfile, zlib, struct, binascii, hashlib, pathlib
H = pathlib.Path.home() / "workspace/arkael-gta5"
base = pathlib.Path(os.environ.get("ARKAEL_BASE_APK", pathlib.Path.home() / "workspace/your_files/Arkael-GTA-5-v410.apk"))
out = pathlib.Path(os.environ.get("ARKAEL_OUT_APK", H / "build-v411/repack.apk"))
z = zipfile.ZipFile(base)
dex = bytearray(z.read('classes.dex'))
assert dex.count(b'build 410') == 1, dex.count(b'build 410')
dex = bytearray(bytes(dex).replace(b'build 410', b'build 411'))
dex[12:32] = hashlib.sha1(bytes(dex[32:])).digest()
struct.pack_into('<I', dex, 8, zlib.adler32(bytes(dex[12:])) & 0xffffffff)
pathlib.Path(os.environ.get("ARKAEL_CLASSES_DEX", H / "build-v411/classes.dex")).write_bytes(bytes(dex))
repl = {'classes.dex': bytes(dex),
        'classes2.dex': pathlib.Path(os.environ.get("ARKAEL_CLASSES2_DEX", H / "build-v411/classes2.dex")).read_bytes(),
        'lib/arm64-v8a/libarkaelmenyoo.so': pathlib.Path(os.environ.get("ARKAEL_NATIVE_SO", H / "build-v411/native/libarkaelmenyoo.so")).read_bytes()}
entries = [(i.filename, i.compress_type, i.external_attr,
            repl.get(i.filename, z.read(i.filename)))
           for i in z.infolist()]
offset = 0; central = []
with open(out, 'wb') as f:
    for filename, ctype, ext_attr, data in entries:
        name = filename.encode()
        if ctype == 8:
            c = zlib.compressobj(6, zlib.DEFLATED, -15)
            comp = c.compress(data) + c.flush()
        else:
            comp = data
        crc = binascii.crc32(data) & 0xffffffff
        align = 16384 if filename.endswith('.so') and ctype == 0 else 4
        extra_b = b''
        if align > 1:
            pad = (align - ((offset + 30 + len(name)) % align)) % align
            if pad:
                while pad < 6: pad += align
                extra_b = struct.pack('<HHH', 0xd935, pad - 4, align) + b'\x00' * (pad - 6)
        hdr = struct.pack('<IHHHHHIIIHH', 0x04034b50, 20, 0, ctype, 0, 0x21,
                          crc, len(comp), len(data), len(name), len(extra_b))
        f.write(hdr + name + extra_b + comp)
        central.append((filename, ctype, ext_attr, name, extra_b, crc,
                        len(comp), len(data), offset))
        offset += len(hdr) + len(name) + len(extra_b) + len(comp)
    cd = offset
    for filename, ctype, ext_attr, name, extra_b, crc, csize, usize, off in central:
        ch = struct.pack('<IHHHHHHIIIHHHHHII', 0x02014b50, 20, 20, 0, ctype,
                         0, 0x21, crc, csize, usize, len(name), len(extra_b),
                         0, 0, 0, ext_attr, off)
        f.write(ch + name + extra_b); offset += len(ch) + len(name) + len(extra_b)
    f.write(struct.pack('<IHHHHIIH', 0x06054b50, 0, 0, len(central),
                        len(central), offset - cd, cd, 0))
print('repacked', len(central))
