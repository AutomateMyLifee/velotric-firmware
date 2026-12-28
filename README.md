# Velotric Firmware

Firmware research and display modding for Velotric D2-generation e-bikes
(currently the Tempo / R01). Reverse-engineered from the Android app
disassembly and validated byte-for-byte against a real captured OTA session.

## Liability disclaimer

**This project is provided "AS IS", without warranty of any kind, express or
implied. Flashing firmware — stock or modified — can brick your bike's
components, void your warranty, and may make your bike non-compliant with
local e-bike class laws and regulations. The author is NOT responsible for
any damage, injury, data loss, legal consequences, or anything else that
results from using the tools, binaries, or documentation in this repository.
You flash at your own risk — you are the only one responsible for what you
flash and how you ride afterwards.**

## What's here

- `bin/` — stock firmware binaries per component and model (plus the display
  modding probes), with `bin/manifest.json` listing SHA-256 checksums and the
  download paths (public S3 bucket, no auth)
- `scripts/velotric_fw_update.py` — BLE OTA flasher for D2-generation bikes
- `scripts/velotric_fw_patch.py` — same-length string patcher for display UI text
- `ble_frames_ota.md` — the documentation: OTA protocol, firmware formats,
  download sources, model map, validation, feasibility analysis
- `display_modding.md` — display firmware RE notes and probe progress

Never cross-flash between components or models — `ble_frames_ota.md` has the
target-id map and the do-not-cross-flash warnings.

## Related

- [ha-velotric](https://github.com/AutomateMyLifee/ha-velotric) — the Home
  Assistant integration for the same bike

## License

GPL-3.0.
