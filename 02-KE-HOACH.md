# Kế hoạch triển khai ParkPilot (Bước 3 — Quy trình thiết kế 9 bước)

> Hồ sơ đầy đủ của cả 9 bước thiết kế (*Bước 1: Nhu cầu & Khảo sát 3 phân khúc SP / 8 bài báo khoa học quốc tế (`2013–2025`) / 2 kho GitHub → Bước 2: SPEC → Bước 3: Lập kế hoạch & Phân công → Bước 4: Sơ đồ khối → Bước 5: Tính toán & Chọn linh kiện → Bước 6: Phương án tối ưu → Bước 7: Kiểm thử → Bước 8–9: Thương mại hóa & Bán hàng*) được trình bày chi tiết tại [`06-QUY-TRINH-9-BUOC.md`](06-QUY-TRINH-9-BUOC.md).

## 1. Sáu đầu việc lớn

| Số | Đầu việc | Đầu ra | Thời lượng | Tiến độ (28/12/2026) |
|---|---|---|---|---|
| 1 | Đặt hàng và nhận linh kiện | Đủ linh kiện theo bảng vật tư | 1 đến 2 tuần | ✅ Đã đủ 100% linh kiện cho cấu hình chốt: ESP32, 2 Blue Pill 128 KB (+1 dự phòng), ST-Link V2, ~14–16 IR, bóng WS2812B rời, 2 SG90, OLED `0x3C`, `VL53L0X 0x29`, đèn giao thông 3 màu, nguồn DC riêng *(đã chốt bỏ mô-đun TTL–RS485 MAX485)* |
| 2 | Dựng nền phần mềm trên mô phỏng | Mã lõi C99/MISRA-C chạy trên máy, bộ kiểm thử qua hết | 2 tuần | ✅ Hoàn thành (`sim/` 29/29 PASS, `--bus`, `--fsm`, `--random`, `--sweep`) |
| 3 | Chế tạo sàn mô hình | Sàn 6 ô (2 khu × 3 ô), cổng vào và cổng ra | 1 tuần | 🔧 Sẵn sàng cố định các cụm mạch đã chạy trên bàn lên sàn `400 × 300 mm` |
| 4 | Tích hợp phần cứng với phần mềm | Hệ thống chạy thông từ cảm biến tới đèn | 2 tuần | ✅ Đã chạy đồng thời 2 nút STM32 trên **bus UART đa điểm Open-Drain 3,3 V** (`~4 ms/vòng`, `0` lỗi), Khu A đủ 3 ô, OLED mũi tên `32×32`, `VL53L0X` + đèn giao thông 3 màu, 2 IR cổng + 2 Servo ngược chiều |
| 5 | Cải tiến thuật toán và đo số liệu | Bảng so sánh với phương án đối chứng G | 1 tuần | ✅ Hoàn thành trên mô phỏng 6 ô (giảm 3,5% tổng quãng đường, 1390/1771 bộ thắng G) |
| 6 | Nghiệm thu và trình diễn | Báo cáo, slide, bảng số liệu, buổi trình diễn | 1 tuần | ✅ Đã cập nhật Báo cáo Word (8 bài báo, BOM `880.000 đ`) & Slide PowerPoint 48 trang; còn đo nghiệm thu 100 lượt trên sàn |

Đường tới hạn là chuỗi 1, 3, 4, 5, 6, tổng khoảng 7 tuần. Việc đặt hàng phải làm trước nhất.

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

Chốt 3 giao diện này trong tuần đầu, ghi vào kho Git, sau đó mới tách việc.

## 5. Bảng phân công

| Thành viên | Mã số sinh viên | Vai trò |
|---|---|---|
| Lê Tuấn Minh | 202414936 | Nhóm trưởng, Vai trò C (Thuật toán điều phối) |
| Võ Phan Phượng Hy | 202414919 | Vai trò A (Truyền thông RS-485) |
| Vũ Thành Lâm | 202414929 | Vai trò B (Cảm biến và lớp lõi) |
| Trần Minh Hiệp | 202414909 | Vai trò D (Phần cứng và mô hình) |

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

| Mốc | Điều kiện hoàn thành | Trạng thái (28/12/2026) |
|---|---|---|
| Hết tuần 1 | Kho Git có đủ thành viên, 3 giao diện đã chốt, linh kiện đã đặt | ✅ Đã tạo kho Git, chốt 3 giao diện, có nhóm MCU chính |
| Hết tuần 3 | Mã lõi chạy trên mô phỏng, bộ kiểm thử đơn vị qua hết | ✅ `sim/` đạt 29/29 PASS, viết xong `firmware/` PlatformIO và nạp chạy trên cả 3 bo |
| Hết tuần 4 | Sàn mô hình xong, cảm biến và đèn đã gắn | 🔄 Khu A đủ 6 IR + 3 bóng, đúng cả 3 ô (trên bàn). Khu B còn chỉnh IR ô 1 và thử 3 bóng. Chưa gắn lên sàn. Đã chốt không dùng mô-đun RS-485 |
| Hết tuần 6 | Hệ thống chạy thông từ cảm biến tới đèn trên mô hình thật | 🔄 Trên bàn đã chạy thông: 2 nút chung bus UART Open-Drain ~4 ms/vòng, 0 lỗi; OLED, VL53L0X, 2 cổng IR + servo. Còn thử MQTT và gắn sàn |
| Hết tuần 7 | Có bảng số liệu so sánh với phương án đối chứng | ✅ Đã có trọn bộ số liệu mô phỏng 6 ô (30 xe, 1000 kịch bản ngẫu nhiên, 1771 bộ trọng số) |
| Ba tuần cuối kỳ | Báo cáo cuối kỳ và buổi trình diễn | 🔄 Đã có Báo cáo `.docx` & Slide `.pptx` 48 trang; còn gắn sàn và 4 bài đo vật lý (Bảng 7.5) |
