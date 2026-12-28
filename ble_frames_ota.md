# Velotric BLE OTA / Firmware Update — Research Notes (2026-12-27)

Sources: decompiled Android app (`captures/blutter_out/asm/`), live API probing,
S3 bucket listing. Firmware archive: `firmware/bin/` (25 binaries + `manifest.json` with sha256).

## 1. Firmware distribution

API base: `http://app.velotricbike.com:7002` (plain HTTP). Endpoints (all require
`Authorization: Bearer <token>`; live but 401 without it):

- `GET /v1/api/firmwares/latest` (params include `bindId`)
- `GET /v1/api/firmwares/links/latest?sn=<SN>` — download links
- `GET /v1/api/firmwares/upgrades` / `POST /v1/api/firmwares/upgrades` (params: `matchMqttServer`, `vcuBeV019`)
- `GET /v1/api/firmwares/firmwareUpdateHistory`
- `POST /v1/api/firmwares/pushUpgradeInfo`

Version metadata model (`latest_firmware_version_response_data.dart`): fields
`version`, `upgradeWay`, `containsBms`, `descEn/Es/Fr`, `id`, `remarks`.
`upgradeWay` + `containsBms` confirm the app itself expects per-component
variants and packages that bundle a BMS image.

**The binaries are on a public S3 bucket** (no auth): `velotric-oms.s3.amazonaws.com/vehicle/firmware/`.
Listable via `?list-type=2&prefix=vehicle/firmware/`. 25 .bin files (~5.9 MB
total), all dated 2023-06-14. Prefixes:

| Prefix | Component (guess) | Note |
|---|---|---|
| `SWT01-1-V*` | Display/UI **package** (container) | V00001 … V80000, 96 KB–594 KB |
| `SWMC-SZ-T01-1-V*` | Motor Controller (SZ = Shenzhen vendor) | 86,100 B, V048–V053 |
| `SWVC-BJ-T01-0-V*` / `VCU_FW_*` | VCU (BJ = Beijing vendor) | 267,520 B, V053/V056 |
| `SWBL-FM-T01-0-V*` | BMS ("Battery Logic", FM vendor?) | 96 KB, V020/V043 |
| `SWFG-WK-T01-0-V*` | "FG" — likely Firmware Manager/Gateway (WK vendor) | 57 KB, V043, "BOOT-V030" |

## 2. Container format ("BSJ FPK")

`SWT01-1-V*.bin` files are multi-part packages: header magic
`1D 42 53 4A` (`\x1D BSJ`) + `46 50 4B` ("FPK"), then package version string
(`SWT01-1-V80000`), then a sub-image table and embedded per-component images,
each starting with its own ASCII product header (e.g. `SWVC-BJ-T01-0-V056`).
The display/VBM redistributes sub-images over the internal bus (matches
`containsBms`). Padding `0xFF` at the tail; no signature trailer observed.
Inside the VCU sub-image there is a nested `BSJFPK` container (with `SWBL-TK`,
`SWMC`, `SWDP` entries) — chained/compound update path.
Interesting: display binaries contain strings like `cent_parse_url` —
evidence of an embedded JS engine in the display firmware.

Single-component files (SWMC/SWVC/SWBL/SWFG): ASCII name (e.g.
`SWMC-SZ-T01-1-V048`), second ASCII header (`HWMC-SZ-T01-1-V010BTSZMC000100`),
then payload; entropy ~6.9.

## 3. D2 BLE update protocol (our Tempo's generation)

From `bycicle_ble/d2/d2_ble.dart` + `d2_ble_controller.dart` +
`modules/d2/firmware_update/firmware_update_controller.dart`:

- `sendRequestUpdateFirmware` — CMD **0x52** → reply **0x53**
  (payload = file-size bytes + CRC8 of the whole file; reply carries status:
  OK / "update in progress" / "not enough storage" / busy)
