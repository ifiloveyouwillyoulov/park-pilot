# Kế hoạch triển khai ParkPilot (Bước 3 — Quy trình thiết kế 9 bước)

> Hồ sơ đầy đủ của cả 9 bước thiết kế (*Bước 1: Nhu cầu & Khảo sát 16 sản phẩm / 25 công trình khoa học / 16 kho GitHub → Bước 2: SPEC → Bước 3: Lập kế hoạch & Phân công → Bước 4: Sơ đồ khối → Bước 5: Tính toán & Chọn linh kiện → Bước 6: Phương án tối ưu → Bước 7: Kiểm thử → Bước 8–9: Thương mại hóa & Bán hàng*) được trình bày chi tiết tại [`06-QUY-TRINH-9-BUOC.md`](06-QUY-TRINH-9-BUOC.md).

## 1. Sáu đầu việc lớn

| Số | Đầu việc | Đầu ra | Kế hoạch | Tiến độ (28/12/2026) |
|---|---|---|---|---|
| 1 | Đặt hàng và nhận linh kiện | Đủ linh kiện theo bảng vật tư | 9–16/12 | ✅ Đã đủ 100% linh kiện cho cấu hình chốt: ESP32, 2 Blue Pill 128 KB (+1 dự phòng), ST-Link V2, ~14–16 IR, bóng WS2812B rời, 2 SG90, OLED `0x3C`, `VL53L0X 0x29`, đèn giao thông 3 màu, nguồn DC riêng *(đã chốt bỏ mô-đun TTL–RS485 MAX485)* |
| 2 | Dựng nền phần mềm trên mô phỏng | Mã lõi C99/MISRA-C chạy trên máy, bộ kiểm thử qua hết | 10–18/12 | ✅ Hoàn thành (`sim/` 29/29 PASS, `--bus`, `--fsm`, `--random`, `--sweep`) |
| 3 | Chế tạo sàn mô hình | Sàn 6 ô (2 khu × 3 ô), cổng vào và cổng ra | 17–23/12 | 🔧 Sẵn sàng cố định các cụm mạch đã chạy trên bàn lên sàn `400 × 300 mm` |
| 4 | Tích hợp phần cứng với phần mềm | Hệ thống chạy thông từ cảm biến tới đèn | 16–23/12 | ✅ Đã chạy đồng thời 2 nút STM32 trên **bus UART đa điểm Open-Drain 3,3 V** (`~4 ms/vòng`, `0` lỗi), Khu A đủ 3 ô, OLED mũi tên `32×32`, `VL53L0X` + đèn giao thông 3 màu, 2 IR cổng + 2 Servo ngược chiều |
| 5 | Cải tiến thuật toán và đo số liệu | Bảng so sánh với phương án đối chứng G | 14–24/12 | ✅ Hoàn thành trên mô phỏng 6 ô (giảm 3,5% tổng quãng đường, 1390/1771 bộ thắng G) |
| 6 | Nghiệm thu và trình diễn | Báo cáo, slide, bảng số liệu, buổi trình diễn | 14–25/12 | ✅ Đã cập nhật Báo cáo Word (59 nguồn tham khảo, BOM `880.000 đ`) & Slide PowerPoint 58 trang; còn đo nghiệm thu 100 lượt trên sàn |

Đường tới hạn là chuỗi 1, 3, 4, 5, 6, nằm trong lịch kế hoạch 1–25/12/2026. Việc đặt hàng phải làm trước nhất.

## 2. Hai nhánh song song

Nhánh phần mềm chạy độc lập với tiến độ giao hàng, nhờ mô phỏng Wokwi và bộ kiểm thử đơn vị chạy thẳng trên máy tính. Nhánh phần cứng phụ thuộc thời gian giao hàng.

Nguyên tắc: bắt đầu nhánh phần mềm ngay, không chờ linh kiện.

## 3. Bốn vai trò kỹ thuật

