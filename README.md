# Velotric Firmware

Firmware research, tooling, and (experimental) display modding for Velotric
D2-generation e-bikes (Tempo / R01). Reverse-engineered from the Android app
disassembly and validated byte-for-byte against a real captured OTA session.

**Everything here can brick your bike's components. You are the only one
responsible for what you flash. No warranty, use at your own risk.**

## Layout

- `bin/` — downloaded stock firmware (**gitignored**). Organized per model:
  - `bin/tempo_r01/` — Tempo (R01): display SWDP V027/V037/V040, UI resource
    pack SWUI V011, controller SWMC V009–V013, BMS SWBL V006
  - `bin/t01_thunder1/` — Thunder 1 (T01) era files; **do not flash on a Tempo**
  - `bin/manifest.json` — sizes + sha256, with the model-code map
- `scripts/` — the tools (self-contained; `velotric_ble_test.py` is vendored
  from the [ha-velotric](https://github.com/AutomateMyLifee/ha-velotric) repo)
  - `velotric_fw_update.py` — BLE OTA flasher (see protocol below)
  - `velotric_fw_patch.py` — same-length string patcher for display UI text
  - `velotric_ble_test.py` — auth/BLE test library
- `ble_frames_ota.md` — full research notes: download sources, container
  formats, protocol, checksum math, feasibility analysis

## The OTA protocol (D2 generation)

Frame: `CA 85 <cmd> <seq=len> <payload> <chk> 0C`,
`chk = 0xB0 ^ cmd ^ seq ^ (all payload bytes)`.

| Step | Frame | Payload |
|---|---|---|
| start | `0x52` | `[target_id][CRC-8 poly 0x07 of file][size u32-BE]` → ack `0x53` |
| data | `0x54` | `[chunk# u16-BE, 1-based][236 file bytes]` → ack `0x55 00 00` |
| finish | `0x56` / `0x5b` | empty; bike reboots |

Target ids: 1=DP Display, 2=MC Motor Controller, 3=BL BMS, 6=BE Bluetooth,
7=UI UI Display, 8=FM Firmware Manager (4=PB, 5=LK unknown).

No cryptographic signature exists anywhere in the app's update path —
integrity is the CRC-8 we send plus per-chunk acks. The flasher reproduces the
captured stock session byte-identically (435/435 chunks + start/finish).

## Suggested order of experiments

1. Re-flash stock image of what is currently running (zero-delta rehearsal).
2. Patched image with one same-length UI string change.
3. Real update to a newer stock version.

## Re-downloading stock firmware

Public S3 bucket, no auth:
`https://velotric-oms.s3.amazonaws.com/?list-type=2&prefix=prod/firmware/`
(older T01-era set under `vehicle/firmware/`). See `ble_frames_ota.md`.

## License

GPL-3.0 (matching ha-velotric). The firmware binaries themselves are Velotric
property and are deliberately not committed.