- data chunks — CMD **0x54** (via `D2BleController.wirteData` → `sendCommandWord`), per-chunk ack
- finish — CMD **0x56** (`sendDataWrite`/`sendDataWriteFinish`), then bike
  says "please restart the display"
- Chunking: MTU 244, **package size 236** (`Uint8ListExtension.chunked(236)`);
  progress reported as 包编号/总包数 (package number / total packages)
- Integrity: **CRC-8 over the entire file** (`Crc8().convert(...)` from the
  `crclib` package, sent in the 0x52 request), per-frame checksum as usual,
  and per-chunk/bike-side CRC ("固件包 CRC 校验失败" = package CRC check failed)
- **No cryptographic signature verification found anywhere in the app's
  update path** (only email-verification endpoints match "verify"). Integrity
  appears to be CRC-only. The bike could still enforce more internally —
  unverified.

Older generation (P1/"mine" module, IoT-module bikes): version-check only in
the app; actual flashing is delegated to `AppUserModel.setFirmWareUpdate` /
native side — different mechanism, not BLE framing. Our Tempo uses the D2 path.

## 4. Feasibility

**Modifying binaries:** no signature in app code → plausibly possible if all
CRC fields (file CRC8 in the 0x52 request, any container-internal CRCs) are
fixed up. Untested end-to-end; the bike is the final arbiter.

**HA integration sending firmware:** mechanically possible — it's the same
CA85 framing we already speak. Biggest package = 594 KB ≈ 2,517 chunks of
236 B; with per-chunk acks over an ESPHome proxy expect several minutes.
Needs MTU ≥ 247. Risks: brick, app race (only one BLE connection), the bike
must be idle ("please stop recording rides"). Recommended path: standalone
laptop script (`bleak`, direct connection) first, integration service later.

*Binaries + sha256 manifest: `bin/manifest.json`*


---

# R01 (our bike) firmware + display analysis — 2026-12-28 follow-up

## Real R01 firmware location (newer than the T01-era `vehicle/firmware/`)

`prod/firmware/<date>/` in the same public bucket. Confirmed R01 set:

| File | Size | Notes |
|---|---|---|
| `SWDP-DT-R01-1-V040.bin` | 252,388 | **Display head unit**, newest (2026-11-27) |
| `SWUI-DT-R01-1-V011.bin` | 3,441,212 | **UI resource pack** (bitmaps/glyphs) |
| `SWMC-LC-R01-1-V013_20260730.bin` | 102,460 | Motor controller — **byte-exact the file the app pushed in our captured OTA** (CRC8 match) |
| `SWBL-FM-R01-0-V006-UP.bin` | 120,640 | BMS |
| + SWDP V027/V037, SWMC V009/V011/V012 | | older |

Bike component names from `0x51`: SWDP (Display), SWMC (Controller), SWBL (Battery),
SWBE (Bluetooth), SWUI (UI Display), SWFM (Firmware Manager).

## SWDP = raw ARM Cortex-M image → Ghidra-decompilable

- 60-byte ASCII header (`SWDP-DT-R01-1-V040,HWDP-DT-R01-1-V003,BTDTDP0M01V03V003…`),
  then vector table at file offset 60: SP=0x2000E938, reset=0x08008149 (Thumb).
  Load at flash base 0x08000000 (header at base, vectab at +0x3C).
- **Complete UI string table in plaintext ASCII** (≈0x113C0–0x16C00 & 0x3D000+):
  "Est. Updating Time", "Est. ChargingTime", "ADVANCED SETTINGS", "SCREEN BRIGHTNESS",
  "CLEAR TRIP DATA", "CRUISE CONTROL", "RIDE TUNING", "SENSORSWAP", "NFC CARD",
  "CONNECT TO APP", "VERSION INFO", "REAR LIGHT MODE", "HEART RATE CONNECT",
  "Display Mismatch / Display not recognized", help texts, `TTM:` BLE-module AT cmds,
  `SWFM-LZ-XXX-0-V%03d` firmware-manager string, build stamps 202509221521/202510131441.
