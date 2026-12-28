# firmware — nạp ParkPilot lên phần cứng thật (PlatformIO)

Mã lõi không chép sang đây. `add_core.py` biên dịch thẳng 5 mô-đun trong `../sim`
(`rs485_protocol`, `slot_fsm`, `bus_node`, `park_graph`, `allocator`), nên phần cứng
chạy đúng mã đã qua `make test`.

| Môi trường | Bo | Nạp qua | Vai trò |
|---|---|---|---|
| `esp32_master` | ESP32 (`esp32dev`) | cáp USB | Bộ trung tâm, chủ bus (6 ô tổng) |
| `node_a` | STM32F103C8 Blue Pill | ST-Link V2 | Nút khu A (3 ô: `PA0–PA5`), địa chỉ 1 |
| `node_b` | STM32F103C8 Blue Pill | ST-Link V2 | Nút khu B (3 ô: `PA0–PA5`), địa chỉ 2 |
| `node_a_u3` | Blue Pill nhãn **A** | ST-Link V2 | **Bàn thử 2 nút (27/12):** địa chỉ 1, bus USART3 (`PB10` TX open-drain, `PB11` RX), nhật ký ra `PA9` |
| `node_b_od` | Blue Pill nhãn **B** | ST-Link V2 | **Bàn thử 2 nút (27/12):** địa chỉ 2, bus USART1 (`PA9` TX open-drain, `PA10` RX) |

