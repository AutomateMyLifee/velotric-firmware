# SWDP display firmware modding — RE notes (2026-12-28, target: "*W" power stat)

Goal: draw battery-drain watts (e.g. "34W", no prefilled 0s, "*W" style like
the clock) in the bottom-left of the main screen, clock-like font. Stock
version header stays (mod targets V040 and keeps its version strings).

## Toolchain (on this box)

- Ghidra 11.3.2 headless + PyGhidra (bundled wheels, venv ~/tools/pyghidra-venv,
  NOTE: venv has no pip; system /usr/bin/python3 has capstone)
- Image imported as ELF (scripts/build_elf.py wraps raw bin in ELF32 ARM with
  PT_LOAD @ 0x08000000) into ghidra_proj2; post-scripts in ghidra_scripts/
- Decompiles + tables in ghidra_out/

## Confirmed facts

### Memory mapping
- File offset == flash - 0x08000000 for code+strings (verified: coherent Thumb,
  string xrefs e.g. "TDTDP"@file 0x222f5, UI strings 0x113C0+).
- **Data-region shift +0x7EE8**: icon metadata tables referenced as flash
  0x080341ac/0x080350f0/0x08035892 live in the FILE at 0x2C2C4/0x2D208/0x2D9AA.
  Boundary between file 0x222F6 and 0x2C2C4. Unresolved: likely an
  LZ-compressed region the FM expands when flashing ("SWFM-LZ-XXX" strings;
  the display blit path itself LZ-decompresses icon data at runtime).

### Rendering stack
- Screen: 320px wide (fb stride 0x140), y bounds < 0xAA; SPI panel, GRAM
  addressed by cmd + 24-bit addr, pixels streamed via DMA.
- ALL glyphs are ICONS: icon blit `FUN_0801f290(x, y, icon_id<977, op)`;
  op 0=draw, 1..7=erase variants (op 3 = erase box — used to hide leading zeros).
- String font: 12x13 glyphs. digit '0'-'9' = icons 0x82-0x8b, ':'=0x8c,
  '.'=0x8d, '-'=0x122, ' '=0x83 (blank erase). NO letters in the font.
- Draw string: `FUN_0801f3a4(x, y, box_w, str, len, align)` (align 0=left,
  1=center, 2=right); width fn FUN_080105f8; erase region `FUN_0801f248(x,y,w,h,color)`.
- Big-number pattern (FUN_080165b8): 4 fixed digit slots 18px apart at
  x=0xee/0xdc/0xca/0xb8, leading digits erased via op=3 — the "no prefilled
  0s" style. Fonts/units are drawn from the same icon library.
- Unit icons: wide 78x22 labels (0xd7, 0xd9, 0xda="KM/H", 0xdb, 0xdf, 0xb0),
  25x29 (0xd4, 0xd5), 56x19 (0xde), 48x10 (0xd6), tiny 9x11 single-char units
  0x60-0x63 used, **0x64-0x7f unused candidates — "W" glyph likely there**.
- Icon metadata: 977 entries; addr table = SWUI-pack-relative offsets
  (runtime +0x780000 external flash base; RAM flag @0x200028bc[0x1d0] toggles).
  SWUI pack: bin/tempo_r01/SWUI-DT-R01-1-V011.bin.
- Icon bitmaps are **LZ-compressed** in the SWUI pack; blit = decompress
  (FUN_0802a9e0 ctx) + 2-channel DMA to SPI. LZ format = TODO.

### The 12+ "element updater" functions (0x163cc..0x175c8 region)
Pattern: sprintf-like (FUN_080296d4) → strlen (FUN_0800023a) → width
(FUN_080105f8) → if width changed: erase (FUN_0801f248) → draw
(FUN_0801f3a4) → unit icon (FUN_0801f290). Screen rows y=0x3c and y=0x79;
e.g. FUN_08017270 = value + "KM/H" at (0x0b, 0x79), FUN_08017498 = H:MM:SS at
(0xa9, 0x3c), FUN_0801732c = H:MM at (0xa4, 0x79), FUN_08016aa0 = "d.d"
(top-right (0xbd,0x3c) box 0x42).

MYSTERY: none of these have direct callers in Ghidra refs, raw pointer words,
MOVW/MOVT pairs, or base-relative tables (all scans negative). 83/91
icon-caller functions show zero refs yet the display demonstrably draws
numbers — the dispatch is indirect through a mechanism not yet found
(runtime-built table? load from compressed region?). Capstone linear scans
must use resync (scripts/scan_callers.py) — naive md.disasm() HALTS at the
first invalid byte (bug that invalidated early scans).

## Mod design (working)

1. Value: battery drain W = bus voltage × current — the display's data model
   must already hold both (BLE 0x73/01 serves battery_bus_current_ma and
   battery_bus_voltage_mv through this module). Locate the RAM global.
2. Rendering: reuse the element pattern — digits via 0x82+d icons (12x13,
   clock font) + "W" unit icon id (find via SWUI render after LZ RE) at
   bottom-left, leading zeros erased (op 3).
3. Hook: main-screen refresh path (find once dispatch is understood).
4. Patch: append code in flash padding, branch-hook the refresh site.
5. Keep version header stock; recompute CRC8 (flasher does); test with
   --dry-run then zero-risk reflash of current image, then the mod.

## Main screen layout (USER-CONFIRMED from manual photo, 2026-12-28)

- Top bar L→R: battery icon, "100%" text, chain-link (connection) icon,
  headlight icon, auto-brightness icon, cruise icon, USB-power icon,
  clock "12:50" (H:MM, right end).
