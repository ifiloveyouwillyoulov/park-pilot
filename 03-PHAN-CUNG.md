# Phần cứng ParkPilot

Tài liệu làm việc. Mục 0, 3 và 4 ghi sơ đồ chân chính thức của mô hình tỉ lệ `1:64` (đã chốt bỏ mô-đun trung gian `TTL ↔ RS-485 MAX485` và `74AHCT125`, chạy chính thức **bus dây đơn UART đa điểm cực máng hở `Open-Drain 3,3 V`** mang khung giao thức nhị phân `CRC-16/MODBUS`, cập nhật `28/12/2026`).

Ký hiệu tình trạng dùng trong tài liệu:

| Ký hiệu | Nghĩa |
|---|---|
| ✅ | Đã nối và đã kiểm chạy đúng (qua log ESP32 hoặc đọc chip qua SWD) |
| 🔧 | Đang lắp, chưa kiểm |
| ⏳ | Chưa nối hoặc chưa có linh kiện |
| ➖ | Không dùng trong cấu hình thử hiện tại |

## 0. Linh kiện đang có và hiện trạng lắp (27/12/2026)

### 0.1. Linh kiện: đang có, cần theo thiết kế, nối vào đâu

| Linh kiện | Đang có | Cần theo thiết kế | Nối vào | Tình trạng |
|---|---|---|---|---|
| Vietduino ESP32 (ESP32-D0WD-V3, USB CH340, MAC `8C:94:DF:6D:90:D4`) | 1 | 1 | Bộ trung tâm | ✅ Nạp `esp32_master`, chạy ổn |
| STM32F103C8T6 Blue Pill 128 KB | 2 | 2 | Nút Khu A (`addr=1`), Khu B (`addr=2`) | ✅ 27/12: cả 2 chạy chung bus, ONLINE cùng lúc. **Khu A** nạp `node_a_u3` (bus `B10/B11`), **Khu B** nạp `node_b_od` (bus `A9/A10`). Dán nhãn A/B lên bo |
| STM32F103C8T6 Blue Pill 64 KB | 1 | 0 | Dự phòng | ❌ Chân nhận `PA10` hỏng, không dùng cho bus |
| ST-Link V2 | 1 | 1 | SWD của Blue Pill (`DIO`, `CLK`, `GND`, `3.3`) | ✅ Đã có lại (27/12) |
| Mô-đun TTL ↔ RS-485 loại MAX485 (chân `DI DE RE RO`) | 1 | **0 (chốt bỏ trên mô hình 1:64)** | Không dùng | ➖ 27/12: đặt 1 mô-đun giữa ESP32 và nút thì **mất tín hiệu ESP32 → nút** (1 mô-đun không chạy được, mục 4.2). Bàn thử nối thẳng UART |
| Mô-đun hồng ngoại LM393 (ô đỗ) | ~14–16 cái IR tổng (gồm cả IR cổng, chưa đếm chính xác) | 12 (2 cái/ô × 6 ô) | `PA0–PA5` của mỗi nút, VCC **3,3 V** | ✅ Khu A: đủ 6 cái `PA0–PA5`, cả 3 ô ra đúng trống/có xe/đỗ lệch (27/12). ⚠️ Khu B: IR ô 1 (`PA0` không bao giờ thấy, `PA1` luôn thấy) cần chỉnh/thay |
| Mô-đun hồng ngoại cổng | Lấy trong số IR ở dòng trên | 2 | ESP32 `GPIO23`, `GPIO25`, VCC 3,3 V | ✅ Đã lắp & chạy đóng/mở tự động 2 servo (27–28/12, lệnh `7` đọc thô) |
| Bóng WS2812B rời, mạch nhỏ 6 chân (`GND DIN 5V` / `GND DOUT 5V`) | ≥ 3 | 6 (1 bóng/ô, 3 bóng/nút) | `PB7` của nút, nối tiếp DOUT → DIN | ✅ Khu A: 3 bóng, 1 bóng/ô (27/12) |
| Động cơ servo SG90 | 2 | 2 | Dây tín hiệu vào ESP32 `GPIO18` (cổng vào), `GPIO19` (cổng ra). **Đỏ/nâu lấy từ nguồn DC riêng, không lấy từ ESP32** | ✅ Đã thử 21/12 bằng nguồn DC riêng, không có lần reset nào |
| Màn hình OLED 0,96" SSD1306 I2C (chân `GND VDD SCK SDA`) | 1 | 1 | ESP32 `GPIO21/22`, địa chỉ `0x3C` | ✅ Đã thử 23/12 (lệnh `4`), hiện đang tháo ra |
| Cảm biến khoảng cách VL53L0X | 1 | 1 | ESP32 `GPIO21/22`, địa chỉ `0x29` | ✅ Đã nhận `0x29` chung I2C với OLED; bù `-12 mm`, ngưỡng `22/42/65 mm`, trễ `4 mm` + `3 mẫu` (27/12) |
| LED mũi tên (3) và LED dẫn dừng (3), kèm trở hạn dòng | ⏳ | 6 | ESP32 `GPIO26, 27, 32` và `33, 13, 14` | ✅ Đèn dẫn dừng 3 màu (27/12). ⏳ LED mũi tên chưa lắp. Từ 27/12 mũi tên **cũng hiện trên OLED** (mũi tên lớn + số ô, 15 s), nên 3 LED mũi tên có thể không cần lắp. OLED giờ hiện số chỗ còn lại + gợi ý TRAI (Khu A) / PHAI (Khu B) |
| Đệm mức 74AHCT125 | 0 | 0 (bỏ) | — | ➖ Không cần: bóng 5 V chạy được khi nối thẳng `PB7` (mục 6.2) |
| Nguồn DC riêng | 1 | 1 bộ 5 V – 3 A | Mục 5 | ✅ Đang cấp cho 2 servo |
| Tụ 470 µF / 1000 µF / 100 nF | ⏳ | Mục 5 | Mục 5 | ⏳ |
| Điện trở 120 Ω, dây xoắn đôi | ⏳ | 2 trở, 1 đoạn dây | 2 đầu bus RS-485 | ➖ Không lắp trên mô hình 1:64, chỉ cần khi chạy RS-485 thật (Bước 8) |

