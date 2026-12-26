/**
 * @file bms_can_if.h
 * @brief Public CAN 2.0B telemetry and fault-handling interface for VoltGuard BMS.
 *
 * @details
 * Provides hardware-independent encoding, decoding, and safety-threshold
 * validation for High-Voltage Battery Management System (BMS) telemetry frames.
 * Designed for 32-bit bare-metal or RTOS automotive/EV microcontrollers.
 *
 * @version 1.2.0
 * @date 2026-12-26
 * @note Compliant with C99 fixed-width types. Does not allocate dynamic memory.
 */

#ifndef BMS_CAN_IF_H
#define BMS_CAN_IF_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @defgroup BMS_CAN_CONSTANTS CAN Frame Identifiers and Limits
 *  @{
 */

/** @brief Standard 11-bit CAN ID for periodic pack telemetry (100 ms cycle). */
#define BMS_CAN_ID_PACK_STATUS      (0x201U)

/** @brief Standard 11-bit CAN ID for active fault & contactor alerts (event-driven). */
#define BMS_CAN_ID_FAULT_ALERT      (0x185U)

/** @brief Maximum allowed cell temperature in tenths of °C (60.0 °C). */
#define BMS_TEMP_MAX_DECI_C         (600)

/** @brief Maximum payload length for Classic CAN 2.0B frames in bytes. */
#define BMS_CAN_MAX_DLC             (8U)

/** @} */ /* end of BMS_CAN_CONSTANTS */

/**
 * @brief Standardized return status codes for all BMS CAN interface calls.
 */
typedef enum {
    BMS_OK                  = 0U, /**< Operation completed successfully. */
    BMS_ERR_NULL_PTR        = 1U, /**< Null pointer supplied to API function. */
    BMS_ERR_INVALID_DLC     = 2U, /**< Payload length does not match expected DLC. */
    BMS_ERR_OUT_OF_RANGE    = 3U, /**< Telemetry signal exceeded physical bounds. */
    BMS_ERR_SAFE_STATE_REQ  = 4U  /**< Critical fault detected; open HV contactors. */
} bms_status_t;

/**
 * @brief Contactor state enumeration reported in @ref BMS_CAN_ID_PACK_STATUS.
 */
typedef enum {
    BMS_CONTACTOR_OPEN      = 0U, /**< High-voltage bus disconnected (safe state). */
    BMS_CONTACTOR_PRECHARGE = 1U, /**< Pre-charge relay active. */
    BMS_CONTACTOR_CLOSED    = 2U, /**< Main positive and negative contactors closed. */
    BMS_CONTACTOR_FAULT     = 3U  /**< Welded contactor or feedback mismatch. */
} bms_contactor_state_t;

/**
 * @brief Physical telemetry snapshot of the battery pack.
 */
typedef struct {
    uint16_t pack_voltage_dv;             /**< Pack voltage in deci-volts (0.1 V/bit). */
    int16_t  pack_current_da;             /**< Pack current in deci-amps (+charge / -discharge). */
    uint8_t  soc_percent;                 /**< State of Charge (0 to 100%). */
    int16_t  max_cell_temp_dc;            /**< Highest cell temp in 0.1 °C (e.g., 455 = 45.5 °C). */
    bms_contactor_state_t contactor_state;/**< Current HV contactor state. */
} bms_pack_telemetry_t;

/**
 * @brief Raw CAN 2.0B frame container decoupled from MCU peripheral registers.
 */
typedef struct {
    uint32_t can_id;                      /**< 11-bit standard CAN identifier. */
    uint8_t  dlc;                         /**< Data Length Code (0 to 8 bytes). */
    uint8_t  data[BMS_CAN_MAX_DLC];       /**< Raw big-endian (Motorola) payload bytes. */
} bms_can_frame_t;

/**
 * @brief Initializes internal sequence counters and resets fault latches.
 *
 * @pre  MCU system clock and CAN transceiver hardware must be initialized.
 * @post Internal rolling alive-counter is reset to 0.
 *
 * @return bms_status_t
 * @retval BMS_OK Initialization completed cleanly.
 */
bms_status_t bms_can_init(void);

/**
 * @brief Encodes pack telemetry into an 8-byte CAN frame (@ref BMS_CAN_ID_PACK_STATUS).
 *
 * @details
 * Packs physical signals using Motorola (big-endian) byte order, appends a
 * 4-bit rolling alive counter, and computes an 8-bit CRC-8/SAE-J1850 checksum
 * in Byte 7 to guarantee end-to-end (E2E) signal integrity.
 *
 * @param[in]  p_telemetry Pointer to validated pack telemetry structure.
 * @param[out] p_frame     Pointer to output CAN frame buffer populated by this call.
 *
 * @return bms_status_t
 * @retval BMS_OK                 Frame encoded and ready for CAN TX mailbox.
 * @retval BMS_ERR_NULL_PTR       Either @p p_telemetry or @p p_frame is NULL.
 * @retval BMS_ERR_OUT_OF_RANGE   @c soc_percent exceeds 100%.
 * @retval BMS_ERR_SAFE_STATE_REQ Cell temperature exceeded @ref BMS_TEMP_MAX_DECI_C;
 *                                frame encoded with fault flag set.
 *
 * @warning If @ref BMS_ERR_SAFE_STATE_REQ is returned, the caller must immediately
 *          broadcast @ref BMS_CAN_ID_FAULT_ALERT and command contactor opening.
 */
bms_status_t bms_can_encode_status(const bms_pack_telemetry_t *p_telemetry,
                                   bms_can_frame_t *p_frame);

/**
 * @brief Validates CRC-8 checksum and decodes a received CAN telemetry frame.
 *
 * @param[in]  p_frame     Pointer to received raw CAN frame.
 * @param[out] p_telemetry Pointer to destination telemetry structure.
 *
 * @return bms_status_t
 * @retval BMS_OK              CRC valid and signals decoded.
 * @retval BMS_ERR_NULL_PTR    Input or output pointer is NULL.
 * @retval BMS_ERR_INVALID_DLC Frame DLC is not equal to 8 bytes.
 */
bms_status_t bms_can_decode_status(const bms_can_frame_t *p_frame,
                                   bms_pack_telemetry_t *p_telemetry);

#ifdef __cplusplus
}
#endif

#endif /* BMS_CAN_IF_H */
