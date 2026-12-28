# Velotric Firmware

Firmware research and display modding for Velotric D2-generation e-bikes
(currently the Tempo / R01). Reverse-engineered from the Android app
disassembly and validated byte-for-byte against a real captured OTA session.

**Flashing firmware can brick your bike's components. No warranty, use at
your own risk — you are the only one responsible for what you flash.**

## What's here

- `scripts/velotric_fw_update.py` — BLE OTA flasher for D2-generation bikes
- `scripts/velotric_fw_patch.py` — same-length string patcher for display UI text
- `ble_frames_ota.md` — the documentation: OTA protocol, firmware formats,
  download sources, model map, validation, feasibility analysis

Stock firmware binaries are **not included** — they're Velotric property.
They download from a public S3 bucket with no auth; `ble_frames_ota.md` has
the paths, the per-model folder layout, and the do-not-cross-flash warnings.

## Related

- [ha-velotric](https://github.com/AutomateMyLifee/ha-velotric) — the Home
  Assistant integration for the same bike

## License

GPL-3.0. Firmware binaries themselves are Velotric property and are
deliberately not committed.
