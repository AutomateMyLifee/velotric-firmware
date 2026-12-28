#!/usr/bin/env python3
"""Velotric BLE firmware updater (D2 generation: Tempo/R01).

Implements the OTA flow the Android app uses, reverse-engineered from the app
disassembly and validated byte-for-byte against our own captured HCI session
(controller V010 -> V013 push):

  0x52 start   payload = [target_id][CRC8 poly 0x07 of file][file size u32-BE]
               seq byte = payload length; bike acks 0x53 [target][status 00=OK]
  0x54 chunk   payload = [chunk index u16-BE, 1-based][file bytes x236]
               seq byte = payload length (0xEE); bike acks 0x55 00 00 per chunk
  0x56 finish  empty payload; 0x5b empty payload; bike reboots.

Frame: CA 85 <cmd> <seq=payload_len> <payload> <chk> 0C,
chk = 0xB0 ^ cmd ^ seq ^ (all payload bytes)  -- verified on every captured frame.

Target ids (app const Map<int,String>(8), blutter pp+0x18210):
  1=DP(Display) 2=MC(Motor Controller) 3=BL(BMS) 4=PB 5=LK 6=BE(Bluetooth)
  7=UI(UI Display) 8=FM(Firmware Manager)

The target id is auto-derived from the file's embedded header name
(e.g. "SWMC-..." -> MC -> 2). No signature verification exists anywhere in
the app's update path; the bike checks the CRC8 we send plus per-chunk acks.

Usage (BlueZ host next to the bike, bike ON, charger OFF, app closed):
    ./velotric_fw_update.py --qr 'SERIAL##MAC##KEY' --file ../bin/SWMC-LC-R01-1-V013_20260730.bin
    ./velotric_fw_update.py --mac 4C:E1:75:82:D9:DC --file <bin> [--target dp] [--dry-run]

--dry-run builds and prints the first/last frames and exits (no BLE).
"""
import asyncio
import sys
import time
from pathlib import Path

# bleak import is deferred into main(): --dry-run must work without it
VelotricBLE = find_device = None

CHUNK_DATA = 236          # file bytes per 0x54 frame (app: chunked(236))
START_TIMEOUT = 20.0      # 0x53 can take a while (bike prepares flash)
CHUNK_TIMEOUT = 10.0
MAX_RETRY = 3

TARGET_BY_CODE = {"DP": 1, "MC": 2, "BL": 3, "PB": 4, "LK": 5, "BE": 6, "UI": 7, "FM": 8}
NAME_BY_ID = {v: k for k, v in TARGET_BY_CODE.items()}

# Exact phone->bike frames the app sends before its 0x52 (btsnoop records
# 4476-4510 of the successful V037->V040 capture, checksums verified).
# REQUIRED: without this prelude the bike acks 0x53 OK but enters the
# "firmware file error" state 0x04 and never stores chunks (proved by
# velotric_ota_probe.py phase experiments, 2026-12-28).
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


def crc8(data: bytes) -> int:
    """CRC-8, poly 0x07, init 0, no reflection (crclib Crc8). Verified 0x57
    over the SWMC-LC-R01-1-V013 file == the byte in our captured 0x52 frame."""
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = ((crc << 1) ^ 0x07) & 0xFF if crc & 0x80 else (crc << 1) & 0xFF
    return crc


def frame(cmd: int, payload: bytes) -> bytes:
    seq = len(payload)
    chk = 0xB0 ^ cmd ^ seq
    for b in payload:
        chk ^= b
    return bytes([0xCA, 0x85, cmd, seq]) + payload + bytes([chk, 0x0C])


def target_id_from_file(path: Path) -> int:
    head = path.read_bytes()[:8].decode("latin1", errors="ignore")
    code = head[2:4]
    if code not in TARGET_BY_CODE:
        raise SystemExit(f"cannot derive target id from header '{head}' — pass --target")
    return TARGET_BY_CODE[code]


def build_start(tid: int, data: bytes) -> bytes:
    return frame(0x52, bytes([tid, crc8(data)]) + len(data).to_bytes(4, "big"))


def build_chunk(idx1: int, blob: bytes) -> bytes:
    return frame(0x54, idx1.to_bytes(2, "big") + blob)


def wait_ack(responses, cmd: int, status_ok: tuple = ()):
    for r in responses:
        if r.cmd == cmd and (not status_ok or r.payload and r.payload[-1] in status_ok):
            return r
    return None


