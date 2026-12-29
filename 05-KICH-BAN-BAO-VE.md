# Kịch bản bảo vệ ParkPilot — Nhóm 17 (Theo Quy trình thiết kế 9 bước)

Tài liệu dùng chung cho 4 thành viên, đồng bộ với **Slide PowerPoint chuẩn HUST 61 trang đầy đủ bảng & link** (`Slide-ParkPilot-Nhom17.pptx`) và Báo cáo Word 49 bảng (`Bao-cao-ParkPilot-Nhom17.docx`). Tổng thời lượng trình bày dự kiến **13–15 phút** (tập trung rõ **2 trọng tâm: Khảo sát 16 sản phẩm + 25 công trình + 16 kho GitHub + Kết luận sau khảo sát & Phân công + Kế hoạch 1–25/12**). Slide bảng khảo sát mở rộng (8, 11–13, 16, 17) chỉ lướt 10–15 giây mỗi trang, để thầy mở khi hỏi.

---

## 1. Phân chia thời lượng và thứ tự trình bày theo Quy trình 9 bước

| Thứ tự / Bước | Thành viên (MSSV) | Slide PPTX (61 tr) | Thời lượng | Trọng tâm trình bày |
|---|---|---|---|---|
| **Mở đầu & Bước 1A** | **Lê Tuấn Minh** (202414936) | Slide 1 – 5 | ~1,5 phút | Phạm vi khảo sát, đặt vấn đề tầng hầm (5W1H), phân biệt dẫn đường PGS vs. đỗ tự động & 5 công nghệ đầu đo |
| **Bước 1B (Sản phẩm & Bài báo)** | **Trần Minh Hiệp** (202414909) | Slide 6 – 13 | ~2,5 phút | **16 sản phẩm** (9 phân tích theo 3 phân khúc, 7 bổ sung), **8 bài phân tích sâu** và **17 bài mở rộng**; Lâm nói trang 11, Minh nói trang 12 |
| **Bước 1C (GitHub & Kết luận)** | **Võ Phan Phượng Hy** (202414919) | Slide 14 – 21 | ~2 phút | **2 kho phân tích sâu**, biên dịch tái hiện (`3/3 PASS`), 3 khoảng trống, 14 kho đối chiếu & **Kết luận sau khảo sát** (Bảng 3.4 điểm chung, 3.5 ba phân khúc, 3.6 nguồn gốc, 3.3) |
| **Bước 2 (SPEC & FR/NFR)** | **Vũ Thành Lâm** (202414929) | Slide 22 – 27 | ~2 phút | Mã hóa **`FR01–FR10` & `NFR01–NFR08`**, đặc tả I/O (`3,3 V`), bảng chân lý ô & **12 ngưỡng SPEC** |
| **Bước 3 (Kế hoạch & Bàn giao)** | **Lê Tuấn Minh** (202414936) | Slide 28 – 33 | ~1,5 phút | Khung SMART, lịch kế hoạch 1–25/12 (Hình 7b), **Bảng 7.1b kế hoạch và thực tế**, phân công 4 người theo tuần (Bảng 7.3c) |
| **Bước 4 (Sơ đồ khối & API)** | **Minh · Lâm · Hy** | Slide 34 – 45 | ~2,5 phút | Luồng dữ liệu, 4 tầng / 7 module, vòng lặp 500 ms, khung nhị phân `CRC-16` trên **bus UART Open-Drain**, FSM, MISRA-C, **`.elf` & API MQTT** |
| **Bước 5 – 6 (Tính toán & Tối ưu)** | **Trần Minh Hiệp · Lê Tuấn Minh** | Slide 46 – 54 | ~2 phút | Hình học IR, nguồn `5V–3A` tách nhánh, **bỏ TTL–RS485 sang UART Open-Drain `3,3 V`**, BOM `880k`, PCB & quét `1.771` `--sweep` |
| **Bước 7 – 9 (Kiểm thử & Dự phòng)** | **Lê Tuấn Minh** (202414936) | Slide 55 – 61 | ~1,5 phút | Mô phỏng 30 xe / 1.000 KB, `29/29 PASS`, **3 bo MCU chung bus `~4 ms` + đủ ngoại vi**, **Bảng 7.10 Sự cố – Dự phòng** & Bước 8–9 |

---

## 2. Gợi ý điểm nhấn trình bày theo từng bước

