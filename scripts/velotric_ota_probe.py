#!/usr/bin/env python3
"""Probe the bike's 0x52 OTA-start gate WITHOUT sending any chunks.

Background: re-flashing V040 onto a display already running V040 fails with
bike error 0x04 ("firmware file error" per the app's error table), broadcast
as 0x7C [01][04]; the display shows the update screen with the progress bar
stuck at 0% before failing. Probe log 1 also showed the failure state
PERSISTS across BLE disconnect, so every probe must start from a
power-cycled bike.

Two single-variable phases, each from a clean (power-cycled) state:

  Phase 1: 0x52 with V037 params (different file), NO prelude
           -> isolates the "different file" variable
  Phase 2: 0x52 with V040 params (same image), WITH the app's full prelude
           -> isolates the "prelude" variable
           (prelude = exact phone->bike frames recorded before the app's
            successful 0x52: 0x72 x4, 0x50, 0x70, 0x80, 0x5C, 0xA4/0xA7 x2,
            0x7D — all checksum-verified against the capture)

No 0x54 chunks, no 0x56/0x5b are ever sent — nothing is written to flash.
The bike cancels update mode on disconnect (app "Update interrupted" path).
Expect an "update failed" screen until the next power cycle — harmless.

Usage (BlueZ laptop, bike ON, charger OFF, app closed):
    ./velotric_ota_probe.py --mac 4C:E1:75:82:D9:DC
"""
import asyncio
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from velotric_ble_test import VelotricBLE, find_device  # noqa: E402
from velotric_fw_update import crc8, frame  # noqa: E402

BIN_DIR = Path(__file__).resolve().parent.parent / "bin" / "tempo_r01"
LISTEN_S = 8.0

# Exact phone->bike frames the app sent before its successful 0x52
# (btsnoop records 4476-4510, checksums verified).
APP_PRELUDE = [
    ("0x72 batt sub1", "ca85720101c20c"),
    ("0x72 batt sub2", "ca85720102c10c"),
    ("0x72 batt sub3", "ca85720103c00c"),
    ("0x72 batt sub4", "ca85720104c70c"),
    ("0x50 fw query", "ca85500100e10c"),
    ("0x70", "ca85700104c50c"),
    ("0x80", "ca85800100310c"),
    ("0x5C hw query", "ca855c0100ed0c"),
    ("0xA4 sub 1d", "ca85a4031d00050f0c"),
    ("0xA7 sub 1d", "ca85a7031d00050c0c"),
    ("0xA4 sub 1e", "ca85a40b1e6174768789a0a2b0b2c1ad0c"),
    ("0xA7 sub 1e", "ca85a70b1e6174768789a0a2b0b2c1ae0c"),
    ("0x7D heartbeat", "ca857d00cd0c"),
]


async def collect_status(ble, seconds):
    """Print non-empty 0x7C status broadcasts + 0xA2/0xA6, return them."""
    seen = []
    deadline = time.monotonic() + seconds
    while True:
        left = deadline - time.monotonic()
        if left <= 0:
            break
        try:
            fr = await asyncio.wait_for(ble.notification_queue.get(), timeout=left)
        except asyncio.TimeoutError:
            break
        if fr.cmd == 0x7C and fr.payload:
            print(f"    <<< 0x7C status: {fr.payload.hex()}")
            seen.append(fr.payload.hex())
        elif fr.cmd in (0xA2, 0xA6):
            print(f"    <<< 0x{fr.cmd:02X}: {fr.payload.hex()}")
            seen.append(f"{fr.cmd:02x}:{fr.payload.hex()}")
    return seen


async def run_phase(mac, label, tid, crc, size, prelude):
    print(f"\n{'=' * 62}\nPHASE {label}: target={tid} crc=0x{crc:02X} "
          f"size={size:,} prelude={'YES' if prelude else 'no'}")
    ble = VelotricBLE(mac)
    if not await ble.connect():
        print("  connect failed")
        return None
    seen = []
    try:
        await ble.enable_notifications()
        if not await ble.run_auth_sequence():
            raise SystemExit("auth failed")

        if prelude:
            print("  --- app prelude ---")
            for name, hexs in APP_PRELUDE:
                await ble.send_frame(bytes.fromhex(hexs), wait_for_response=0.4)
                print(f"  >>> {name}")

        start = frame(0x52, bytes([tid, crc]) + size.to_bytes(4, "big"))
        print(f"  >>> 0x52: {start.hex()}")
        rs = await ble.send_frame(start, wait_for_response=4.0)
        for r in rs:
            if r.cmd == 0x53:
                status = r.payload[-1] if r.payload else None
                print(f"  0x53 ack: {r.payload.hex()}  (status 0x{status:02X})")
        print("  listening for status broadcasts…")
        seen = await collect_status(ble, LISTEN_S)
        if not seen:
            print("    (no status broadcasts — gate looks OPEN)")
    except SystemExit:
        raise
    except Exception as e:  # noqa: BLE001 — report, keep phases independent
        print(f"  phase error: {e!r}")
    finally:
        try:
            await ble.disconnect()
        except Exception:
            pass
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
    print("The bike must be POWER-CYCLED before each phase (failure state "
          "persists across BLE disconnect).")

    input("\nPhase 1 (V037, no prelude): clear the error on the bike "
          "(power-cycle), turn it ON, then press ENTER… ")
    r1 = await run_phase(mac, "1: different file, no prelude",
                         1, crc8(v37), len(v37), prelude=False)
    print(f"\n  PHASE 1 RESULT: {'GATE OPEN' if r1 == [] else f'gate status: {r1}'}")

    input("\nPhase 2 (V040, app prelude): clear the error on the bike "
          "(power-cycle), turn it ON, then press ENTER… ")
    r2 = await run_phase(mac, "2: same image, app prelude",
                         1, crc8(v40), len(v40), prelude=True)
    print(f"\n  PHASE 2 RESULT: {'GATE OPEN' if r2 == [] else f'gate status: {r2}'}")

    print("\nReading:")
    print("  P1 open + P2 closed  -> same-image gate; patched files will flash")
    print("  P1 open + P2 open   -> prelude unlocks the update engine")
    print("  P1 closed + P2 open -> prelude required (battery/version check?)")
    print("  P1 closed + P2 closed -> something else; bring logs back")
    print("\nPower-cycle the bike to clear any 'update failed' screen.")
    return 0


if __name__ == "__main__":
    raise SystemExit(asyncio.run(main()))
