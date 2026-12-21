# firmware — nạp ParkPilot lên phần cứng thật (PlatformIO)

Mã lõi không chép sang đây. `add_core.py` biên dịch thẳng 5 mô-đun trong `../sim`
(`rs485_protocol`, `slot_fsm`, `bus_node`, `park_graph`, `allocator`), nên phần cứng
chạy đúng mã đã qua `make test`.

| Môi trường | Bo | Nạp qua | Vai trò |
|---|---|---|---|
| `esp32_master` | ESP32 (`esp32dev`) | cáp USB | Bộ trung tâm, chủ bus (6 ô tổng) |
| `node_a` | STM32F103C8 Blue Pill | ST-Link V2 | Nút khu A (3 ô: `PA0–PA5`), địa chỉ 1 |
| `node_b` | STM32F103C8 Blue Pill | ST-Link V2 | Nút khu B (3 ô: `PA0–PA5`), địa chỉ 2 |

## Lệnh

Trong VS Code dùng thanh PlatformIO. Ngoài terminal, `pio` nằm ở
`~/.platformio/penv/bin/pio`.

```bash
cd firmware
pio run                                   # build cả 3
pio device list                           # xem máy có thấy bo không
pio run -e esp32_master -t upload         # nạp ESP32
pio device monitor -e esp32_master        # xem nhật ký ESP32
pio run -e node_a -t upload               # nạp nút A (cắm ST-Link)
```

## Tình trạng nạp (cập nhật 21/12/2026)

| Nhãn | Flash | Code đã nạp | Thử bus với ESP32 | Ghi chú |
|---|---|---|---|---|
| **A** | 128 KB | `node_a` (địa chỉ 1) | ✅ `nut 1 ONLINE FFF` | Bo mới, thay cho bo 64 KB |
| **B** | 128 KB | `node_b` (địa chỉ 2) | ✅ `nut 2 ONLINE FFF` | |
| Dự phòng | 64 KB | `node_a` (bản cũ) | ❌ PA10 không nhận được byte nào | Chưa rõ do dây hay chân hỏng; không lắp vào mô hình |
| ESP32 | (chưa đọc) | `esp32_master` | ✅ hỏi vòng, đặt đèn, báo mất nút đều đúng | Vietduino, CH340, MAC `8C:94:DF:6D:90:D4` |

- 2 bo A và B **trông giống hệt nhau** và đều là chip clone: thanh ghi UID (`0x1FFFF7E8`) đọc ra toàn 0, nên không phân biệt được bằng số hiệu chip. **Phải dán nhãn A/B lên bo** để không lẫn.
- Lẫn bo thì cắm ST-Link và đọc byte địa chỉ nút (`g_node`, ở `0x20000258` trong bản build hiện tại): `01` là A, `02` là B.

Cách thử bus khi chưa có MAX3485 (chỉ 1 nút một lúc): ESP32 GPIO17 → PA10, GPIO16 ← PA9, GND chung. STM32 lấy nguồn từ ST-Link, **không nối 3V3 giữa 2 bo**. Nối đúng thì trong ~1 s log ESP32 chuyển nút đó sang `ONLINE FFF` và chu kỳ bus giảm từ ~40,5 ms xuống ~22,5 ms.

Xem nhanh nút có chạy không khi chỉ có ST-Link (không cần nối gì thêm):

```bash
OCD=~/.platformio/packages/tool-openocd
$OCD/bin/openocd -s $OCD/openocd/scripts -f interface/stlink.cfg -f target/stm32f1x.cfg \
  -c init -c "mdw 0x4001100C" -c "sleep 120" -c "mdw 0x4001100C" -c shutdown
# Bit 13 (0x2000) đổi giữa 2 lần đọc là PC13 đang nháy, tức chương trình đang chạy.
```

## ESP32 làm gì (theo báo cáo Chương 2, 4)

| Khối | Tệp | Yêu cầu |
|---|---|---|
| Bus RS-485 | `bus_master.cpp` | Hỏi 2 nút mỗi 500 ms, chu kỳ ≤ 50 ms, watchdog 15 s (Bảng 2.7, 2.10) |
| Cổng và chỉ định ô | `gate.cpp` | Có xe ở cổng vào thì tính hàm chi phí (0,35/0,35/0,15/0,15), giữ chỗ 60 s, mở servo 1,0→2,0 ms, bật mũi tên. Hết chỗ thì giữ thanh chắn đóng (mục 4.5) |
| Biển cổng | `display.cpp` | Số ô trống từng khu. Khu mất liên lạc hiện `--` và không được cộng vào tổng. Tự nhận LCD 16x2 (0x27/0x3F) hoặc OLED SSD1306 (0x3C/0x3D) |
| Dẫn dừng | `guide.cpp` | VL53L0X 30 ms. Xanh trên 90 mm, cam 30–90 mm, đỏ dưới 30 mm |
| Giám sát | `telemetry.cpp` | JSON lên `parkpilot/status` khi có thay đổi; cảnh báo đỗ lệch hoặc mất nút lên `parkpilot/alert`; Last Will lên `parkpilot/online` |

