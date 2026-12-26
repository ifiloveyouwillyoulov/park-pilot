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
| 2 | **Võ Phan Phượng Hy** | `202414919` | Vai trò A — Truyền thông | Bus RS-485 nửa song công, khung truyền, CRC-16 MODBUS & watchdog 15 giây (`sim/rs485_protocol.c`, `sim/bus_node.c`, `firmware/src/esp32_master/bus_master.cpp`) |
| 3 | **Vũ Thành Lâm** | `202414929` | Vai trò B — Cảm biến & lớp lõi | Chỉ tiêu SPEC, máy trạng thái ô đỗ, bộ lọc trung vị 3/5 mẫu, trễ ổn định 2s/5s, MISRA-C, driver WS2812 & dẫn dừng (`sim/slot_fsm.c`, `sim/test_all.c`, `firmware/src/bluepill_node/`, `firmware/src/esp32_master/guide.cpp`) |
| 4 | **Trần Minh Hiệp** | `202414909` | Vai trò D — Phần cứng & mô hình | Khảo sát thị trường, bảng vật tư, sơ đồ nối dây ESP32/STM32, nguồn & 3 điểm khớp mức áp, hiển thị & MQTT (`03-PHAN-CUNG.md`, `firmware/src/esp32_master/display.cpp`, `telemetry.cpp`) |

## Tổng quan đề tài & Cấu trúc Quy trình thiết kế 9 bước

Bãi đỗ xe tự biết ô nào trống bằng cảm biến tại từng ô (2 cảm biến hồng ngoại/ô phát hiện xe đỗ lệch), tự chỉ định ô hợp lý nhất bằng hàm chi phí số nguyên 4 thành phần, hiển thị trạng thái bằng đèn địa chỉ WS2812 và biển chỉ hướng, đồng thời hỗ trợ dẫn dừng đúng vị trí trong ô.

Toàn bộ hồ sơ thiết kế, hai bộ Slide thuyết trình và kịch bản bảo vệ đã được chuẩn hóa theo **Quy trình thiết kế hệ thống nhúng 9 bước** (chi tiết tại [`06-QUY-TRINH-9-BUOC.md`](06-QUY-TRINH-9-BUOC.md)):