- Editing text = same-length in-place byte patch (strings referenced by address).
- Header bytes 53–59: V027/V037 `00 00 00 03 xx xx 00`, V040 `00 5A 00 03 D9 C8 00`
  — function unknown (u24-BE near file size; V040 has extra 0x5A flag). If the
  bootloader verifies this field it must be understood before flashing patched files.

## SWUI = graphics resource pack

3.4 MB: 53-byte ASCII header + ~45 data regions (20 KB–900 KB) separated by 0xFF gaps;
repeating ~21–22 KB blocks look like glyph/font pages, 900 KB tail block like a bitmap
bank. No PNG/JPEG/BMP containers; likely raw indexed bitmaps. Editing graphics = needs
format RE; editing text doesn't touch this file.

## OTA frame format — CONFIRMED empirically from our own HCI capture

- Start: `CA 85 52 06 02 57 00 01 90 3C 1C 0C` — payload `[target_id=02(SWMC?)] [CRC8] [u32-BE size]`
  - **CRC8 = CRC-8 poly 0x07 (init 0, no reflect) over the whole file** — verified:
    computed 0x57 over the S3 `SWMC-LC-R01-1-V013` file = byte in captured frame.
- Data: `CA 85 54 <len> <file bytes>` — seq byte = payload length (238 B in capture,
  app code says 236); **first chunk = the file's own ASCII header**, then raw bytes.
  Bike acks each chunk with `0x55 00 00`.
- End/progress: `0x56`, `0x5b`; bike reboots.
- 435 chunks observed for the 102,460-byte controller file.
- Sender controls CRC8 + target version string + size → **no server-side or
  app-side signing at any point**. Unknown: receiver-side header checksum /
  monotonic version enforcement.

## Feasibility verdict

- **Text edits: feasible** once the update script exists; only sender-side CRC8 must
  be recomputed. Test path: patch one benign string (e.g. "ADVANCED SETTINGS" → same
  length), push, observe.
- **Display flash risk**: bootloader presumably separate (SWFG file carries BOOT in
  its name for the T01 family), so a failed app-image flash likely falls back to the
  bootloader's recovery/OTA — but unverified.
- `SWMC-LC-R01-1-V013` S3 file + capture = ground-truth reference pair for building
  and testing the update script offline.


## Target IDs (from app const map, blutter `pp+0x18210`) — 2026-12-28

`Map<int, String>(8)`: **1=DP** (Display), **2=MC** (Motor Controller),
**3=BL** (BMS), 4=PB, 5=LK (unknown — lock?), **6=BE** (Bluetooth),
**7=UI** (UI Display), **8=FM** (Firmware Manager).
Empirically confirmed: our captured 0x52 used id 2 = MC for the controller
update. The 0x51 version-string parser uses the same map to name components.

## Tools (`scripts/`, self-contained)

- `scripts/velotric_fw_update.py` — full BLE OTA flasher: auth → `0x52 [id][CRC8][size BE32]`
  → wait 0x53 → `0x54 [chunk# BE16][236 B]` × N (wait 0x55 per chunk, 3 retries)
  → `0x56` → `0x5b`. Auto-derives target id from the file's `SWxx` header.
  `--dry-run` prints frames without BLE.
- `scripts/velotric_fw_patch.py` — same-length ASCII string patcher for the SWDP UI
  text (zero-pads shorter replacements, never touches the 60-byte image header),
  reports new CRC8.

**Validation against ground truth (offline):** regenerating the entire captured
session from the S3 `SWMC-LC-R01-1-V013` file yields byte-identical frames —
0x52 start, 434/434 full 0x54 chunks, 1/1 partial last chunk, 0x56 and 0x5b.
Checksum formula `0xB0 ^ cmd ^ seq ^ payload…` verified on every frame type.


## Model-code mapping + folder layout (2026-12-28)