| Vai trò | Phạm vi | Đầu ra cụ thể | Bắt đầu được ngay |
|---|---|---|---|
| A. Truyền thông | Bus nối tiếp đa điểm Open-Drain (khung chuẩn RS-485/MODBUS), hỏi đáp chủ tớ | Hàm mã hoá và giải mã khung CRC-16, vòng quét địa chỉ, xử lý khung lỗi & watchdog 15 s, bộ kiểm thử | Có |
| B. Cảm biến và lớp lõi | Đọc cảm biến, máy trạng thái, bộ lọc, dẫn dừng 3 vùng | Bộ lọc trung vị, cơ chế trễ trạng thái, trình điều khiển VL53L0X, hồ sơ MISRA-C | Có |
| C. Thuật toán điều phối | Đồ thị bãi, hàm chi phí, giữ chỗ, đo đạc | Cấu trúc đồ thị, hàm chi phí 4 thành phần, chương trình mô phỏng, bảng số liệu | Có |
| D. Phần cứng và mô hình | Mua sắm, chế tạo, lắp ráp, cấp nguồn, tầng giám sát | Sàn mô hình, cảm biến và đèn đã gắn, cổng hoạt động, bus đã đấu, bảng điều khiển web | Nằm trên đường tới hạn |

Nhóm trưởng phụ trách tích hợp, quản lý kho mã nguồn và tổng hợp báo cáo.

Nếu nhóm ít hơn 4 người: gộp A với B trước, sau đó gộp C vào nhóm trưởng, giữ D độc lập.

## 4. Ba giao diện phải chốt trước khi làm song song

Đây là điều kiện để 4 vai trò không chặn nhau.

1. Định dạng khung truyền trên bus, giữa A và B.
2. Cấu trúc dữ liệu trạng thái một ô đỗ, giữa B và C.
3. Sơ đồ chân kết nối, giữa D với A và B.

Chốt 3 giao diện này trong khoảng 8–11/12 theo kế hoạch, ghi vào kho Git, sau đó mới tách việc.

## 5. Bảng phân công

| Thành viên | Mã số sinh viên | Vai trò |
|---|---|---|
| Lê Tuấn Minh | 202414936 | Nhóm trưởng, Vai trò C (Thuật toán điều phối) |
| Võ Phan Phượng Hy | 202414919 | Vai trò A (Truyền thông RS-485) |
| Vũ Thành Lâm | 202414929 | Vai trò B (Cảm biến và lớp lõi) |
| Trần Minh Hiệp | 202414909 | Vai trò D (Phần cứng và mô hình) |

### Kế hoạch 15 việc và thực tế theo nhật ký

Lịch 1–25/12/2026 là khung kế hoạch, tổng hợp khi hoàn thiện hồ sơ ngày 28/12/2026. Cột thực tế lấy từ `01-TIEN-DO.md`.

| Số | Việc | Người chính | Phối hợp | Kế hoạch | Thực tế theo nhật ký | Tình trạng 28/12 |
|---|---|---|---|---|---|---|
| 1 | Xác định nhu cầu, chọn đề tài | **Minh** | Hy, Lâm, Hiệp | 1–3/12 | Chốt đề tài 11/12 | Xong |
| 2 | Khảo sát sản phẩm thương mại | **Hiệp** | Minh | 2–6/12 | 12–14/12, bổ sung 28/12 | Xong |
| 3 | Khảo sát bài báo khoa học | **Minh** | Hy, Lâm | 3–8/12 | 13/12, bổ sung 28/12 | Xong |
| 4 | Khảo sát, tái hiện kho GitHub | **Hy** | Lâm | 5–9/12 | 13/12, bổ sung 28/12 | Xong |
| 5 | Chốt chỉ tiêu, 3 giao diện, bảng vật tư | **Lâm** | Minh, Hy, Hiệp | 8–11/12 | 12–14/12, chốt 6 ô 20/12 | Xong |
| 6 | Đặt mua, nhận linh kiện | **Hiệp** | Minh | 9–16/12 | Có bo để nạp từ 20/12 | Xong |
| 7 | Viết mã lõi và 29 ca kiểm thử | **Lâm** | Hy, Minh | 10–16/12 | 14–15/12 | Xong |
| 8 | Mô phỏng, quét trọng số | **Minh** | Lâm | 14–18/12 | 14–20/12 | Xong |
| 9 | Firmware ESP32 và 2 nút STM32 | **Minh** | Hy, Lâm, Hiệp | 16–20/12 | 20–27/12 | Xong |
| 10 | Nạp bo, thông bus nhiều nút | **Hy** | Minh | 18–21/12 | 20–27/12 | Xong |
| 11 | Lắp cảm biến và đèn từng ô | **Lâm** | Hiệp | 19–23/12 | Từ 22/12; Khu A xong 27/12 | Còn Khu B |
| 12 | OLED, cổng servo, dẫn dừng, MQTT | **Hiệp** | Lâm, Minh | 19–23/12 | 21–28/12 | Còn thử MQTT |
| 13 | Làm sàn 400 × 300 mm, gắn mạch | **Hiệp** | Hy, Lâm | 17–23/12 | Chưa gắn sàn | Chưa xong |
| 14 | Bốn phép đo trên mô hình | **Lâm** | Minh, Hy, Hiệp | 23–24/12 | Chưa đo | Chưa làm |
| 15 | Báo cáo, slide, kịch bản bảo vệ | **Minh** | Hy, Lâm, Hiệp | 14–25/12 | 14–28/12 | Xong bản 28/12 |