Đơn giá và tổng chi phí xem bảng BOM ở `06-QUY-TRINH-9-BUOC.md` mục 5.6.2.

### 0.2. Bộ thử trên bàn đang lắp (ESP32 + 2 nút, 27/12)

```
                        ┌──────────────► B11 ┐ Nút Khu A (node_a_u3, địa chỉ 1)
 USB ── ESP32 ── GPIO17 ┤                    │  A0–A5 ◄─ 6 IR (3,3 V)
                        └──────────────► A10 │  B7 ──► bóng 1 ─► bóng 2 ─► bóng 3
                 GPIO16 ◄──┬──────────── B10 ┘
                           │               ┌ Nút Khu B (node_b_od, địa chỉ 2)
                           └──────────── A9│  A0–A5 ◄─ 6 IR, B7 ──► 3 bóng
                 GND ───────── G (A) ─── G (B)
                 GPIO21/22 ─ OLED, GPIO18/19 ─ 2 servo (nguồn DC riêng)
```

Kết quả 27/12: `nut 1 ONLINE | nut 2 ONLINE`, **số lỗi bus đứng yên** (không đè khung), một vòng hỏi 2 nút ~4 ms.

Lưu ý:
- **Nối thẳng, không qua mô-đun MAX485.** `GPIO17` tỏa 2 nhánh tới RX của 2 nút; TX của 2 nút (`B10` của A, `A9` của B) nối chung một điểm rồi về `GPIO16`. TX 2 nút để **open-drain** (cờ `BUS_TX_OPEN_DRAIN=1`), ESP32 bật kéo lên `GPIO16`. Nếu bus hay lỗi, thêm trở 4,7 kΩ từ `GPIO16` lên `3V3`.
- **Khu A chạy bus trên USART3 (`B10` phát, `B11` nhận).** Lúc thử, `A10` của bo này không nhận được gì; nguyên nhân thật là đoạn đi qua mô-đun MAX485 (mục 4.2), chân `A10` chưa chắc hỏng. Giữ `B10/B11` cho bo này; muốn về `A9/A10` thì nạp `node_a`.
- **Kiểm dây bus nhanh:** gõ `5` vào cổng Serial của ESP32 → `GPIO17` lên/xuống 1 Hz trong 20 s. Đọc chân RX của nút qua ST-Link (hoặc đo đồng hồ) phải thấy 0/1 xen kẽ; toàn 1 là dây hở.
- **Phân biệt 2 bo:** chip clone UID = 0, dán nhãn A/B. Lẫn thì đọc byte `g_node` (`0x20000268`) qua ST-Link: `01` = A, `02` = B; hoặc đọc `GPIOB_CRH` (`0x40010C04`): chữ số `d` ở vị trí `PB10` là bo A.