File naming: `SW<component>-<vendor>-<MODEL>-<ver>`. The app contains no
marketing names (they come from the cloud API); codes identified from app
constants (bike_setting R01/C01 branches, `isThunderOne`/`ThunderOneBle`,
Discover refs in bledata.proto) plus our own bike:

| Code | Model | Confidence |
|---|---|---|
| **R01** | **Tempo** — our bike | confirmed: BLE advertises "Vel R01", 0x51 reports SWDP-DT-R01-* |
| T01 | Thunder 1 | very likely (app: ThunderOneBle, onTapThunder1; 2023 file era) |
| D02 | Discover 2 | likely (referenced in SWDP V040 strings + app connect guide) |
| C01 | unknown D2-gen model | app bike-setting branches |

`bin/tempo_r01/` — 9 files, **the only ones for our bike**:
SWDP display V027/V037/V040, SWUI resource pack V011, SWMC controller
V009–V013, SWBL BMS V006.
`bin/t01_thunder1/` — 26 files (old generation: standalone SW*-T01-*
images + SWT01-1-V* packages + VCU_FW_V053). **Do not flash these.**
`bin/manifest.json` — per-file sha256 with model grouping.


## Suggested order of experiments (agreed with the bike's owner)

1. Re-flash the stock image of what is currently running (zero-delta rehearsal —
   e.g. `bin/tempo_r01/SWDP-DT-R01-1-V037.bin`, the current display version).
2. Patched image with one same-length UI string change.
3. Real update to a newer stock version (V040 adds Apple Watch support).

Each step gates the next; stop and investigate if the bike refuses (0x53/0x55).


## First-flash runbook (laptop, BlueZ, bike ON, charger OFF, Android app closed)

```bash
cd velotric-firmware/scripts

# 1) dry-run: prints target id / CRC8 / first+last frames, no BLE
python3 velotric_fw_update.py --file ../bin/tempo_r01/SWDP-DT-R01-1-V040.bin --dry-run
#    expect: target id 1 = DP, crc8 0xE4, 1070 chunks

# 2) live rehearsal — re-flash the exact image the display already runs.
#    Script asks to retype the filename before writing anything.
python3 velotric_fw_update.py --mac 4C:E1:75:82:D9:DC \
    --file ../bin/tempo_r01/SWDP-DT-R01-1-V040.bin
#    (or --qr 'SERIAL##MAC##KEY'; auth is codebook-based, no key needed)

# 3) the bike POWERS OFF at the end (normal). Switch it back on and
#    verify versions read back V040 (HA firmware sensors, or
#    velotric_ble_test.py query_firmware)
```

Notes: chunk frames are 244 B — BlueZ negotiates MTU ≥ 247 by default; if the
bike stalls on chunk 1, check `hciconfig` MTU before suspecting the protocol.
Each chunk is acked (`0x55 00 00`) with 3 retries; a failed abort mid-transfer
leaves the running image intact (the bike only swaps after the final CRC
window — same behavior as the app's interrupted-update handling, and the
`0x53` "update in progress" state exists for resume-style re-entry).


## V037 → V040 display diff (Apple Watch heart rate feature)

V040 is a full rebuild (only ~32% of 16-byte blocks identical; code reordered),
plus two new blobs: ~2 KB at 0x2F020–0x2F830 and ~1.3 KB at 0x3D350–0x3D9F0
(the latter adjacent to the BLE-module command strings). New strings:
`Applewatch`, `TTM:PID-`; removed: `TTM:CONNECT_UUID=<mac literal>`,
`TTM:PID-9` (the TTM AT-command set changed with the feature).

**How the feature works (app disassembly):** iOS `heart_rate_broadcaster.dart`
native channel receives Apple Watch HR → `D2BleController.syncHeartRateToVehicle()`
→ `D2Ble.sendCommandWord(cmd=0x90, <heart rate bytes>)` — i.e. the phone pushes
HR to the display as a regular CA85 frame, cmd **0x90** (expect reply 0x91).
V037 predates this; only V040+ displays will accept it.

