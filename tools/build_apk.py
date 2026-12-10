"""Build and sign the rebranded Arkael GTA 5 APK.

Rebuilds the APK ZIP from the extracted dir, then JAR-signs it (v1) using
openssl. Native .so files are stored uncompressed (Android requirement).

Usage:
    python tools/build_apk.py --extract-dir apk-extract --out Arkael-GTA-5-v2.2.1.apk [--keydir keys]

The signing key is generated once into <keydir> and reused.
"""

import argparse
import base64
import hashlib
import os
import subprocess
import zipfile


def sha256_b64(data):
    return base64.b64encode(hashlib.sha256(data).digest()).decode()


def build_apk(extract_dir, out_apk):
    # Remove old signatures
    metainf = os.path.join(extract_dir, "META-INF")
    if os.path.isdir(metainf):
        for f in os.listdir(metainf):
            os.remove(os.path.join(metainf, f))
    else:
        os.makedirs(metainf)
    # Collect files
    files = []
    for root, dirs, names in os.walk(extract_dir):
        for n in names:
            full = os.path.join(root, n)
            rel = os.path.relpath(full, extract_dir).replace(os.sep, "/")
            if rel.startswith("META-INF/"):
                continue
            files.append((full, rel))
    files.sort(key=lambda x: x[1])
    # Write ZIP: .so stored, everything else deflated
    with zipfile.ZipFile(out_apk, "w", zipfile.ZIP_DEFLATED) as z:
        for full, rel in files:
            comp = zipfile.ZIP_STORED if rel.endswith(".so") else zipfile.ZIP_DEFLATED
            z.write(full, rel, compress_type=comp)
    print(f"built {out_apk}: {len(files)} files, {os.path.getsize(out_apk)} bytes")


def jar_sign(apk_path, keydir):
    """JAR v1 sign using openssl. Returns True on success."""
    os.makedirs(keydir, exist_ok=True)
    key_pem = os.path.join(keydir, "arkael.key.pem")
    cert_pem = os.path.join(keydir, "arkael.cert.pem")
    if not os.path.exists(key_pem):
        subprocess.run(
            ["openssl", "genrsa", "-out", key_pem, "2048"],
            check=True, capture_output=True,
        )
        subprocess.run(
            [
                "openssl", "req", "-new", "-x509", "-key", key_pem,
                "-out", cert_pem, "-days", "3650",
                "-subj", "/C=ID/ST=Jawa Tengah/L=Purbalingga/O=Arkael/CN=Arkael GTA 5",
            ],
            check=True, capture_output=True,
        )
        print("generated signing key")
    # Read APK entries (excluding META-INF)
    with zipfile.ZipFile(apk_path, "r") as z:
        names = [n for n in z.namelist() if not n.startswith("META-INF/")]
        contents = {n: z.read(n) for n in names}
    # MANIFEST.MF
    lines = ["Manifest-Version: 1.0", "Created-By: Arkael GTA 5 Rebrand", ""]
    for n in sorted(contents):
        lines.append(f"Name: {n}")
        lines.append(f"SHA-256-Digest: {sha256_b64(contents[n])}")
        lines.append("")
    manifest = ("\r\n".join(lines)).encode()
    # CERT.SF
    sf_lines = [
        "Signature-Version: 1.0",
        "Created-By: Arkael GTA 5 Rebrand",
        f"SHA-256-Digest-Manifest: {sha256_b64(manifest)}",
        "",
    ]
    for n in sorted(contents):
        entry = f"Name: {n}\r\nSHA-256-Digest: {sha256_b64(contents[n])}\r\n\r\n".encode()
        sf_lines.append(f"Name: {n}")
        sf_lines.append(f"SHA-256-Digest: {sha256_b64(entry)}")
        sf_lines.append("")
    cert_sf = ("\r\n".join(sf_lines)).encode()
    # Sign CERT.SF -> CERT.RSA (PKCS#7 DER) via openssl cms
    with open(os.path.join(keydir, "cert.sf"), "wb") as f:
        f.write(cert_sf)
    subprocess.run(
        [
            "openssl", "cms", "-sign", "-binary", "-noattr",
            "-in", os.path.join(keydir, "cert.sf"),
            "-signer", cert_pem, "-inkey", key_pem,
            "-outform", "DER",
            "-out", os.path.join(keydir, "cert.rsa"),
        ],
        check=True, capture_output=True,
    )
    cert_rsa = open(os.path.join(keydir, "cert.rsa"), "rb").read()
    # Append META-INF entries to the APK
    with zipfile.ZipFile(apk_path, "a", zipfile.ZIP_DEFLATED) as z:
        z.writestr("META-INF/MANIFEST.MF", manifest)
        z.writestr("META-INF/CERT.SF", cert_sf)
        z.writestr("META-INF/CERT.RSA", cert_rsa)
    print(f"signed {apk_path} (JAR v1, RSA 2048)")
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--extract-dir", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--keydir", default="keys")
    args = ap.parse_args()
    unsigned = args.out + ".unsigned"
    aligned = args.out + ".aligned"
    build_apk(args.extract_dir, unsigned)
    # zipalign BEFORE signing (page-align .so so native libs extract)
    import zipalign as _za
    import subprocess, sys
    subprocess.run([sys.executable, os.path.join(os.path.dirname(__file__), "zipalign.py"), unsigned, aligned], check=True)
    jar_sign(aligned, args.keydir)
    os.replace(aligned, args.out)
    os.remove(unsigned)
    # Verify: list + check zip integrity
    with zipfile.ZipFile(args.out, "r") as z:
        bad = z.testzip()
        print("zip integrity:", "OK" if bad is None else f"BAD: {bad}")
        print("entries:", len(z.namelist()))
        for n in ["META-INF/MANIFEST.MF", "META-INF/CERT.SF", "META-INF/CERT.RSA",
                  "AndroidManifest.xml", "classes.dex", "assets/arkael.png"]:
            print(f"  {'OK' if n in z.namelist() else 'MISSING'}: {n}")
        for info in z.infolist():
            if info.filename.endswith(".so"):
                data_off = info.header_offset + 30 + len(info.filename.encode()) + len(info.extra)
                print(f"  .so aligned: {info.filename} data_off%4096={data_off % 4096}")


if __name__ == "__main__":
    main()
