# ParkPilot — Hệ thống hướng dẫn đỗ xe trong bãi

Bài tập lớn học phần **Hệ thống nhúng và thiết kế giao tiếp** — Đại học Bách Khoa Hà Nội.

| Mục | Nội dung |
|---|---|
| Mã lớp | `176063` |
| Nhóm thực hiện | **Nhóm 17** |
| Phương án đề bài | Phương án 1 — Tham chiếu sản phẩm thương mại có sẵn |
| Quy mô trình diễn | Mô hình tỉ lệ 1:64, bãi 6 ô, 2 nhánh (3 ô/nhánh), 12 cảm biến IR, xe Hot Wheels |
| Chuẩn lập trình | C99 (`-Wall -Wextra -Werror`), phạm vi MISRA-C cho 3 mô-đun lõi |
| Kho mã nguồn | https://github.com/ifiloveyouwillyoulov/park-pilot |

## Thành viên nhóm và phân công

| STT | Họ và tên | MSSV | Vai trò | Phạm vi phụ trách & tệp mã nguồn |
|---|---|---|---|---|
| 1 | **Lê Tuấn Minh** *(Nhóm trưởng)* | `202414936` | Vai trò C — Thuật toán điều phối & tích hợp | Kiến trúc hệ thống, đồ thị bãi, hàm chi phí 4 thành phần (`sim/park_graph.c`, `sim/allocator.c`, `sim/sim_main.c`, `firmware/src/esp32_master/gate.cpp`), quản lý kho Git |
| 2 | **Võ Phan Phượng Hy** | `202414919` | Vai trò A — Truyền thông | Bus nối tiếp đa điểm Open-Drain `3,3 V` (khung nhị phân chuẩn RS-485/MODBUS), CRC-16 `0xA001` & watchdog 15 giây (`sim/rs485_protocol.c`, `sim/bus_node.c`, `firmware/src/esp32_master/bus_master.cpp`) |
| 3 | **Vũ Thành Lâm** | `202414929` | Vai trò B — Cảm biến & lớp lõi | Chỉ tiêu SPEC, máy trạng thái ô đỗ, bộ lọc trung vị 3/5 mẫu, trễ ổn định 2s/5s, MISRA-C, driver WS2812 & dẫn dừng (`sim/slot_fsm.c`, `sim/test_all.c`, `firmware/src/bluepill_node/`, `firmware/src/esp32_master/guide.cpp`) |
| 4 | **Trần Minh Hiệp** | `202414909` | Vai trò D — Phần cứng & mô hình | Khảo sát thị trường, bảng vật tư, sơ đồ nối dây ESP32/STM32, nguồn & 3 điểm khớp mức áp, hiển thị & MQTT (`03-PHAN-CUNG.md`, `firmware/src/esp32_master/display.cpp`, `telemetry.cpp`) |

## Tổng quan đề tài & Cấu trúc Quy trình thiết kế 9 bước

Bãi đỗ xe tự biết ô nào trống bằng cảm biến tại từng ô (2 cảm biến hồng ngoại/ô phát hiện xe đỗ lệch), tự chỉ định ô hợp lý nhất bằng hàm chi phí số nguyên 4 thành phần, hiển thị trạng thái bằng đèn địa chỉ WS2812 và biển chỉ hướng, đồng thời hỗ trợ dẫn dừng đúng vị trí trong ô.

Toàn bộ hồ sơ thiết kế, hai bộ Slide thuyết trình và kịch bản bảo vệ đã được chuẩn hóa theo **Quy trình thiết kế hệ thống nhúng 9 bước** (chi tiết tại [`06-QUY-TRINH-9-BUOC.md`](06-QUY-TRINH-9-BUOC.md)):