| Bước | Giai đoạn quy trình | Trọng tâm & Kết quả trong dự án ParkPilot |
|---|---|---|
| **Bước 1** | **Xác định nhu cầu & Khảo sát** | Khảo sát sâu **3 phân khúc sản phẩm thương mại** (9 SP kèm giá & link), **3 bài báo quốc tế** (*Geng 2013*, *Mohandes 2019*, *Bo Li 2017*) và **2 kho GitHub** (`adwar1209`, `aymanmali` MIT — `3/3 PASS`); lập **Bảng kết luận tổng hợp sau khảo sát** & chốt 5 HLR |
| **Bước 2** | **Xác định yêu cầu kỹ thuật (SPEC)** | Hệ thống hóa **10 yêu cầu chức năng (`FR01–FR10`)** và **8 yêu cầu phi chức năng (`NFR01–NFR08`)**, đặc tả I/O (`3,3 V`), bảng chân lý ô đỗ và **12 ngưỡng SPEC định lượng** truy vết xuyên suốt |
| **Bước 3** | **Lập kế hoạch & Phân công** | Khung SMART (`< 1,2 triệu`, `7 tuần`), 2 nhánh song song, 3 giao diện chốt sớm, phân công 4 vai trò và **Bảng bàn giao tệp cụ thể kèm hạn hoàn thành** |
| **Bước 4** | **Thiết kế sơ đồ khối** | Sơ đồ khối phần cứng phân tán, luồng dữ liệu, kiến trúc 4 tầng / 7 mô-đun, trình tự khởi động & dung lượng `.elf` thực tế 3 bo, khung RS-485 CRC-16, API MQTT & FSM 5 trạng thái |
| **Bước 5** | **Tính toán thiết kế & Chọn linh kiện** | Tính hình học ô `1:64` (IR `7 cm`), dòng đỉnh `2,43 A → nguồn 5V–3A` tách 2 nhánh, bus `115.200 bps` & trở `120 Ω`, **3 mạch khớp áp** (`14 IR cấp 3,3 V`), `TIM4+DMA` `800 kHz` & BOM `974.000 đ` |
| **Bước 6** | **Chọn phương án tối ưu** | Bảng so sánh đa tiêu chí tối ưu phần cứng (`STM32 Blue Pill`, `2×IR MH-IR01`, `VL53L0X`, `RS-485`), đối chiếu PCB công nghiệp & quét **`1.771` bộ trọng số (`--sweep`)** chốt `350/350/150/150` (`-3,5%` vs G) |
| **Bước 7** | **Chế tạo mẫu & Kiểm thử** | Mã lõi `sim/` đạt **`29/29 PASS`**, `--bus` bắt **`3.240/3.240`** lỗi bit, `--fsm` trễ **`2.005 ms`** (`0,0%` sai); chạy thật **3 bo MCU (`ESP32 + 2 STM32 128 KB`)**, **Bảng 7 kịch bản xử lý sự cố – dự phòng** & 4 bài đo vật lý |
| **Bước 8–9** | **Thương mại hóa & Triển khai B2B** | Định hướng ngoài phạm vi học phần: lộ trình lên PCB công nghiệp `12–24 V` (TVS `SM712/SMBJ28A`, đầu đo `IP65`, giá SMT `< 15–25 USD/ô`) và giải pháp B2B cho bãi đỗ vừa `50–300 chỗ` |

## Kết quả mô phỏng và kiểm thử

- **Bộ kiểm thử đơn vị & tích hợp (`sim/test_all`):** **29/29 PASS**, biên dịch sạch không cảnh báo với `gcc -Wall -Wextra -Werror -std=c99 -O2` (thuần số nguyên, không cấp phát động, không đệ quy).
- **Kiểm chứng truyền thông (`./sim --bus`) & máy trạng thái (`./sim --fsm`):** vét cạn đảo 1–2 bit khung 10 byte (3 ô/nút) bắt **3240/3240 (100%)**; ổn định 2 giây (trống/có xe) & 5 giây (đỗ lệch) cho trễ trung bình **2005 ms** (đạt SPEC ≤ 3 giây) và **0,0%** báo sai ở nhiễu 2%.
- **Mô phỏng điều phối (`./sim`, `--random 1000`, `--sweep`):** trên bãi 6 ô (kịch bản cố định 30 xe), ParkPilot giảm **4,7%** quãng lái (44,8 vs 47,0 cm/xe), **1,7%** đi bộ (30,5 vs 31,0 cm/xe), **3,5%** tổng quãng (75,3 vs 78,0 cm/xe), thời gian chờ giảm từ 61 s xuống 54 s, lệch tải giữ nguyên **2 xe**. Trên **1000 kịch bản ngẫu nhiên**, ParkPilot thắng **579**, hoà **163**, thua **258** (cộng dồn giảm **0,3%**); trên **1771 bộ trọng số**, **1390/1771 bộ thắng G**, trong đó bộ mặc định `350/350/150/150` đạt đúng mức tối ưu **75,3 cm/xe** (262 bộ đồng hạng).

![So sánh kết quả mô phỏng ParkPilot và Đối chứng G](sim/sim_chart.png)

## Tiến trình dự án (cập nhật 21/12/2026)

### 1. Tổng quan các giai đoạn

