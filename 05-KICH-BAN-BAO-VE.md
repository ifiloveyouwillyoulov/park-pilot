# Kịch bản bảo vệ ParkPilot — Nhóm 17 (16/12/2026)

Tài liệu dùng chung cho 4 thành viên. Tổng thời lượng trình bày dự kiến **12–15 phút** (mỗi slide nói khoảng 20–30 giây, tập trung ý chính, không đọc lại chữ trên slide).

---

## 1. Phân chia thời lượng và thứ tự nói

| Thứ tự | Thành viên (MSSV) | Slide phụ trách | Thời lượng | Trọng tâm |
|---|---|---|---|---|
| Mở đầu | **Lê Tuấn Minh** (202414936) | Slide 1 – 4 | ~1,5 phút | Giới thiệu nhóm, mục tiêu bài toán, phân biệt dẫn đường vs đỗ tự động |
| Phần 1 | **Trần Minh Hiệp** (202414909) | Slide 5 – 11 | ~3 phút | Khảo sát 9 sản phẩm thương mại, ưu/nhược điểm, phần cứng & 3 điểm khớp áp |
| Phần 2 | **Võ Phan Phượng Hy** (202414919) | Slide 12 – 16 | ~2,5 phút | Khảo sát 2 kho GitHub, tái hiện B3, 3 khoảng trống, giao thức RS-485 & CRC-16 |
| Phần 3 | **Vũ Thành Lâm** (202414929) | Slide 17 – 23 | ~3 phút | SPEC chức năng/phi chức năng, 12 ngưỡng, máy trạng thái ô đỗ & MISRA-C |
| Phần 4 | **Lê Tuấn Minh** (202414936) | Slide 24 – 34 | ~4,5 phút | Kiến trúc 4 tầng & 7 mô-đun, hàm chi phí 4 thành phần, kết quả mô phỏng 30 xe, `--sweep` & kết luận |

---

## 2. Gợi ý lời trình bày theo từng thành viên

### A. Mở đầu — Lê Tuấn Minh (Slide 1 – 4)
- **Slide 1–2:** Giới thiệu đề tài **ParkPilot** (Phương án 1, mô hình 1:64 xe Hot Wheels), giới thiệu 4 thành viên và thứ tự trình bày 4 phần rõ ràng.
- **Slide 3:** Tóm tắt 1 câu: bãi đỗ xe tự biết ô nào trống bằng cảm biến từng ô (không dùng camera), tự chỉ ô hợp lý nhất bằng đèn/biển chỉ hướng và dẫn dừng đúng vị trí.
- **Slide 4:** Nhấn mạnh ranh giới đề tài: ParkPilot là **hệ dẫn đường bãi đỗ** (người tự lái), không phải hệ đỗ xe tự động dùng pallet/robot.

### B. Phần 1 — Trần Minh Hiệp (Slide 5 – 11)
- **Slide 5–6:** Điểm nhanh 5 hãng dẫn đường bãi đỗ (Park Agility, INDECT, Entry2Exit, Kyosis, Omnitec) + 3 sản phẩm dẫn dừng; chốt 2 bài học lớn: hồng ngoại không phụ thuộc ánh sáng và đổi đèn trong 2–3 giây.
- **Slide 7 (Ưu/nhược điểm):** Nhấn mạnh lý do không dùng camera LPR (quá đắt, vượt tài nguyên MCU) và vì sao phải nâng từ 1 lên **2 cảm biến IR/ô** (để bắt xe đỗ lệch).
- **Slide 8–10 (Phần cứng & bố trí):**
  - Giải thích chọn **dev kit** thay gia công PCB (giới hạn thời gian & ngân sách).
  - Mặt bằng **6 ô, 2 khu (3 ô/khu, 12 cảm biến IR)**, 2 nút STM32 Blue Pill (`PA0–PA5`) nối chung trục bus RS-485 với Vietduino ESP32.
  - Ô sâu 7,5 cm nên đổi cảm biến IR cố định 2–5 cm sang loại chỉnh được **2–30 cm** (vặn ~7 cm); 2 cảm biến cách nhau 2,4 cm bắt đỗ lệch ngang.
- **Slide 11 (Tài nguyên & 3 điểm khớp áp — HAY BỊ HỎI):**
  - Loại Arduino Nano vì chỉ có 1 UART dùng chung cổng nạp USB; chọn **STM32 Blue Pill** (3 USART, 37 GPIO, PA8–PA15 chịu 5 V (PA0–PA7 thì không, nên cảm biến IR cấp 3,3 V), TIM4+DMA lái WS2812).
  - Tách **2 đường nguồn 5 V riêng** (đường 2 nuôi 2 servo SG90 dòng khởi động ~700 mA kèm tụ 470–1000 µF tránh sụt áp reset MCU).
  - Nêu gọn 3 chỗ lệch mức áp 5 V / 3,3 V: (1) MAX485→ESP32 dùng MAX3485 hoặc chia áp 1k/2k, (2) STM32→WS2812 dùng 74AHCT125 hoặc hạ nguồn LED còn ~4,5 V, (3) IR cổng→ESP32 cấp 3,3 V.