### Việc của từng người theo tuần

| Thành viên | Tuần 1 (1–6/12) | Tuần 2 (7–13/12) | Tuần 3 (14–20/12) | Tuần 4 (21–25/12) | Tệp chịu trách nhiệm |
|---|---|---|---|---|---|
| **Lê Tuấn Minh** (Nhóm trưởng, vai trò C) | Chốt đề tài; bài báo về điều phối [1], [3], [16], [21], [22], [27], [28] | Giao diện dữ liệu ô; viết park_graph, allocator | Mô phỏng 30 xe, quét 1.771 bộ trọng số; firmware ESP32 | Tích hợp; đo 100 lượt vào ra; gộp báo cáo và slide | `sim/park_graph, allocator, sim_main; esp32_master/main.cpp, gate.cpp` |
| **Võ Phan Phượng Hy** (Vai trò A, truyền thông) | Tìm kho GitHub [4], [5], [46]–[59]; bài [17], [20], [26], [29], [30], [34] | Tái hiện kho MIT; chốt khung truyền; viết rs485_protocol | Viết bus_node, vòng hỏi đáp; nạp bo | Thông bus 2 nút; đo độ trễ đèn bằng video 60 khung/giây | `sim/rs485_protocol, bus_node; esp32_master/bus_master.cpp` |
| **Vũ Thành Lâm** (Vai trò B, cảm biến) | Bài báo cảm biến [2], [18], [19], [23]–[25], [31]–[33], [38] | Bảng chỉ tiêu; viết slot_fsm, bộ lọc trung vị | 29 ca kiểm thử, hồ sơ MISRA-C; firmware nút STM32 | Lắp IR và đèn từng ô; đo sai số dừng xe bằng thước kẹp | `sim/slot_fsm, test_all; bluepill_node/*, guide.cpp` |
| **Trần Minh Hiệp** (Vai trò D, phần cứng) | Khảo sát 16 sản phẩm [6]–[14], [39]–[45]; mô hình tương tự [35]–[37] | Bảng vật tư, sơ đồ chân; đặt mua linh kiện | Nhận hàng; bắt đầu làm sàn; nguồn 5 V hai nhánh | OLED, cổng servo, MQTT; gắn sàn; đo dòng và sụt áp | `03-PHAN-CUNG.md; display.cpp, telemetry.cpp; sàn mô hình` |

## 6. Bảy mô-đun chương trình

Biên giới mô-đun trùng biên giới phân công, để hạn chế xung đột khi cùng làm trên một kho.

| Mô-đun | Nội dung | Vai trò |
|---|---|---|
| rs485_protocol | Tính mã kiểm tra, mã hoá và giải mã khung | A |
| bus_master | Vòng quét địa chỉ, xử lý khung lỗi và quá hạn | A |
| slot_fsm | Máy trạng thái ô đỗ, bộ lọc trung vị, bộ đếm ổn định | B |
| sensor_io | Đọc chân vào số, đọc cảm biến VL53L0X | B |
| allocator | Đồ thị bãi, hàm chi phí, danh sách chỗ giữ | C |
| led_driver | Sinh tín hiệu điều khiển chuỗi bóng WS2812B rời (`PB7`) | B |
| telemetry | Đóng gói bản tin JSON, gửi qua MQTT | D |

