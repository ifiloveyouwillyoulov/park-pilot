# Nhật ký tiến độ ParkPilot

Ghi theo ngày, mới nhất ở trên.

## Trạng thái tổng thể

| Nhánh | Tiến độ | Ghi chú |
|---|---|---|
| Khảo sát thị trường | Xong | 9 sản phẩm thương mại, có liên kết và thông số |
| Khảo sát bài báo | Xong | 3 bài, chọn 1 bài chính |
| Khảo sát kho mã nguồn | Xong | 2 kho, đã tải về và đọc mã |
| Tái hiện kho tham chiếu | Xong phần kiểm thử đơn vị | Biên dịch sạch, 3 ca kiểm thử đều qua |
| Chốt chỉ tiêu kỹ thuật | Xong | 12 ngưỡng, có đơn vị và lý do chọn |
| Thiết kế kiến trúc | Xong | 4 tầng, 7 mô-đun |
| Cấu trúc dữ liệu | Xong | Sơ đồ lớp 4 lớp |
| Sơ đồ nối dây | Xong | Bảng 6.1, hình 6 và hình 7 |
| Báo cáo | Xong bản nộp bảo vệ | Đã điền đủ 4 thành viên, link GitHub và kết quả mô phỏng |
| Slide | Xong (34 trang) | Đã chia 4 khối theo người trình bày, bổ sung biểu đồ mô phỏng |
| Mã nguồn mô phỏng & kiểm thử (`sim/`) | Xong giai đoạn thiết kế | 3 mô-đun MISRA-C + bus RS-485, 28/28 test PASS, mô phỏng 30 xe (-8% tổng quãng) |
| Kho Git | Đã tạo & đẩy lên GitHub | https://github.com/ifiloveyouwillyoulov/park-pilot (cần mời thêm 3 thành viên) |
| Đặt hàng linh kiện | Chưa bắt đầu | Nằm trên đường tới hạn |
| Lắp ráp mô hình | Chưa bắt đầu | Phụ thuộc đặt hàng |

## 14/12/2026 (cập nhật tối — chuẩn bị bảo vệ 16/12)

- Khởi tạo kho Git `park-pilot` và đẩy lên https://github.com/ifiloveyouwillyoulov/park-pilot qua SSH.
- Hoàn thiện toàn bộ mã nguồn C99 chuẩn MISRA-C trong `sim/`: `rs485_protocol` (CRC-16 + encode/decode), `slot_fsm` (lọc trung vị 3/5 mẫu + trễ 5 giây), `bus_node` (chủ-tớ RS-485 + tự sửa đèn + watchdog 15 giây), `park_graph`, `allocator`, `sim_main` và `test_all`.
- Biên dịch sạch trên macOS với `-Wall -Wextra -Werror -std=c99`: `make test` đạt **28/28 PASS**; `./sim` giảm 6% quãng lái, 10% quãng đi bộ, 8% tổng quãng đường so với đối chứng G.
- Vẽ biểu đồ kết quả mô phỏng (`sim/sim_chart.png`) từ nhật ký `--log`.
- Cập nhật báo cáo Word (đủ 4 thành viên trên trang bìa và bảng 7.3, link GitHub, kết quả kiểm chứng mô phỏng ở mục 7.6 và chương 8).
- Nâng cấp PowerPoint lên 34 trang: thêm 7 slide mới (ưu/nhược điểm, phần cứng & 3 điểm khớp áp, giao thức RS-485 & CRC-16, kiến trúc 7 mô-đun, hàm chi phí số nguyên, biểu đồ mô phỏng 30 xe, khảo sát `--sweep`) và sắp xếp rõ thành 4 khối theo 4 thành viên trình bày.

## 14/12/2026

Hoàn thiện báo cáo bản giữa kỳ.

- Chốt cấu trúc 8 chương, bỏ phần giả định đã có phần cứng.
- Vẽ 7 hình minh hoạ: lưu đồ thuật toán, sơ đồ khối đường dữ liệu, kiến trúc 4 tầng, sơ đồ chuyển trạng thái, sơ đồ lớp, mặt bằng mô hình, bố trí cảm biến trên ô.
- Đồng bộ toàn bộ phông chữ về Times New Roman, kể cả chữ trong hình.
- Lập bảng 7.5 phân giai đoạn kiểm chứng: 5 nội dung thuộc giai đoạn thiết kế, 4 nội dung thuộc giai đoạn thử nghiệm.
- Phát hiện khi vẽ hình 7: đặt cảm biến ở vách sau ô sâu 7,5 cm thì loại hồng ngoại 2 đến 5 cm quá ngắn. Đổi sang loại chỉnh được 2 đến 30 cm, vặn về khoảng 7 cm.

## 13/12/2026

Khảo sát và đánh giá 2 kho mã nguồn nền tảng.

- Tải và biên dịch kho aymanmali/smart-parking-guidance-system. Lệnh clang với 3 tuỳ chọn cảnh báo coi cảnh báo là lỗi: biên dịch sạch, mã thoát 0. Bộ kiểm thử 3 ca đều báo thành công.
- Xác định 3 khoảng trống làm cơ sở cải tiến. Quan trọng nhất: kho chỉ chọn khu, không chọn ô cụ thể, không có hàm chi phí, không có đồ thị. Đối chiếu bài báo chính thì đây đúng là phương án đối chứng G, nên có sẵn mốc so sánh định lượng.
- Khoảng trống thứ hai: tệp tiêu đề lớp giao thức chỉ có hàm giải mã khung, không có hàm mã hoá. Nút không bao giờ trả lời được. Nhóm phải tự viết phần mã hoá.
- Chốt bộ 3 bài báo, lấy Geng và Cassandras 2013 làm bài chính.

## 12/12/2026

Chốt danh sách linh kiện và khảo giá.

- Chốt Vietduino ESP32 làm bộ điều khiển trung tâm, giá 195.000 đồng.
- Loại Arduino Nano khỏi phương án nút cảm biến vì chỉ có 1 cổng nối tiếp phần cứng và cổng đó dùng chung với cổng nạp USB. Đổi sang STM32 Blue Pill, có 3 cổng USART và 37 chân vào ra.
- Đã xác nhận giá 421.000 đồng cho phần đã khảo. Dự kiến tổng 800.000 đến 1.200.000 đồng.

## 11/12/2026

Chốt hướng đề tài.

- Loại các hướng đã xét trước đó: giám sát chất lượng không khí (đã có nhóm khác), mỏ hàn (quá hẹp), hệ quản lý pin lithium (chi phí 2,5 đến 4 triệu, linh kiện khan ở Việt Nam), ổ cắm thông minh NILM, cảnh báo điểm mù trên xe đồ chơi (tiết diện phản xạ ra đa của xe đồ chơi quá nhỏ).
- Chốt ParkPilot: hệ thống hướng dẫn đỗ xe, trình diễn trên mô hình tỉ lệ với xe Hot Wheels.
