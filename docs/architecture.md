# System Architecture & Fault Handling Flow

## Layered Architecture

The SDK isolates application logic from MCU-specific CAN registers so the entire encoding and fault-detection stack can be unit-tested on a host PC (SIL/VECU) before flashing target silicon.

```mermaid
flowchart LR
    A[BMS Cell Monitor / ADC] --> B[Application Control Layer]
    B --> C[VoltGuard bms_can_if SDK]
    C --> D[MCU HAL / CAN Driver]
    D --> E((Vehicle CAN Bus 500 kbps))
```

## Over-Temperature Safe-State Sequence

The sequence below illustrates the deterministic response when a cell exceeds the **60.0 °C** (`BMS_TEMP_MAX_DECI_C`) safety threshold during a normal 100 ms telemetry cycle.

```mermaid
sequenceDiagram
    autonumber
    participant Sensor as Cell Temp Sensor
    participant App as BMS App Task (100ms)
    participant SDK as VoltGuard CAN SDK
    participant CAN as Vehicle CAN Bus
    participant VCU as Vehicle Control Unit (VCU)

    Sensor->>App: Report max_cell_temp_dc = 625 (62.5 °C)
    App->>SDK: bms_can_encode_status(&telemetry, &frame)
    Note over SDK: Threshold Check:<br/>625 > 600 (BMS_TEMP_MAX_DECI_C)
    SDK-->>App: Return BMS_ERR_SAFE_STATE_REQ + Fault Frame
    
    par Immediate Safe-State Action
        App->>App: Command HV Contactors OPEN
    and Bus Broadcast
        App->>CAN: Transmit 0x185 (BMS_CAN_ID_FAULT_ALERT)
        CAN->>VCU: Deliver Critical Thermal Fault (DTC P0A80)
    end

    VCU->>CAN: Request UDS ReadDTC (0x19 0x02)
    CAN->>App: Forward Diagnostic Request
    App-->>VCU: Positive Response (0x59) + Snapshot Data
```

!!! warning "Timing Requirement"
    Total latency from sensor threshold breach to `0x185` transmission on the CAN bus must remain under **50 ms** to satisfy pack thermal-runaway safety budgets.
