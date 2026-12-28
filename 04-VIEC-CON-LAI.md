# Việc còn lại & Cẩm nang bàn giao / bảo vệ (cập nhật 28/12/2026)

Tài liệu tổng hợp danh sách việc phần cứng còn lại để các thành viên trong nhóm kéo Git về làm tiếp, kèm bảng phân công trình bày, đối chiếu tiêu chí đánh giá và câu hỏi phản biện.

## 1. Checklist phần cứng & tích hợp (cập nhật 28/12/2026)

Bảng chân và tình trạng từng dây nối: `03-PHAN-CUNG.md` mục 0, 3, 4.

### Đã hoàn thành
1. [x] Khởi tạo kho Git `park-pilot` và đồng bộ toàn bộ mã nguồn, báo cáo, slide, firmware lên nhánh `main` tại https://github.com/ifiloveyouwillyoulov/park-pilot.
2. [x] Hoàn thiện mã lõi C99 chuẩn MISRA-C + giao tiếp chủ–tớ RS-485 trong `sim/` (quy mô 6 ô: 2 khu × 3 ô), biên dịch sạch `-Wall -Wextra -Werror -std=c99`, đạt **29/29 PASS** (`make test`), đầy đủ chế độ `--bus`, `--fsm`, `--random`, `--peak`, `--sweep` và `make demo`.
3. [x] Hoàn thiện báo cáo Word (`Bao-cao-ParkPilot-Nhom17.docx`) và bộ Slide (`Slide-ParkPilot-Nhom17.pptx` 58 trang) đồng bộ sang số liệu bản 6 ô. Bản `Slide-ParkPilot-Nhom17-Canva.pptx`/`.pdf` 31 trang là bản cũ, chưa cập nhật.
4. [x] Dựng project PlatformIO `firmware/` dùng chung trực tiếp 5 mô-đun lõi từ `sim/`, build sạch cả 3 môi trường (`esp32_master`, `node_a`, `node_b`).
5. [x] Nạp thành công cả 3 mạch thật: **Vietduino ESP32** (`esp32_master`), **STM32 Blue Pill Khu A** (`node_a`, địa chỉ 1, 128 KB) và **STM32 Blue Pill Khu B** (`node_b`, địa chỉ 2, 128 KB). *(Bo 64 KB cũ lỗi chân nhận `PA10` đã tách riêng làm dự phòng).*
6. [x] Kiểm chứng giao tiếp bus thật giữa ESP32 và từng nút STM32 (nối thẳng UART, không mô-đun: `GPIO17→A10`, `GPIO16←A9`, `GND`): nút được nối lên `ONLINE FFF`, chu kỳ quét ~22,5 ms, nhận lệnh `SET_LED` đổi màu đúng; nút tháo ra sau 15 s chuyển `OFFLINE XXX` đúng thiết kế watchdog.
7. [x] Driver WS2812 (TIM4 + DMA1 kênh 7) kiểm tra qua SWD: PWM 800 kHz (`ARR=89`), bit 0/1 = `20/54` nhịp (0,28/0,75 µs). **22/12 đổi chân dữ liệu sang `PB7`** (`WS2812_TIM_CH=2`) và đổi linh kiện sang **bóng WS2812B rời** (mạch nhỏ 6 chân), nối thẳng không đệm 74AHCT125: bóng nháy đúng đỏ/xanh lá/xanh dương theo lệnh.
8. [x] 22/12: chạy trọn vòng **cảm biến IR ô 1 (`PA0/PA1`, 3,3 V) → STM32 → ESP32 → lệnh đèn → bóng WS2812B** trên bo Khu A; ESP32 hạ chu kỳ hỏi xuống 100 ms (`BUS_PERIOD_MS`).
9. [x] 21/12: 2 servo SG90 (`GPIO18/19`) chạy bằng **nguồn DC riêng** (GND chung với ESP32), không reset; đóng 667 µs, mở 1667 µs.
10. [x] 23/12: OLED SSD1306 0,96" trên `GPIO21/22` nhận ở `0x3C`, lệnh thử `4` chạy đủ.
11. [x] 27/12: Khu A đủ 6 IR (`PA0–PA5`) + 3 bóng `WS2812B` rời (`WS2812_NLED = 3`, 1 bóng/ô), cả 3 ô ra đúng trống/có xe/đỗ lệch.
12. [x] 27/12: **Chốt bỏ mô-đun trung gian `TTL ↔ RS-485` (`MAX485`) trên mô hình `1:64`**, chạy chính thức **2 nút STM32 chung bus UART đa điểm Open-Drain `3,3 V`** (`node_a_u3` bus `B10/B11`, `node_b_od` bus `A9/A10`) mang nguyên vẹn khung nhị phân `CRC-16/MODBUS`: cả 2 `ONLINE` đồng thời, `0` lỗi khung, vòng hỏi **`~4 ms`**.
13. [x] 27/12: **`OLED 0x3C` + `VL53L0X 0x29` + Đèn giao thông 3 màu (`D14/D13/D33`):** OLED vẽ mũi tên lớn `32×32` gợi ý `TRAI / PHAI` + ô được cấp; `VL53L0X` bù `-12 mm`, ngưỡng `22 / 42 / 65 mm`, trễ `4 mm` + lọc bền vững `3 mẫu` chạy mượt không nháy.
14. [x] 27–28/12: **2 IR cổng (`D23, D25`) + 2 Servo cổng (`D18, D19`) lắp đối xứng:** chốt `D18` đóng `667 µs` ↔ mở `1.667 µs`, `D19` đóng `1.667 µs` ↔ mở `667 µs`, trễ đóng `2,0 s`, tự thử cấp lại mỗi `2,0 s` khi xe chờ lúc đầy, bổ sung lệnh Serial `5, 6, 7`.
15. [x] 28/12: Mở rộng khảo sát lên **16 sản phẩm, 25 công trình khoa học, 16 kho GitHub** (59 nguồn có liên kết), lập lịch kế hoạch 1–25/12 theo từng người và đồng bộ toàn bộ kiến trúc **UART đa điểm Open-Drain** + BOM **`880.000 VNĐ`** vào Báo cáo Word & Slide PowerPoint.