### A. Bước 1 — Xác định nhu cầu & Khảo sát hiện trạng *(Trọng tâm số 1)*
- **Minh (Mở đầu & Bước 1A):** Nêu gọn nhu cầu bãi đỗ tầng hầm (>80% lấp đầy, mất GPS, xe đi lòng vòng & đỗ đè vạch); chốt rõ ParkPilot là **hệ dẫn đường & điều phối chỗ đỗ (người tự lái)**, không phải hệ cơ khí pallet/robot.
- **Hiệp (16 sản phẩm & 25 công trình khoa học):**
  - Chỉ vào **bảng 3 phân khúc sản phẩm**:
    1. *Cao cấp (hệ camera 400–800 USD/ô — INDECT Upsolut, Hikvision):* Học tính năng bắt đỗ lệch, nhưng không gộp tới 6 ô bằng camera như INDECT Upsolut và không dùng Camera AI tốn Server.
    2. *Tầm trung (hệ siêu âm 300–500 USD/ô — Entry2Exit, Kyosis, Omnitec, INDECT UMS; Park Agility dùng hồng ngoại, không ghi giá):* Học cách mỗi ô một đèn, lọc nhiễu tại đầu đo (`< 1%` sai), hiển thị phân cấp 3 lớp và phân loại xe, nhưng khắc phục việc để tài xế tự chọn ô.
    3. *Phổ thông dân dụng (Swann 19,99 USD/bộ — Swann, Hella PDC, Mazda 3):* Học dẫn dừng 3 vùng `Xanh – Cam – Đỏ` (`90 / 60 / 30 cm`), đưa cảm biến cố định lên vách ô bằng `VL53L0X`.
  - Trang 8 (7 sản phẩm bổ sung): chỉ cần nói SWARCO và Elefine cũng nối RS-485, mỗi ô một cảm biến; KPS là nhà cung cấp trong nước.
  - Chỉ vào **2 bảng 8 bài phân tích sâu**, rồi lướt **3 bảng 17 bài mở rộng**. Nên nói rõ Shoup `[21]` và Weinberger `[22]` cho số ngược nhau, nên nhóm chỉ so với đối chứng G:
    1. *Nhóm Thuật toán điều phối & Chọn ô (`[1] Geng 2013`, `[3] Bo Li 2017`, `[16] Zhaobo Qin 05/2024`):* Từ giảm `50,1%` thời gian đỗ nhờ giữ chỗ + baseline **G** (Geng), mở rộng MADM (Bo Li) tới chọn đích danh từng ô theo quãng đi bộ và loại ô (Qin 2024), số nguyên hóa `int32_t ×1000` chuẩn MISRA-C + giữ chỗ `60 s`.
    2. *Nhóm Cảm biến, `VL53L0X`, Bus dây & Kiến trúc ESP32+MQTT (`[2] Mohandes 2019`, `[17] Messina 09/2025`, `[18] Lin IEEE T-ITS 2017`, `[19] Laković 2019`, `[20] Zhou & Li 2016`):* IR hợp bãi trong nhà (Fahim 2021 `[25]`), siêu âm đúng 100% và camera 98% (Mohandes); bù offset `-12 mm` + trễ `4 mm` + lọc `3 mẫu` cho `VL53L0X`, kiến trúc **ESP32 tự hành cục bộ + MQTT không chặn (`2025`)** và bus RS-485 ở bãi đỗ. *Bài Zhou & Li nhóm chưa đọc được toàn văn, nếu thầy hỏi thì nói thẳng.*
- **Hy (16 kho GitHub & Tái hiện):**
  - 14 kho đối chiếu (trang 16, 17): phần lớn so ngưỡng cứng, bốn kho có lọc nhiều mẫu, không kho nào có hàm chi phí theo quãng đường. Nói rõ là đọc mã, chưa biên dịch.
  - Đối chiếu kỹ 2 kho: `adwar1209` (7 tệp, 380 dòng ESP-IDF, 4×HC-SR04 `< 50 cm`, timeout `30 ms`, gửi MQTT định kỳ `2 s`, không license, thiếu lọc nhiễu & cổng) vs. `aymanmali` (MIT, 63 tệp, khung RS-485 `0xAA 0x55` `115.200 bps`, CRC-16 `0xA001`, watchdog `15 s`, PCB `12–24 V`).
  - Nhấn mạnh đã tải & biên dịch sạch `clang -Wall -Wextra -Werror -std=c99` (`0 cảnh báo`, `3/3 PASS`, vector `"123456789" → 0x4B37`), phát hiện **3 khoảng trống cốt lõi**: (1) `backend/state.py` chỉ chọn khu nhiều ô trống nhất (= **Đối chứng G**), (2) thiếu hàm `encode` ở MCU nên nút không trả lời được, (3) thiếu lọc nhiễu & bắt đỗ lệch.

