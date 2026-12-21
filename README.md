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
| 1 | **Lê Tuấn Minh** *(Nhóm trưởng)* | `202414936` | Vai trò C — Thuật toán điều phối & tích hợp | Kiến trúc hệ thống, đồ thị bãi, hàm chi phí 4 thành phần (`sim/park_graph.c`, `sim/allocator.c`, `sim/sim_main.c`), quản lý kho Git |
| 2 | **Võ Phan Phượng Hy** | `202414919` | Vai trò A — Truyền thông | Bus RS-485 nửa song công, khung truyền, CRC-16 MODBUS & watchdog 15 giây (`sim/rs485_protocol.c`, `sim/bus_node.c`) |
| 3 | **Vũ Thành Lâm** | `202414929` | Vai trò B — Cảm biến & lớp lõi | Chỉ tiêu SPEC, máy trạng thái ô đỗ, bộ lọc trung vị 3/5 mẫu, trễ ổn định 5 giây, MISRA-C (`sim/slot_fsm.c`, `sim/test_all.c`) |
| 4 | **Trần Minh Hiệp** | `202414909` | Vai trò D — Phần cứng & mô hình | Khảo sát thị trường, bảng vật tư, sơ đồ nối dây ESP32/STM32, nguồn & 3 điểm khớp mức áp (`03-PHAN-CUNG.md`) |

## Tổng quan đề tài

Bãi đỗ xe tự biết ô nào trống bằng cảm biến tại từng ô (2 cảm biến hồng ngoại/ô phát hiện xe đỗ lệch), tự chỉ định ô hợp lý nhất bằng hàm chi phí số nguyên 4 thành phần, hiển thị trạng thái bằng đèn địa chỉ WS2812 và biển chỉ hướng, đồng thời hỗ trợ dẫn dừng đúng vị trí trong ô.

## Kết quả mô phỏng và kiểm thử

- **Bộ kiểm thử đơn vị & tích hợp (`sim/test_all`):** **29/29 PASS**, biên dịch sạch không cảnh báo với `gcc -Wall -Wextra -Werror -std=c99 -O2` (thuần số nguyên, không cấp phát động, không đệ quy).
- **Kiểm chứng truyền thông (`./sim --bus`) & máy trạng thái (`./sim --fsm`):** vét cạn đảo 1–2 bit khung 10 byte (3 ô/nút) bắt **3240/3240 (100%)**; ổn định 2 giây (trống/có xe) & 5 giây (đỗ lệch) cho trễ trung bình **2005 ms** (đạt SPEC ≤ 3 giây) và **0,0%** báo sai ở nhiễu 2%.
- **Mô phỏng điều phối (`./sim`, `--random 1000`, `--sweep`):** trên bãi 6 ô (kịch bản cố định 30 xe), ParkPilot giảm **4,7%** quãng lái (44,8 vs 47,0 cm/xe), **1,7%** đi bộ (30,5 vs 31,0 cm/xe), **3,5%** tổng quãng (75,3 vs 78,0 cm/xe), thời gian chờ giảm từ 61 s xuống 54 s, lệch tải giữ nguyên **2 xe**. Trên **1000 kịch bản ngẫu nhiên**, ParkPilot thắng **579**, hoà **163**, thua **258** (cộng dồn giảm **0,3%**); trên **1771 bộ trọng số**, **1390/1771 bộ thắng G**, trong đó bộ mặc định `350/350/150/150` đạt đúng mức tối ưu **75,3 cm/xe** (262 bộ đồng hạng).

![So sánh kết quả mô phỏng ParkPilot và Đối chứng G](sim/sim_chart.png)

## Tiến độ phần cứng (cập nhật 21/12/2026)