- Center: big speed circle with huge digits.
- Right column: CLASS2 / ECO (assist mode — NOT "ODO"/riding-data box;
  corrected after misread) / CADENCE.
- Bottom: page dot (center) only; error code bottom-right when active.
  BOTTOM-LEFT CORNER IS EMPTY = the "*W" target spot (user request).

### PROBE-A RESULTS (flashed, reverted to stock — 2026-12-28)

- Upload + flash + boot worked; bike recovered fine on stock reflash.
- The POWER PAGE (rider/bike power combined) rendered mangled + navigation
  froze there; main + other pages stock. Cause: FUN_080165b8 IS the power
  page's right-side (bike power) 4-digit renderer — the "dead" function I
  used as the cave is LIVE, called by the runtime page dispatch (which is
  why no static callers exist).
- FUN_08016720 = mirror twin (digits x=21..75, left side = rider power).
  Both on ONE page, same y=0x61 (97). DO NOT sacrifice either for a cave.
- Probe draws on main page were invisible (main screen repaints bury
  static draws); the power page (static) kept them -> "mangled".
- Navigation freeze = likely event-loop starvation (14 icon blits per
  redraw, each an LZ decompress + DMA).

### PROBE-B (current, zero-overwrite)

scripts/make_probeB.py: ONLY change = BL@0x0801a9d6 (case-0x17 body,
was -> FUN_0801ee08 widget reset) now -> UNMODIFIED FUN_080165b8.
- r0 at that site = event code 0x17 -> draws "23"-ish (leading-zero erase)
  + indicator icon 0x63 at fw x=190..251, y=63..110 on the CURRENT screen.
- Expected effects: marks appear while riding (speed events); power page
  right-side digits flicker between real watts and the probe number
  (harmless); case-0x17 loses its widget-table reset (other events reset).
- Read from result: physical position -> orientation; the indicator icon
  drawn above-right of digits (candidate "W"); digit font look; hook safe.

### Post-probe-B plan

- Cave for final mod: find a clobberable 4-byte literal-pool slot near the
  dispatcher (unreferenced pool padding) for a shadow-pointer literal; then
  repurpose the 12 bytes at 0x801a9d6 (BL ee08 + movs + ldr + strb.w) as
  [ldr r0,[pool]; ldrh/loads; bl 080165b8] to draw LIVE shadow values on
  the main screen (probe-C iterates candidate offsets 0xb80..0xbaa to find
  bike power; verify against app's live Bike Power page, coasting test
  separates bike vs rider power).
- File layout insight: file 0x222F5+ contains sub-image headers "DTDP",
  "HWBE-DT-C01" (BLE), "HWFM-LZ" (FM), "BTLZFM" (bootloader) — the SWDP
  update file is a COMPOSITE. The display flash +0x7EE8 shift = an extra
  region the FM materializes (likely the DTDP sub-image, 0x7EE8 bytes).

## PROGRESS LOG

- 2026-12-28: probe-A flashed -> power page mangled (080165b8 IS live =
  power page renderer); user reflashed stock, all normal. Details above.
- 2026-12-28: probe-B (pure BL redirect, no overwrite) flashed -> NO
  visible change: marks draw mid-screen where the main page repaints
  buries them, and only fire on speed-change events (user likely checked
  stationary). No harm done.
- 2026-12-28: probe-C built (NOT yet flashed): cave found + verified —
  file 0x2E80A-0x2E84A, flash 0x080366F2, 65B alignment gap between the
  calendar tables (0x8036570, fixed 0x60-byte stack copy, bounded) and
  the u16 struct tables; zero references from all 1891 pool slots.
  Corner marks '3' at fw (8,4)(8,150)(250,4)(250,150) on speed events.
  NEXT: user flashes probe-C, rides/spins wheel, photographs main page
  -> orientation + hook validation. Also wants stock power-page photo
  (unit labels 0x63/0x6e + zero-state look).
- 2026-12-28: SIDE QUEST (user): HA button entity to power off the bike
  via BLE. Parked the watts mod here; resumed after side quest.

## Next steps

1. Flash probe-A, map photo -> fw coords (orientation), identify W strip
   + digit font ids.
2. Probe-B: dump controller-shadow bytes (DAT_0801acd0+0xb80..0xbaa —
   case handlers 0x14/0x17/0x19/0x1a/0x1b/0x1c/0x1e/0x1f copy these) as
   decimal via icon digits; identify watts source (battery current ×
   voltage, or direct power field) against live app values.
3. Final mod: hook -> draw watts digits + W icon bottom-left,
   leading zeros erased (op 3), stock version header kept.
   DATA SOURCE MUST BE **BIKE POWER** (motor/battery output = battery
   drain W) — NOT RIDER POWER (pedaling watts). User-confirmed 2026-12-28.
   USER DESIGN DECISIONS (2026-12-28):
   - At zero watts show a literal "0W" (force normal digit path; do NOT
     use the stock zero-state: 0x8e 160x52 placeholder + 0x6e indicator).
   - Font must be SMALLER than the power page's digits — target the
     clock-like look. Main-page clock glyphs measure ~13-17px tall =>
     the 13x16 digit icon sets (0x1e6-0x1ef / 0x1f1-0x1fa) are the
     candidates; confirm set + digit order from probe-B photo.
   - No regen braking on this bike (user-verified) => treat shadow value
     as unsigned; no negative handling.
   In probe-B, disambiguate the two candidate shadow fields by comparing
   against the app's live Bike Power page while pedaling vs coasting.
4. RE the LZ decompressor (FUN_0802a9e0) only if needed for offline
   SWUI rendering; the empirical route likely avoids it entirely.