### 0.3. Sơ đồ cắm trọn bộ (chốt 27/12)

**Nguồn:** ESP32 lấy điện từ USB máy tính. **Nguồn DC riêng 5 V** nuôi 2 servo và (nên) cả 6 bóng WS2812B. **Mọi GND nối chung:** ESP32, nguồn DC, 2 Blue Pill.

| ESP32 | Nối tới | Ghi chú |
|---|---|---|
| D17 | `B11` (Khu A) + `A10` (Khu B) | Bus, ESP32 phát |
| D16 | `B10` (Khu A) + `A9` (Khu B) | Bus, ESP32 nhận |
| D21 | SDA của OLED + SDA của VL53L0X | I2C chung |
| D22 | SCK của OLED + SCL của VL53L0X | I2C chung |
| 3V3 | VDD OLED, VIN VL53L0X, VCC 2 IR cổng | |
| D18 | Dây cam servo cổng vào | Đỏ → +5 V nguồn DC, nâu → GND |
| D19 | Dây cam servo cổng ra | Đỏ → +5 V nguồn DC, nâu → GND |
| D23 | OUT IR cổng vào | |
| D25 | OUT IR cổng ra | |
| D14 / D13 / D33 | Đèn giao thông Đỏ / Vàng / Xanh | Mô-đun 4 chân cắm thẳng; LED rời thì thêm 220–330 Ω |
| D26 / D27 / D32 | (Không bắt buộc) 3 LED mũi tên | Mũi tên đã hiện trên OLED |
| GND | GND mọi thứ | |

| Blue Pill | Khu A (`node_a_u3`) | Khu B (`node_b_od`) |
|---|---|---|
| Bus phát | `B10` → D16 | `A9` → D16 |
| Bus nhận | `B11` ← D17 | `A10` ← D17 |
| IR ô 1 / 2 / 3 | `A0 A1` / `A2 A3` / `A4 A5`, VCC 3.3 | như Khu A |
| Đèn | `B7` → DIN bóng 1 → bóng 2 → bóng 3 | như Khu A |
| 5 V bóng | +5 V nguồn DC (hoặc chân 5V khi cắm micro-USB) | như Khu A |
| GND | GND chung | GND chung |

## 1. Kiến trúc phần cứng (chốt 6 ô: 2 khu × 3 ô)

Một bộ điều khiển trung tâm (ESP32), 2 nút cảm biến (STM32F103C8T6 Khu A và Khu B), nối chung trên **1 bus UART đa điểm Open-Drain 3,3 V nửa song công** (`GPIO17` phát, `GPIO16` nhận, `GND` chung; sơ đồ dây ở mục 0.2). Mô hình 1:64 không lắp MAX485 và trở 120 Ω.

Sơ đồ dưới đây là phương án RS-485 vi sai, **chỉ dùng cho PCB Bước 8 khi kéo cáp dài**:

```
   STM32F Khu A (addr=1)            ESP32 (chủ bus)            STM32F Khu B (addr=2)
   6 cảm biến IR (PA0–PA5)          Cổng IR + 2 Servo          6 cảm biến IR (PA0–PA5)
   3 bóng WS2812B rời (PB7)         OLED + VL53L0X (I2C)       3 bóng WS2812B rời (PB7)
          |                                |                                |
      MAX485 #1 (5V)                 MAX3485 (3,3V)                    MAX485 #2 (5V)
          |                                |                                |
  [120Ω]--+---------- bus RS-485 A/B xoắn đôi + GND chung -----------------+--[120Ω]
```

Khi lắp theo phương án này, điện trở kết cuối **120 ôm** đặt ở **2 đầu xa nhất của bus** (tại MAX485 Khu A và MAX485 Khu B nếu ESP32 nằm giữa), **không đặt cái thứ 3 ở giữa**. Tất cả các nút nối chung điểm đất (`GND`) với bộ điều khiển. Thiếu 1 trong 2 điều kiện này thì triệu chứng là dữ liệu sai ngẫu nhiên chứ không mất hẳn tín hiệu, rất khó chẩn đoán.

## 2. Danh sách linh kiện

Số lượng đang có, số lượng cần và chỗ nối của từng linh kiện xem bảng ở mục 0.1. Đơn giá xem BOM ở `06-QUY-TRINH-9-BUOC.md` mục 5.6.2.

