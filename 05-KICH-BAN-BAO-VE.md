# Kịch bản bảo vệ ParkPilot — Nhóm 17 (Theo Quy trình thiết kế 9 bước)

Tài liệu dùng chung cho 4 thành viên, đồng bộ cả 2 bộ Slide (**PowerPoint chuẩn HUST 36 trang** `Slide-ParkPilot-Nhom17.pptx` và **bản Canva 31 trang** `Slide-ParkPilot-Nhom17-Canva.pptx`/`.pdf`). Tổng thời lượng trình bày dự kiến **13–15 phút** (tập trung rõ **2 trọng tâm: Khảo sát & Phân công công việc**).

---

## 1. Phân chia thời lượng và thứ tự trình bày theo Quy trình 9 bước

| Thứ tự / Bước | Thành viên (MSSV) | Slide PPTX (36 tr) | Slide Canva (31 tr) | Thời lượng | Trọng tâm trình bày |
|---|---|---|---|---|---|
| **Mở đầu & Bước 1A** | **Lê Tuấn Minh** (202414936) | Slide 1 – 4 | Slide 1 – 3 | ~1,5 phút | Đặt vấn đề tầng hầm, mục tiêu bài toán, phân biệt dẫn đường PGS vs. đỗ tự động |
| **Bước 1B (Survey SP & Báo)** | **Trần Minh Hiệp** (202414909) | Slide 5 – 7 | Slide 4 – 7 | ~2,5 phút | Khảo sát kỹ **3 phân khúc sản phẩm thương mại** (9 SP) & **bảng so sánh 3 bài báo quốc tế** |
| **Bước 1C (Survey GitHub)** | **Võ Phan Phượng Hy** (202414919) | Slide 8 – 10 | Slide 8 – 10 | ~2 phút | Bảng so sánh **2 kho GitHub**, kết quả biên dịch tái hiện (`3/3 PASS`) & **3 khoảng trống** |
| **Bước 2 (SPEC)** | **Vũ Thành Lâm** (202414929) | Slide 11 – 14 | Slide 11 – 14 | ~2 phút | Đặc tả tín hiệu I/O (`3,3 V`), yêu cầu phi chức năng & **12 ngưỡng SPEC** rút từ Bước 1 |
| **Bước 3 (Kế hoạch & Phân công)** | **Lê Tuấn Minh** (202414936) | Slide 15 – 16 | Slide 15 | ~1,5 phút | Ràng buộc SMART, WBS 7 tuần (2 nhánh), 3 giao diện chốt & **bảng phân công 4 thành viên** |
| **Bước 4 (Sơ đồ khối & Thiết kế)** | **Minh · Lâm · Hy** | Slide 17 – 24 | Slide 16 – 22 | ~2,5 phút | Sơ đồ khối luồng dữ liệu, 4 tầng / 7 module, vòng lặp 500 ms, khung RS-485, FSM & MISRA-C |
| **Bước 5 – 6 (Tính toán & Tối ưu)** | **Trần Minh Hiệp · Lê Tuấn Minh** | Slide 25 – 31 | Slide 23 – 27 | ~2 phút | Tính hình học IR, nguồn `5V–3A` tách nhánh, **3 mạch khớp áp** (`14 IR cấp 3,3 V`), BOM `974k`, so sánh tối ưu phần cứng & quét `1.771` trọng số `--sweep` |
| **Bước 7 – 9 (Kiểm thử & Mở rộng)** | **Lê Tuấn Minh** (202414936) | Slide 32 – 36 | Slide 28 – 31 | ~1,5 phút | Kết quả mô phỏng 30 xe / 1.000 kịch bản, `29/29 test PASS`, **thực nghiệm nạp 3 bo MCU thật** & định hướng Thương mại hóa / B2B (Bước 8–9) |

---

## 2. Gợi ý điểm nhấn trình bày theo từng bước