### Việc cần làm tiếp (cho thành viên nhận bàn giao)
1. [ ] **Khu B: chỉnh/thay IR ô 1 và lắp đủ 3 bóng `WS2812B`.** `PA0` không bao giờ thấy, `PA1` luôn thấy (đọc qua ST-Link 27/12), nên ô 1 kẹt đỗ lệch. Kiểm đèn báo trên mạch IR, vặn biến trở, hoặc thay; sau đó che thử đủ 3 ô Khu B.
2. [ ] **Chỉnh cảm biến khi cố định lên sàn mô hình `1:64` (`400 × 300 mm`):** IR cấp **3,3 V** (chân `PA0–PA7` không chịu 5 V), vặn biến trở nhận xe ở `~7 cm`.
3. [ ] **Nguồn bóng khi lắp đủ 6 bóng:** lấy `5 V` từ **nguồn DC riêng** thay vì chân `5V` của Blue Pill, kèm tụ `1000 µF`, `GND` chung toàn hệ thống.
4. [ ] **Cấu hình MQTT & đo nghiệm thu 4 phép đo vật lý:**
   - Chép `firmware/src/esp32_master/secrets.example.h` thành `secrets.h` để thử Wi-Fi/MQTT (`parkpilot/status`, `parkpilot/alert`, `parkpilot/online`).
   - Lắp cố định lên sàn mô hình 6 ô (tỉ lệ `1:64`, xe Hot Wheels) và thực hiện 4 bài đo nghiệm thu (quay 60 fps, 100 lượt vào/ra, thước kẹp dẫn dừng, DMM đo nguồn).
5. [ ] **Quản trị kho Git & nhãn bo:**
   - Đảm bảo đủ 3 thành viên (Hy, Lâm, Hiệp) trong **Settings → Collaborators** trên GitHub.
   - Giữ nhãn dán **A** (`node_a_u3`, bus `B10/B11`) và **B** (`node_b_od`, bus `A9/A10`) trên 2 bo STM32 128 KB.

---

## 2. Phân công trình bày

