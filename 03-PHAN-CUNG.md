# Phần cứng ParkPilot

Tài liệu làm việc. Số chân ở đây là phương án đề xuất, chốt lại sau khi lắp thử.

## 1. Kiến trúc phần cứng (chốt 6 ô: 2 khu × 3 ô)

Một bộ điều khiển trung tâm (ESP32), 2 nút cảm biến (STM32F103C8T6 Khu A và Khu B), nối chung trên **1 trục bus RS-485 nửa song công** (`A`, `B`, `GND`).

```
   STM32F Khu A (addr=1)            ESP32 (chủ bus)            STM32F Khu B (addr=2)
   6 cảm biến IR (PA0–PA5)          Cổng IR + 2 Servo          6 cảm biến IR (PA0–PA5)
   1 thanh LED WS2812 (PB6)         OLED + VL53L0X (I2C)       1 thanh LED WS2812 (PB6)
          |                                |                                |
      MAX485 #1 (5V)                 MAX3485 (3,3V)                    MAX485 #2 (5V)
          |                                |                                |
  [120Ω]--+---------- bus RS-485 A/B xoắn đôi + GND chung -----------------+--[120Ω]
```

Điện trở kết cuối **120 ôm** đặt ở **2 đầu xa nhất của bus** (tại MAX485 Khu A và MAX485 Khu B nếu ESP32 nằm giữa), **không đặt cái thứ 3 ở giữa**. Tất cả các nút nối chung điểm đất (`GND`) với bộ điều khiển. Thiếu 1 trong 2 điều kiện này thì triệu chứng là dữ liệu sai ngẫu nhiên chứ không mất hẳn tín hiệu, rất khó chẩn đoán.

## 2. Danh sách linh kiện

| Linh kiện | Nhiệm vụ | Số lượng | Đơn giá | Nguồn |
|---|---|---|---|---|
| Vietduino ESP32 (ESP-WROOM-32E, dạng Arduino) | Bộ điều khiển trung tâm | 1 | 195.000 | Đã khảo |
| STM32F103C8T6 Blue Pill | Nút cảm biến khu A và khu B | 2 | Đang khảo giá |  |
| Mô-đun MAX485 (Nshop I4SM) | Thu phát bus cho 2 nút | 2 | 8.000 | Đã khảo |
| Mô-đun MAX3485 hoặc SN65HVD72 | Thu phát bus cho ESP32, mức 3,3 vôn | 1 | Đang khảo giá | Xem mục 6 |
| Mô-đun hồng ngoại LM393 chỉnh được (MH-IR01) | Phát hiện xe trong ô, 2 cái mỗi ô (6 ô tổng) | 12 | 35.000 | banlinhkien |
| Mô-đun hồng ngoại cho cổng | Đếm xe qua cổng | 2 | Đang khảo giá |  |
| Thanh đèn WS2812 8 bóng | Báo trạng thái ô | 2 | 11.500 | Nshop |
| Cảm biến khoảng cách VL53L0X (HS000201) | Dẫn dừng ở ô trình diễn | 1 | 41.000 | hshop |
| Động cơ servo SG90 (Nshop RK7A) | Thanh chắn cổng vào và cổng ra | 2 | 34.000 | Nshop |
| Nguồn 5 vôn 3 ăm pe | Cấp nguồn hệ thống | 1 | Đang khảo giá |  |
| Màn hình OLED hoặc LCD giao tiếp 2 dây | Biển báo số ô trống ở cổng | 1 | Đang khảo giá |  |
| Tấm nền và vật tư cơ khí | Sàn mô hình | 1 | Đang khảo giá |  |
| Điện trở 120 ôm | Kết cuối bus | 2 | Không đáng kể |  |
| Dây xoắn đôi | Bus A và B | 1 | Không đáng kể |  |

Phần đã có đơn giá (quy mô 6 ô / 12 cảm biến IR): 763.000 đồng. Dự kiến tổng cả mô hình 900.000 đến 1.200.000 đồng (cần thêm 1 mạch nạp ST-Link V2 cho 2 bo Blue Pill nếu chưa có).