| Giai đoạn | Hạng mục | Trạng thái | Kết quả đạt được |
|---|---|---|---|
| 1 | Khảo sát & chốt chỉ tiêu SPEC | ✅ Hoàn thành | 9 sản phẩm thương mại, 3 bài báo (chính: Geng & Cassandras 2013), 2 kho GitHub, 12 ngưỡng kỹ thuật |
| 2 | Thiết kế kiến trúc & mã lõi C99/MISRA-C (`sim/`) | ✅ Hoàn thành | Kiến trúc 4 tầng / 7 mô-đun, quy mô 6 ô (2 khu × 3 ô), **29/29 test PASS**, giảm 3,5% tổng quãng đường |
| 3 | Báo cáo cuối kỳ & Slide thuyết trình | ✅ Hoàn thành | Báo cáo Word 8 chương (**41 bảng**, `FR01–FR10 / NFR01–NFR08`, kết luận khảo sát, bàn giao file, dung lượng `.elf`, bảng dự phòng sự cố & link bấm được) + Slide PowerPoint **47 trang** đầy đủ bảng |
| 4 | Firmware PlatformIO (`firmware/`) | ✅ Hoàn thành | 3 môi trường (`esp32_master`, `node_a`, `node_b`) dùng chung trực tiếp mã lõi `sim/`, có driver WS2812 TIM4+DMA |
| 5 | Nạp mạch & kiểm chứng giao tiếp trên bo thật | ✅ Hoàn thành | Đã nạp cả 3 bo (1 ESP32 + 2 STM32 128 KB), nối thử UART 3,3 V từng nút lên `ONLINE` (~22,5 ms), kiểm tra PWM WS2812 qua SWD |
| 6 | Đấu ngoại vi, bus RS-485 đa nút & dựng sàn mô hình | 🔄 Đang thực hiện | Đã chạy vòng cảm biến → ESP32 → đèn trên nút Khu A (nối thẳng UART), OLED, 2 servo. Còn: IR ô 2–3 & cổng, bóng 2–3, VL53L0X, đèn mũi tên, bus RS-485 2 nút |

### 2. Trạng thái phần cứng chi tiết

Bảng chân và tình trạng từng dây nối: **`03-PHAN-CUNG.md` mục 0, 3, 4**.

| Hạng mục | Trạng thái | Kết quả kiểm chứng |
|---|---|---|
| ESP32 bộ trung tâm (`esp32_master`) | ✅ Đã nạp, chạy | Vietduino CH340 (`8C:94:DF:6D:90:D4`); hỏi vòng bus **100 ms** (thiết kế 500 ms, hạ từ 22/12 cho đèn đổi nhanh), báo mất nút sau 15 s, heap ổn định (344888 byte), lệnh Serial `i`/`o`/`s`/`r`, `1`/`2`/`3` (servo), `4` (thử OLED) |
| STM32 nút Khu A (`node_a`, địa chỉ 1) | ⚠️ Cần nạp lại | Bo đang lắp trên bàn hiện chạy firmware `node_b` (địa chỉ 2, đèn `PB7`) nên log ESP32 hiện cảm biến ở ô 4–6. Nạp lại `node_a` khi có ST-Link (đang cho mượn) |
| STM32 nút Khu B (`node_b`, địa chỉ 2) | ✅ Đã nạp | Blue Pill 128 KB (nhãn **B**), đã giao thành viên khác |
| Bus ESP32 ↔ 1 nút (nối thẳng UART, không mô-đun) | ✅ Chạy đúng | `GPIO17 → A10`, `GPIO16 ← A9`, `GND`; chu kỳ ~22,5 ms, nút đổi màu đèn theo lệnh `SET_LED` |
| Cảm biến IR ô 1 (`PA0/PA1`, cấp 3,3 V) | ✅ Đã thử 22/12 | Che 2 cái: có xe (đỏ); che 1 cái: đỗ lệch (vàng); bỏ ra: trống (xanh) |
| Cảm biến IR ô 2, ô 3 (`PA2–PA5`) | 🔧 Đang lắp | Có ~14–16 module IR (cần 12 ô + 2 cổng) |
| Đèn WS2812B (bóng rời, `PB7`, TIM4 kênh 2 + DMA1 kênh 7) | ✅ Bóng 1 chạy | Nối thẳng `PB7`, không đệm 74AHCT125; nháy đúng đỏ/xanh lá/xanh dương, đổi màu theo cảm biến. Bóng 2–3 nối tiếp đang lắp; firmware vẫn chia đèn theo thanh 8 bóng, cần nạp bản 3 bóng/nút |
| 2 servo thanh chắn (ESP32 `GPIO18/19`) | ✅ Đã thử | Cấp từ **nguồn DC riêng** (GND chung với ESP32), không reset; đóng 667 µs, mở 1667 µs (90°) |
| OLED SSD1306 0,96" (ESP32 `GPIO21/22`) | ✅ Đã thử 23/12 | Nhận ở `0x3C`, lệnh `4` chạy đủ các bước thử |
| Bus 2 nút qua RS-485 | ⏳ Thiếu linh kiện | Mới có 1 mô-đun MAX485, cần 3 (1 ESP32 + 2 nút) |
| VL53L0X, 2 IR cổng, đèn mũi tên & dẫn dừng | ⏳ Chưa lắp | **Lưu ý an toàn:** IR nối `PA0–PA5` của STM32 **bắt buộc cấp 3,3 V** (chỉ `PA8–PA15` chịu 5 V) |