| Hạng mục | Trạng thái | Kết quả kiểm chứng |
|---|---|---|
| ESP32 bộ trung tâm (`esp32_master`) | ✅ Đã nạp, chạy | Hỏi vòng bus 500 ms, báo mất nút sau 15 s, heap ổn định; chưa nối màn hình, VL53L0X, servo, MQTT |
| STM32 nút Khu A (`node_a`, địa chỉ 1) | ✅ Đã nạp, chạy | Đọc RAM qua SWD: địa chỉ 1, 3 ô trống, PC13 nháy, IWDG 4 s |
| STM32 nút Khu B (`node_b`, địa chỉ 2) | ✅ Đã nạp, chạy | Đọc RAM qua SWD: địa chỉ 2, 3 ô trống, PC13 nháy |
| Bus ESP32 ↔ từng nút (nối thẳng UART 3,3 V) | ✅ Chạy đúng | Nút được nối chuyển `ONLINE`, nút còn lại `OFFLINE`; chu kỳ hỏi ~22,5 ms, nút nhận khung đều và đặt đèn theo lệnh `SET_LED` |
| Driver WS2812 (PB6, TIM4 + DMA1 kênh 7) | ✅ Viết xong, kiểm tra thanh ghi | 800 kHz, bit 0/1 = 0,40/0,80 µs, DMA gửi trọn khung 8 bóng; chưa thử với thanh đèn thật |
| Bus 2 nút cùng lúc qua MAX3485 | ⏳ Chờ linh kiện | — |
| Cảm biến IR, WS2812, servo, VL53L0X, màn hình | ⏳ Chờ linh kiện | IR phải cấp 3,3 V (PA0–PA7 của STM32 không chịu 5 V) |

Chi tiết từng ngày ở `01-TIEN-DO.md`, việc còn lại ở `04-VIEC-CON-LAI.md`, cách nạp và kiểm tra ở `firmware/README.md`.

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
| `Bao-cao-ParkPilot-Nhom17.docx` | Báo cáo bài tập lớn Nhóm 17 (8 chương, 8 hình, Mục 7.7 kết quả mô phỏng & kiểm thử) |
| `Slide-ParkPilot-Nhom17.pptx` | Bộ slide thuyết trình bảo vệ Nhóm 17 (34 trang, chia 4 khối theo 4 thành viên) |
| `Slide-ParkPilot-Nhom17-Canva.pptx` / `.pdf` | Bản slide thiết kế trên Canva |
| `sim/` | Mã nguồn C99 chuẩn MISRA-C (`rs485_protocol`, `slot_fsm`, `bus_node`, `park_graph`, `allocator`), mô phỏng 30 xe và bộ 29 ca kiểm thử |
| `firmware/` | Project PlatformIO cho phần cứng thật: `esp32_master` (ESP32) và `node_a`/`node_b` (Blue Pill, có driver WS2812), dùng chung mã lõi trong `sim/` |
| `01-TIEN-DO.md` | Nhật ký tiến độ dự án theo ngày |
| `02-KE-HOACH.md` | Kế hoạch công việc, phân công, mốc kiểm tra |
| `03-PHAN-CUNG.md` | Danh sách linh kiện, sơ đồ chân ESP32/STM32, cấp nguồn, khớp mức điện áp và mã khung |
| `04-VIEC-CON-LAI.md` | Đối chiếu tiêu chí đánh giá và câu hỏi phản biện |
| `05-KICH-BAN-BAO-VE.md` | Kịch bản trình bày 4 thành viên và hướng dẫn demo/sửa code tại chỗ |

## Nguồn tham chiếu kỹ thuật

| Nguồn | Vai trò |
|---|---|
| Geng & Cassandras, *IEEE Trans. ITS*, vol. 14, no. 3, pp. 1129–1139, 2013 | Hàm chi phí, cơ chế giữ chỗ, phương án đối chứng G |
| `aymanmali/smart-parking-guidance-system` (MIT) | Khung truyền RS-485, mã CRC-16, cấu trúc firmware tham chiếu |
| `adwar1209/iot-smart-parking-esp32` | Cấu hình mô phỏng Wokwi, luồng đọc cảm biến |