Chuẩn MISRA-C áp dụng cho 3 mô-đun slot_fsm, allocator và rs485_protocol. Ba mô-đun này chỉ dùng số nguyên, không cấp phát động, không đệ quy.

## 7. Phân giai đoạn kiểm chứng

### Giai đoạn thiết kế, làm trên máy tính

| Nội dung | Phương pháp |
|---|---|
| Khung truyền và mã CRC-16 | Bộ kiểm thử đơn vị, đã xác nhận |
| Máy trạng thái ô đỗ và bộ lọc nhiễu | Bơm chuỗi giá trị cảm biến mô phỏng |
| Hàm chi phí và cơ chế giữ chỗ | Chạy chuỗi 30 xe theo kịch bản cố định |
| So sánh với phương án đối chứng | Tính 3 chỉ số từ đồ thị bãi |
| Cơ chế an toàn khi mất liên lạc | Ngắt nút trong mô phỏng, kiểm sau 15 giây |

### Giai đoạn thử nghiệm, làm trên mô hình

| Nội dung | Phương pháp |
|---|---|
| Thời gian đáp ứng của đèn báo | Quay video 60 khung hình trên giây, đếm khung |
| Tỉ lệ phát hiện sai và nhiễu chéo | Chạy 100 lượt vào ra, đối chiếu với quan sát |
| Sai số dừng xe | Đo bằng thước kẹp sau mỗi lượt |
| Dòng tiêu thụ và sụt áp khi servo khởi động | Đo bằng đồng hồ vạn năng tại đầu vào mỗi khối |

## 8. Ba chỉ số so sánh với phương án đối chứng

Ba chỉ số này tính thẳng từ đồ thị bãi, không cần đo vật lý, nên có số liệu ngay trong giai đoạn thiết kế.

| Chỉ số | Đơn vị | Ý nghĩa |
|---|---|---|
| Quãng đường lái trung bình | Xen ti mét trên mỗi xe | Từ cổng vào tới ô được chỉ định |
| Quãng đường đi bộ trung bình | Xen ti mét trên mỗi xe | Từ ô tới cửa ra dành cho người |
| Mức lệch tải giữa các nhánh | Xe | Chênh lệch số xe giữa nhánh đông nhất và nhánh vắng nhất |

Phương án đối chứng G lấy từ bài báo Geng và Cassandras 2013, và trùng với cách làm của kho tham chiếu thứ hai: chọn khu đang mở có nhiều ô trống nhất, không xét khoảng cách.

## 9. Mốc kiểm tra

| Mốc kế hoạch | Điều kiện hoàn thành | Trạng thái (28/12/2026) |
|---|---|---|
| 11/12 | Kho Git có đủ thành viên, 3 giao diện đã chốt, linh kiện đã đặt | ✅ Đã tạo kho Git, chốt 3 giao diện, có nhóm MCU chính |
| 18/12 | Mã lõi chạy trên mô phỏng, bộ kiểm thử đơn vị qua hết | ✅ `sim/` đạt 29/29 PASS, viết xong `firmware/` PlatformIO và nạp chạy trên cả 3 bo |
| 23/12 | Sàn mô hình xong, cảm biến và đèn đã gắn | 🔄 Khu A đủ 6 IR + 3 bóng, đúng cả 3 ô (trên bàn). Khu B còn chỉnh IR ô 1 và thử 3 bóng. Chưa gắn lên sàn. Đã chốt không dùng mô-đun RS-485 |
| 23/12 | Hệ thống chạy thông từ cảm biến tới đèn trên mô hình thật | 🔄 Trên bàn đã chạy thông: 2 nút chung bus UART Open-Drain ~4 ms/vòng, 0 lỗi; OLED, VL53L0X, 2 cổng IR + servo. Còn thử MQTT và gắn sàn |
| 24/12 | Có bảng số liệu so sánh với phương án đối chứng | ✅ Đã có trọn bộ số liệu mô phỏng 6 ô (30 xe, 1000 kịch bản ngẫu nhiên, 1771 bộ trọng số) |
| 25/12 | Báo cáo cuối kỳ và buổi trình diễn | 🔄 Đã có Báo cáo `.docx` & Slide `.pptx` 58 trang; còn gắn sàn và 4 bài đo vật lý (Bảng 7.5) |
