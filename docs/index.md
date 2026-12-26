# VoltGuard BMS CAN Interface SDK

**VoltGuard** is a hardware-independent Embedded C library for High-Voltage EV Battery Management Systems. It handles deterministic CAN 2.0B frame serialization, E2E CRC-8 integrity checks, and thermal safe-state fault escalation.

!!! info "Portfolio Sample Notice"
    This live Docs-as-Code portal demonstrates production-grade embedded engineering documentation—combining Markdown architecture guides, Mermaid.js sequence diagrams, CAN signal matrices, and automated Doxygen C API generation via GitHub Actions.

## Key Capabilities

- **Zero Dynamic Allocation:** Strict C99 fixed-width types (`stdint.h`) suited for MISRA-C environments.
- **End-to-End (E2E) Protection:** Built-in 4-bit rolling counter and CRC-8/SAE-J1850 validation.
- **Thermal Safe-State Guard:** Flags over-temperature events above `60.0 °C` directly inside the encoding path.

## 60-Second Integration Quickstart

```c
#include "bms_can_if.h"

void bms_task_100ms(const bms_pack_telemetry_t *p_pack) {
    bms_can_frame_t tx_frame = {0};
    bms_status_t status = bms_can_encode_status(p_pack, &tx_frame);

    if (status == BMS_ERR_SAFE_STATE_REQ) {
        /* Trigger immediate contactor shutdown & broadcast 0x185 */
        hal_contactor_open();
    }
    hal_can_transmit(&tx_frame);
}
```