Lý do chọn STM32 Blue Pill thay Arduino Nano: Nano chỉ có 1 cổng nối tiếp phần cứng và cổng đó dùng chung với cổng nạp USB, nên vừa nạp vừa chạy bus là không được. Blue Pill có 3 cổng USART và 37 chân vào ra.

Lý do chọn loại hồng ngoại chỉnh được 2 đến 30 cm thay loại cố định 2 đến 5 cm: ô đỗ sâu 7,5 cm, cảm biến gắn ở vách sau, nên tầm 5 cm không tới được đuôi xe. Loại chỉnh được vặn về khoảng 7 cm.

## 3. Sơ đồ chân ESP32, bộ điều khiển trung tâm

| Chân | Chức năng | Nối tới |
|---|---|---|
| GPIO17 | UART2 TX | Chân DI của mô-đun thu phát |
| GPIO16 | UART2 RX | Chân RO của mô-đun thu phát |
| GPIO4 | Điều khiển hướng truyền DE và RE | Chân DE và RE nối chung |
| GPIO21 | Giao tiếp 2 dây, đường dữ liệu SDA | VL53L0X và màn hình |
| GPIO22 | Giao tiếp 2 dây, đường xung nhịp SCL | VL53L0X và màn hình |
| GPIO18 | Xung điều khiển servo cổng vào | Chân tín hiệu SG90 số 1 |
| GPIO19 | Xung điều khiển servo cổng ra | Chân tín hiệu SG90 số 2 |
| GPIO23 | Chân vào, cảm biến hồng ngoại cổng vào | Qua mạch chia áp, xem mục 6 |
| GPIO25 | Chân vào, cảm biến hồng ngoại cổng ra | Qua mạch chia áp |
| GND | Đất chung | Nối chung toàn hệ thống |

Chân phải tránh trên ESP32:

| Chân | Lý do |
|---|---|
| GPIO6 đến GPIO11 | Nối thẳng vào bộ nhớ flash, dùng là treo máy |
| GPIO34 đến GPIO39 | Chỉ vào, không ra được, và không có điện trở kéo trong |
| GPIO0, GPIO2, GPIO12, GPIO15 | Chân quyết định chế độ khởi động, mức sai lúc cấp nguồn thì không khởi động được |

Chọn UART2 chứ không dùng UART0, vì UART0 là cổng nạp và cổng in nhật ký. Dùng UART0 cho bus thì mỗi dòng in ra sẽ phát thẳng lên bus.

## 4. Sơ đồ chân STM32 Blue Pill, nút cảm biến (Khu A `addr=1` & Khu B `addr=2`)

Hai nút Khu A và Khu B đấu dây **giống hệt nhau**, chỉ khác hằng số `NODE_ADDR` (`1` và `2`). Mỗi nút phụ trách **1 khu gồm 3 ô**, mỗi ô 2 cảm biến IR (`S1`, `S2`), tổng **6 chân vào** (`PA6`–`PA7` để dự phòng nếu mở rộng lên 4 ô/khu).

| Chân | Chức năng | Nối tới |
|---|---|---|
| PA0 | Ô 1 của khu, cảm biến S1 | Chân OUT mô-đun hồng ngoại |
| PA1 | Ô 1 của khu, cảm biến S2 | Chân OUT |
| PA2 | Ô 2 của khu, cảm biến S1 | Chân OUT |
| PA3 | Ô 2 của khu, cảm biến S2 | Chân OUT |
| PA4 | Ô 3 của khu, cảm biến S1 | Chân OUT |
| PA5 | Ô 3 của khu, cảm biến S2 | Chân OUT |
| PA6, PA7 | *(Dự phòng cho ô 4 nếu mở rộng 8 ô)* | Để trống ở bản 6 ô |
| PA9 | USART1 TX | Chân DI của MAX485 |
| PA10 | USART1 RX | Chân RO của MAX485 (5V-tolerant, nối thẳng) |
| PA8 | Điều khiển hướng DE và RE | Chân DE và RE nối chập chung |
| PB6 | Dữ liệu thanh đèn WS2812 | Qua mạch nâng mức `74AHCT125`, xem mục 6 |
| PB10 | USART3 TX (tùy chọn) | Nhật ký gỡ lỗi 115200 bps qua USB-UART |
| GND | Đất chung | Nối chung toàn hệ thống (Khu A – ESP32 – Khu B) |

