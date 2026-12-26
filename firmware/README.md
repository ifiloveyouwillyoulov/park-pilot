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

## Tình trạng nạp (cập nhật 26/12/2026)

Bảng chân và tình trạng từng dây nối: `../03-PHAN-CUNG.md` mục 0, 3, 4.

| Nhãn | Flash | Code đã nạp | Thử bus với ESP32 | Ghi chú |
|---|---|---|---|---|
| **A** | 128 KB | ⚠️ bo Khu A đang trên bàn chạy `node_b` (địa chỉ 2, đèn `PB7`) | ✅ hiện ở `nut 2`, ô 4–6 | Nạp lại `node_a` khi có ST-Link (đang cho mượn) |
| **B** | 128 KB | `node_b` (địa chỉ 2) | ✅ `nut 2 ONLINE FFF` | Đã giao thành viên khác |
| Dự phòng | 64 KB | `node_a` (bản cũ) | ❌ PA10 không nhận được byte nào | Chưa rõ do dây hay chân hỏng; không lắp vào mô hình |
| ESP32 | (chưa đọc) | `esp32_master` | ✅ hỏi vòng, đặt đèn, báo mất nút đều đúng | Vietduino, CH340, MAC `8C:94:DF:6D:90:D4` |

- 2 bo A và B **trông giống hệt nhau** và đều là chip clone: thanh ghi UID (`0x1FFFF7E8`) đọc ra toàn 0, nên không phân biệt được bằng số hiệu chip. **Phải dán nhãn A/B lên bo** để không lẫn.
- Lẫn bo thì cắm ST-Link và đọc byte địa chỉ nút (`g_node`; địa chỉ RAM đổi theo bản build, tra bằng `arm-none-eabi-nm .pio/build/node_a/firmware.elf | grep g_node`, bản 22/12 là `0x20000278`): `01` là A, `02` là B.

Cách thử bus không cần mô-đun RS-485 (chỉ 1 nút một lúc): ESP32 GPIO17 → PA10, GPIO16 ← PA9, GND chung. STM32 lấy nguồn từ micro-USB hoặc ST-Link, **không nối 3V3/5V giữa 2 bo**. Nối đúng thì trong ~1 s log ESP32 chuyển nút đó sang `ONLINE FFF` và chu kỳ bus giảm từ ~40,5 ms xuống ~22,5 ms.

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
| Bus RS-485 | `bus_master.cpp` | Hỏi 2 nút mỗi 100 ms (`BUS_PERIOD_MS`; thiết kế 500 ms), chu kỳ ≤ 50 ms, watchdog 15 s (Bảng 2.7, 2.10). Mã lệnh `0x01` hỏi, `0x02` đặt đèn, `0x11` trả lời |
| Cổng và chỉ định ô | `gate.cpp` | Có xe ở cổng vào thì tính hàm chi phí (0,35/0,35/0,15/0,15), giữ chỗ 60 s, mở servo 667→1667 µs, bật mũi tên. Hết chỗ thì giữ thanh chắn đóng (mục 4.5) |
| Biển cổng | `display.cpp` | Số ô trống từng khu. Khu mất liên lạc hiện `--` và không được cộng vào tổng. Tự nhận LCD 16x2 (0x27/0x3F) hoặc OLED SSD1306 (0x3C/0x3D). Bản lắp dùng OLED SSD1306 (`0x3C`, đã thử 23/12) |
| Dẫn dừng | `guide.cpp` | VL53L0X 30 ms. Xanh trên 90 mm, cam 30–90 mm, đỏ dưới 30 mm |
| Giám sát | `telemetry.cpp` | JSON lên `parkpilot/status` khi có thay đổi; cảnh báo đỗ lệch hoặc mất nút lên `parkpilot/alert`; Last Will lên `parkpilot/online` |

Chân, ngưỡng và trọng số nằm hết trong `src/esp32_master/config.h`.

**MQTT:** chép `src/esp32_master/secrets.example.h` thành `secrets.h` rồi điền Wi-Fi
và broker. Thiếu tệp này thì MQTT tắt, các khối còn lại vẫn chạy. `secrets.h` đã
nằm trong `.gitignore`.

**Thử khi chưa lắp cảm biến:** mở `pio device monitor -e esp32_master` rồi gõ `i`
(giả xe vào), `o` (giả xe ra), `s` (in trạng thái), `r` (khởi động lại), `4` (thử riêng OLED: sáng hết → chữ to → đảo màu 3 lần → đếm 3-2-1).

