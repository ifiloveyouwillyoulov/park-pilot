# Việc còn lại & Cẩm nang bàn giao / bảo vệ (cập nhật 21/12/2026)

Tài liệu tổng hợp danh sách việc phần cứng còn lại để các thành viên trong nhóm kéo Git về làm tiếp, kèm bảng phân công trình bày, đối chiếu tiêu chí đánh giá và câu hỏi phản biện.

## 1. Checklist phần cứng & tích hợp (cập nhật 27/12/2026)

Bảng chân và tình trạng từng dây nối: `03-PHAN-CUNG.md` mục 0, 3, 4.

### Đã hoàn thành
1. [x] Khởi tạo kho Git `park-pilot` và đồng bộ toàn bộ mã nguồn, báo cáo, slide, firmware lên nhánh `main` tại https://github.com/ifiloveyouwillyoulov/park-pilot.
2. [x] Hoàn thiện mã lõi C99 chuẩn MISRA-C + giao tiếp chủ–tớ RS-485 trong `sim/` (quy mô 6 ô: 2 khu × 3 ô), biên dịch sạch `-Wall -Wextra -Werror -std=c99`, đạt **29/29 PASS** (`make test`), đầy đủ chế độ `--bus`, `--fsm`, `--random`, `--peak`, `--sweep` và `make demo`.
3. [x] Hoàn thiện báo cáo Word (`Bao-cao-ParkPilot-Nhom17.docx`) và bộ Slide (`Slide-ParkPilot-Nhom17.pptx` 47 trang + `Slide-ParkPilot-Nhom17-Canva.pptx`/`.pdf`) đồng bộ sang số liệu bản 6 ô.
4. [x] Dựng project PlatformIO `firmware/` dùng chung trực tiếp 5 mô-đun lõi từ `sim/`, build sạch cả 3 môi trường (`esp32_master`, `node_a`, `node_b`).
5. [x] Nạp thành công cả 3 mạch thật: **Vietduino ESP32** (`esp32_master`), **STM32 Blue Pill Khu A** (`node_a`, địa chỉ 1, 128 KB) và **STM32 Blue Pill Khu B** (`node_b`, địa chỉ 2, 128 KB). *(Bo 64 KB cũ lỗi chân nhận `PA10` đã tách riêng làm dự phòng).*
6. [x] Kiểm chứng giao tiếp bus thật giữa ESP32 và từng nút STM32 (nối thẳng UART, không mô-đun: `GPIO17→A10`, `GPIO16←A9`, `GND`): nút được nối lên `ONLINE FFF`, chu kỳ quét ~22,5 ms, nhận lệnh `SET_LED` đổi màu đúng; nút tháo ra sau 15 s chuyển `OFFLINE XXX` đúng thiết kế watchdog.
7. [x] Driver WS2812 (TIM4 + DMA1 kênh 7) kiểm tra qua SWD: PWM 800 kHz (`ARR=89`), bit 0/1 = `20/54` nhịp (0,28/0,75 µs). **22/12 đổi chân dữ liệu sang `PB7`** (`WS2812_TIM_CH=2`) và đổi linh kiện sang **bóng WS2812B rời** (mạch nhỏ 6 chân), nối thẳng không đệm 74AHCT125: bóng nháy đúng đỏ/xanh lá/xanh dương theo lệnh.
8. [x] 22/12: chạy trọn vòng **cảm biến IR ô 1 (`PA0/PA1`, 3,3 V) → STM32 → ESP32 → lệnh đèn → bóng WS2812B** trên bo Khu A; ESP32 hạ chu kỳ hỏi xuống 100 ms (`BUS_PERIOD_MS`).
9. [x] 21/12: 2 servo SG90 (`GPIO18/19`) chạy bằng **nguồn DC riêng** (GND chung với ESP32), không reset; đóng 667 µs, mở 1667 µs.
10. [x] 23/12: OLED SSD1306 0,96" trên `GPIO21/22` nhận ở `0x3C`, lệnh thử `4` chạy đủ.
11. [x] 27/12: Khu A đủ 6 IR (`PA0–PA5`) + 3 bóng (1 bóng/ô), cả 3 ô ra đúng trống/có xe/đỗ lệch.
12. [x] 27/12: **2 nút chạy chung bus** nối thẳng UART, TX open-drain (`node_a_u3` bus `B10/B11`, `node_b_od` bus `A9/A10`): cả 2 ONLINE, không lỗi, vòng hỏi ~4 ms. Lệnh `5` của ESP32 để kiểm dây bus.