Chọn PB6 cho thanh đèn vì đó là kênh 1 của bộ định thời TIM4, có hỗ trợ truy nhập bộ nhớ trực tiếp. WS2812 đòi hỏi định thời chính xác tới hàng trăm na nô giây, nên bắt buộc phát bằng bộ định thời và truy nhập bộ nhớ trực tiếp, không phát bằng vòng lặp chờ.

Chân phải tránh trên Blue Pill:

| Chân | Lý do |
|---|---|
| PB3, PB4, PA13, PA14, PA15 | Mặc định dành cho cổng gỡ lỗi JTAG, muốn dùng phải đổi chức năng bằng phần mềm |
| PC13 | Có đèn LED trên bo, chỉ chịu được dòng nhỏ |
| BOOT0 và BOOT1 | Chân chọn chế độ nạp, phải đặt đúng vị trí cầu nối |

## 5. Cấp nguồn

Hai đường 5 vôn tách riêng từ cùng một bộ nguồn, nối chung đất tại một điểm duy nhất.

| Đường | Tải |
|---|---|
| Đường 1 | Vi điều khiển, cảm biến, thanh đèn |
| Đường 2 | Hai động cơ servo |

Lý do tách: SG90 lúc khởi động và lúc kẹt có thể rút tới khoảng 700 mi li ăm pe, gây sụt áp đủ để vi điều khiển khởi động lại. Triệu chứng điển hình là hệ thống chạy bình thường cho tới khi thanh chắn nhấc lên thì reset.

Tụ lọc cần có:

| Vị trí | Giá trị |
|---|---|
| Đầu vào mỗi đường nguồn | 470 mi crô fara |
| Sát chân nguồn mỗi vi điều khiển | 100 na nô fara |
| Sát thanh đèn WS2812 | 1000 mi crô fara |

## 6. Ba chỗ không khớp mức điện áp

Đây là 3 lỗi dễ mắc nhất khi lắp. Ghi rõ để không phải gỡ ra làm lại.

### 6.1. ESP32 với mô-đun MAX485

MAX485 chạy ở 5 vôn, chân RO xuất ra mức 5 vôn. ESP32 không chịu được 5 vôn ở chân vào. Nối thẳng là hỏng chân.

Cách xử lý, theo thứ tự ưu tiên:

1. Dùng MAX3485 hoặc SN65HVD72 chạy ở 3,3 vôn cho phía ESP32. Kho tham chiếu thứ hai dùng SN65HVD72DR ở mức 3,3 vôn.
2. Nếu chỉ có MAX485, đặt mạch chia áp trên đường RO về ESP32: điện trở 1 ki lô ôm nối tiếp và 2 ki lô ôm xuống đất, cho ra khoảng 3,3 vôn.

Phía STM32 không có vấn đề này, vì chân nhận RO là PA10, thuộc nhóm chân chịu được 5 vôn (FT). Lưu ý: không phải mọi chân PA đều chịu 5 vôn, xem mục 6.3.

### 6.2. STM32 với thanh đèn WS2812

WS2812 cấp nguồn 5 vôn thì ngưỡng nhận mức cao khoảng 3,5 vôn. Chân ra của STM32 chỉ 3,3 vôn, nằm dưới ngưỡng. Mạch có thể chạy lúc thử rồi chập chờn lúc lắp xong.

Cách xử lý:

1. Dùng mạch nâng mức, ví dụ 74AHCT125, một cổng đệm cho đường dữ liệu.
2. Hoặc cấp cho thanh đèn khoảng 4,5 vôn thay vì 5 vôn, bằng cách mắc nối tiếp 1 đi ốt trên đường nguồn của thanh đèn, hạ ngưỡng xuống khoảng 3,15 vôn.