> **Lưu ý phần cứng khi làm tiếp:** Hai bo Blue Pill 128 KB (A và B) là chip clone có thanh ghi UID đọc ra toàn `0`, cần giữ nhãn dán **A / B** trên bo (nếu lẫn có thể đọc byte đầu của `g_node` qua ST-Link: `01` = Khu A, `02` = Khu B). Bo Blue Pill 64 KB cũ bị lỗi chân nhận `PA10`, để riêng làm dự phòng.

### 3. Việc cần làm tiếp (Checklist bàn giao)

- [ ] **Khi có lại ST-Link:** nạp `node_a` cho bo Khu A trên bàn; đổi bảng đèn sang **3 bóng/nút, 1 bóng/ô** (`SLOT_LED`, `WS2812_NLED` trong `firmware/src/bluepill_node/`).
- [ ] **Kiểm 4 cảm biến IR ô 2, ô 3** (`PA2–PA5`, cấp 3,3 V) và vặn biến trở phát hiện ở ~7 cm.
- [ ] **Đấu bus RS-485 cả 2 nút cùng lúc:** mô-đun 3,3 V cho ESP32 (`GPIO17→DI`, `GPIO16←RO`, `GPIO4→DE+RE`) và 2 mô-đun `MAX485` cho 2 nút (`PA9→DI`, `PA10←RO`, `PA8→DE+RE`), nối chung `GND`, 2 trở `120 Ω` ở 2 đầu bus.
- [ ] **Đấu nốt ngoại vi ESP32:** `VL53L0X` chung I2C với OLED (`GPIO21/22`); 2 IR cổng (`GPIO23/25`, cấp 3,3 V, nối thẳng); đèn mũi tên (`GPIO26/27/32`) và dẫn dừng (`GPIO33/13/14`) đang là chân `GIẢ ĐỊNH` trong `config.h`.
- [ ] **Nguồn:** tải nào lấy được từ **nguồn DC riêng** thì lấy từ nguồn (servo, chuỗi bóng khi lắp đủ), không lấy từ chân 5V/3V3 của bo; luôn nối chung GND.
- [ ] **Bật MQTT & lắp mô hình 1:64:** Tạo `firmware/src/esp32_master/secrets.h` từ `secrets.example.h` để kiểm tra bản tin JSON MQTT, hoàn thiện sàn mô hình 6 ô và đo kiểm thực nghiệm.

