# Bi-Directional Requirements Traceability Matrix (RTM)

- **Document ID:** `VG-RTM-001`
- **Version:** `v1.0.0`
- **Standard Alignment:** ASPICE SWE.4 / SWE.5 Traceability

This matrix links **Software Requirements** → **C API Functions** → **Test Cases** → **Verification Status** so engineering managers and auditors can confirm zero untested requirements.

## Traceability Table

| Req ID | Requirement Summary | C Interface / Symbol | Linked Test ID(s) | Coverage Status |
|---|---|---|---|---|
| `REQ-001` | Module shall initialize sequence counters cleanly before CAN TX | `bms_can_init()` | `TC-BMS-001` | Planned (Ready) |
| `REQ-002` | Public encode/decode APIs shall safely reject `NULL` pointers | `bms_can_encode_status()`, `bms_can_decode_status()` | `TC-BMS-002`, `TC-BMS-003` | Planned (Ready) |
| `REQ-003` | SoC signal shall be validated strictly within `0..100%` | `bms_pack_telemetry_t.soc_percent` | `TC-BMS-004`, `TC-BMS-005` | Planned (Ready) |
| `REQ-004` | Cell temp `> 60.0 °C` shall return `BMS_ERR_SAFE_STATE_REQ` | `BMS_TEMP_MAX_DECI_C`, `bms_can_encode_status()` | `TC-BMS-006`, `TC-BMS-007` | Planned (Ready) |
| `REQ-005` | Decoder shall reject any `0x201` frame with `DLC != 8` | `bms_can_decode_status()` | `TC-BMS-008` | Planned (Ready) |

## Summary Metrics

| Metric | Value |
|---|---|
| Total Software Requirements | 5 |
| Requirements Linked to C Code | 5 (100%) |
| Requirements Linked to Test Cases | 5 (100%) |
| Total Specified Test Cases | 8 |
| Critical / Safety Test Cases | 1 (`TC-BMS-007`) |