### B. Bước 2 — Yêu cầu kỹ thuật (SPEC) *(Lâm)*
- Trình bày 4 nhóm đầu vào (nhấn mạnh **12 cảm biến IR ô + 2 IR cổng đều cấp 3,3 V**), 5 nhóm đầu ra và 12 ngưỡng SPEC — chỉ rõ ngưỡng nào lấy từ khảo sát, ngưỡng nào nhóm tự đặt (`≤ 3 s` là tự đặt: 2 s ổn định + tối đa 1 s lọc và truyền; `115.200 bps`, `120 Ω`, ổn định `2 s / 5 s`, giữ chỗ `60 s`, watchdog `15 s`).

### C. Bước 3 — Lập kế hoạch & Phân công công việc *(Trọng tâm số 2 — Minh)*
- Nêu chiến lược **2 nhánh song song** (Phần mềm `sim/` không chờ linh kiện; Phần cứng nằm trên đường tới hạn của lịch 1–25/12) nhờ chốt cứng **3 hợp đồng giao diện** (`rs485_protocol.h`, `slot_state.h`, sơ đồ chân `03-PHAN-CUNG.md`).
- Chỉ vào **Hình 7b** (kế hoạch) rồi **Bảng 7.1b**: nói rõ đây là lịch kế hoạch, cột bên cạnh là ngày thật theo nhật ký (chốt đề tài 11/12; Khu B, MQTT, gắn sàn và 4 phép đo chưa xong).
- Chỉ rõ trên **Bảng phân công 4 thành viên**: ranh giới phân công trùng khít ranh giới module mã nguồn và khối mạch, mỗi người đều có đầu việc khảo sát, tính toán, tệp code C/C++ và bộ lệnh kiểm chứng độc lập.

### D. Bước 4 — Thiết kế sơ đồ khối *(Minh, Lâm, Hy)*
- **Minh:** Sơ đồ khối luồng dữ liệu (H.2), kiến trúc 4 tầng (H.3), bảng 7 module và sơ đồ lớp `< 300 byte` RAM tĩnh không dùng `malloc` (H.5).
- **Hy:** Khung nhị phân RS-485 `7 + N` byte (khung trạng thái `10 byte`), tự viết `spg_encode_frame`, kèm 3 bit phản hồi màu đèn để trung tâm tự phát lại `0x02` khi nhiễu và watchdog `15 s`.
- **Lâm:** Vòng lặp `500 ms` (H.1), FSM 5 trạng thái với 2 lớp chống nhiễu nối tiếp (`lọc trung vị 3/5 mẫu` + `bộ đếm ổn định 2 s / 5 s` có xóa `pending`) và tuân thủ **MISRA-C** trên 3 module lõi.