**Thử servo** (SG90: cam → GPIO18 cổng vào / GPIO19 cổng ra, đỏ → **+ nguồn DC riêng**, nâu → **− nguồn DC**, GND nguồn nối chung GND ESP32):
`1` / `2` mở thẳng cổng vào / ra rồi tự hạ sau 1,5 s (bỏ qua bước chọn ô, dùng được cả
khi chưa nối nút); `3` quay cả 2 servo hết dải 0° → 180° hai lần rồi về vị trí đóng.
Vị trí đóng 667 µs, mở 1667 µs (`SERVO_CLOSED_US`, `SERVO_OPEN_US` trong `config.h`).
Luôn cấp servo từ nguồn DC riêng, không lấy từ chân 5V/VIN của ESP32 (đã thử 21/12, không reset); log báo `BROWNOUT` là sụt áp.

## Biết bo còn sống không

| Bo | Bình thường | Có vấn đề |
|---|---|---|
| ESP32 | Đèn GPIO2 nháy 1 Hz, mỗi 5 s in một dòng trạng thái, MQTT `parkpilot/online` = `1` | Đèn đứng yên là treo. Task watchdog 8 s sẽ tự khởi động lại, rồi in `Ly do khoi dong: TASK_WDT`. `BROWNOUT` là sụt áp, xem nguồn servo. `parkpilot/online` = `0` là ESP32 đã mất kết nối |
| Blue Pill | Đèn PC13 nháy 1 Hz | Nháy nhanh 5 Hz là quá 15 s không nghe ESP32 hỏi. Đứng yên là nút treo, IWDG 4 s sẽ tự khởi động lại |

Bo ESP32 khác `esp32dev` mà đèn không nằm ở GPIO2 thì thêm
`-DPIN_HEARTBEAT=<chân>` vào `build_flags` của `esp32_master`.

## Đèn WS2812B (nút STM32)

`src/bluepill_node/ws2812.cpp`: TIM4 PWM 800 kHz; DMA1 kênh 7 (yêu cầu TIM4_UP) chép
độ rộng xung từng bit vào `CCRx`, CPU không phải đợi. Bit 0 = 0,28 µs, bit 1 = 0,75 µs
(20/54 trên 90 nhịp ở 72 MHz), im ≥ 300 µs để chốt.

Chân ra chọn bằng `WS2812_TIM_CH` trong `platformio.ini`: 1 = PB6, **2 = PB7 (đang
dùng từ 22/12)**, 3 = PB8, 4 = PB9.

Linh kiện thật là **bóng WS2812B rời** trên mạch nhỏ 6 chân (`GND DIN 5V` / `GND DOUT 5V`),
nối tiếp DOUT → DIN. Nối thẳng PB7 → DIN bóng 1, 5V và GND đi thẳng qua các bóng.
Không cần 74AHCT125 (đã chạy 22/12). Bóng chập chờn thì lắp 1 kΩ từ DIN lên 5V và
nạp `WS2812_OPEN_DRAIN=1`. Khi lắp đủ bóng, lấy 5 V từ nguồn DC riêng, tụ 1000 µF.

Bảng chia bóng hiện tại vẫn theo thanh 8 bóng (`SLOT_LED`, `WS2812_NLED 8`):

| Bóng | 0–1 | 2 | 3–4 | 5 | 6–7 |
|---|---|---|---|---|---|
| Ô | ô 1 | tắt (vạch ngăn) | ô 2 | tắt | ô 3 |

Với 3 bóng rời thì bóng 2 lặp lại ô 1, bóng 3 tắt. **Việc cần làm khi có ST-Link:** đổi
sang `WS2812_NLED 3`, `SLOT_LED = {0}, {1}, {2}` rồi nạp lại.

Màu (độ sáng ~15 %): trống = xanh, giữ chỗ = xanh nháy 2 Hz, có xe = đỏ, đỗ lệch =
vàng, mất liên lạc = trắng mờ (sau 15 s không có ESP32 hỏi; **không phải lỗi bóng**).
Đổi màu ở `LED_RGB` trong `main.cpp`. Khung được gửi lại mỗi 1 s dù không đổi màu.
Lúc khởi động nút tự thử đỏ → xanh lá → xanh dương, mỗi màu 1 s.

Thử đèn khi chưa có ESP32: ghi `1` vào biến `g_ws_cmd` qua ST-Link, nút nháy 3 lần đỏ,
3 lần xanh lá, 3 lần xanh dương (`2` = giữ màu `g_ws_rgb` 10 s).

## Chưa làm

- Đèn: đã chạy với bóng WS2812B thật trên PB7 (22/12), còn đổi bảng chia sang 3 bóng/nút.
- Chưa có thiết bị nhập loại xe (Bảng 2.1). Mọi xe đều coi là loại 1, và mã lõi
  chưa có trường loại ô.
- **Chân giả định** (đã ghi trong `03-PHAN-CUNG.md` mục 3, chưa lắp): mũi tên trái/phải/thẳng ở
  GPIO26/27/32, đèn dẫn dừng xanh/cam/đỏ ở GPIO33/13/14. Ngưỡng dẫn dừng giả định
  tỉ lệ 1:10.
- Cảm biến tích cực mức thấp (`SENSOR_ACTIVE_LOW=1`): đã đúng với mô-đun IR thật (22/12).