Đổi so với thiết kế ban đầu (21–23/12):
- **Đèn:** thanh WS2812 8 bóng đổi thành **bóng WS2812B rời**, 1 bóng mỗi ô, nối tiếp 3 bóng mỗi nút.
- **Chân dữ liệu đèn:** PB6 đổi sang **PB7**.
- **Đệm 74AHCT125:** bỏ, vì nối thẳng đã chạy được.
- **Màn hình:** chốt **OLED SSD1306** thay vì LCD 16x2.

Lý do chọn STM32 Blue Pill thay Arduino Nano: Nano chỉ có 1 cổng nối tiếp phần cứng và cổng đó dùng chung với cổng nạp USB, nên vừa nạp vừa chạy bus là không được. Blue Pill có 3 cổng USART và 37 chân vào ra.

Lý do chọn loại hồng ngoại chỉnh được 2 đến 30 cm thay loại cố định 2 đến 5 cm: ô đỗ sâu 7,5 cm, cảm biến gắn ở vách sau, nên tầm 5 cm không tới được đuôi xe. Loại chỉnh được vặn về khoảng 7 cm.

## 3. Sơ đồ chân ESP32, bộ điều khiển trung tâm

Các chân lấy theo `firmware/src/esp32_master/config.h`.

| Chân | Chức năng | Nối tới (thiết kế RS-485) | Đang nối trên bàn | Tình trạng |
|---|---|---|---|---|
| GPIO17 | UART2 TX | Chân DI của mô-đun thu phát | Thẳng vào **B11** (Khu A) và **A10** (Khu B) | ✅ 27/12 |
| GPIO16 | UART2 RX (bật kéo lên) | Chân RO của mô-đun thu phát (mô-đun phải chạy 3,3 V, mục 6.1) | Chung **B10** (Khu A) + **A9** (Khu B), TX 2 nút open-drain | ✅ 27/12 |
| GPIO4 | Điều khiển hướng DE và RE | DE và RE của mô-đun nối chung | Để trống | ➖ Chỉ cần khi có mô-đun |
| GPIO21 | I2C SDA | Chân SDA của OLED và VL53L0X | SDA của OLED | ✅ 23/12 (OLED `0x3C`) |
| GPIO22 | I2C SCL | Chân SCK/SCL của OLED và VL53L0X | SCK của OLED | ✅ 23/12 |
| 3V3 | Nguồn OLED, VL53L0X, 2 IR cổng | Chân VDD/VCC | VDD của OLED | ✅ 23/12 |
| GPIO18 | Xung servo cổng vào (LEDC 50 Hz, nghỉ 667 µs, mở 1667 µs = 90°; cổng ra GPIO19 ngược lại: nghỉ 1667, mở 667 µs; 2 s sau về nghỉ) | Dây tín hiệu (cam) SG90 số 1 | Đúng như thiết kế | ✅ 21/12 |
| GPIO19 | Xung servo cổng ra | Dây tín hiệu SG90 số 2 | Đúng như thiết kế | ✅ 21/12 |
| GPIO23 | Vào, IR cổng vào | OUT của IR, VCC 3,3 V nên nối thẳng, không cần chia áp | — | ✅ 27–28/12 |
| GPIO25 | Vào, IR cổng ra | OUT của IR, VCC 3,3 V | — | ✅ 27–28/12 |
| GPIO26, GPIO27, GPIO32 | Đèn mũi tên Trái, Phải, Thẳng | LED + trở hạn dòng xuống GND | — | ⏳ Chân đang là giả định trong code |
| GPIO33, GPIO13, GPIO14 | Đèn giao thông dẫn dừng Xanh, Vàng, Đỏ (theo VL53L0X): xanh > 4,2 cm tiến vào, vàng 2,2–4,2 cm giảm tốc, đỏ ≤ 2,2 cm dừng ngay | LED + trở hạn dòng xuống GND | — | ✅ 27/12 |
| GPIO2 | Đèn nhịp tim trên bo, nháy 1 Hz | Có sẵn trên bo | — | — |
| GND | Đất chung | Nối chung toàn hệ thống | Với GND của STM32, OLED và GND nguồn DC (servo) | ✅ |

Nguồn của ESP32 hiện lấy từ USB máy tính. **Không nối 3V3 hay 5V giữa ESP32 và STM32**, mỗi bo lấy điện riêng, chỉ nối chung GND.

Chân phải tránh trên ESP32:

| Chân | Lý do |
|---|---|
| GPIO6 đến GPIO11 | Nối thẳng vào bộ nhớ flash, dùng là treo máy |
| GPIO34 đến GPIO39 | Chỉ vào, không ra được, và không có điện trở kéo trong |
| GPIO0, GPIO2, GPIO12, GPIO15 | Chân quyết định chế độ khởi động, mức sai lúc cấp nguồn thì không khởi động được |

Chọn UART2 chứ không dùng UART0, vì UART0 là cổng nạp và cổng in nhật ký. Dùng UART0 cho bus thì mỗi dòng in ra sẽ phát thẳng lên bus.

## 4. Sơ đồ chân STM32 Blue Pill, nút cảm biến (Khu A `addr=1` & Khu B `addr=2`)

Hai nút Khu A và Khu B đấu dây **giống hệt nhau**, chỉ khác hằng số `NODE_ADDR` (`1` và `2`). Mỗi nút phụ trách **1 khu gồm 3 ô**, mỗi ô 2 cảm biến IR (`S1`, `S2`), tổng **6 chân vào** (`PA6`–`PA7` để dự phòng nếu mở rộng lên 4 ô/khu).

Trên Blue Pill, chân in là `A0`, `B7`, `G`, `3.3`, `5V`; trong tài liệu viết là `PA0`, `PB7`. Hàng chân `A0–A7, B0, B1` nằm **đối diện** hàng chân có `A8, A9, A10`. Cột "Tình trạng" là của bo Khu A đang trên bàn.

### 4.1. Bảng chân

| Chân | Chức năng | Nối tới | Tình trạng |
|---|---|---|---|
| PA0 | Ô 1, cảm biến S1 | OUT (hoặc DO) của IR; VCC → `3.3`, GND → `G` | ✅ 22/12 |
| PA1 | Ô 1, cảm biến S2 | OUT của IR | ✅ 22/12: che 1 cái ra đỗ lệch, che 2 cái ra có xe |
| PA2 | Ô 2, cảm biến S1 | OUT của IR | ✅ 27/12 |
| PA3 | Ô 2, cảm biến S2 | OUT của IR | ✅ 27/12 |
| PA4 | Ô 3, cảm biến S1 | OUT của IR | ✅ 27/12 |
| PA5 | Ô 3, cảm biến S2 | OUT của IR | ✅ 27/12 |
| PA6, PA7 | Dự phòng cho ô 4 nếu mở rộng | Để trống | — |
| PA9 | USART1 TX | **Nối thẳng:** GPIO16 (RX) của ESP32. **RS-485:** DI của MAX485 | ✅ Khu B (open-drain). Khu A dùng `PB10` |
| PA10 | USART1 RX (chịu 5 V) | **Nối thẳng:** GPIO17 (TX) của ESP32. **RS-485:** RO của MAX485 | ✅ Khu B. Khu A dùng `PB11` |
| PA8 | Điều khiển hướng DE và RE | **RS-485:** DE và RE của MAX485 chập chung. Nối thẳng thì để trống | ➖ |
| **PB7** | Dữ liệu đèn WS2812B (TIM4 kênh 2 + DMA1 kênh 7) | DIN của bóng 1, **nối thẳng**, không đệm | ✅ 22/12: nháy đúng đỏ, xanh lá, xanh dương |
| 5V | Nguồn cho bóng WS2812B | Chân 5V phía IN của bóng 1 | ✅ (chỉ có điện khi Blue Pill cắm micro-USB) |
| 3.3 | Nguồn cho cảm biến IR | VCC của cả 6 IR | ✅ |
| PB10 / PB11 | Bản thường: `PB10` = nhật ký gỡ lỗi. Bản `node_a_u3`: **bus** (`PB10` TX open-drain → GPIO16, `PB11` RX ← GPIO17), nhật ký chuyển ra `PA9` | ✅ Khu A (27/12) |
| SWD (`DIO`, `CLK`, `GND`, `3.3`) | Nạp và gỡ lỗi | ST-Link V2 cùng tên chân | ✅ |
| GND (`G`) | Đất chung | GND của ESP32, cảm biến, bóng | ✅ |

### 4.2. Hai cách nối bus

**Cách 1, nối thẳng UART (đang dùng trên bàn):** không cần mô-đun nào, chỉ 3 dây.

| ESP32 | Blue Pill |
|---|---|
| GPIO17 (TX) | A10 (RX) |
| GPIO16 (RX) | A9 (TX) |
| GND | G |