| Thành viên | MSSV | Vai trò | Trình bày phần |
|---|---|---|---|
| Lê Tuấn Minh | 202414936 | Nhóm trưởng, thuật toán điều phối | Kiến trúc, hàm chi phí, kết quả so sánh |
| Võ Phan Phượng Hy | 202414919 | Truyền thông | Bus RS-485, khung truyền, CRC-16 |
| Vũ Thành Lâm | 202414929 | Cảm biến và lớp lõi | Máy trạng thái, lọc nhiễu, MISRA-C |
| Trần Minh Hiệp | 202414909 | Phần cứng và mô hình | Khảo sát thị trường, linh kiện, sơ đồ mạch |

## 3. Đối chiếu 6 tiêu chí đánh giá

| Tiêu chí | Trạng thái (cập nhật 28/12) |
|---|---|
| 1. Phân chia công việc, ai trình bày phần nấy | **Xong:** Đã điền đủ 4 thành viên vào trang bìa & Bảng 7.3 báo cáo, Bảng 7.1b, 7.3c, Slide 1, 25–30 và gắn nhãn người trình bày trên thanh Navy của các slide nội dung |
| 2. Khảo sát sản phẩm, bài báo, github, ưu nhược điểm | **Xong:** Báo cáo (Chương 1, 3) & Slide 5–18 có đầy đủ bảng phân tích ưu/nhược điểm |
| 3. Mục tiêu, yêu cầu chức năng và phi chức năng, spec | **Xong:** Báo cáo Chương 2 & Slide 19–24 |
| 4. Tập trung kiến trúc đề xuất | **Xong:** Cụm slide kiến trúc (Slide 31–34 kiến trúc 4 tầng, 7 mô-đun & 3 giao diện chốt, Slide 36 khung truyền, Slide 43–47 phần cứng & 3 điểm khớp áp, Slide 50 hàm chi phí) |
| 5. Mỗi SV chạy mô phỏng và sửa code tại chỗ | **Xong mã nguồn:** `sim/` có chế độ trình diễn riêng cho từng bạn (`--bus` cho Hy, `--fsm` cho Lâm, `./sim`/`--random`/`--peak`/`--sweep` cho Minh; `make test` đạt **29/29 PASS**) |
| 6. Phần cứng & tích hợp thực tế | **Đã nạp & chạy 3 bo vi điều khiển:** `firmware/` PlatformIO dùng chung mã lõi `sim/`, đã nạp ESP32 + 2 nút STM32, 2 nút chung bus ~4 ms/vòng, OLED, VL53L0X, 2 cổng IR + servo đã chạy trên bàn (28/12); còn Khu B ô 1 và đèn, MQTT, gắn sàn, 4 bài đo |

## 4. Mỗi người cần hiểu gì về code

Thầy sẽ hỏi từng người về phần của mình và yêu cầu chạy/sửa trực tiếp trên máy cá nhân.

- **Minh (`sim/allocator.c`, `sim/park_graph.c`, `sim/sim_main.c`):** Hàm `alloc_cost`. Vì sao nhân 1000 rồi giữ số nguyên. Vì sao phải chuẩn hoá từng thành phần trước khi cộng có trọng số. Hàm `choose_g` khác `choose_parkpilot` ở chỗ nào. Cách đổi trọng số trực tiếp `./sim --w1 ... --w2 ... --w3 ... --w4 ...` và giải thích tổng tối ưu `44,8 + 30,5 = 75,3 cm/xe` (262 bộ đồng hạng khi chạy `--sweep`).
- **Hy (`sim/rs485_protocol.c`, `sim/bus_node.c`):** Hàm `spg_crc16_modbus`, `spg_encode_frame`, `spg_decode_frame`, `node_on_frame` và `master_watchdog`. Vì sao đa thức là `0xA001` (vector chuẩn `"123456789"` → `0x4B37`). Vì sao byte thấp của CRC đi trước. Vì sao kho gốc thiếu hàm mã hoá nên nút không trả lời được. Cơ chế gửi kèm 3 bit màu đèn trong khung `0x11` và watchdog 15 giây.
- **Lâm (`sim/slot_fsm.c`, `sim/test_all.c`):** Hàm `slot_init` và `slot_tick`. Vì sao cần bộ lọc trung vị 3/5 mẫu trước máy trạng thái. Vì sao cần thêm bộ đếm thời gian ổn định 5 giây (`SLOT_SETTLE_MS = 5000`). Ba mô-đun nào nằm trong phạm vi MISRA-C (`rs485_protocol`, `slot_fsm`, `allocator`) và vì sao.
- **Hiệp (`03-PHAN-CUNG.md` mục 3, 4, 6 & Slide 43–49):** Bảng chân ESP32 và STM32 Blue Pill (vì sao loại Arduino Nano). Hai đường nguồn 5 V tách riêng tránh sụt áp servo SG90. Ba chỗ không khớp mức điện áp 5 V / 3,3 V và cách xử lý. Vì sao chọn bộ kit thay vì làm mạch in.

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