### C. Phần 2 — Võ Phan Phượng Hy (Slide 12 – 16)
- **Slide 12–13 (Survey GitHub & Tái hiện B3):** Giới thiệu 2 kho (`aymanmali` về RS-485/CRC-16, `adwar1209` về luồng cảm biến/Wokwi). Nhấn mạnh nhóm đã tải, biên dịch sạch kho `aymanmali` với `-Wall -Wextra -Werror` và chạy đạt **3/3 ca kiểm thử**.
- **Slide 14–15 (3 khoảng trống & SPEC bổ sung):** Chỉ ra 3 lỗ hổng làm cơ sở cải tiến B4: (1) kho chỉ chọn khu không chọn ô/không hàm chi phí, (2) **thiếu hàm mã hoá khung** nên nút không bao giờ trả lời được, (3) thiếu lọc nhiễu/trễ trạng thái.
- **Slide 16 (Giao thức RS-485 & CRC-16):**
  - Đọc cấu trúc khung `7 + N` byte (`0xAA 0x55 | ADDR | CMD | LEN | PAYLOAD | CRC_LO | CRC_HI`), 115200 bps 8N1, kết cuối 120 Ω, quét 500 ms.
  - Nêu 2 cơ chế nổi bật: khung `0x11` gửi kèm 3 bit màu đèn để trung tâm **tự gửi lại lệnh `0x02`** nếu khung đèn trước bị hỏng; và **watchdog 15 giây** tự bật đèn trắng mờ + loại 3 ô của khu đó khỏi tính toán khi đứt bus.
  - Chốt kết quả: `make test` đạt **16/16 PASS** cho `rs485_protocol` và `bus_node`, và chạy `./sim --bus` vét cạn mọi cách đảo 1–2 bit khung 10 byte bắt được **3240/3240 (100%)**.

### D. Phần 3 — Vũ Thành Lâm (Slide 17 – 23)
- **Slide 17–19 (Chức năng & vòng lặp 500 ms):** Trình bày ngắn 4 nhóm đầu vào, 5 nhóm đầu ra và lưu đồ 5 bước của vòng lặp 500 ms (H.1).
- **Slide 20–21 (Phi chức năng & 12 ngưỡng SPEC):** Nhấn mạnh mọi ngưỡng đều có đơn vị và lý do chọn (500 ms chu kỳ quét, 2–3 s đổi đèn theo Park Agility, 2 s ổn định vào/ra & 5 s cho đỗ lệch, 15 s watchdog mất nút).
- **Slide 22 (Máy trạng thái — H.4):** Giải thích 2 lớp chống nhiễu nối tiếp trong `sim/slot_fsm.c`: (1) **bộ lọc trung vị 3/5 mẫu**, (2) **bộ đếm ổn định 2 giây (trống/có xe) và 5 giây (đỗ lệch)** kèm cơ chế reset `pending` tránh cộng dồn khi người đi chậm qua ô.
- **Slide 23 (Chuẩn MISRA-C):** Nêu rõ 3 mô-đun lõi áp dụng MISRA-C (`rs485_protocol`, `slot_fsm`, `allocator`), chạy `./sim --fsm` cho độ trễ TB **2005 ms ≤ 3 giây** và **0,0%** báo sai ở nhiễu 2%; riêng `slot_fsm` đạt **7/7 ca test**.

### E. Phần 4 — Lê Tuấn Minh (Slide 24 – 34)
- **Slide 24–27 (Kiến trúc & cấu trúc dữ liệu):** Đi nhanh qua đường dữ liệu (H.2), kiến trúc 4 tầng (H.3), bảng **7 mô-đun & 3 giao diện chốt** (`slot_state.h`, `rs485_protocol.h`, sơ đồ chân) cho phép phát triển song song, và sơ đồ lớp 4 lớp (H.5).
- **Slide 28–29 (Bài báo chính & Hàm chi phí):**
  - Kế thừa bài báo *Geng & Cassandras (IEEE Trans. ITS 2013)* (có sẵn đối chứng G trùng với `backend/state.py` của kho `aymanmali`).
  - Rút gọn MILP thành hàm chi phí 4 thành phần chuẩn hoá `[0..1000]` nhân 1000 giữ số nguyên (`int32_t`, không float), trọng số mặc định `350/350/150/150`, kèm giữ chỗ `pg_reserve` 60 giây.
