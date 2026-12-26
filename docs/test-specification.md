# Software Test Specification (ASPICE SWE.4 / ISO 29119)

- **Document ID:** `VG-STS-001`
- **Version:** `v1.0.0`
- **Target Module:** `include/bms_can_if.h` (`VoltGuard BMS CAN SDK v1.2.0`)
- **Reference Standards:** ISO/IEC/IEEE 29119-3 (Test Documentation), ASPICE SWE.4 (Software Unit Verification)
- **Test Environment:** Host PC SIL (GCC + Unity/CMock / Python `pytest` + SocketCAN)

---

## 1. Test Scope & Entry/Exit Criteria

### In Scope
- Null-pointer robustness on all public APIs (`bms_can_init`, `bms_can_encode_status`, `bms_can_decode_status`)
- Boundary-value analysis for `soc_percent` (0–100%) and `max_cell_temp_dc` (`60.0 °C` fault threshold)
- DLC validation and End-to-End (E2E) CRC-8 / alive-counter handling on frame `0x201`
- Thermal safe-state escalation returning `BMS_ERR_SAFE_STATE_REQ`

### Entry Criteria
- `bms_can_if.h` builds cleanly with `-Wall -Wextra -Werror` (zero compiler warnings).
- Static analysis (Cppcheck / MISRA-C check) shows zero critical violations.

### Exit Criteria
- **100% pass rate** on all high-priority safety test cases (`TC-BMS-001` through `TC-BMS-008`).
- **100% branch coverage** on threshold and null-guard paths.
- Zero open Severity-1 or Severity-2 defects.

---

## 2. Unit & Interface Test Cases

| Test ID | Req ID | Target Function | Test Type | Preconditions & Input | Expected Result | Priority |
|---|---|---|---|---|---|---|
| `TC-BMS-001` | `REQ-001` | `bms_can_init()` | Functional | Cold boot; MCU clock & CAN transceiver ready | Returns `BMS_OK`; internal alive counter reset to `0` | High |
| `TC-BMS-002` | `REQ-002` | `bms_can_encode_status()` | Robustness | `p_telemetry = NULL`, valid `p_frame` | Returns `BMS_ERR_NULL_PTR`; no memory dereference | High |
| `TC-BMS-003` | `REQ-002` | `bms_can_encode_status()` | Robustness | Valid `p_telemetry`, `p_frame = NULL` | Returns `BMS_ERR_NULL_PTR`; no memory dereference | High |
| `TC-BMS-004` | `REQ-003` | `bms_can_encode_status()` | Boundary | `soc_percent = 100`, `max_cell_temp_dc = 450` (45.0 °C) | Returns `BMS_OK`; `frame.can_id = 0x201`, `frame.dlc = 8` | High |
| `TC-BMS-005` | `REQ-003` | `bms_can_encode_status()` | Negative | `soc_percent = 101` (out of range) | Returns `BMS_ERR_OUT_OF_RANGE` | Medium |
| `TC-BMS-006` | `REQ-004` | `bms_can_encode_status()` | Safety Boundary | `max_cell_temp_dc = 600` (exact 60.0 °C limit) | Returns `BMS_OK` (no fault below/at threshold) | High |
| `TC-BMS-007` | `REQ-004` | `bms_can_encode_status()` | Safety Fault | `max_cell_temp_dc = 601` (60.1 °C over-temp) | Returns `BMS_ERR_SAFE_STATE_REQ`; fault flag set | Critical |
| `TC-BMS-008` | `REQ-005` | `bms_can_decode_status()` | Negative | Valid pointer, `frame.dlc = 7` (truncated) | Returns `BMS_ERR_INVALID_DLC` | High |

---

## 3. Defect & Safe-State Verification Note

!!! warning "Timing Budget Verification"
    When `TC-BMS-007` triggers `BMS_ERR_SAFE_STATE_REQ`, system-level integration testing (SWE.5) must additionally verify that `0x185` (`BMS_CAN_ID_FAULT_ALERT`) is transmitted on the CAN bus within **50 ms**.