Hỏi: phần cứng hiện đã chạy được đến đâu và vì sao không lắp mô-đun `MAX485` trên mô hình `1:64`?
Trả lời: nhóm đã nạp và chạy thực tế toàn bộ các cụm trên cả 3 bo vi điều khiển (`Vietduino ESP32` + 2 nút `STM32 Blue Pill 128 KB`): cả 2 nút STM32 chạy đồng thời trên **bus dây đơn UART đa điểm cực máng hở (`Open-Drain 3,3 V`)** mang nguyên vẹn khung nhị phân `0xAA 0x55` + `CRC-16/MODBUS` đạt chu kỳ quét **`~4 ms` (`0` lỗi khung)**, Khu A chạy đủ 6 IR + 3 bóng `WS2812B` rời (`TIM4+DMA 800 kHz`), `OLED 0x3C` vẽ mũi tên `32×32` chỉ hướng, `VL53L0X 0x29` lái đèn giao thông 3 màu chống nháy 2 lớp và 2 IR cổng đóng/mở tự động 2 Servo SG90 trên nhánh nguồn DC riêng. Trên mặt sàn `40 × 30 cm` (dây `< 0,5 m`), bỏ mô-đun `TTL ↔ RS-485` giúp triệt tiêu nguy cơ chân `RO = 5 V` làm hỏng ESP32 và giảm điểm lỗi phần cứng, trong khi tầng liên kết dữ liệu vẫn giữ 100% khung chuẩn RS-485/MODBUS và sẵn chân `DE/RE` để gắn IC thu phát vi sai khi kéo cáp hàng trăm mét dưới hầm thật (Bước 8).

Hỏi: số liệu so sánh lấy ở đâu ra.
Trả lời: từ chương trình mô phỏng, kịch bản cố định 30 xe, chạy lại bao nhiêu
lần cũng ra cùng một số. Mặt bằng là bản vẽ thiết kế, chưa đo trên sàn thật.

Hỏi: lịch 1–25/12 có đúng như đã làm không.
Trả lời: đó là lịch kế hoạch. Bảng 7.1b để riêng cột kế hoạch và cột thực tế theo nhật ký, ví dụ
chốt đề tài ngày 11/12, sàn mô hình và 4 phép đo chưa xong.

Hỏi: các nguồn khảo sát đã đọc tới đâu.
Trả lời: 8 bài phân tích sâu, trong đó bài Zhou và Li [20] chưa đọc được toàn văn. 17 bài mở rộng
ghi phần đã đọc trong bảng. 1 kho đã biên dịch và chạy kiểm thử, 15 kho đọc mã. Mỗi bạn nên tự mở
lại nguồn mình phụ trách trước buổi bảo vệ.

Hỏi: ngưỡng 3 giây lấy ở đâu.
Trả lời: nhóm tự đặt, gồm 2 giây chờ ổn định và tối đa 1 giây lọc mẫu, truyền lệnh. Mô hình ESP32
của Saenong và cộng sự [37] cập nhật sau 2 đến 3 giây.

Hỏi: đối chứng G có phải nhóm tự nghĩ ra cho dễ thắng không.
Trả lời: không. Lấy từ bài báo Geng và Cassandras 2013, và trùng với cách làm
thật trong tệp backend/state.py của kho aymanmali.