- Dây ngắn dưới 1 m. 1 nút: bản `node_a`/`node_b` thường.
- **2 nút chung dây (đang dùng 27/12):** nạp `node_a_u3` + `node_b_od` (TX open-drain), nối như sơ đồ mục 0.2. Không được nối chung TX của 2 nút khi còn bản thường (đẩy kéo), 2 chân sẽ chập nhau.
- **Không đặt 1 mô-đun MAX485 ở giữa.** MAX485 đổi UART sang vi sai A/B, cần 1 con ở **mỗi đầu**. Một con đặt phía nút thì DE/RE nối `A8` luôn ở mức thấp (đang nghe), bộ phát tắt, tín hiệu vào DI bị bỏ; RO chỉ phản ánh A/B mà không ai lái. Đo 27/12: qua mô-đun thì chân nhận của nút toàn 1, nối thẳng thì thấy tín hiệu.

**Cách 2, Mở rộng công nghiệp cáp dài hàng trăm mét (Bước 8 — Thương mại hóa, không lắp trên mô hình `1:64`):** giữ nguyên 100% khung `0xAA 0x55` + `CRC-16`, chỉ tắt cờ Open-Drain và gắn IC thu phát vi sai `SN65HVD72DR / MAX3485` ở mỗi đầu kèm 2 trở `120 Ω`.

| Mô-đun MAX485 phía nút | Blue Pill | | Mô-đun phía ESP32 (3,3 V, mục 6.1) | ESP32 |
|---|---|---|---|---|
| DI | A9 | | DI | GPIO17 |
| RO | A10 | | RO | GPIO16 |
| DE + RE chập chung | A8 | | DE + RE chập chung | GPIO4 |
| VCC | 5V | | VCC | 3V3 |
| GND | G | | GND | GND |

Giữa các mô-đun: **A nối A, B nối B, GND nối GND**. Đặt trở 120 Ω giữa A và B ở 2 mô-đun nằm ở 2 đầu xa nhất.

### 4.3. Chuỗi bóng WS2812B (3 bóng mỗi nút)

```
PB7 ──► [bóng 1: ô 1] DIN   DOUT ──► DIN [bóng 2: ô 2]   DOUT ──► DIN [bóng 3: ô 3]
5V  ──►  5V ════════════════════════ 5V ════════════════════════ 5V
G   ──►  GND ═══════════════════════ GND ═══════════════════════ GND
```

- Mỗi mạch bóng có 6 chân: một bên `GND DIN 5V`, bên kia `GND DOUT 5V`.
- Tín hiệu luôn đi **vào DIN, ra DOUT**. Cắm ngược chiều thì bóng không nhận dữ liệu.
- Bóng **sáng trắng mờ** sau khoảng 15 s không có ESP32 là **đúng thiết kế**: đó là trạng thái mất liên lạc, không phải lỗi bóng.

Chọn PB7 vì đây là kênh 2 của TIM4, chạy được với DMA1 kênh 7 giống PB6. WS2812 cần định thời chính xác tới hàng trăm na nô giây, nên phải phát bằng bộ định thời kết hợp DMA, không dùng vòng lặp chờ. Đổi lại PB6 thì đặt `WS2812_TIM_CH=1` trong `platformio.ini`.

Chân phải tránh trên Blue Pill:

| Chân | Lý do |
|---|---|
| PB3, PB4, PA13, PA14, PA15 | Mặc định dành cho cổng gỡ lỗi JTAG, muốn dùng phải đổi chức năng bằng phần mềm |
| PC13 | Có đèn LED trên bo, chỉ chịu được dòng nhỏ. Firmware dùng làm đèn nhịp tim: nháy 1 Hz là có ESP32 hỏi, 5 Hz là mất ESP32 quá 15 s |
| BOOT0 và BOOT1 | Chân chọn chế độ nạp, phải đặt đúng vị trí cầu nối |
| PA9, PA10 | Chân bus, **không cắm cảm biến vào đây**. PA9 luôn đẩy mức cao, cảm biến kéo xuống là chập |
| PA0–PA7 lấy 5 V | Không chịu 5 V. Cảm biến cắm vào đây phải cấp VCC 3,3 V |

## 5. Cấp nguồn

Hai đường 5 vôn tách riêng từ cùng một bộ nguồn, nối chung đất tại một điểm duy nhất.

| Đường | Tải |
|---|---|
| Đường 1 | Vi điều khiển, cảm biến, bóng WS2812B |
| Đường 2 | Hai động cơ servo |

