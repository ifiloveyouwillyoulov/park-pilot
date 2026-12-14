#include "rs485_protocol.h"
#include <stddef.h>

/* CRC-16/MODBUS: đa thức đảo 0xA001, giá trị khởi tạo 0xFFFF.
 * Vector chuẩn: chuỗi ASCII "123456789" -> 0x4B37.
 */
uint16_t spg_crc16_modbus(const uint8_t *buf, uint16_t len)
{
    uint16_t crc = 0xFFFFU;
    if (buf == NULL) {
        return 0U;
    }
    for (uint16_t i = 0U; i < len; i++) {
        crc ^= (uint16_t)buf[i];
        for (uint8_t b = 0U; b < 8U; b++) {
            if ((crc & 1U) != 0U) {
                crc = (uint16_t)((crc >> 1U) ^ 0xA001U);
            } else {
                crc = (uint16_t)(crc >> 1U);
            }
        }
    }
    return crc;
}

/* Đóng gói khung RS-485. Trả về tổng số byte đã ghi, hoặc 0 nếu lỗi tham số. */
uint16_t spg_encode_frame(uint8_t *out, uint16_t out_cap,
                          uint8_t addr, uint8_t cmd,
                          const uint8_t *payload, uint8_t len)
{
    const uint16_t total_len = (uint16_t)len + SPG_FRAME_OVERHEAD;
    if ((out == NULL) || (len > SPG_MAX_PAYLOAD) || (out_cap < total_len)) {
        return 0U;
    }
    if ((len > 0U) && (payload == NULL)) {
        return 0U;
    }

    out[0] = SPG_SOF0;
    out[1] = SPG_SOF1;
    out[2] = addr;
    out[3] = cmd;
    out[4] = len;

    for (uint8_t i = 0U; i < len; i++) {
        out[5U + (uint16_t)i] = payload[i];
    }

    const uint16_t crc = spg_crc16_modbus(&out[2], (uint16_t)len + 3U);
    out[5U + (uint16_t)len] = (uint8_t)(crc & 0xFFU);
    out[6U + (uint16_t)len] = (uint8_t)(crc >> 8U);
    return total_len;
}

/* Giải mã và kiểm tra toàn vẹn khung RS-485. */
spg_status_t spg_decode_frame(const uint8_t *in, uint16_t in_len,
                              spg_frame_t *frame)
{
    if ((in == NULL) || (frame == NULL)) {
        return SPG_ERR_ARG;
    }
    if (in_len < SPG_FRAME_OVERHEAD) {
        return SPG_ERR_LEN;
    }
    if ((in[0] != SPG_SOF0) || (in[1] != SPG_SOF1)) {
        return SPG_ERR_MAGIC;
    }

    const uint8_t len = in[4];
    const uint16_t expected_len = (uint16_t)len + SPG_FRAME_OVERHEAD;
    if ((len > SPG_MAX_PAYLOAD) || (in_len != expected_len)) {
        return SPG_ERR_LEN;
    }

    const uint16_t crc_calc = spg_crc16_modbus(&in[2], (uint16_t)len + 3U);
    const uint16_t crc_recv = (uint16_t)in[5U + (uint16_t)len]
                            | (uint16_t)((uint16_t)in[6U + (uint16_t)len] << 8U);
    if (crc_calc != crc_recv) {
        return SPG_ERR_CRC;
    }

    frame->addr = in[2];
    frame->cmd  = in[3];
    frame->len  = len;
    for (uint8_t i = 0U; i < len; i++) {
        frame->payload[i] = in[5U + (uint16_t)i];
    }
    return SPG_OK;
}