async def main() -> int:
    args = sys.argv[1:]
    opt = {}
    i = 0
    while i < len(args):
        if args[i] == "--dry-run":
            opt["dry-run"] = "1"
            i += 1
        elif args[i].startswith("--") and i + 1 < len(args) and not args[i + 1].startswith("--"):
            opt[args[i][2:]] = args[i + 1]
            i += 2
        else:
            i += 1
    if "file" not in opt:
        print(__doc__)
        return 1
    path = Path(opt["file"])
    if not path.exists():
        raise SystemExit(f"file not found: {path}")
    data = path.read_bytes()
    tid = int(opt.get("target", 0)) or target_id_from_file(path)
    name = NAME_BY_ID.get(tid, "?")
    n_chunks = (len(data) + CHUNK_DATA - 1) // CHUNK_DATA

    print(f"file     : {path.name}  ({len(data):,} bytes, {n_chunks} chunks)")
    print(f"header   : {data[:40].decode('latin1', errors='ignore')}")
    print(f"target   : id {tid} = {name}")
    print(f"crc8(0x07): 0x{crc8(data):02X}")

    start = build_start(tid, data)
    print(f"start    : {start.hex()}")
    if "dry-run" in opt:
        print(f"chunk  1 : {build_chunk(1, data[:CHUNK_DATA]).hex()[:80]}…")
        tail = data[(n_chunks - 1) * CHUNK_DATA:]
        print(f"chunk {n_chunks:>3}: {build_chunk(n_chunks, tail).hex()[:80]}…")
        print(f"finish   : {frame(0x56, b'').hex()}  end: {frame(0x5B, b'').hex()}")
        return 0

    global VelotricBLE, find_device
    sys.path.insert(0, str(Path(__file__).resolve().parent))  # vendored velotric_ble_test.py
    from velotric_ble_test import VelotricBLE as _B, find_device as _F
    VelotricBLE, find_device = _B, _F

    print("\n*** THIS FLASHES FIRMWARE OVER BLE — A BAD IMAGE CAN BRICK THE TARGET. ***")
    print(f"*** target: {name} (id {tid}), file: {path.name} ***")

    mac = opt.get("mac") or (opt.get("qr", "").split("##")[1].upper() if "qr" in opt else None)
    mac = mac or await find_device()
    if not mac:
        print("ERROR: no device found")
        return 1

    ble = VelotricBLE(mac)
    if not await ble.connect():
        return 1
    try:
        await ble.enable_notifications()
        if not await ble.run_auth_sequence():
            raise SystemExit("auth failed")

        print("\n=== app prelude (REQUIRED — arms the update engine) ===")
        for name, hexs in APP_PRELUDE:
            rs = await ble.send_frame(bytes.fromhex(hexs), wait_for_response=0.5)
            print(f"  >>> {name}")
            for r in rs:
                if r.cmd == 0x51:  # running firmware versions
                    txt = "".join(chr(c) if 32 <= c < 127 else " "
                                  for c in r.payload)
                    print(f"      bike runs: {txt}")
                elif r.cmd == 0x5D:  # hardware versions
                    txt = "".join(chr(c) if 32 <= c < 127 else " "
                                  for c in r.payload)
                    print(f"      hw: {txt}")

        print("\n=== 0x52 start OTA (waiting for 0x53 ack, up to 20s) ===")
        for attempt in range(MAX_RETRY):
            # collect 0x53 then 0xA2 (both arrive in one notification), then stop
            rs = await ble.send_frame(start, wait_for_response=START_TIMEOUT,
                                      stop_cmds=(0xA2,))
            ack = wait_ack(rs, 0x53, (0x00,))
            if ack:
                print(f"0x53 ok: {ack.payload.hex()}  (status 0x00)")
                break
            print(f"start attempt {attempt + 1}: no 0x53 ok — got "
                  f"{[(hex(r.cmd), r.payload.hex()) for r in rs]}")
        else:
            raise SystemExit("bike refused OTA start")

        # REQUIRED HANDSHAKE: after 0x53 the bike sends 0xA2 [target][00][00]
        # and waits for us to echo it as 0xA3. Until it gets the 0xA3 it acks
        # every chunk with 0x55 [01][00] WITHOUT storing anything, then fails
        # with error 0x04 (update-attempt-log_2-failed.log). Captured session:
        # bike 0xA2 at record 4515 -> phone 0xA3 at 4516 -> chunk 1 stored.
        a2 = next((r for r in rs if r.cmd == 0xA2), None)
        if a2 is None:
            raise SystemExit("no 0xA2 handshake frame after 0x53 — aborting")
        await ble.send_frame(frame(0xA3, a2.payload), wait_for_response=2.0)
        print(f"0xA2 {a2.payload.hex()} -> replied 0xA3 (storage armed)")

        sent = 0
        t0 = time.monotonic()
        tty = sys.stdout.isatty()
        bike_pct = 0
        for idx in range(1, n_chunks + 1):
            blob = data[(idx - 1) * CHUNK_DATA: idx * CHUNK_DATA]
            ok = False
            for attempt in range(MAX_RETRY):
                # ack arrives immediately; stop as soon as it lands
                rs = await ble.send_frame(build_chunk(idx, blob),
                                          wait_for_response=CHUNK_TIMEOUT,
                                          stop_cmds=(0x55,))
                # bike entered the "firmware file error" state mid-transfer
                if any(r.cmd == 0x7C and r.payload and r.payload[-1] == 0x04
                       for r in rs):
                    raise SystemExit(
                        f"bike entered error state 0x04 at chunk {idx} — it is "
                        "NOT storing the image. Power-cycle the bike and retry. "
                        "(Known cause: missing/failed prelude or stale failure "
                        "state from a previous attempt.)")
                # 0x55 ack = [status][progress%]; status 00 = storing, 01 = NOT
                ack = next((r for r in rs if r.cmd == 0x55 and r.payload), None)
                if ack and ack.payload[0] == 0x00:
                    ok = True
                    if len(ack.payload) > 1:
                        bike_pct = ack.payload[1]
                    break
                hint = ("  <-- bike NOT storing (status 0x01); power-cycle "
                         "the bike and retry" if ack else "")
                print(f"\n  chunk {idx}: retry {attempt + 1} "
                      f"({[(hex(r.cmd), r.payload.hex()) for r in rs]}){hint}")
            if not ok:
                raise SystemExit(f"chunk {idx} failed after {MAX_RETRY} attempts — ABORTED")
            sent += len(blob)
            elapsed = time.monotonic() - t0
            speed = sent / max(elapsed, 1e-9)
            eta = (len(data) - sent) / speed
            if tty:
                print(f"\r  {idx}/{n_chunks} chunks  {100 * idx // n_chunks}%  "
                      f"{sent:,}/{len(data):,} B  {speed / 1024:.1f} kB/s  "
                      f"ETA {int(eta):>3}s  bike {bike_pct:>3}%",
                      end="", flush=True)
            elif idx % 20 == 0 or idx == n_chunks:
                print(f"  chunk {idx}/{n_chunks}  {sent:,}/{len(data):,} B "
                      f"({100 * sent // len(data)}%)  {speed / 1024:.1f} kB/s  "
                      f"bike {bike_pct}%")
        if tty:
            print()

        print("\n=== 0x56 finish ===")
        rs = await ble.send_frame(frame(0x56, b""), wait_for_response=20.0,
                                  stop_cmds=(0x57,))
        ack57 = wait_ack(rs, 0x57, (0x00,))
        print(f"0x57 finish ack: {ack57.payload.hex() if ack57 else 'NOT RECEIVED'}"
              f"  ({[(hex(r.cmd), r.payload.hex()) for r in rs]})")

        # Bike acks with 0x57, then pushes 0x5A [target][percent] while it
        # flashes itself (10..100% in the captured session).
        print("=== 0x5A progress (bike writing its own flash) ===")
        pct = -1
        # Captured session: ALL ten 0x5A frames arrive in a burst right after
        # the 0x57, i.e. INSIDE the 20s 0x56 response window — pull them from
        # the collected responses first, top up from the queue only if 100%
        # has not been seen yet.
        for r in rs:
            if r.cmd == 0x5A and len(r.payload) >= 2:
                pct = r.payload[1]
                print(f"  installing on bike: {pct}%")
        if pct < 100:
            loop = asyncio.get_event_loop()
            deadline = loop.time() + 300.0
            while loop.time() < deadline:
                try:
                    fr = await asyncio.wait_for(ble.notification_queue.get(), timeout=15.0)
                except asyncio.TimeoutError:
                    print("  (no further progress frames)")
                    break
                if fr.cmd == 0x5A and len(fr.payload) >= 2:
                    pct = fr.payload[1]
                    if tty:
                        print(f"\r  installing on bike: {pct}%", end="", flush=True)
                    else:
                        print(f"  installing on bike: {pct}%")
                    if pct >= 100:
                        break
            if tty:
                print()

        print("=== 0x5b end ===")
        rs = await ble.send_frame(frame(0x5B, b""), wait_for_response=5.0)
        print(f"responses: {[(hex(r.cmd), r.payload.hex()) for r in rs]}")
        print("\nDone — the bike powers off after an update (normal behavior, "
              "observed in the captured session). Switch it back on and verify "
              "the version with the firmware sensor / "
              "velotric_ble_test.py query_firmware().")
    finally:
        await ble.disconnect()
    return 0


if __name__ == "__main__":
    raise SystemExit(asyncio.run(main()))