`pio run` không tham số chỉ build 3 bản đầu. 2 bản bàn thử nạp bằng `-e node_a_u3` / `-e node_b_od`.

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
pio run -e node_a_u3 -t upload            # bàn thử 2 nút: bo A
pio run -e node_b_od -t upload            # bàn thử 2 nút: bo B
```

## Tình trạng nạp (cập nhật 28/12/2026)

Bảng chân và tình trạng từng dây nối: `../03-PHAN-CUNG.md` mục 0, 3, 4.

| Nhãn | Flash | Code đã nạp | Thử bus với ESP32 | Ghi chú |
|---|---|---|---|---|
| **A** | 128 KB | `node_a_u3` (địa chỉ 1, bus `B10/B11`) | ✅ `nut 1 ONLINE` | Đủ 6 IR + 3 bóng, cả 3 ô đúng |
| **B** | 128 KB | `node_b_od` (địa chỉ 2, bus `A9/A10`) | ✅ `nut 2 ONLINE` | IR ô 1 lỗi: `PA0` không thấy, `PA1` luôn thấy |
| Dự phòng | 64 KB | `node_a` (bản cũ) | ❌ PA10 không nhận được byte nào | Chưa rõ do dây hay chân hỏng (27/12 phát hiện lỗi giống vậy ở bo A là do mô-đun MAX485 đặt giữa đường); không lắp vào mô hình |
| ESP32 | (chưa đọc) | `esp32_master` | ✅ hỏi 2 nút, không lỗi, vòng ~4 ms | Vietduino, CH340, MAC `8C:94:DF:6D:90:D4` |

- 2 bo A và B **trông giống hệt nhau** và đều là chip clone: thanh ghi UID (`0x1FFFF7E8`) đọc ra toàn 0, nên không phân biệt được bằng số hiệu chip. **Phải dán nhãn A/B lên bo** để không lẫn.
- Lẫn bo thì cắm ST-Link và đọc byte địa chỉ nút `g_node` (bản 27/12 ở `0x20000268`; địa chỉ RAM đổi theo bản build, tra bằng `arm-none-eabi-nm .pio/build/node_a_u3/firmware.elf | grep g_node`): `01` là A, `02` là B.

**Nối bus không cần mô-đun RS-485.** STM32 lấy nguồn từ micro-USB hoặc ST-Link, **không nối 3V3/5V giữa các bo**, GND chung.

| ESP32 | Bo A (`node_a_u3`) | Bo B (`node_b_od`) |
|---|---|---|
| GPIO17 (TX) | → `B11` | → `A10` |
| GPIO16 (RX, ESP32 bật kéo lên) | ← `B10` | ← `A9` |
| GND | `G` | `G` |

- TX 2 nút nối chung một điểm về GPIO16, được vì cả 2 để open-drain. **Không nối chung TX khi còn bản thường** (`node_a`/`node_b`, đẩy kéo), 2 chân sẽ chập.
- 1 nút một mình: bản thường, GPIO17 → `PA10`, GPIO16 ← `PA9`.
- Bus hay lỗi thì thêm trở 4,7 kΩ từ GPIO16 lên 3V3.
- **Không đặt 1 mô-đun MAX485 ở giữa đường:** mô-đun cần 1 con ở mỗi đầu. Một con phía nút thì DE/RE (`PA8`) luôn thấp, bộ phát tắt, tín hiệu vào DI bị bỏ (đo 27/12: chân nhận của nút toàn 1).
- Nối đúng thì trong ~1 s log ESP32 chuyển nút sang `ONLINE`. Vòng hỏi: ~40 ms khi cả 2 nút vắng, ~22 ms khi 1 nút, ~4 ms khi đủ 2 nút.

**Kiểm dây bus (lệnh `5` của ESP32):** ESP32 bỏ UART, lái `GPIO17` lên/xuống 1 Hz trong 20 s rồi bật lại bus. Trong lúc đó đọc chân nhận của nút qua ST-Link (`mdw 0x40010808` → bit 10 là `PA10`; `mdw 0x40010C08` → bit 11 là `PB11`) hoặc đo đồng hồ: thấy 0/1 xen kẽ là dây thông, toàn 1 là hở.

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
| Cổng và chỉ định ô | `gate.cpp` | Có xe ở cổng vào thì tính hàm chi phí (0,35/0,35/0,15/0,15), giữ chỗ 60 s, mở servo 90° (cổng vào 667 → 1667 µs, cổng ra 1667 → 667 µs, chỉnh riêng trong `config.h`), bật mũi tên. Hết chỗ thì giữ thanh chắn đóng (mục 4.5) |
| Biển cổng | `display.cpp` | Số ô trống từng khu. Khu mất liên lạc hiện `--` và không được cộng vào tổng. Tự nhận LCD 16x2 (0x27/0x3F) hoặc OLED SSD1306 (0x3C/0x3D). Bản lắp dùng OLED SSD1306 (`0x3C`, đã thử 23/12). OLED (27/12): trên là **số chỗ còn lại** (chữ to, `HET CHO` / `LOI BUS`) + số trống Khu A/B; dưới là **mũi tên gợi ý TRAI (Khu A) / PHAI (Khu B)** theo ô hàm chi phí sẽ chọn cho xe kế tiếp; 15 s sau khi chỉ định ô thì ghi `vao o N`. 3 LED mũi tên không bắt buộc |
| Đèn giao thông dẫn dừng | `guide.cpp` | VL53L0X 30 ms, bù −12 mm. Đỏ ≤ 2,2 cm (DỪNG NGAY), vàng 2,2–4,2 cm (GIẢM TỐC), xanh > 4,2 cm (TIẾN VÀO / SẴN SÀNG). Chống nháy: trễ ngưỡng 4 mm + 3 lần đo liên tiếp. Chân đỏ/vàng/xanh = GPIO14/13/33 |
| Giám sát | `telemetry.cpp` | JSON lên `parkpilot/status` khi có thay đổi; cảnh báo đỗ lệch hoặc mất nút lên `parkpilot/alert`; Last Will lên `parkpilot/online` |

Chân, ngưỡng và trọng số nằm hết trong `src/esp32_master/config.h`.

**MQTT:** chép `src/esp32_master/secrets.example.h` thành `secrets.h` rồi điền Wi-Fi
và broker. Thiếu tệp này thì MQTT tắt, các khối còn lại vẫn chạy. `secrets.h` đã
nằm trong `.gitignore`.

**Thử khi chưa lắp cảm biến:** mở `pio device monitor -e esp32_master` rồi gõ `i`
(giả xe vào), `o` (giả xe ra), `s` (in trạng thái), `r` (khởi động lại), `4` (thử riêng OLED: sáng hết → chữ to → đảo màu 3 lần → đếm 3-2-1 → 3 mũi tên), `5` (kiểm dây bus, xem trên), `7` (đọc thô mức điện IR D23/D25 mỗi 200 ms trong 15 s), `6` (ép chế độ thử cổng: IR cổng vào thấy xe là mở thẳng servo, bỏ qua bước chọn ô). **Khi không có nút nào trên bus** (sau 15 s đầu), cổng vào **tự** chạy kiểu này như barie thường, không cần gõ `6`. Mỗi lần IR cổng đổi trạng thái ESP32 in `IR GPIO23: THAY XE / het xe`.

**Thử servo** (SG90: cam → GPIO18 cổng vào / GPIO19 cổng ra, đỏ → **+ nguồn DC riêng**, nâu → **− nguồn DC**, GND nguồn nối chung GND ESP32):
`1` / `2` mở thẳng cổng vào / ra rồi 2 s sau tự về vị trí nghỉ (bỏ qua bước chọn ô, dùng được cả
khi chưa nối nút); `3` quay cả 2 servo hết dải 0° → 180° hai lần rồi về vị trí đóng.
Từng servo có vị trí nghỉ/mở riêng (`SERVO_IN_CLOSED_US/OPEN_US`, `SERVO_OUT_CLOSED_US/OPEN_US` trong `config.h`): cổng vào nghỉ 667 → mở 1667 µs, cổng ra nghỉ 1667 → mở 667 µs (cả 2 đã chỉnh theo thử thật 27/12). Tráo 2 số của một servo để đổi chiều.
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

Bảng chia bóng (`SLOT_LED`, `WS2812_NLED 3`, sửa 27/12): 1 bóng/ô, tính từ bóng nối vào `PB7`.

| Bóng | 0 (nối `PB7`) | 1 | 2 |
|---|---|---|---|
| Ô | ô 1 | ô 2 | ô 3 |

Đã nạp cả 2 bo (27/12).

Màu (độ sáng ~15 %): trống = xanh, giữ chỗ = xanh nháy 2 Hz, có xe = đỏ, đỗ lệch =
vàng, mất liên lạc = trắng mờ (sau 15 s không có ESP32 hỏi; **không phải lỗi bóng**).
Đổi màu ở `LED_RGB` trong `main.cpp`. Khung được gửi lại mỗi 1 s dù không đổi màu.
Lúc khởi động nút tự thử đỏ → xanh lá → xanh dương, mỗi màu 1 s.

Thử đèn khi chưa có ESP32: ghi `1` vào biến `g_ws_cmd` qua ST-Link, nút nháy 3 lần đỏ,
3 lần xanh lá, 3 lần xanh dương (`2` = giữ màu `g_ws_rgb` 10 s).

## Chưa làm

- RS-485 vi sai: đã chốt không lắp trên mô hình 1:64, để dành cho PCB Bước 8. Khi lắp bộ thu phát phải nạp lại bản TX đẩy kéo.
- Chưa thử Wi-Fi/MQTT với broker thật (chưa tạo `secrets.h`).
- Khu B: IR ô 1 lỗi, 3 bóng đèn chưa thử đủ.
- Chưa có thiết bị nhập loại xe (Bảng 2.1). Mọi xe đều coi là loại 1, và mã lõi
  chưa có trường loại ô.
- 3 LED mũi tên trái/phải/thẳng ở GPIO26/27/32: chưa lắp, không bắt buộc vì mũi tên đã có trên OLED.
- Đèn giao thông (GPIO33/13/14) và ngưỡng 2,2 / 4,2 / 6,5 cm đã chạy với VL53L0X thật ngày 27/12; sai số dừng xe chưa đo bằng thước kẹp.
- Cảm biến tích cực mức thấp (`SENSOR_ACTIVE_LOW=1`): đã đúng với mô-đun IR thật (22/12).