Chân, ngưỡng và trọng số nằm hết trong `src/esp32_master/config.h`.

**MQTT:** chép `src/esp32_master/secrets.example.h` thành `secrets.h` rồi điền Wi-Fi
và broker. Thiếu tệp này thì MQTT tắt, các khối còn lại vẫn chạy. `secrets.h` đã
nằm trong `.gitignore`.

**Thử khi chưa lắp cảm biến:** mở `pio device monitor -e esp32_master` rồi gõ `i`
(giả xe vào), `o` (giả xe ra), `s` (in trạng thái), `r` (khởi động lại).

**Thử servo** (SG90: cam → GPIO18 cổng vào / GPIO19 cổng ra, đỏ → 5V/VIN, nâu → GND):
`1` / `2` mở thẳng cổng vào / ra rồi tự hạ sau 1,5 s (bỏ qua bước chọn ô, dùng được cả
khi chưa nối nút); `3` quay cả 2 servo hết dải 0° → 180° hai lần rồi về vị trí đóng.
Vị trí đóng 667 µs, mở 1667 µs (`SERVO_CLOSED_US`, `SERVO_OPEN_US` trong `config.h`).
Lắp cuối nên cấp 5 V riêng cho servo, chung GND; log báo `BROWNOUT` là sụt áp.

## Biết bo còn sống không

| Bo | Bình thường | Có vấn đề |
|---|---|---|
| ESP32 | Đèn GPIO2 nháy 1 Hz, mỗi 5 s in một dòng trạng thái, MQTT `parkpilot/online` = `1` | Đèn đứng yên là treo. Task watchdog 8 s sẽ tự khởi động lại, rồi in `Ly do khoi dong: TASK_WDT`. `BROWNOUT` là sụt áp, xem nguồn servo. `parkpilot/online` = `0` là ESP32 đã mất kết nối |
| Blue Pill | Đèn PC13 nháy 1 Hz | Nháy nhanh 5 Hz là quá 15 s không nghe ESP32 hỏi. Đứng yên là nút treo, IWDG 4 s sẽ tự khởi động lại |

Bo ESP32 khác `esp32dev` mà đèn không nằm ở GPIO2 thì thêm
`-DPIN_HEARTBEAT=<chân>` vào `build_flags` của `esp32_master`.

## Thanh đèn WS2812 (nút STM32)

`src/bluepill_node/ws2812.cpp`: PB6 = TIM4 kênh 1, PWM 800 kHz; DMA1 kênh 7 (yêu cầu
TIM4_UP) chép độ rộng xung từng bit vào `CCR1`, CPU không phải đợi. Bit 0 = 0,40 µs,
bit 1 = 0,80 µs (29/58 trên 90 nhịp ở 72 MHz). 1 khung 8 bóng ≈ 245 µs, sau đó im
≥ 300 µs để chốt.

| Bóng | 0–1 | 2 | 3–4 | 5 | 6–7 |
|---|---|---|---|---|---|
| Ô | ô 1 | tắt (vạch ngăn) | ô 2 | tắt | ô 3 |

Màu (độ sáng ~15 %, 8 bóng sáng hết ~70 mA): trống = xanh, giữ chỗ = xanh nháy 2 Hz,
có xe = đỏ, đỗ lệch = vàng, mất liên lạc = trắng mờ. Đổi cách chia bóng ở bảng
`SLOT_LED`, đổi màu ở `LED_RGB` trong `main.cpp`. Khung được gửi lại mỗi 1 s dù
không đổi màu.

Nối dây: PB6 → `74AHCT125` (cấp 5 V) → DIN của thanh; GND chung; tụ 1000 µF ở
nguồn thanh đèn. Thử nhanh không có 74AHCT125: nối thẳng PB6 → DIN, thường vẫn
chạy nếu thanh đèn cấp ~4,5–5 V và dây ngắn, nhưng không dùng cho bản lắp cuối.

## Chưa làm

- Thanh WS2812: đã có driver, đã kiểm tra thanh ghi trên bo A (21/12): TIM4 ARR = 89, CCR1 = 29/58, DMA1 kênh 7 gửi xong khung, bộ đệm đúng mã GRB, 1 khung/giây. **Chưa thử với thanh đèn thật** (chưa mua). 21/12: đã nạp bản có driver cho 1 bo nữa làm B (địa chỉ 2), kiểm tra thanh ghi đúng như bo A.
- Chưa có thiết bị nhập loại xe (Bảng 2.1). Mọi xe đều coi là loại 1, và mã lõi
  chưa có trường loại ô.
- **Chân giả định**, chưa có trong `03-PHAN-CUNG.md`: mũi tên trái/phải/thẳng ở
  GPIO26/27/32, đèn dẫn dừng xanh/cam/đỏ ở GPIO33/13/14. Ngưỡng dẫn dừng giả định
  tỉ lệ 1:10.
- Cảm biến mặc định tích cực mức thấp (`SENSOR_ACTIVE_LOW=1`). Đo mô-đun thật rồi
  sửa nếu ngược.