Chi tiết nhật ký từng ngày ở `01-TIEN-DO.md`, kế hoạch ở `02-KE-HOACH.md`, việc còn lại & câu hỏi phản biện ở `04-VIEC-CON-LAI.md`, hướng dẫn nạp & chẩn đoán mạch ở `firmware/README.md`.

## Nạp firmware (PlatformIO)

```bash
cd firmware
pio run -e esp32_master -t upload   # ESP32 qua cáp USB (CH340)
pio run -e node_a -t upload         # Blue Pill Khu A qua ST-Link V2
pio run -e node_b -t upload         # Blue Pill Khu B qua ST-Link V2
pio device monitor -e esp32_master  # xem nhật ký ESP32, 115200
```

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
| `Bao-cao-ParkPilot-Nhom17.docx` | Báo cáo bài tập lớn Nhóm 17 (8 chương, **41 bảng**, 8 hình, `FR01–FR10 / NFR01–NFR08`, kết luận khảo sát, dung lượng `.elf`, bảng bàn giao & dự phòng sự cố, 20 link bấm trực tiếp) |
| `06-QUY-TRINH-9-BUOC.md` | Hồ sơ kỹ thuật chi tiết theo **Quy trình thiết kế hệ thống nhúng 9 bước** (khảo sát 3 phân khúc, kết luận khảo sát, `FR/NFR`, WBS & bàn giao, tính toán, kiểm thử & dự phòng) |
| `Slide-ParkPilot-Nhom17.pptx` | Bộ slide thuyết trình bảo vệ chuẩn HUST (**47 trang**, bao phủ đủ toàn bộ 41 bảng chi tiết, 8 hình vẽ & link bấm trực tiếp) |
| `Slide-ParkPilot-Nhom17-Canva.pptx` / `.pdf` | Bản slide thiết kế trên Canva (31 trang, đồng bộ **Quy trình thiết kế 9 bước**) |
| `sim/` | Mã nguồn C99 chuẩn MISRA-C (`rs485_protocol`, `slot_fsm`, `bus_node`, `park_graph`, `allocator`), mô phỏng 30 xe và bộ 29 ca kiểm thử |
| `firmware/` | Project PlatformIO cho phần cứng thật: `esp32_master` (ESP32) và `node_a`/`node_b` (Blue Pill, có driver WS2812), dùng chung mã lõi trong `sim/` |
| `01-TIEN-DO.md` | Nhật ký tiến độ dự án theo ngày |
| `02-KE-HOACH.md` | Kế hoạch công việc, phân công, mốc kiểm tra |
| `03-PHAN-CUNG.md` | Danh sách linh kiện, sơ đồ chân ESP32/STM32, cấp nguồn, khớp mức điện áp và mã khung |
| `04-VIEC-CON-LAI.md` | Đối chiếu tiêu chí đánh giá và câu hỏi phản biện |
| `05-KICH-BAN-BAO-VE.md` | Kịch bản trình bày 4 thành viên theo Quy trình 9 bước và hướng dẫn demo/sửa code tại chỗ |
| `06-QUY-TRINH-9-BUOC.md` | Hồ sơ thiết kế tổng hợp đầy đủ theo **Quy trình 9 bước** (khảo sát sâu 3 phân khúc SP + 3 bài báo + 2 kho GitHub, phân công chi tiết, tính toán chọn linh kiện, tối ưu & kiểm thử) |

## Nguồn tham chiếu kỹ thuật

| Nguồn | Vai trò |
|---|---|
| Geng & Cassandras, *IEEE Trans. ITS*, vol. 14, no. 3, pp. 1129–1139, 2013 | Hàm chi phí, cơ chế giữ chỗ, phương án đối chứng G |
| `aymanmali/smart-parking-guidance-system` (MIT) | Khung truyền RS-485, mã CRC-16, cấu trúc firmware tham chiếu |
| `adwar1209/iot-smart-parking-esp32` | Cấu hình mô phỏng Wokwi, luồng đọc cảm biến |