### Việc cần làm tiếp (cho thành viên nhận bàn giao)
1. [ ] **Khu B: chỉnh/thay IR ô 1.** `PA0` không bao giờ thấy, `PA1` luôn thấy (đọc qua ST-Link 27/12), nên ô 1 kẹt đỗ lệch. Kiểm đèn báo trên mạch IR, vặn biến trở, hoặc thay; sau đó che thử đủ 3 ô Khu B.
2. [ ] **Bus RS-485 thật (khi bảo vệ cần dây dài):**
   - Mới có **1 mô-đun MAX485**, cần 3: 1 mô-đun 3,3 V cho ESP32 (`GPIO17`→DI, `GPIO16`←RO, `GPIO4`→DE+RE) và 1 `MAX485` cho mỗi nút (DI/RO vào chân bus của nút, `PA8`→DE+RE), nối chung `GND`, 2 trở `120 Ω` ở 2 đầu mút bus.
   - **Không đặt 1 mô-đun ở giữa** (đã thử 27/12: chặn tín hiệu). Khi lắp RS-485 thì nạp lại bản thường (`node_a`/`node_b`, TX đẩy kéo); Khu A nếu vẫn dùng `B10/B11` thì cần thêm bản `node_a_u3` không open-drain.
3. [ ] **Chỉnh cảm biến khi lên mô hình:** IR cấp **3,3 V** (chân `PA0–PA7` không chịu 5 V), vặn biến trở nhận xe ở ~7 cm. Nhóm có khoảng 14–16 module IR (cần 12 ô + 2 cổng).
4. [ ] **Nguồn bóng khi lắp đủ 6 bóng:** lấy 5 V từ **nguồn DC riêng** thay vì chân 5V của Blue Pill, kèm tụ `1000 µF`, GND chung.
5. [ ] **Đấu nốt ngoại vi phía bộ trung tâm ESP32:**
   - Cảm biến khoảng cách `VL53L0X` (`0x29`) chung I2C với OLED trên `GPIO21` (SDA) / `GPIO22` (SCL).
   - 2 cảm biến IR cổng vào/ra (`GPIO23`, `GPIO25`), cấp 3,3 V, nối thẳng không cần chia áp.
   - Servo: xác nhận chiều quay khi gắn thanh chắn, sửa Bảng 2.2 báo cáo (đang ghi 1000/2000 µs).
6. [ ] **Chốt các chân GPIO giả định trên ESP32:**
   - Xác nhận chân thực tế cho đèn mũi tên nút giao (`GPIO26/27/32`) và đèn dẫn dừng 3 vùng (`GPIO33/13/14`) đang đánh dấu `GIẢ ĐỊNH` trong `firmware/src/esp32_master/config.h`, rồi ghi chính thức vào mục 3 của `03-PHAN-CUNG.md`.
7. [ ] **Cấu hình MQTT & hoàn thiện mô hình 1:64:**
   - Chép `firmware/src/esp32_master/secrets.example.h` thành `secrets.h` để thử Wi-Fi/MQTT (`parkpilot/status`, `parkpilot/alert`, `parkpilot/online`).
   - Lắp toàn bộ lên sàn mô hình 6 ô (tỉ lệ 1:64, xe Hot Wheels) và đo kiểm thực nghiệm.
8. [ ] **Quản trị kho Git & hồ sơ nhóm:**
   - Đảm bảo đã mời đủ 3 thành viên (Hy, Lâm, Hiệp) vào **Settings → Collaborators** trên GitHub để mỗi bạn tự `git pull` / `git push` phần việc của mình.
   - Giữ nhãn dán **A** và **B** trên 2 bo STM32 128 KB (chip clone có UID = 0 nên không phân biệt được qua UID; nếu lẫn thì đọc byte đầu biến `g_node` qua ST-Link: `01` = A, `02` = B). Bo A chạy bus trên `B10/B11`, bo B trên `A9/A10`.