**HA integration opportunity:** cmd 0x90 means any HR source HA knows about
(BLE strap, watch proxy, etc.) can be pushed to the bike display — no Apple
Watch required. Confirm payload layout from a live app capture before wiring
it in (one byte? scaled?), and note the 0x76 riding stream also has an HR field
that should reflect it.


## Captured display OTA (V037 → V040) — FULL validation, 2026-12-28

Capture: `captures/btsnoop_hci_update-display-v037-to-v040.log` (app-initiated).
**Our flasher reproduces the entire session byte-identically**: 0x52 start
(`[01][E4][00 03 D9 E4]`), 1070/1070 chunks, 0x56, 0x5b. Zero mismatches.

Complete flow with directions (phone→bike | bike→phone):

| Frame | Dir | Payload | Notes |
|---|---|---|---|
| `0x5C 00` ×4 | phone→bike | `[00]` | hardware-version query |
| `0x5D` ×4 | bike→phone | `[id][HW…][id][HW…]` | **HW versions**, not update state: `[1]HWDP-DT-R01-1-V006 [2]HWMC-LC-R01-0-V001 [3]HWBL-FM-R01-0-V002 [6]HWBE-DT-C01-0-V001 [8]HWFM-LZ-XXX-0-V001` — ids match the target-id map; no id 4/5/7 |
| `0x52` | phone | `[01][CRC8 0xE4][size BE32]` | display, target id 1 |
| `0x53` | bike | `[01][00]` | OK |
| `0x54`/`0x55` ×1070 | both | chunk/ack | 236 B + 2 B index |
| `0x56` | phone | empty | finish |
| **`0x57`** | bike | `[00]` | finish ACK (bike now writes its own flash) |
| **`0x5A`** ×10 | bike→phone | `[01][10,20,…,100]` | self-flash progress pushes |
| `0x5B` | phone | empty | end |
| — | | | **bike powers off** (confirmed by owner) — power back on to verify |

Post-update `0x51`: **SWDP V040** running (with SWMC V013, SWBL V006,
SWBE V010, SWUI V011, SWFM V173 — the firmware-manager build counter bumped).
The flasher now implements the full sequence incl. 0x5C info, 0x57 wait and
live 0x5A progress, and prints the expected power-off.

Implication for experiments: the bike is now on V040, so the zero-delta
rehearsal and first patch test target **V040**.


## Zero-delta rehearsal FAILED — update error 0x04 (2026-12-28)

Attempt log: `captures/update-attempt-log_1-failed.log`. Re-flashing V040 onto a
display already running V040: 0x52/0x53 accepted ([01][00] OK, plus 0xA2
[01 00 00] like the app session), chunks 1–18 acked `0x55 [01][00]` — but the
bike broadcast `0x7C [01][04]` right after 0x53, BEFORE chunk 1, and the
display showed "update failed 0X04". No chunks were lost; the bike kept
running V040 fine after power cycle.

Decoded:
- App error table (firmware_update_controller.dart) for transfer results:
  **4 = "固件包文件错误" = "Firmware file error, try again!"**, 2 = retries
  exceeded, 6 = data transmission failed, -2 = BLE disconnected.
- 0x7C (bike heartbeat) carries the update status byte when non-empty;
  `[04]` = file-error state. The successful app session shows NO non-empty
  0x7C during OTA. App chunk acks are `0x55 [00][percent]` (progress counter);
  in our failed run they were `0x55 [01][00]` — different first byte, progress
  stuck at 0, i.e. the bike never started storing the image.
- Timing (failure decided before chunk 1) + "file error" semantics + identical
  frames to the successful app session ⇒ hypothesis: the update engine
  compares the announced file (CRC8/size in 0x52, or version from chunk 1)
  against the running image and refuses a same-image re-flash. The app never
  does this (only pushes newer versions), so the capture couldn't show the
  gate.

