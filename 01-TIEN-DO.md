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
| Báo cáo | Xong bản giữa kỳ | 43 trang |
| Slide | Đang dựng | Theo 7 quy tắc trình bày |
| Đặt hàng linh kiện | Chưa bắt đầu | Nằm trên đường tới hạn |
| Lắp ráp mô hình | Chưa bắt đầu | Phụ thuộc đặt hàng |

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