---

## 2. Phân công trình bày

| Thành viên | MSSV | Vai trò | Trình bày phần |
|---|---|---|---|
| Lê Tuấn Minh | 202414936 | Nhóm trưởng, thuật toán điều phối | Kiến trúc, hàm chi phí, kết quả so sánh |
| Võ Phan Phượng Hy | 202414919 | Truyền thông | Bus RS-485, khung truyền, CRC-16 |
| Vũ Thành Lâm | 202414929 | Cảm biến và lớp lõi | Máy trạng thái, lọc nhiễu, MISRA-C |
| Trần Minh Hiệp | 202414909 | Phần cứng và mô hình | Khảo sát thị trường, linh kiện, sơ đồ mạch |

## 3. Đối chiếu 6 tiêu chí đánh giá

| Tiêu chí | Trạng thái (cập nhật 21/12) |
|---|---|
| 1. Phân chia công việc, ai trình bày phần nấy | **Xong:** Đã điền đủ 4 thành viên vào trang bìa & Bảng 7.3 báo cáo, Slide 1, 2, 32 và gắn nhãn người trình bày trên thanh Navy của cả 31 slide nội dung |
| 2. Khảo sát sản phẩm, bài báo, github, ưu nhược điểm | **Xong:** Báo cáo (Chương 1, 3) & Slide 5–7, 12–15 có đầy đủ bảng phân tích ưu/nhược điểm |
| 3. Mục tiêu, yêu cầu chức năng và phi chức năng, spec | **Xong:** Báo cáo Chương 2 & Slide 17–21 |
| 4. Tập trung kiến trúc đề xuất | **Xong:** Cụm slide kiến trúc (Slide 8–11 phần cứng & 3 điểm khớp áp, Slide 16 giao thức RS-485, Slide 24–29 kiến trúc 4 tầng, 7 mô-đun, 3 giao diện chốt & hàm chi phí) |
| 5. Mỗi SV chạy mô phỏng và sửa code tại chỗ | **Xong mã nguồn:** `sim/` có chế độ trình diễn riêng cho từng bạn (`--bus` cho Hy, `--fsm` cho Lâm, `./sim`/`--random`/`--peak`/`--sweep` cho Minh; `make test` đạt **29/29 PASS**) |
| 6. Phần cứng & tích hợp thực tế | **Đã nạp & chạy 3 bo vi điều khiển:** `firmware/` PlatformIO dùng chung mã lõi `sim/`, đã nạp ESP32 + 2 nút STM32, chạy thông giao tiếp bus UART & driver WS2812 TIM4+DMA; đang chờ lắp ngoại vi còn lại |

## 4. Mỗi người cần hiểu gì về code

Thầy sẽ hỏi từng người về phần của mình và yêu cầu chạy/sửa trực tiếp trên máy cá nhân.

- **Minh (`sim/allocator.c`, `sim/park_graph.c`, `sim/sim_main.c`):** Hàm `alloc_cost`. Vì sao nhân 1000 rồi giữ số nguyên. Vì sao phải chuẩn hoá từng thành phần trước khi cộng có trọng số. Hàm `choose_g` khác `choose_parkpilot` ở chỗ nào. Cách đổi trọng số trực tiếp `./sim --w1 ... --w2 ... --w3 ... --w4 ...` và giải thích tổng tối ưu `44,8 + 30,5 = 75,3 cm/xe` (262 bộ đồng hạng khi chạy `--sweep`).
- **Hy (`sim/rs485_protocol.c`, `sim/bus_node.c`):** Hàm `spg_crc16_modbus`, `spg_encode_frame`, `spg_decode_frame`, `node_on_frame` và `master_watchdog`. Vì sao đa thức là `0xA001` (vector chuẩn `"123456789"` → `0x4B37`). Vì sao byte thấp của CRC đi trước. Vì sao kho gốc thiếu hàm mã hoá nên nút không trả lời được. Cơ chế gửi kèm 3 bit màu đèn trong khung `0x11` và watchdog 15 giây.
- **Lâm (`sim/slot_fsm.c`, `sim/test_all.c`):** Hàm `slot_init` và `slot_tick`. Vì sao cần bộ lọc trung vị 3/5 mẫu trước máy trạng thái. Vì sao cần thêm bộ đếm thời gian ổn định 5 giây (`SLOT_SETTLE_MS = 5000`). Ba mô-đun nào nằm trong phạm vi MISRA-C (`rs485_protocol`, `slot_fsm`, `allocator`) và vì sao.
- **Hiệp (`03-PHAN-CUNG.md` mục 3, 4, 6 & Slide 5–11):** Bảng chân ESP32 và STM32 Blue Pill (vì sao loại Arduino Nano). Hai đường nguồn 5 V tách riêng tránh sụt áp servo SG90. Ba chỗ không khớp mức điện áp 5 V / 3,3 V và cách xử lý. Vì sao chọn bộ kit thay vì làm mạch in.