### 6.3. Mô-đun hồng ngoại với ESP32 và với STM32

Mô-đun LM393 cấp nguồn 5 vôn thì chân OUT xuất 5 vôn.

Cách xử lý: cấp cho mô-đun 3,3 vôn thay vì 5 vôn. LM393 làm việc được trong dải 3 đến 5 vôn, tầm phát hiện giảm chút ít, bù lại bằng cách vặn biến trở.

**Hai nút STM32 cũng phải xử lý** (sửa ngày 20/12). Bản trước ghi "chân PA chịu được 5 vôn" là sai: theo datasheet STM32F103, **PA0–PA7 không chịu được 5 vôn**, vì đây là các chân có ADC. Chỉ PA8–PA15 và phần lớn chân PB mới chịu được 5 vôn (FT). Cảm biến ô đỗ đang nối vào PA0–PA5, nên cấp 3,3 vôn cho mô-đun LM393 như phía ESP32, hoặc chuyển sang chân FT như PB12–PB15, PB8, PB9.

## 7. Giao thức trên bus

Lấy từ kho aymanmali, giữ nguyên định dạng khung để tận dụng được bộ kiểm thử có sẵn.

| Trường | Độ dài | Giá trị |
|---|---|---|
| Khởi đầu khung | 2 byte | 0xAA 0x55 |
| Địa chỉ | 1 byte | 1 đến 247, riêng 0xFF là phát cho tất cả |
| Mã lệnh | 1 byte | 0x01 hỏi trạng thái, 0x02 đặt đèn, 0x03 trả lời |
| Độ dài | 1 byte | 0 đến 64 |
| Dữ liệu | 0 đến 64 byte |  |
| Mã kiểm tra | 2 byte | CRC-16 kiểu MODBUS, byte thấp trước |

Tham số đường truyền: 115200 bit trên giây, 8 bit dữ liệu, không kiểm chẵn lẻ, 1 bit dừng.

Chu kỳ quét: 500 mi li giây. Bộ điều khiển hỏi lần lượt từng nút, chờ trả lời. Nút không trả lời quá 15 giây thì toàn bộ đèn của nút đó chuyển trắng mờ và biển cổng ngừng tính số ô của khu đó.

## 8. Mã nguồn khung

### 8.1. Cấu hình UART nửa song công trên ESP32

ESP-IDF tự lái chân DE theo tín hiệu RTS, không cần tự bật tắt trong chương trình.

```c
#define BUS_UART   UART_NUM_2
#define PIN_TX     17
#define PIN_RX     16
#define PIN_DE      4

static void bus_init(void)
{
    const uart_config_t cfg = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };
    uart_driver_install(BUS_UART, 512, 512, 0, NULL, 0);
    uart_param_config(BUS_UART, &cfg);
    uart_set_pin(BUS_UART, PIN_TX, PIN_RX, PIN_DE, UART_PIN_NO_CHANGE);
    uart_set_mode(BUS_UART, UART_MODE_RS485_HALF_DUPLEX);
}
```

### 8.2. Mã kiểm tra CRC-16 kiểu MODBUS

Đã kiểm bằng vector chuẩn: chuỗi 123456789 phải cho 0x4B37.

```c
uint16_t spg_crc16_modbus(const uint8_t *buf, uint16_t len)
{
    uint16_t crc = 0xFFFFU;
    for (uint16_t i = 0U; i < len; i++) {
        crc ^= (uint16_t)buf[i];
        for (uint8_t b = 0U; b < 8U; b++) {
            if ((crc & 1U) != 0U) {
                crc = (uint16_t)((crc >> 1) ^ 0xA001U);
            } else {
                crc = (uint16_t)(crc >> 1);
            }
        }
    }
    return crc;
}
```

### 8.3. Hàm mã hoá khung, phần kho tham chiếu còn thiếu

Kho aymanmali chỉ có hàm giải mã, không có hàm mã hoá, nên nút không bao giờ trả lời được. Đây là phần nhóm phải tự viết.