### A. Bước 1 — Xác định nhu cầu & Khảo sát hiện trạng *(Trọng tâm số 1)*
- **Minh (Mở đầu & Bước 1A):** Nêu gọn nhu cầu bãi đỗ tầng hầm (>80% lấp đầy, mất GPS, xe đi lòng vòng & đỗ đè vạch); chốt rõ ParkPilot là **hệ dẫn đường & điều phối chỗ đỗ (người tự lái)**, không phải hệ cơ khí pallet/robot.
- **Hiệp (3 phân khúc sản phẩm & 3 bài báo khoa học):**
  - Chỉ vào **bảng 3 phân khúc sản phẩm**:
    1. *Cao cấp (150–300 USD/ô — Park Agility, INDECT, Hikvision):* Học ngưỡng đổi đèn `2–3 s` và tính năng bắt đỗ lệch, nhưng không gộp 6 ô như INDECT và không dùng Camera AI tốn Server.
    2. *Tầm trung (60–150 USD/ô — Entry2Exit, Kyosis, Omnitec):* Học lọc nhiễu tại đầu đo (`< 1%` sai), hiển thị phân cấp 3 lớp và phân loại xe, nhưng khắc phục việc để tài xế tự chọn ô.
    3. *Phổ thông dân dụng (15–50 USD — Swann, Hella PDC, Mazda 3):* Học dẫn dừng 3 vùng `Xanh – Cam – Đỏ` (`90 / 60 / 30 cm`), đưa cảm biến cố định lên vách ô bằng `VL53L0X`.
  - Chỉ vào **bảng so sánh 3 bài báo quốc tế**:
    1. *Geng & Cassandras (IEEE Trans. ITS 2013):* Giảm thời gian đỗ `70,85 → 35,34 (-50,1%)` so với đối chứng **G**; kế thừa chuẩn hóa + giữ chỗ (co từ `1 giờ` xuống `60 s`) + baseline **G**, thay MILP số thực bằng duyệt số nguyên `×1000` chuẩn MISRA-C.
    2. *Mohandes et al. (IET ITS 2019):* Thực nghiệm chứng minh cảm biến vật lý từng ô ổn định vượt camera; thay HC-SR04 (`45 mm > ô 1:64 rộng 42 mm`) bằng `2 × IR MH-IR01 (14 mm)` + `STM32 (3 USART)`.
    3. *Bo Li et al. (PLOS ONE 2017):* Mở rộng khung MADM 3 yếu tố thành **hàm chi phí MADM 4 thành phần** cấp từng ô đỗ nội bộ.
- **Hy (2 kho mã nguồn mở GitHub & Tái hiện):**
  - Đối chiếu kỹ 2 kho: `adwar1209` (7 tệp, 380 dòng ESP-IDF, 4×HC-SR04 `< 50 cm`, timeout `30 ms`, gửi MQTT định kỳ `2 s`, không license, thiếu lọc nhiễu & cổng) vs. `aymanmali` (MIT, 63 tệp, khung RS-485 `0xAA 0x55` `115.200 bps`, CRC-16 `0xA001`, watchdog `15 s`, PCB `12–24 V`).
  - Nhấn mạnh đã tải & biên dịch sạch `clang -Wall -Wextra -Werror -std=c99` (`0 cảnh báo`, `3/3 PASS`, vector `"123456789" → 0x4B37`), phát hiện **3 khoảng trống cốt lõi**: (1) `backend/state.py` chỉ chọn khu nhiều ô trống nhất (= **Đối chứng G**), (2) thiếu hàm `encode` ở MCU nên nút không trả lời được, (3) thiếu lọc nhiễu & bắt đỗ lệch.

### B. Bước 2 — Yêu cầu kỹ thuật (SPEC) *(Lâm)*
- Trình bày 4 nhóm đầu vào (nhấn mạnh **12 cảm biến IR ô + 2 IR cổng đều cấp 3,3 V**), 5 nhóm đầu ra và 12 ngưỡng SPEC — chỉ rõ mọi con số đều có nguồn gốc từ khảo sát Bước 1 (`≤ 3 s`, `115.200 bps`, `120 Ω`, ổn định `2 s / 5 s`, giữ chỗ `60 s`, watchdog `15 s`).

### C. Bước 3 — Lập kế hoạch & Phân công công việc *(Trọng tâm số 2 — Minh)*
- Nêu chiến lược **2 nhánh song song** (Phần mềm `sim/` chạy ngay Tuần 1 không chờ linh kiện; Phần cứng nằm trên đường tới hạn 7 tuần) nhờ chốt cứng **3 hợp đồng giao diện** (`rs485_protocol.h`, `slot_state.h`, sơ đồ chân `03-PHAN-CUNG.md`).
- Chỉ rõ trên **Bảng phân công 4 thành viên**: ranh giới phân công trùng khít ranh giới module mã nguồn và khối mạch, mỗi người đều có đầu việc khảo sát, tính toán, tệp code C/C++ và bộ lệnh kiểm chứng độc lập.

### D. Bước 4 — Thiết kế sơ đồ khối *(Minh, Lâm, Hy)*
- **Minh:** Sơ đồ khối luồng dữ liệu (H.2), kiến trúc 4 tầng (H.3), bảng 7 module và sơ đồ lớp `< 300 byte` RAM tĩnh không dùng `malloc` (H.5).
- **Hy:** Khung nhị phân RS-485 `7 + N` byte (khung trạng thái `10 byte`), tự viết `spg_encode_frame`, kèm 3 bit phản hồi màu đèn để trung tâm tự phát lại `0x02` khi nhiễu và watchdog `15 s`.
- **Lâm:** Vòng lặp `500 ms` (H.1), FSM 5 trạng thái với 2 lớp chống nhiễu nối tiếp (`lọc trung vị 3/5 mẫu` + `bộ đếm ổn định 2 s / 5 s` có xóa `pending`) và tuân thủ **MISRA-C** trên 3 module lõi.