## 5. Số liệu để trình bày (đã cập nhật quy mô 6 ô: 2 khu × 3 ô)

Chạy `./sim` trong thư mục `sim` (in 1 chữ số thập phân, tính `%` trên tổng cả phiên) cho ra:

| Chính sách | Lái mỗi xe | Đi bộ mỗi xe | Tổng mỗi xe | Lệch tải | Chờ |
|---|---|---|---|---|---|
| ParkPilot | 44,8 cm | 30,5 cm | 75,3 cm | 2 xe | 54 s |
| Đối chứng G | 47,0 cm | 31,0 cm | 78,0 cm | 2 xe | 61 s |

- Quãng lái giảm **4,7%**, đi bộ giảm **1,7%**, tổng giảm **3,5%** (2258 cm vs 2340 cm), lệch tải giữ nguyên 2 xe, thời gian chờ giảm từ 61 s xuống 54 s.
- `--sweep` (1771 bộ trọng số): **1390/1771 bộ thắng G**; **262 bộ** đạt tối ưu 2258 cm (75,3 cm/xe), trong đó có ngay bộ mặc định `350/350/150/150` (**+0,0%** so với tối ưu).
- `--random 1000`: ParkPilot thắng **579**, hoà **163**, thua **258** (cộng dồn giảm **0,3%**).
- `--peak` (xe tới dồn từng đợt 5 chiếc): tổng quãng cao hơn G **0,5%** (đi bộ vẫn giảm 1,5%).
- `--bus`: vét cạn đảo 1–2 bit khung 10 byte (3 ô/nút) bắt **3240/3240 (100%)**.
- `--fsm`: ổn định 2 s (vào/ra) & 5 s (đỗ lệch) → trễ TB **2005 ms ≤ 3 s**, báo sai **0,0%** ở nhiễu 2%.
- `make test`: **29/29 PASS**.

## 6. Câu hỏi khó có thể gặp, và câu trả lời thật

Hỏi: phần cứng hiện đã chạy được đến đâu.
Trả lời: nhóm đã dựng `firmware/` trên PlatformIO dùng chung trực tiếp 5 mô-đun lõi C99/MISRA-C từ `sim/`, đã nạp chạy trên cả 3 bo vi điều khiển thật (Vietduino ESP32 và 2 nút STM32 Blue Pill Khu A, Khu B), kiểm chứng giao tiếp khung + CRC-16 + lệnh đèn + watchdog 15 s trên đường UART thật (~22,5 ms/chu kỳ) và kiểm chứng xung PWM 800 kHz TIM4+DMA của driver WS2812 qua SWD. Phần còn lại chỉ là đấu thu phát MAX3485/MAX485 và gắn nốt các cảm biến/cơ cấu chấp hành lên sàn mô hình.

Hỏi: số liệu so sánh lấy ở đâu ra.
Trả lời: từ chương trình mô phỏng, kịch bản cố định 30 xe, chạy lại bao nhiêu
lần cũng ra cùng một số. Mặt bằng là bản vẽ thiết kế, chưa đo trên sàn thật.

Hỏi: đối chứng G có phải nhóm tự nghĩ ra cho dễ thắng không.
Trả lời: không. Lấy từ bài báo Geng và Cassandras 2013, và trùng với cách làm
thật trong tệp backend/state.py của kho aymanmali.
