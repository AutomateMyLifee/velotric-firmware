#!/usr/bin/env python3
"""Probe the bike's 0x52 OTA-start gate WITHOUT sending any chunks.

Diagnoses the "update failed 0x04" (firmware file error) from the zero-delta
rehearsal: the bike broadcast 0x7C [04] immediately after accepting 0x52 for
the exact image it was already running, so we suspect it compares the
announced file (CRC8/size) against the running image and refuses a same-image
re-flash. The app never does that (it only pushes newer versions), so the
capture can't show this gate.

This script sends ONLY the 0x52 start frame for two candidate files, watches
0x53 + the 0x7C status broadcasts for ~12 s, then disconnects. No 0x54 chunks,
no 0x56/0x5b — nothing is written to flash; the bike cancels update mode on
disconnect (same path as the app's "Update interrupted" handling). The display
may show "update failed" until the next power cycle — expected, harmless.

Probes:
  A: running image V040 CRC (0xE4)      -> expect 0x7C [04] (reproduces failure)
  B: V037 file CRC/size (older version) -> does the gate open for a different file?

Usage (BlueZ laptop, bike ON, charger OFF, app closed):
    ./velotric_ota_probe.py --mac 4C:E1:75:82:D9:DC
"""
import asyncio
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from velotric_ble_test import VelotricBLE, find_device  # noqa: E402
from velotric_fw_update import crc8, frame  # noqa: E402

BIN_DIR = Path(__file__).resolve().parent.parent / "bin" / "tempo_r01"
LISTEN_S = 12.0
RECONNECT_S = 8.0


async def collect_7c(ble, seconds):
    """Drain notifications, print non-empty 0x7C (status broadcasts) + 0xA6."""
    import time
    seen = []
    deadline = time.monotonic() + seconds
    while time.monotonic() < deadline:
        left = deadline - time.monotonic()
        if left <= 0:
            break
        try:
            fr = await asyncio.wait_for(ble.notification_queue.get(), timeout=left)
        except asyncio.TimeoutError:
            break
        if fr.cmd == 0x7C and fr.payload:
            print(f"    <<< 0x7C status: {fr.payload.hex()}")
            seen.append(fr.payload)
        elif fr.cmd in (0xA2, 0xA6):
            print(f"    <<< 0x{fr.cmd:02X}: {fr.payload.hex()}")
            seen.append(fr.payload)
    return seen


async def probe(ble, label, tid, crc, size):
    print(f"\n=== PROBE {label}: target={tid} crc=0x{crc:02X} size={size:,} ===")
    start = frame(0x52, bytes([tid, crc]) + size.to_bytes(4, "big"))
    print(f"  >>> {start.hex()}")
    rs = await ble.send_frame(start, wait_for_response=4.0)
    for r in rs:
        if r.cmd == 0x53:
            status = r.payload[-1] if r.payload else None
            print(f"  0x53 ack: {r.payload.hex()}  (status 0x{status:02X})")
    print("  listening for status broadcasts…")
    seen = await collect_7c(ble, LISTEN_S)
    if not seen:
        print("    (no status broadcasts — gate looks OPEN)")
    return seen


async def main() -> int:
    args = sys.argv[1:]
    mac = None
    for i, a in enumerate(args):
        if a == "--mac":
            mac = args[i + 1]
        elif a == "--qr":
            mac = args[i + 1].split("##")[1].upper()
    mac = mac or await find_device()
    if not mac:
        print("no device found")
        return 1

    v40 = (BIN_DIR / "SWDP-DT-R01-1-V040.bin").read_bytes()
    v37 = (BIN_DIR / "SWDP-DT-R01-1-V037.bin").read_bytes()

    print("PROBE ONLY — no chunks are sent, nothing is flashed.")
    ble = VelotricBLE(mac)
    if not await ble.connect():
        return 1
    try:
        await ble.enable_notifications()
        if not await ble.run_auth_sequence():
            raise SystemExit("auth failed")
        await probe(ble, "A: same image as running (V040)", 1, crc8(v40), len(v40))
    finally:
        await ble.disconnect()

    print(f"\n(disconnected; waiting {RECONNECT_S:.0f}s before probe B…)")
    await asyncio.sleep(RECONNECT_S)

    ble = VelotricBLE(mac)
    if not await ble.connect():
        return 1
    try:
        await ble.enable_notifications()
        if not await ble.run_auth_sequence():
            raise SystemExit("auth failed on second connection")
        await probe(ble, "B: different file (V037)", 1, crc8(v37), len(v37))
    finally:
        await ble.disconnect()

    print("\nDone. Power-cycle the bike to clear any 'update failed' screen. "
          "Nothing was written to flash.")
    return 0


if __name__ == "__main__":
    raise SystemExit(asyncio.run(main()))