### E. Bước 5 & Bước 6 — Tính toán chọn linh kiện & Chọn phương án tối ưu *(Hiệp, Minh)*
- **Hiệp (Tính toán & Tối ưu phần cứng):**
  - Hình học ô `75 × 42 mm` → chọn IR chỉnh được `2–30 cm` vặn `~7 cm`, đặt 2 mắt cách nhau `24 mm` bắt đỗ lệch.
  - Tổng dòng đỉnh xấu nhất `~2,43 A` (riêng 2 servo SG90 khởi động `~1,4 A`) → chọn nguồn `5 V – 3 A (dự phòng 1,23×)`, **tách 2 nhánh 5 V riêng chung Star-GND** + tụ `470 / 1.000 µF`.
  - **3 điểm khớp mức áp 5 V ↔ 3,3 V** (HAY ĐƯỢC HỎI): (1) `MAX3485 3,3 V` (hoặc chia áp `1k/2k`) cho ESP32 `GPIO16`, trong khi `PA10` STM32 chịu 5 V; (2) Đệm `74AHCT125` nâng `3,3 V → 5 V` cho WS2812; (3) **`PA0–PA7` STM32F103 tích hợp ADC không chịu 5 V** → cấp đồng bộ `3,3 V` cho cả 14 cảm biến IR LM393. Tổng BOM `974.000 đ < 1,2 triệu`.
  - Bảng so sánh chọn phương án tối ưu: vì sao chọn `STM32 Blue Pill` (loại Arduino Nano 1 UART), `2×IR MH-IR01` (loại HC-SR04 `45 mm`), `VL53L0X I2C`, `RS-485 + WS2812 đúc sẵn`, và `Dev Kit + Shield` (kèm đối chiếu PCB công nghiệp `aymanmali`).
- **Minh (Tối ưu thuật toán & Trọng số):**
  - Rút gọn MILP thành hàm chi phí số nguyên 4 thành phần nhân `1000` (`int32_t`, MISRA-C).
  - Quét vét cạn **`1.771` bộ trọng số (`./sim --sweep`)**: `1.390/1.771` bộ thắng G, chốt bộ `350/350/150/150` chạm đúng cực tiểu toàn cục **`75,3 cm/xe (-3,5% vs G)`**, giữ lệch tải `2 xe`, giảm chờ `61 s → 54 s`.

### F. Bước 7, 8, 9 — Kiểm thử (Mô phỏng + 3 bo thật) & Định hướng Thương mại hóa *(Minh)*
- **Bước 7A (Mô phỏng `sim/`):** `29/29 test PASS`, `--bus` bắt `3.240/3.240 (100%)` lỗi 1–2 bit, `--fsm` `1.000` lượt nhiễu 2% đạt `0,0%` sai & trễ `2.005 ms ≤ 3 s`, thắng `579/1.000` kịch bản ngẫu nhiên.
- **Bước 7B (Thực nghiệm `firmware/` PlatformIO dùng chung mã `sim/`):** Đã nạp chạy thật **Vietduino ESP32 + 2 bo STM32 Blue Pill 128 KB** (loại sớm 1 bo 64 KB hỏng `PA10`), đo khung UART thật `~2,5 ms`/nút (chu kỳ `~22,5 ms`), rút cáp đúng `15 s` báo `MAT LIEN LAC`, đọc thanh ghi SWD xác nhận `TIM4+DMA` phát chuẩn `800 kHz` WS2812 (`0,28/0,75 µs`), quay đồng thời 2 servo `667/1.667 µs` không sụt áp reset (Heap `344.888 B`).
- **Bước 8 & 9 (Ngoài phạm vi học phần):** Nêu gọn lộ trình lên PCB công nghiệp `12–24 V` có TVS `SM712/SMBJ28A`, cảm biến `IP65`, giá SMT `< 15–25 USD/ô` cho các bãi đỗ hầm tòa nhà vừa (`50–300 chỗ`) và bảo trì thay nóng từng nút.

---

## 3. Lệnh demo & sửa code trực tiếp trên máy khi bảo vệ

Mở Terminal tại `ParkPilot/sim`:

```bash
make demo                              # chạy trọn bộ 6 bước kiểm chứng tự động
make test                              # 29/29 ca kiểm thử (RS-485, slot_fsm, bus_node, allocator)
./sim                                  # Minh: so sánh ParkPilot vs Đối chứng G (30 xe)
./sim --random 1000                    # Minh: 1.000 kịch bản ngẫu nhiên (thắng 579 / hòa 163 / thua 258)
./sim --peak                           # Minh: kịch bản cao điểm bão hòa (thấy tác dụng của w4)
./sim --w1 700 --w2 100 --w3 100 --w4 100   # Minh: đổi trọng số trực tiếp theo yêu cầu của thầy
./sim --sweep                          # Minh: quét vét cạn 1.771 tổ hợp trọng số
./sim --bus                            # Hy: khung hex RS-485 (10 B) & vét cạn 3.240 lỗi 1–2 bit
./sim --fsm --noise 20                 # Lâm: 5 tình huống & 1.000 lượt nhiễu 2% (lọc 3 vs 5 mẫu)
```