```c
/* Trả về số byte đã ghi, hoặc 0 nếu không đủ chỗ. */
uint16_t spg_encode_frame(uint8_t *out, uint16_t out_cap,
                          uint8_t addr, uint8_t cmd,
                          const uint8_t *payload, uint8_t len)
{
    if ((out == NULL) || (len > 64U) || (out_cap < (uint16_t)(len + 7U))) {
        return 0U;
    }
    out[0] = 0xAAU;
    out[1] = 0x55U;
    out[2] = addr;
    out[3] = cmd;
    out[4] = len;
    for (uint8_t i = 0U; i < len; i++) {
        out[5U + i] = payload[i];
    }
    const uint16_t crc = spg_crc16_modbus(&out[2], (uint16_t)(len + 3U));
    out[5U + len] = (uint8_t)(crc & 0xFFU);
    out[6U + len] = (uint8_t)(crc >> 8);
    return (uint16_t)(len + 7U);
}
```

### 8.4. Máy trạng thái một ô đỗ

Bốn trạng thái chính, cộng trạng thái mất liên lạc xử lý ở tầng trên.

```c
typedef enum {
    SLOT_FREE = 0,      /* trống */
    SLOT_RESERVED,      /* đã giữ chỗ, chưa có xe */
    SLOT_OCCUPIED,      /* có xe, đỗ đúng */
    SLOT_MISPARKED      /* có xe, đỗ lệch */
} slot_state_t;

typedef struct {
    slot_state_t state;
    uint8_t      s1_hist[3];   /* bộ lọc trung vị 3 mẫu */
    uint8_t      s2_hist[3];
    uint8_t      idx;
    uint16_t     settle_ms;    /* bộ đếm thời gian ổn định */
} slot_t;

#define SETTLE_MS   5000U      /* 5 giây */
#define TICK_MS      500U

static uint8_t median3(const uint8_t *h)
{
    const uint8_t sum = (uint8_t)(h[0] + h[1] + h[2]);
    return (sum >= 2U) ? 1U : 0U;   /* biểu quyết đa số trên tín hiệu nhị phân */
}

void slot_tick(slot_t *s, uint8_t s1_raw, uint8_t s2_raw)
{
    s->s1_hist[s->idx] = s1_raw;
    s->s2_hist[s->idx] = s2_raw;
    s->idx = (uint8_t)((s->idx + 1U) % 3U);

    const uint8_t s1 = median3(s->s1_hist);
    const uint8_t s2 = median3(s->s2_hist);

    slot_state_t want;
    if ((s1 == 1U) && (s2 == 1U)) {
        want = SLOT_OCCUPIED;
    } else if ((s1 == 0U) && (s2 == 0U)) {
        want = (s->state == SLOT_RESERVED) ? SLOT_RESERVED : SLOT_FREE;
    } else {
        want = SLOT_MISPARKED;          /* một bên thấy, một bên không */
    }

    if (want == s->state) {
        s->settle_ms = 0U;
    } else {
        s->settle_ms = (uint16_t)(s->settle_ms + TICK_MS);
        if (s->settle_ms >= SETTLE_MS) {
            s->state = want;
            s->settle_ms = 0U;
        }
    }
}
```

Bộ đếm thời gian ổn định 5 giây là để người đi bộ ngang qua ô không làm đổi trạng thái.

### 8.5. Hàm chi phí chọn ô

```c
/* Mọi đại lượng nhân 1000 và giữ ở số nguyên, theo yêu cầu MISRA-C. */
#define W1  350   /* quãng đường lái   */
#define W2  350   /* quãng đường đi bộ */
#define W3  150   /* độ khó vào ô      */
#define W4  150   /* lệch tải nhánh    */

int32_t slot_cost(const park_graph_t *g, uint8_t j)
{
    const int32_t a = (g->d_drive[j]  * 1000) / g->d_drive_max;
    const int32_t b = (g->d_walk[j]   * 1000) / g->d_walk_max;
    const int32_t c = (int32_t)g->hard[j] * 1000;
    const int32_t d = (g->branch_load[g->branch_of[j]] * 1000) / g->load_max;
    return (W1 * a + W2 * b + W3 * c + W4 * d) / 1000;
}
```

