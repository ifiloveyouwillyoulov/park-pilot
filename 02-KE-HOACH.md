# Kế hoạch triển khai ParkPilot

## 1. Sáu đầu việc lớn

| Số | Đầu việc | Đầu ra | Thời lượng |
|---|---|---|---|
| 1 | Đặt hàng và nhận linh kiện | Đủ linh kiện theo bảng vật tư | 1 đến 2 tuần |
| 2 | Dựng nền phần mềm trên mô phỏng | Firmware chạy được trên Wokwi, bộ kiểm thử đơn vị qua hết | 2 tuần |
| 3 | Chế tạo sàn mô hình | Sàn 6 ô (2 khu × 3 ô), cổng vào và cổng ra | 1 tuần |
| 4 | Tích hợp phần cứng với phần mềm | Hệ thống chạy thông từ cảm biến tới đèn | 2 tuần |
| 5 | Cải tiến thuật toán và đo số liệu | Bảng so sánh với phương án đối chứng G | 1 tuần |
| 6 | Nghiệm thu và trình diễn | Bảng số liệu, video, buổi trình diễn | 1 tuần |

Đường tới hạn là chuỗi 1, 3, 4, 5, 6, tổng khoảng 7 tuần. Việc đặt hàng phải làm trước nhất.

## 2. Hai nhánh song song

Nhánh phần mềm chạy độc lập với tiến độ giao hàng, nhờ mô phỏng Wokwi và bộ kiểm thử đơn vị chạy thẳng trên máy tính. Nhánh phần cứng phụ thuộc thời gian giao hàng.

Nguyên tắc: bắt đầu nhánh phần mềm ngay, không chờ linh kiện.

## 3. Bốn vai trò kỹ thuật

| Vai trò | Phạm vi | Đầu ra cụ thể | Bắt đầu được ngay |
|---|---|---|---|
| A. Truyền thông | Bus RS-485, khung truyền, hỏi đáp chủ tớ | Hàm mã hoá và giải mã khung, vòng quét địa chỉ, xử lý khung lỗi, bộ kiểm thử | Có |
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
| led_driver | Sinh tín hiệu điều khiển thanh đèn địa chỉ | B |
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

| Mốc | Điều kiện hoàn thành |
|---|---|
| Hết tuần 1 | Kho Git có đủ thành viên, 3 giao diện đã chốt, linh kiện đã đặt |
| Hết tuần 3 | Firmware chạy trên mô phỏng, bộ kiểm thử đơn vị qua hết |
| Hết tuần 4 | Sàn mô hình xong, cảm biến và đèn đã gắn |
| Hết tuần 6 | Hệ thống chạy thông từ cảm biến tới đèn trên mô hình thật |
| Hết tuần 7 | Có bảng số liệu so sánh với phương án đối chứng |
| Ba tuần cuối kỳ | Báo cáo cuối kỳ và buổi trình diễn |