| Bước | Giai đoạn quy trình | Trọng tâm & Kết quả trong dự án ParkPilot |
|---|---|---|
| **Bước 1** | **Xác định nhu cầu & Khảo sát** | Khảo sát **16 sản phẩm thương mại**, **25 công trình khoa học (`2004–2026`)** và **16 kho GitHub** (đã biên dịch, chạy `3/3 PASS` kho `aymanmali` MIT), có liên kết từng nguồn; lập **Bảng kết luận tổng hợp sau khảo sát** & chốt 5 HLR |
| **Bước 2** | **Xác định yêu cầu kỹ thuật (SPEC)** | Hệ thống hóa **10 yêu cầu chức năng (`FR01–FR10`)** và **8 yêu cầu phi chức năng (`NFR01–NFR08`)**, đặc tả I/O (`3,3 V`), bảng chân lý ô đỗ và **12 ngưỡng SPEC định lượng** truy vết xuyên suốt |
| **Bước 3** | **Lập kế hoạch & Phân công** | Khung SMART (`< 1,2 triệu`, lịch kế hoạch `1–25/12/2026`), 2 nhánh song song, 3 giao diện chốt sớm, phân công 4 vai trò, **kế hoạch 15 việc đối chiếu thực tế** và **bảng việc theo người, theo tuần** |
| **Bước 4** | **Thiết kế sơ đồ khối** | Sơ đồ khối phần cứng phân tán trên **bus UART đa điểm Open-Drain `3,3 V`** (bỏ mô-đun trung gian `TTL–RS485`), kiến trúc 4 tầng / 7 mô-đun, dung lượng `.elf`, khung nhị phân `CRC-16/MODBUS`, API MQTT & FSM 5 trạng thái |
| **Bước 5** | **Tính toán thiết kế & Chọn linh kiện** | Tính hình học ô `1:64` (IR `7 cm`), dòng đỉnh `2,43 A → nguồn 5V–3A` tách 2 nhánh, bus `115.200 bps` quét `~4 ms`, xử lý 3 giao diện `5 V/3,3 V` (`14 IR cấp 3,3 V`), `TIM4+DMA` `800 kHz`, `VL53L0X` chống nháy & BOM **`880.000 đ`** |
| **Bước 6** | **Chọn phương án tối ưu** | Bảng so sánh đa tiêu chí tối ưu phần cứng (`STM32 Blue Pill`, `2×IR MH-IR01`, `VL53L0X`, **UART đa điểm Open-Drain `3,3 V`**), đối chiếu PCB công nghiệp & quét **`1.771` bộ trọng số (`--sweep`)** chốt `350/350/150/150` (`-3,5%` vs G) |
| **Bước 7** | **Chế tạo mẫu & Kiểm thử** *(đang thực hiện: còn Khu B ô 1 và đèn, MQTT, gắn sàn, 4 phép đo)* | Mã lõi `sim/` đạt **`29/29 PASS`**, `--bus` bắt **`3.240/3.240`** lỗi bit, `--fsm` trễ **`2.005 ms`** (`0,0%` sai); chạy thật **3 bo MCU chung bus (`~4 ms/vòng`, `0` lỗi)** + OLED mũi tên `32×32` + `VL53L0X` + 2 cổng Servo & **Bảng 7 kịch bản dự phòng** |
| **Bước 8–9** | **Thương mại hóa & Triển khai B2B** | Định hướng ngoài phạm vi học phần: lộ trình lên PCB công nghiệp `12–24 V` (TVS `SM712/SMBJ28A`, đầu đo `IP65`, giá SMT `< 15–25 USD/ô`) và giải pháp B2B cho bãi đỗ vừa `50–300 chỗ` |

## Kết quả mô phỏng và kiểm thử

- **Bộ kiểm thử đơn vị & tích hợp (`sim/test_all`):** **29/29 PASS**, biên dịch sạch không cảnh báo với `gcc -Wall -Wextra -Werror -std=c99 -O2` (thuần số nguyên, không cấp phát động, không đệ quy).
- **Kiểm chứng truyền thông (`./sim --bus`) & máy trạng thái (`./sim --fsm`):** vét cạn đảo 1–2 bit khung 10 byte (3 ô/nút) bắt **3240/3240 (100%)**; ổn định 2 giây (trống/có xe) & 5 giây (đỗ lệch) cho trễ trung bình **2005 ms** (đạt SPEC ≤ 3 giây) và **0,0%** báo sai ở nhiễu 2%.
- **Mô phỏng điều phối (`./sim`, `--random 1000`, `--sweep`):** trên bãi 6 ô (kịch bản cố định 30 xe), ParkPilot giảm **4,7%** quãng lái (44,8 vs 47,0 cm/xe), **1,7%** đi bộ (30,5 vs 31,0 cm/xe), **3,5%** tổng quãng (75,3 vs 78,0 cm/xe), thời gian chờ giảm từ 61 s xuống 54 s, lệch tải giữ nguyên **2 xe**. Trên **1000 kịch bản ngẫu nhiên**, ParkPilot thắng **579**, hoà **163**, thua **258** (cộng dồn giảm **0,3%**); trên **1771 bộ trọng số**, **1390/1771 bộ thắng G**, trong đó bộ mặc định `350/350/150/150` đạt đúng mức tối ưu **75,3 cm/xe** (262 bộ đồng hạng).

![So sánh kết quả mô phỏng ParkPilot và Đối chứng G](sim/sim_chart.png)