**Nguyên tắc: tải nào lấy được từ nguồn DC riêng thì luôn lấy từ nguồn**, không lấy từ chân 5V/3V3 của ESP32 hay Blue Pill. Chân nguồn trên bo chỉ dùng cho tải nhỏ (cảm biến, màn hình) khi chưa đi dây từ nguồn. GND của nguồn DC phải nối chung với GND của ESP32 và STM32, không thì xung điều khiển servo không có mốc.

**Hiện trạng trên bàn thử (26/12):** đã có nguồn DC riêng, hiện chỉ cấp cho servo.

| Bo / Linh kiện | Lấy điện từ |
|---|---|
| 2 servo SG90 (dây đỏ +, dây nâu −) | **Nguồn DC riêng** (GND nguồn nối chung GND ESP32) |
| ESP32 | USB máy tính |
| Blue Pill | Cổng micro-USB |
| Bóng WS2812B | Chân `5V` của Blue Pill. Khi lắp đủ 6 bóng nên chuyển sang nguồn DC riêng (đường 1) |
| Cảm biến IR | Chân `3.3` của Blue Pill |
| OLED | Chân `3V3` của ESP32 |

Cảnh báo: nếu Blue Pill chỉ lấy điện từ chân 3.3 của ST-Link thì **chân 5V trên bo không có điện**, và bóng sẽ không chạy. Phải cắm micro-USB, hoặc nối chân 5V của ST-Link vào chân 5V của Blue Pill.

Lý do tách: SG90 lúc khởi động và lúc kẹt có thể rút tới khoảng 700 mi li ăm pe, gây sụt áp đủ để vi điều khiển khởi động lại. Triệu chứng điển hình là hệ thống chạy bình thường cho tới khi thanh chắn nhấc lên thì reset.

Tụ lọc cần có:

| Vị trí | Giá trị |
|---|---|
| Đầu vào mỗi đường nguồn | 470 mi crô fara |
| Sát chân nguồn mỗi vi điều khiển | 100 na nô fara |
| Sát bóng WS2812B đầu chuỗi mỗi nút | 1000 mi crô fara |

## 6. Ba chỗ không khớp mức điện áp

Đây là 3 lỗi dễ mắc nhất khi lắp. Ghi rõ để không phải gỡ ra làm lại.

### 6.1. ESP32 với mô-đun MAX485

MAX485 chạy ở 5 vôn, chân RO xuất ra mức 5 vôn. ESP32 không chịu được 5 vôn ở chân vào. Nối thẳng là hỏng chân.

Cách xử lý, theo thứ tự ưu tiên:

1. Dùng MAX3485 hoặc SN65HVD72 chạy ở 3,3 vôn cho phía ESP32. Kho tham chiếu thứ hai dùng SN65HVD72DR ở mức 3,3 vôn.
2. Nếu chỉ có MAX485, đặt mạch chia áp trên đường RO về ESP32: điện trở 1 ki lô ôm nối tiếp và 2 ki lô ôm xuống đất, cho ra khoảng 3,3 vôn.

Phía STM32 không có vấn đề này, vì chân nhận RO là PA10, thuộc nhóm chân chịu được 5 vôn (FT). Lưu ý: không phải mọi chân PA đều chịu 5 vôn, xem mục 6.3.

### 6.2. STM32 với bóng đèn WS2812B

WS2812 cấp nguồn 5 vôn thì ngưỡng nhận mức cao khoảng 3,5 vôn. Chân ra của STM32 chỉ 3,3 vôn, nằm dưới ngưỡng. Mạch có thể chạy lúc thử rồi chập chờn lúc lắp xong.

Cách xử lý:

1. Dùng mạch nâng mức, ví dụ 74AHCT125, một cổng đệm cho đường dữ liệu.
2. Hoặc cấp cho bóng khoảng 4,5 vôn thay vì 5 vôn, bằng cách mắc nối tiếp 1 đi ốt trên đường nguồn của bóng, hạ ngưỡng xuống khoảng 3,15 vôn.
3. Hoặc dùng chế độ open-drain: lắp điện trở 1 kΩ từ DIN lên 5V, rồi nạp bản `WS2812_OPEN_DRAIN=1`. PB7 là chân FT nên chịu được mức 5 V này.