- **Slide 30–31 (Kết quả mô phỏng & `--sweep` — ĐỈNH CAO ĂN ĐIỂM):**
  - Chỉ vào kết quả mô phỏng **bãi 6 ô (30 xe)**: ParkPilot giảm **4,7%** quãng lái (44,8 vs 47,0 cm), giảm **1,7%** quãng đi bộ (30,5 vs 31,0 cm), **tổng giảm 3,5%** (75,3 vs 78,0 cm), giảm thời gian chờ từ 61 s xuống 54 s, lệch tải giữ nguyên 2 xe. Trên **1000 kịch bản ngẫu nhiên** (`--random 1000`), ParkPilot thắng **579**, hoà **163**, thua **258**.
  - Chỉ vào **Bảng `--sweep`**: **1390/1771 bộ trọng số thắng G**, **262 bộ** đạt tối ưu 75,3 cm/xe — trong đó có ngay bộ mặc định `350/350/150/150` (**+0,0%** so với tốt nhất). Nếu thầy hỏi về `w4`: mở `./sim --peak`.
- **Slide 32–34:** Tóm tắt phân công 4 thành viên, kho Git `park-pilot`, 4 gạch đầu dòng kết luận và mở phần hỏi đáp + demo trực tiếp trên máy.

---

## 3. Lệnh demo & sửa code trực tiếp trên máy (Tiêu chí 5)

Cả 4 bạn mở sẵn Terminal tại thư mục `ParkPilot/sim`:

```bash
make demo                              # chạy trọn bộ 6 bước: 29 test + --bus + --fsm + 30 xe + --random 1000 + --sweep
make test                              # chạy 29 ca kiểm thử (RS-485, slot_fsm, bus_node, allocator)
./sim                                  # Minh: so sánh ParkPilot vs Đối chứng G (30 xe)
./sim --random 1000                    # Minh: 1000 kịch bản ngẫu nhiên (thắng 579 / hoà 163 / thua 258)
./sim --peak                           # Minh: kịch bản giờ cao điểm (thấy tác dụng của w4)
./sim --w1 700 --w2 100 --w3 100 --w4 100   # Minh: đổi trọng số trực tiếp theo yêu cầu của thầy
./sim --sweep                          # Minh: quét toàn bộ 1771 tổ hợp trọng số
./sim --bus                            # Hy: khung hex RS-485 (10 byte) & vét cạn 3240 lỗi 1-2 bit
./sim --fsm --noise 20                 # Lâm: 5 tình huống & 1000 lượt nhiễu 2% (lọc 3 vs 5 mẫu)
```

### Nếu thầy yêu cầu sửa code tại chỗ theo từng người
- **Minh:**
  - Đổi trọng số ngay bằng CLI (`./sim --w1 ... --w2 ...`) hoặc sửa mặc định trong `sim/sim_main.c` dòng 136, hoặc đổi khoảng cách 1 ô trong `sim/park_graph.c` dòng 14–16 rồi chạy `make && ./sim`.
- **Hy:**
  - Mở `sim/rs485_protocol.c` (dòng 7: `spg_crc16_modbus`, dòng 28: `spg_encode_frame`, dòng 56: `spg_decode_frame`) và `sim/bus_node.c` (`node_on_frame`, `master_watchdog`).
  - Nếu thầy bảo thử hỏng bit hoặc đổi timeout: sửa `OFFLINE_MS` trong `sim/bus_node.h` dòng 15 hoặc bit lật trong `sim/test_all.c` dòng 48 rồi chạy `make test`.
- **Lâm:**
  - Mở `sim/slot_fsm.c` (`median_win`, `slot_tick`) và `sim/slot_fsm.h` (`SLOT_SETTLE_MS = 5000U`).
  - Nếu thầy bảo đổi thời gian chống nhiễu (ví dụ 3 giây thay vì 5 giây) hoặc tăng cửa sổ lọc lên 5 mẫu: sửa `SLOT_SETTLE_MS` / `slot_init(&s, 5U)` rồi chạy `make test`.
- **Hiệp:**
  - Mở `03-PHAN-CUNG.md` (Mục 3, 4, 5, 6) giải thích sơ đồ chân, nguồn tách 2 nhánh và 3 điểm khớp áp; chạy `make test` và `./sim` chứng minh nắm được tổng thể dự án.

---

## 4. Tin nhắn mẫu đăng ký xung phong trên Teams (gửi trước 19:00 ngày 15/12)

> Em chào thầy ạ. Em là Lê Tuấn Minh (MSSV: 202414936), đại diện **Nhóm 17 (ParkPilot)** mã lớp **176063** (gồm 4 thành viên: Lê Tuấn Minh, Võ Phan Phượng Hy, Vũ Thành Lâm, Trần Minh Hiệp). Nhóm 17 xin đăng ký xung phong bảo vệ vào buổi học ngày 16/12 ạ. Em cảm ơn thầy!