## Tiến trình dự án (cập nhật 28/12/2026)

### 1. Tổng quan các giai đoạn

| Giai đoạn | Hạng mục | Trạng thái | Kết quả đạt được |
|---|---|---|---|
| 1 | Khảo sát & chốt chỉ tiêu SPEC | ✅ Hoàn thành | 16 sản phẩm thương mại, 25 công trình khoa học (8 phân tích sâu, 17 mở rộng), 16 kho GitHub (2 phân tích sâu, 14 đối chiếu), 12 ngưỡng kỹ thuật |
| 2 | Thiết kế kiến trúc & mã lõi C99/MISRA-C (`sim/`) | ✅ Hoàn thành | Kiến trúc 4 tầng / 7 mô-đun, quy mô 6 ô (2 khu × 3 ô), **29/29 test PASS**, giảm 3,5% tổng quãng đường |
| 3 | Báo cáo cuối kỳ & Slide thuyết trình | ✅ Hoàn thành | Báo cáo Word 8 chương (68 trang, **46 bảng**, 9 hình, **59 nguồn tham khảo**, kiến trúc **UART đa điểm Open-Drain**, BOM `880.000 đ`, link DOI bấm được) + Slide PowerPoint **58 trang** đầy đủ bảng |
| 4 | Firmware PlatformIO (`firmware/`) | ✅ Hoàn thành | `esp32_master` + `node_a_u3`/`node_b_od` (TX Open-Drain `3,3 V`) dùng chung mã lõi `sim/`, driver WS2812 `TIM4+DMA` (`PB7`), OLED mũi tên `32×32`, `VL53L0X` chống nháy, 2 cổng Servo đối xứng |
| 5 | Nạp mạch & chạy đồng thời 3 bo + ngoại vi | ✅ Hoàn thành | Cả 2 nút STM32 chạy chung **bus UART Open-Drain** (`~4 ms/vòng`, `0` lỗi, bỏ mô-đun `MAX485`); Khu A đủ 3 ô; `OLED 0x3C`, `VL53L0X 0x29` + đèn giao thông 3 màu, 2 IR cổng + 2 Servo đã chạy chuẩn |
| 6 | Cố định lên sàn mô hình `1:64` & đo nghiệm thu | 🔄 Đang hoàn thiện | Chỉnh nốt IR ô 1 Khu B, gắn cố định lên sàn `400 × 300 mm` và thực hiện 4 bài đo vật lý |

### 2. Trạng thái phần cứng chi tiết

Bảng chân và tình trạng từng dây nối: **`03-PHAN-CUNG.md` mục 0, 3, 4**.

| Hạng mục | Trạng thái | Kết quả kiểm chứng |
|---|---|---|
| ESP32 bộ trung tâm (`esp32_master`) | ✅ Đã nạp, chạy | Vietduino CH340 (`8C:94:DF:6D:90:D4`); hỏi vòng bus **100 ms**, báo mất nút sau 15 s, heap ổn định (`344.888 byte`), lệnh Serial `i`/`o`/`s`/`r`, `1..3` (servo), `4` (OLED), `5` (kiểm dây bus), `6` (mở cổng thủ công), `7` (đọc thô IR cổng) |
| STM32 nút Khu A (`node_a_u3`, địa chỉ 1) | ✅ Đủ 3 ô (27/12) | Bus trên USART3 (`B10` phát open-drain, `B11` nhận); 6 IR `PA0–PA5` + 3 bóng `PB7`, che từng ô ra đúng trống/có xe/đỗ lệch |
| STM32 nút Khu B (`node_b_od`, địa chỉ 2) | ✅ ONLINE, ⚠️ IR ô 1 | Bus `A9` (open-drain) / `A10`. IR ô 1 cần chỉnh biến trở/thay (`PA0` không thấy, `PA1` luôn thấy) |
| Bus ESP32 ↔ 2 nút (**UART đa điểm Open-Drain `3,3 V`**, bỏ `MAX485`) | ✅ Chốt chính thức (27/12) | `GPIO17` → `B11` (A) + `A10` (B); `B10` (A) + `A9` (B) Open-Drain chung → `GPIO16` (pull-up); `GND` chung. Cả 2 `ONLINE`, `0` lỗi khung, vòng hỏi **`~4 ms`** |
| Cảm biến IR (`PA0–PA5`, cấp 3,3 V) | ✅ Khu A đủ 3 ô (27/12) | Che 2 cái: có xe (đỏ); che 1 cái: đỗ lệch (vàng); bỏ ra: trống (xanh). **Bắt buộc cấp `3,3 V`** (`PA0–PA7` không chịu 5 V) |
| Đèn WS2812B (bóng rời, `PB7`, TIM4 kênh 2 + DMA1 kênh 7) | ✅ 3 bóng/nút (27/12) | Nối thẳng `PB7`, bỏ đệm `74AHCT125`; 1 bóng/ô (`WS2812_NLED = 3`), đổi màu theo cảm biến |
| 2 IR cổng (`D23, D25`) & 2 Servo thanh chắn (`D18, D19`) | ✅ Chốt góc (28/12) | Cấp Servo từ **nguồn DC riêng** (`0` reset); Cổng vào `D18` đóng `667` → mở `1667 µs` (ngược kim đồng hồ), Cổng ra `D19` đóng `1667` → mở `667 µs` (cùng kim đồng hồ), trễ đóng `2,0 s`, retry khi đầy mỗi `2,0 s` |
| OLED SSD1306 0,96" (`0x3C`) + Mũi tên chỉ hướng `32×32` | ✅ Chốt hiển thị (27/12) | Hiện số chỗ trống lớn `CON n cho`, `Khu A/B` và vẽ **mũi tên `32×32` (`TRAI / PHAI`)** gợi ý ô tiếp theo & ô vừa cấp (`15 s`) |
| `VL53L0X (0x29)` + Đèn giao thông 3 màu (`D14/D13/D33`) | ✅ Chốt ngưỡng (27/12) | Chung I2C với OLED; bù `-12 mm`, Đỏ `≤ 22 mm`, Vàng `22–42 mm`, Xanh `> 42 mm`; trễ `4 mm` + lọc bền vững `3 mẫu (~90 ms)` không nháy |

