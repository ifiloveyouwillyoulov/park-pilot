/* rs485_protocol.h — giao thức khung truyền bus RS-485 và CRC-16 MODBUS
 * Vai trò A (Truyền thông): Võ Phan Phượng Hy (202414919)
 *
 * Định dạng khung (kế thừa từ kho aymanmali/smart-parking-guidance-system,
 * bổ sung hàm mã hoá spg_encode_frame mà kho gốc còn thiếu):
 *   [0]     0xAA (SOF 0)
 *   [1]     0x55 (SOF 1)
 *   [2]     addr (1..247, hoặc 0xFF phát quảng bá)
 *   [3]     cmd  (0x01 hỏi trạng thái, 0x02 đặt đèn, 0x11 trả lời trạng thái)
 *   [4]     len  (0..64)
 *   [5..5+len-1] payload
 *   [5+len] crc_lo (byte thấp trước, little-endian)
 *   [6+len] crc_hi
 *
 * Thuộc phạm vi MISRA-C: chỉ dùng số nguyên, không cấp phát động, không đệ quy.
 */
#ifndef RS485_PROTOCOL_H
#define RS485_PROTOCOL_H

#include <stdint.h>

#define SPG_SOF0            0xAAU
#define SPG_SOF1            0x55U
#define SPG_ADDR_BROADCAST  0xFFU
#define SPG_MAX_PAYLOAD     64U
#define SPG_FRAME_OVERHEAD  7U
#define SPG_MAX_FRAME_LEN   (SPG_MAX_PAYLOAD + SPG_FRAME_OVERHEAD)

#define CMD_POLL            0x01U
#define CMD_SET_LED         0x02U
#define CMD_STATUS          0x11U

typedef enum {
    SPG_OK = 0,
    SPG_ERR_ARG,
    SPG_ERR_MAGIC,
    SPG_ERR_LEN,
    SPG_ERR_CRC
} spg_status_t;

typedef struct {
    uint8_t addr;
    uint8_t cmd;
    uint8_t len;
    uint8_t payload[SPG_MAX_PAYLOAD];
} spg_frame_t;

uint16_t     spg_crc16_modbus(const uint8_t *buf, uint16_t len);
uint16_t     spg_encode_frame(uint8_t *out, uint16_t out_cap,
                              uint8_t addr, uint8_t cmd,
                              const uint8_t *payload, uint8_t len);
spg_status_t spg_decode_frame(const uint8_t *in, uint16_t in_len,
                              spg_frame_t *frame);

#endif
