#!/usr/bin/env python3
"""Same-length string patcher for Velotric firmware binaries.

The display firmware (SWDP-DT-R01-*) stores its UI text as plaintext ASCII
referenced by address, so only same-length (or shorter, zero-padded) edits are
safe. This tool patches every occurrence, prints the offsets, and reports the
new whole-file CRC8 (0x07) that velotric_fw_update.py sends in the 0x52 frame.

Example (harmless first test — renames a settings menu label):
    ./velotric_fw_patch.py --file ../firmware/bin/SWDP-DT-R01-1-V040.bin \
        --find "ADVANCED SETTINGS" --replace "MY CUSTOM MENU" --out SWDP-patched.bin

Guards: refuses longer replacements, refuses zero occurrences, never touches
the 60-byte ASCII image header.
"""
import argparse
import re
from pathlib import Path


def crc8(data: bytes) -> int:
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = ((crc << 1) ^ 0x07) & 0xFF if crc & 0x80 else (crc << 1) & 0xFF
    return crc


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--file", required=True, type=Path)
    ap.add_argument("--find", required=True)
    ap.add_argument("--replace", required=True)
    ap.add_argument("--out", required=True, type=Path)
    a = ap.parse_args()

    data = a.file.read_bytes()
    if len(a.replace.encode("latin1")) > len(a.find.encode("latin1")):
        raise SystemExit("replacement must be <= find length (pad happens automatically)")
    if data[:2] != b"SW":
        raise SystemExit("file does not look like a Velotric image (no SW header)")

    needle = a.find.encode("latin1")
    repl = a.replace.encode("latin1").ljust(len(needle), b"\x00")
    offsets = [m.start() for m in re.finditer(re.escape(needle), data)]
    # never patch inside the ASCII image header
    offsets = [o for o in offsets if o >= 60]
    if not offsets:
        raise SystemExit(f"string {needle!r} not found outside the image header")

    patched = bytearray(data)
    for o in offsets:
        patched[o:o + len(needle)] = repl

    print(f"file     : {a.file.name} ({len(data):,} B)")
    print(f"header   : {data[:40].decode('latin1', errors='ignore')}")
    print(f"patched  : {a.find!r} -> {a.replace!r} at " +
          ", ".join(f"0x{o:X}" for o in offsets))
    print(f"crc8     : 0x{crc8(data):02X} -> 0x{crc8(bytes(patched)):02X}")
    a.out.write_bytes(bytes(patched))
    print(f"written  : {a.out} ({len(patched):,} B)")
    print("\nflash with: ../firmware/scripts/velotric_fw_update.py --file " + str(a.out))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
