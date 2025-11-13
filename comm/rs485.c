#include "rs485.h"
#include <string.h>

uint8_t rs485_crc8(const uint8_t *data, size_t len) {
    uint8_t crc = 0x00;
    for(size_t i=0;i<len;i++) {
        crc ^= data[i];
        for(int b=0;b<8;b++) {
            if(crc & 0x80) crc = (crc << 1) ^ 0x07; else crc <<= 1;
        }
    }
    return crc;
}

size_t rs485_build_frame(const uint8_t *payload, size_t len, uint8_t *out_frame) {
    if(len > RS485_MAX_PAYLOAD) return 0;
    out_frame[0] = RS485_SYNC;
    out_frame[1] = (uint8_t)len;
    memcpy(&out_frame[2], payload, len);
    uint8_t crc = rs485_crc8(payload, len);
    out_frame[2+len] = crc;
    return 3 + len - 0; // sync + len + payload + crc
}

rs485_status_t rs485_parse_frame(const uint8_t *frame, size_t frame_len, uint8_t *out_payload, size_t *out_len) {
    if(frame_len < 4) return RS485_ERR_LENGTH;
    if(frame[0] != RS485_SYNC) return RS485_ERR_LENGTH;
    uint8_t len = frame[1];
    if(len > RS485_MAX_PAYLOAD || (size_t)(len + 3) != frame_len) return RS485_ERR_LENGTH;
    uint8_t crc_rx = frame[frame_len - 1];
    const uint8_t *payload = &frame[2];
    uint8_t crc_calc = rs485_crc8(payload, len);
    if(crc_calc != crc_rx) return RS485_ERR_CRC;
    memcpy(out_payload, payload, len);
    *out_len = len;
    return RS485_OK;
}

size_t rs485_encode_telemetry(float bpm, float spo2, float confidence, uint8_t *payload_out) {
    // Pack as 3 floats (little endian). For portability you may add explicit endianness conversion.
    union { float f; uint8_t b[4]; } u;
    size_t offset=0;
    u.f = bpm; memcpy(&payload_out[offset], u.b, 4); offset+=4;
    u.f = spo2; memcpy(&payload_out[offset], u.b, 4); offset+=4;
    u.f = confidence; memcpy(&payload_out[offset], u.b, 4); offset+=4;
    return offset;
}
