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

Probe-A (built, not yet flashed) resolves orientation + W-strip + hook:
scripts/make_probeA.py — hook BL@0x0801a9d6 (case-0x17 speed event,
FUN_0801a89c dispatcher) -> cave overwriting FUN_080165b8 (0x80165b8,
186/232 bytes, capstone-verified); draws 14 candidate icons at known fw
coords, then calls original FUN_0801ee08. Flash with
scripts/velotric_fw_update.py --file bin/tempo_r01/SWDP-DT-R01-1-V040-probeA.bin
then photograph main screen with wheel spun (speed events fire the hook).

## Next steps

1. Flash probe-A, map photo -> fw coords (orientation), identify W strip
   + digit font ids.
2. Probe-B: dump controller-shadow bytes (DAT_0801acd0+0xb80..0xbaa —
   case handlers 0x14/0x17/0x19/0x1a/0x1b/0x1c/0x1e/0x1f copy these) as
   decimal via icon digits; identify watts source (battery current ×
   voltage, or direct power field) against live app values.
3. Final mod: hook -> draw watts digits + W strip bottom-left,
   leading zeros erased (op 3), stock version header kept.
   DATA SOURCE MUST BE **BIKE POWER** (motor/battery output = battery
   drain W) — NOT RIDER POWER (pedaling watts). User-confirmed 2026-12-28.
   In probe-B, disambiguate the two candidate shadow fields by comparing
   against the app's live Bike Power page while pedaling vs coasting.
4. RE the LZ decompressor (FUN_0802a9e0) only if needed for offline
   SWUI rendering; the empirical route likely avoids it entirely.
