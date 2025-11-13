#ifndef RS485_H
#define RS485_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Simple RS485 framed protocol
// Frame: 0xA5 | LEN | PAYLOAD[LEN] | CRC8
// CRC8: polynomial 0x07, initial 0x00

#define RS485_SYNC 0xA5
#define RS485_MAX_PAYLOAD 32

typedef enum {
    RS485_OK = 0,
    RS485_ERR_LENGTH,
    RS485_ERR_CRC
} rs485_status_t;

uint8_t rs485_crc8(const uint8_t *data, size_t len);
size_t rs485_build_frame(const uint8_t *payload, size_t len, uint8_t *out_frame);
rs485_status_t rs485_parse_frame(const uint8_t *frame, size_t frame_len, uint8_t *out_payload, size_t *out_len);

// Helper: encode telemetry (BPM, SpO2, confidence) into binary payload
size_t rs485_encode_telemetry(float bpm, float spo2, float confidence, uint8_t *payload_out);

#endif // RS485_H