Diagnostic (safe, no chunks sent): `scripts/velotric_ota_probe.py` sends only
the 0x52 start for (A) the running V040 image and (B) the V037 file, watches
the 0x7C broadcasts for ~12 s, then disconnects. Bike cancels update mode on
disconnect; nothing is written. Expect "update failed" screen until the next
power cycle — harmless.


## RESOLVED: the 0x04 gate is a missing PRELUDE, not a same-image check

Probe log 2 (two runs) settled it:
- V037 (different file), NO prelude -> 0x53 OK then `0x7C [04]` again.
- V040 (same image), WITH the app prelude replayed -> 0x53 OK, **no [04]
  broadcasts**, bike entered update mode and waited for chunks (display showed
  the update screen; failure only appeared after the script disconnected —
  the bike timed out waiting for data, ~8-10 s after 0x52 it drops the link).

So the update engine must be ARMED by the app's prelude before the 0x52:
`0x72 x4 -> 0x50 -> 0x70 -> 0x80 -> 0x5C -> 0xA4/0xA7 x2 -> 0x7D`
(exact frames in `velotric_fw_update.py::APP_PRELUDE`). Without it the bike
reports "firmware file error" (0x04) and never stores chunks. There is no
same-image or version gate observed.

Other facts from the probes:
- The failure state PERSISTS across BLE disconnect — power-cycle the bike
  between attempts or the next session inherits [04].
- Auth can intermittently fail after a failed update session (0x11 payload 01)
  — also cleared by power-cycling.
- 0xA4 is echoed by the bike as 0xA6 + 0xA5 (settings/mode sync family).
- The bike drops the link ~8-10 s after a 0x52 that receives no chunks.

The flasher now sends the prelude (prints running versions from 0x51 / HW
versions from 0x5D as a pre-flight sanity line). Probe result printing fixed:
errored phases now report INCONCLUSIVE instead of a false "GATE OPEN".


## RESOLVED (2): the REAL storage gate — the 0xA2 → 0xA3 handshake

The prelude alone was NOT enough: with the full prelude replayed, the bike
still acked chunk 1 with `0x55 [01][00]` (not storing) —
`captures/update-attempt-log_2-failed.log`. Diffing the captured session
record-by-record at the 0x53/chunk-1 boundary found the missing step:

    record 4515: bike → phone  0x53 [01][00]  (OK)
    record 4515: bike → phone  0xA2 [01][00][00]   <- handshake offer
    record 4516: phone → bike  0xA3 [01][00][00]    <- phone echoes it  *** WE NEVER SENT THIS ***
    record 4518: phone → bike  0x54 chunk 1
    record 4520: bike → phone  0x55 [00][00]  (stored!)

The bike will not store a single chunk until its 0xA2 is echoed back as 0xA3
(same payload). Until then it acks every chunk with `0x55 [01][00]`, shows the
update screen at 0%, and eventually fails with 0x04 — which retroactively
explains ALL three failed attempts (no-prelude, no-A3; prelude, no-A3) and the
"bike waiting for frames" observation in probe log 2. Whether the prelude is
strictly required in addition to the 0xA3 handshake is untested; the flasher
sends both to mirror the app exactly.

The flasher now: 0x53 OK → finds 0xA2 in the ack window → replies 0xA3 →
then sends chunks (and aborts cleanly if no 0xA2 appears). The
type-the-filename confirmation prompt was removed on request.


## Full re-validation before attempt 3 (2026-12-28)