### E. Bước 5 & Bước 6 — Tính toán chọn linh kiện & Chọn phương án tối ưu *(Hiệp, Minh)*
- **Hiệp (Tính toán & Tối ưu phần cứng):**
  - Hình học ô `75 × 42 mm` → chọn IR chỉnh được `2–30 cm` vặn `~7 cm`, đặt 2 mắt cách nhau `24 mm` bắt đỗ lệch.
  - Tổng dòng đỉnh xấu nhất `~2,43 A` (riêng 2 servo SG90 khởi động `~1,4 A`) → chọn nguồn `5 V – 3 A (dự phòng 1,23×)`, **tách 2 nhánh 5 V riêng chung Star-GND** + tụ `470 / 1.000 µF`.
  - **Xử lý 3 giao diện điện áp 5 V ↔ 3,3 V** (HAY ĐƯỢC HỎI): (1) **Bỏ hẳn mô-đun trung gian `TTL ↔ RS-485` (`MAX485 5 V`)** trên mô hình `1:64` (`40 × 30 cm`, dây `< 0,5 m`), chuyển sang **bus dây đơn UART đa điểm cực máng hở (`Open-Drain 3,3 V`)** → triệt tiêu tận gốc nguy cơ chân `RO = 5 V` làm cháy `GPIO16` ESP32 mà vẫn chạy nguyên vẹn khung nhị phân `CRC-16/MODBUS` (`~4 ms/vòng`, `0` lỗi); (2) WS2812B nối thẳng `PB7` (bỏ `74AHCT125`, có sẵn cờ dự phòng `WS2812_OPEN_DRAIN=1` + trở `1 kΩ`); (3) **`PA0–PA7` STM32F103 tích hợp ADC không chịu 5 V** → cấp đồng bộ `3,3 V` cho cả 14 cảm biến IR LM393. Tổng BOM giảm còn **`880.000 đ < 1,2 triệu`**.
  - Bảng so sánh chọn phương án tối ưu: vì sao chọn `STM32 Blue Pill` (loại Arduino Nano 1 UART), `2×IR MH-IR01` (loại HC-SR04 `45 mm`), `VL53L0X I2C` (bù `-12 mm` + trễ `4 mm`), **Bus UART đa điểm Open-Drain `3,3 V`** trên mô hình (kèm lộ trình gắn `SN65HVD72DR` ở Bước 8), `6 bóng WS2812B rời` và `Dev Kit + Shield`.
- **Minh (Tối ưu thuật toán & Trọng số):**
  - Rút gọn MILP thành hàm chi phí số nguyên 4 thành phần nhân `1000` (`int32_t`, MISRA-C).
  - Quét vét cạn **`1.771` bộ trọng số (`./sim --sweep`)**: `1.390/1.771` bộ thắng G, chốt bộ `350/350/150/150` chạm đúng cực tiểu toàn cục **`75,3 cm/xe (-3,5% vs G)`**, giữ lệch tải `2 xe`, giảm chờ `61 s → 54 s`.

### F. Bước 7, 8, 9 — Kiểm thử (Mô phỏng + 3 bo thật) & Định hướng Thương mại hóa *(Minh)*
- **Bước 7A (Mô phỏng `sim/`):** `29/29 test PASS`, `--bus` bắt `3.240/3.240 (100%)` lỗi 1–2 bit, `--fsm` `1.000` lượt nhiễu 2% đạt `0,0%` sai & trễ `2.005 ms ≤ 3 s`, thắng `579/1.000` kịch bản ngẫu nhiên.
- **Bước 7B (Thực nghiệm `firmware/` PlatformIO dùng chung mã `sim/` — cập nhật `28/12`):** Đã nạp chạy đồng thời **Vietduino ESP32 + 2 bo STM32 Blue Pill 128 KB** trên **bus dây đơn UART đa điểm Open-Drain `3,3 V`** (`nut 1 ONLINE | nut 2 ONLINE`, `err_frames = 0`, vòng quét trọn 2 nút **`~4 ms << 50 ms`**), rút cáp đúng `15 s` báo `MAT LIEN LAC`; Khu A chạy đủ 6 IR + 3 bóng `WS2812B` rời (`PB7`, `TIM4+DMA 800 kHz`); `OLED 0x3C` hiển thị số chỗ + vẽ **mũi tên lớn `32×32` (`TRAI / PHAI`)** gợi ý ô tiếp theo; `VL53L0X 0x29` lái **đèn giao thông 3 màu (`D14/D13/D33`)** với bù `-12 mm`, vùng trễ `4 mm` + lọc `3 mẫu` không nháy; 2 IR cổng (`D23/D25`) đóng/mở tự động **2 Servo SG90 ngược chiều (`667 ↔ 1.667 µs`, trễ `2,0 s`)** trên nhánh nguồn DC riêng (`0` reset, Heap `344.888 B`). *Nếu bị hỏi vì sao bỏ mô-đun `TTL–RS485`:* Trên sàn `40 × 30 cm` (dây `< 0,5 m`), bus UART đa điểm Open-Drain `3,3 V` tránh hoàn toàn áp `5 V` từ chân `RO` làm hỏng ESP32 và bỏ điểm lỗi module rời, trong khi tầng liên kết dữ liệu vẫn giữ 100% khung `0xAA 0x55` + `CRC-16/MODBUS` và sẵn chân `DE/RE` để gắn transceiver vi sai khi kéo cáp hàng trăm mét ở Bước 8.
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
