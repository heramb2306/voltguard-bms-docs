# CAN 2.0B Protocol Reference

- **Baud Rate:** 500 kbps
- **Byte Order:** Motorola (Big-Endian)
- **Frame Format:** Standard 11-bit Identifier

## Frame `0x201` — `BMS_CAN_ID_PACK_STATUS` (100 ms Cyclic)

| Byte | Bits | Signal Name | Type | Scale | Range | Description |
|---|---|---|---|---|---|---|
| 0–1 | 0..15 | `pack_voltage_dv` | `uint16` | 0.1 V | 0 – 1000.0 V | Total HV stack voltage |
| 2–3 | 16..31 | `pack_current_da` | `int16` | 0.1 A | -500.0 – +500.0 A | Positive = Charge, Negative = Discharge |
| 4 | 32..39 | `soc_percent` | `uint8` | 1 % | 0 – 100 % | Validated State of Charge |
| 5–6 | 40..51 | `max_cell_temp_dc` | `int12` | 0.1 °C | -40.0 – +120.0 °C | Highest cell thermistor reading |
| 6 | 52..55 | `alive_counter` | `uint4` | 1 | 0 – 15 | Increments by 1 per TX frame |
| 7 | 56..63 | `crc8_j1850` | `uint8` | — | 0x00 – 0xFF | Polynomial `0x1D`, Init `0xFF` |