> **Lưu ý phần cứng khi làm tiếp:** Hai bo Blue Pill 128 KB (A và B) là chip clone có thanh ghi UID đọc ra toàn `0`, cần giữ nhãn dán **A / B** trên bo (nếu lẫn có thể đọc byte đầu của `g_node` qua ST-Link: `01` = Khu A, `02` = Khu B). Bo Blue Pill 64 KB cũ bị lỗi chân nhận `PA10`, để riêng làm dự phòng.

### 3. Việc cần làm tiếp (Checklist bàn giao)

- [ ] **Khu B: chỉnh/thay IR ô 1** (`PA0` không thấy, `PA1` luôn thấy) và gắn đủ 3 bóng `WS2812B`, rồi che thử đủ 3 ô; vặn biến trở IR nhận ở `~7 cm`.
- [ ] **Nguồn:** tải nào lấy được từ **nguồn DC riêng** thì lấy từ nguồn (2 servo, chuỗi 6 bóng WS2812B khi lắp lên sàn), không lấy từ chân 5V/3V3 của bo; luôn nối chung `GND`.
- [ ] **Bật MQTT & cố định lên sàn mô hình `1:64` (`400 × 300 mm`):** Tạo `firmware/src/esp32_master/secrets.h` từ `secrets.example.h` để kiểm tra bản tin JSON MQTT, hoàn thiện sàn mô hình 6 ô và thực hiện 4 bài đo vật lý.

Chi tiết nhật ký từng ngày ở `01-TIEN-DO.md`, kế hoạch ở `02-KE-HOACH.md`, việc còn lại & câu hỏi phản biện ở `04-VIEC-CON-LAI.md`, hướng dẫn nạp & chẩn đoán mạch ở `firmware/README.md`.

## Nạp firmware (PlatformIO)

```bash
cd firmware
pio run -e esp32_master -t upload   # ESP32 qua cáp USB (CH340)
pio run -e node_a_u3 -t upload      # Blue Pill Khu A qua ST-Link V2
pio run -e node_b_od -t upload      # Blue Pill Khu B qua ST-Link V2
pio device monitor -e esp32_master  # xem nhật ký ESP32, 115200
```

Hai nút chung dây phải nạp đúng `node_a_u3` và `node_b_od` (TX open-drain). Không nối chung TX khi còn nạp bản `node_a`/`node_b` (TX đẩy kéo), hai chân sẽ chập.

## Chạy nhanh mô phỏng và kiểm thử