Chọn ô: duyệt các ô trống, chưa bị giữ chỗ và tương thích loại xe, lấy ô có chi phí nhỏ nhất.

### 8.6. Tình trạng kiểm chứng của mã ở mục 8

Toàn bộ mã ở mục 8.2, 8.3 và 8.4 đã biên dịch bằng gcc với 3 tuỳ chọn -Wall -Wextra -Werror theo chuẩn C99, không một cảnh báo, và chạy qua 4 phép kiểm sau.

| Phép kiểm | Kết quả |
|---|---|
| CRC-16 với vector chuẩn chuỗi 123456789 | 0x4B37, đúng giá trị chuẩn |
| Độ dài khung trả lời `0x11` khi dữ liệu 3 byte (3 ô/nút) | 10 byte, đúng công thức 7 cộng độ dài |
| Mã kiểm tra ghi trong khung so với tính lại | Trùng khớp |
| Máy trạng thái với 2 chuỗi đầu vào mẫu | Chuyển đúng sang trạng thái có xe và trạng thái đỗ lệch sau thời gian ổn định |

Mã ở mục 8.1 và 8.5 chưa kiểm được độc lập vì 8.1 cần thư viện ESP-IDF và 8.5 cần cấu trúc đồ thị bãi của mô-đun allocator.

## 9. Thứ tự lắp ráp

Lắp theo thứ tự này để mỗi bước đều kiểm được trước khi sang bước sau.

1. Cấp nguồn cho từng bo riêng lẻ, đo điện áp tại chân nguồn mỗi bo, xác nhận 5 vôn và 3,3 vôn đúng.
2. Nạp chương trình nhấp nháy đèn cho cả 3 bo, xác nhận nạp được và chạy được.
3. Nối bus giữa ESP32 và 1 nút, chưa gắn cảm biến. Gửi khung hỏi, xác nhận nhận được khung trả lời đúng mã kiểm tra.
4. Nối nút thứ hai vào bus, đặt điện trở kết cuối ở 2 đầu. Chạy vòng quét 2 nút.
5. Gắn 1 cảm biến hồng ngoại, vặn biến trở tới khi phát hiện đúng ở khoảng 7 cm. Ghi lại vị trí biến trở.
6. Gắn nốt 11 cảm biến còn lại (tổng 12 cái cho 6 ô), vặn theo vị trí đã ghi, kiểm từng cái.
7. Gắn thanh đèn, kiểm mạch nâng mức trước khi cấp nguồn thanh đèn.
8. Gắn servo, kiểm trên đường nguồn tách riêng, quan sát điện áp đường 1 lúc servo khởi động.
9. Gắn VL53L0X và màn hình lên giao tiếp 2 dây, quét địa chỉ xác nhận thấy cả 2 thiết bị. Địa chỉ mặc định của VL53L0X là 0x29.
10. Chạy toàn hệ thống, đối chiếu trạng thái máy báo với quan sát trực tiếp 100 lượt.

## 10. Việc cần quyết khi có linh kiện trong tay

| Việc | Cách xác định |
|---|---|
| Vị trí biến trở của mô-đun hồng ngoại | Vặn tới khi phát hiện ổn định ở 7 cm, ghi lại |
| Hiệu quả của ống thu hẹp chùm tia | Lắp ống đen dài 15 mi li mét, đo lại tỉ lệ nhiễu chéo giữa 2 cảm biến cùng ô |
| Số mẫu bộ lọc trung vị | Đo mức nhiễu thực tế, nếu 3 mẫu chưa đủ thì tăng lên 5 |
| Thời gian ổn định 5 giây | Đếm số lần đổi trạng thái sai trong 100 lượt, điều chỉnh |
| Ba ngưỡng dẫn dừng 90 cm, 30 cm | Quy về tỉ lệ 1:64 của mô hình, kiểm bằng VL53L0X thật |