**Thực tế 22/12:** bóng WS2812B rời cấp 5 V, **nối thẳng PB7, không đệm, không điện trở kéo**, vẫn nhận đúng màu (nháy đỏ, xanh lá, xanh dương, đổi màu theo cảm biến). Vì vậy bỏ 74AHCT125. Khi nối thêm bóng mà bóng đầu chập chờn hoặc sai màu, dùng cách 3 trước.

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
| Mã lệnh | 1 byte | 0x01 hỏi trạng thái, 0x02 đặt đèn, 0x11 trả lời trạng thái (theo `sim/rs485_protocol.h`) |
| Độ dài | 1 byte | 0 đến 64 |
| Dữ liệu | 0 đến 64 byte |  |
| Mã kiểm tra | 2 byte | CRC-16 kiểu MODBUS, byte thấp trước |

Tham số đường truyền: 115200 bit trên giây, 8 bit dữ liệu, không kiểm chẵn lẻ, 1 bit dừng.

Chu kỳ quét: 500 mi li giây theo thiết kế. Từ 22/12, firmware ESP32 hỏi mỗi 100 ms (`BUS_PERIOD_MS` trong `config.h`) để đèn đổi nhanh hơn. Bộ điều khiển hỏi lần lượt từng nút, chờ trả lời. Nút không trả lời quá 15 giây thì toàn bộ đèn của nút đó chuyển trắng mờ và biển cổng ngừng tính số ô của khu đó.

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

| Bước | Việc | Tình trạng (28/12) |
|---|---|---|
| 1 | Cấp nguồn cho từng bo riêng lẻ, đo điện áp tại chân nguồn mỗi bo, xác nhận 5 V và 3,3 V | ✅ |
| 2 | Nạp chương trình cho cả 3 bo, xác nhận nạp được và chạy được | ✅ 21/12 |
| 3 | Nối bus giữa ESP32 và 1 nút, chưa gắn cảm biến. Gửi khung hỏi, xác nhận khung trả lời đúng mã kiểm tra | ✅ Nối thẳng UART, khoảng 22,5 ms/vòng |
| 4 | Nối nút thứ hai vào bus (UART Open-Drain, không cần trở kết cuối), chạy vòng quét 2 nút | ✅ 27/12, ~4 ms/vòng, 0 lỗi |
| 5 | Gắn 1 cảm biến hồng ngoại, vặn biến trở tới khi phát hiện đúng ở khoảng 7 cm, ghi lại vị trí biến trở | ✅ Ô 1 (`PA0/PA1`). Chưa đo đúng 7 cm trên sàn |
| 6 | Gắn nốt các cảm biến còn lại (12 cái cho 6 ô), vặn theo vị trí đã ghi, kiểm từng cái | ✅ Khu A đủ 6 IR (27/12). ⚠️ Khu B: IR ô 1 cần chỉnh/thay |
| 7 | Gắn đèn: bóng WS2812B rời nối tiếp vào PB7 | ✅ Khu A đủ 3 bóng (27/12). 🔧 Khu B chưa thử đủ 3 bóng |
| 8 | Gắn servo, kiểm trên đường nguồn tách riêng, quan sát điện áp đường 1 lúc servo khởi động | ✅ Servo chạy bằng nguồn DC riêng, ESP32 không reset. Chưa đo bằng đồng hồ |
| 9 | Gắn VL53L0X và màn hình lên I2C, quét địa chỉ xác nhận thấy cả 2 thiết bị (VL53L0X mặc định 0x29) | ✅ OLED `0x3C`, VL53L0X `0x29` (27/12) |
| 10 | Chạy toàn hệ thống, đối chiếu trạng thái máy báo với quan sát trực tiếp 100 lượt | ⏳ |

## 10. Việc cần quyết khi có linh kiện trong tay

| Việc | Cách xác định |
|---|---|
| Vị trí biến trở của mô-đun hồng ngoại | Vặn tới khi phát hiện ổn định ở 7 cm, ghi lại |
| Hiệu quả của ống thu hẹp chùm tia | Lắp ống đen dài 15 mi li mét, đo lại tỉ lệ nhiễu chéo giữa 2 cảm biến cùng ô |
| Số mẫu bộ lọc trung vị | Đo mức nhiễu thực tế, nếu 3 mẫu chưa đủ thì tăng lên 5 |
| Thời gian ổn định 5 giây | Đếm số lần đổi trạng thái sai trong 100 lượt, điều chỉnh |
| Ba ngưỡng dẫn dừng 90 cm, 30 cm | Quy về tỉ lệ 1:64 của mô hình, kiểm bằng VL53L0X thật |