```bash
cd sim
make          # biên dịch sạch -Wall -Wextra -Werror -std=c99
make demo     # chạy trọn bộ 6 bước: 29 test + --bus + --fsm + 30 xe + --random 1000 + --sweep
make test     # chạy 29 ca kiểm thử (RS-485, slot_fsm, bus_node, allocator)
./sim         # so sánh ParkPilot với phương án đối chứng G (kịch bản cố định 30 xe)
./sim --bus   # trình diễn khung hex RS-485 (10 byte), giải nghĩa bit & vét cạn 3240 lỗi 1-2 bit
./sim --fsm   # trình diễn lọc trung vị 3/5 mẫu, 5 tình huống & 1000 lượt có nhiễu
./sim --random 1000   # 1000 kịch bản ngẫu nhiên kiểm chứng tính tổng quát
./sim --peak  # kịch bản giờ cao điểm (đợt 5 xe cách nhau 2 s, kích hoạt w4)
./sim --sweep # quét toàn bộ 1771 tổ hợp trọng số
./sim --w1 700 --w2 100 --w3 100 --w4 100   # thử đổi trọng số trực tiếp
```

## Cấu trúc kho mã nguồn

| Tệp / Thư mục | Nội dung |
|---|---|
| `Bao-cao-ParkPilot-Nhom17.docx` | Báo cáo bài tập lớn Nhóm 17 (8 chương, **46 bảng**, 9 hình, **16 sản phẩm, 25 công trình, 16 kho GitHub**, lịch kế hoạch 1–25/12, kiến trúc **UART đa điểm Open-Drain**, BOM `880.000 đ`, `FR01–FR10 / NFR01–NFR08`, link DOI bấm trực tiếp) |
| `06-QUY-TRINH-9-BUOC.md` | Hồ sơ kỹ thuật chi tiết theo **Quy trình thiết kế hệ thống nhúng 9 bước** (khảo sát 16 sản phẩm + **25 công trình khoa học** + 16 kho GitHub, kết luận khảo sát, `FR/NFR`, WBS, tính toán & dự phòng) |
| `Slide-ParkPilot-Nhom17.pptx` | Bộ slide thuyết trình bảo vệ chuẩn HUST (**58 trang**, 16 trang khảo sát ở Bước 1, 6 trang kế hoạch và phân công ở Bước 3, 9 hình vẽ, link bấm trực tiếp) |
| `Slide-ParkPilot-Nhom17-Canva.pptx` / `.pdf` | Bản slide thiết kế trên Canva (31 trang, **bản cũ**: còn 3 bài báo, BOM 974.000 đ và MAX485). Bản dùng để bảo vệ là `Slide-ParkPilot-Nhom17.pptx` |
| `sim/` | Mã nguồn C99 chuẩn MISRA-C (`rs485_protocol`, `slot_fsm`, `bus_node`, `park_graph`, `allocator`), mô phỏng 30 xe và bộ 29 ca kiểm thử |
| `firmware/` | Project PlatformIO cho phần cứng thật: `esp32_master` (ESP32) và `node_a_u3`/`node_b_od` (Blue Pill, có driver WS2812), dùng chung mã lõi trong `sim/` |
| `01-TIEN-DO.md` | Nhật ký tiến độ dự án theo ngày |
| `02-KE-HOACH.md` | Kế hoạch công việc, phân công, mốc kiểm tra |
| `03-PHAN-CUNG.md` | Danh sách linh kiện, sơ đồ chân ESP32/STM32, cấp nguồn, khớp mức điện áp và mã khung |
| `04-VIEC-CON-LAI.md` | Đối chiếu tiêu chí đánh giá và câu hỏi phản biện |
| `05-KICH-BAN-BAO-VE.md` | Kịch bản trình bày 4 thành viên theo Quy trình 9 bước và hướng dẫn demo/sửa code tại chỗ |
| `06-QUY-TRINH-9-BUOC.md` | Hồ sơ thiết kế tổng hợp đầy đủ theo **Quy trình 9 bước** (khảo sát 16 sản phẩm + 25 công trình + 16 kho GitHub, kế hoạch và phân công chi tiết, tính toán chọn linh kiện, tối ưu & kiểm thử) |

## Nguồn tham chiếu kỹ thuật

Bảng dưới là các nguồn dùng trực tiếp trong thiết kế. Danh mục đủ 59 nguồn có liên kết nằm ở cuối [`06-QUY-TRINH-9-BUOC.md`](06-QUY-TRINH-9-BUOC.md) và trong báo cáo Word.

| Nguồn | Vai trò |
|---|---|
| Geng & Cassandras, *IEEE Trans. ITS*, vol. 14, no. 3, pp. 1129–1139, 2013 | Hàm chi phí, cơ chế giữ chỗ, phương án đối chứng G |
| `aymanmali/smart-parking-guidance-system` (MIT) | Khung truyền RS-485, mã CRC-16, cấu trúc firmware tham chiếu |
| `adwar1209/iot-smart-parking-esp32` | Cấu hình mô phỏng Wokwi, luồng đọc cảm biến |