Replayed the entire captured session against the current flasher:
prelude 13/13, 0x52, 0xA3 echo (from the bike's 0xA2 payload),
1070/1070 chunks, 0x56, 0x5b — all byte-exact; reverse check found zero
capture frames we don't send. Mid-transfer the phone sends nothing but
chunks and the bike nothing but `0x55` acks — no hidden keepalives.
Timing detail this surfaced: ALL ten 0x5A install-progress frames arrive in a
burst right after 0x57 (records 7758–7769, app sends 0x5b 13 records after
its 0x56) — i.e. inside the 0x56 response window, so the flasher now reads
them from the collected responses instead of waiting on the notification
queue. The 0x5A "progress" burst is a completion report, not a live install
bar (the FM writes the image during chunk transfer).


## Attempt 3 hang: write-with-response (2026-12-28)

After the 0xA3 handshake the script hung at the chunk writes: the bike showed
"updating", script idle. Capture analysis of the ATT layer: EVERY phone write
in the app session — auth, prelude, 0x52, 0xA3, chunks, 0x56, 0x5b — is an
ATT **Write Command (opcode 0x52, no response)**; the bike sends zero ATT
Write-Responses anywhere in the session. Our lib used bleak
`write_gatt_char(..., response=True)` (Write Request). The bike answers those
in normal/pre-update mode, but once 0xA3 arms update mode it stops answering
ATT Write Requests and the write blocks forever. Fixed: `response=False`
everywhere (matches the app), plus `stop_cmds` early-exit in send_frame so
each frame returns as soon as its expected reply lands (0xA2 for the 0x52,
0x55 per chunk, 0x57 for the 0x56) instead of always burning the full wait
window.


## Attempt 3: parser bug at 12% — chunk-ack progress byte = 0x0C (2026-12-28)

Attempt 3 (with prelude + 0xA3 handshake + Write Commands) transferred chunks
1-128 perfectly (`0x55 [00][progress]` climbing 0->11%, bike % in lockstep),
then broke at exactly chunk 129. Cause: VelotricFrame.parse() scanned for the
first 0x0C byte to terminate frames, but 0x0C is ALSO a legal payload value —
the chunk-ack progress byte hit 12% (0x0C) for the first time at chunk ~128,
so the valid ack `ca855502000ceb0c` was mangled into an empty-payload frame;
the flasher saw "no ack", retried chunk 129 3x (each ack mangled the same
way), aborted, and the bike timed out into "update failed". The bike was
fine throughout — duplicates of chunk 129 were re-acked with the same
progress, i.e. duplicate chunks are idempotent.

Fix: parse is now LENGTH-BASED (seq byte IS the payload length; frame spans
seq+6 bytes; resync to next CA85 on malformed data). Unit-tested against the
exact failing ack, concatenated frames, 0x5A install progress, battery
payloads, and garbage-resync cases.

NOTE: the HA integration's custom_components/velotric/ble_client.py has its
own frame parser that may share this 0x0C-in-payload flaw — check before next
HA release.


## Attempt 4: SUCCESS — full validated transfer sequence (2026-12-28)

`captures/update-attempt-log_4-success.log`: 1070/1070 chunks, bike progress
0->100% in lockstep (0x55 [00][pct] every 10 chunks), 0x56 -> 0x57 [00] ack,
ten 0x5A install frames (bike writing its own flash, 10->100%), 0x5b end,
bike powered off and rebooted normally on V040 (zero-delta re-flash of the
display module). The complete, working sequence: connect -> auth -> update-
mode prelude (queries as the app sends them) -> 0x52 [04|00|03|crc|target]
-> 0x53/0xA2 acks -> 0xA3 [00] handshake -> 0x54 chunks (Write Commands,
244 B data, ack 0x55 [status][progress]) -> 0x56 -> 0x57 -> 0x5A burst ->
0x5b -> power-off. All writes as ATT Write Commands (response=False).


---

# FINAL PROTOCOL REFERENCE — validated end-to-end 2026-12-28 (attempt 4)

Everything above is the discovery narrative; THIS section is the distilled
spec. Source of truth: the app capture + our successful attempt-4 log.

## Transport (ATT layer)

- **ALL phone→bike writes are ATT Write Commands (bleak `response=False`)**
  — the app never uses Write Requests, and the bike sends zero ATT
  Write-Responses in any mode. It tolerates Write Requests in normal mode
  but stops answering them once 0xA3 arms update mode → write blocks
  forever. Always `response=False`.
- Chunk frames are 244 B on air → requires MTU ≥ 247 (BlueZ negotiates by
  default; ESPHome proxies handle it).
- Notifications may contain multiple concatenated frames.

## Frame format (CA85 protocol)

- `CA 85 <cmd> <seq> <payload> <chk> 0C` where **seq IS the payload length**,
  `chk = 0xB0 ^ cmd ^ seq ^ payload[0] ^ … ^ payload[n-1]`, frame spans
  `seq+6` bytes.
- **Parse by LENGTH, never by scanning for the 0x0C terminator** — 0x0C is a
  legal payload byte (it killed attempt 3 when the chunk-ack progress hit
  12% = 0x0C). Resync to the next `CA 85` on malformed data.

## Complete validated OTA sequence

```
connect → subscribe notify (0x39F6)
auth:      0x10 challenge → 0x11 ack (payload 00 = ok) → config frames
prelude:   the app's query burst (velotric_fw_update.py::APP_PRELUDE,
           13 frames: 0x72 x4 → 0x50 → 0x70 → 0x80 → 0x5C → 0xA4/0xA7 x2
           → 0x7D) — arms the update engine; without it → 0x7C [04]
0x52 start:  payload [target_id][CRC8 poly-0x07 of whole file][size BE32]
0x53 ack:    [01][00] = OK; then bike sends 0xA2 [01][00][00] handshake offer
0xA3 echo:   phone echoes the 0xA2 payload back   ← THE storage gate;
             without it chunks ack [01][00] "not storing" and fail 0x04
0x54 chunks: payload [index BE16][file bytes, 236 data], first chunk =
             the file's ASCII header; ack 0x55 [status][progress%]
             status 00 = stored (progress counts up in lockstep),
             status 01 = not storing (handshake missing); duplicates are
             idempotent (re-acked with the same progress)
0x56 finish: bike acks 0x57 [status] (00 = ok), then bursts ten 0x5A
             [01][10,20,…,100] install-progress frames (FM already wrote
             the image during transfer; this is the completion report)
0x5b end:    → bike POWERS OFF (normal). Power back on to verify via 0x51.
```

## Ack/status semantics

| Frame | Meaning |
|---|---|
| `0x55 [00][pct]` | chunk stored, bike progress = pct% |
| `0x55 [01][00]` | chunk NOT stored — 0xA3 handshake missing |
| `0x53 [01][00]` | start accepted |
| `0x7C [04]` | "firmware file error" — prelude missing (not a file/version gate; no same-image check exists) |
| `0x7C [xx]` (non-empty) | bike heartbeat carries update status; EMPTY during a healthy OTA |
| `0x57 [00]` | finish OK; bike writes its own flash |

App error table: 4 = file error, 2 = retries exceeded, 6 = transmission
failed, -2 = BLE disconnected.

## Behavioral facts (learned the hard way)

- The bike drops the link ~8–10 s after a 0x52 that receives no chunks.
- The failed-update state PERSISTS across BLE disconnect — **power-cycle
  the bike between attempts** or the next session inherits the error and
  auth may fail (0x11 payload 01).
- Update mode tolerates duplicate chunks; 3 retries per chunk is safe.
- A mid-transfer abort leaves the running image intact (swap happens only
  at the finish window).
- 0x52 payload target ids: 1=DP 2=MC 3=BL 6=BE 7=UI 8=FM (never
  cross-flash; 0x51 component names use the same map).
- 0x90/0x91 = heart-rate push to display (V040+ Apple Watch feature) —
  future HA opportunity.

## Porting notes for other CA85 clients (e.g. the HA integration)

1. Length-based frame parser (0x0C-in-payload hazard) — mandatory.
2. `response=False` writes — matches the app; also removes per-write RTT.
3. Handle auth 0x11 payload 01 as retry-after-power-cycle, not a hard fail.
4. 0x5C/0x5D HW-version query exists if HW-revision sensors are wanted.
