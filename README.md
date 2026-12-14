# ParkPilot — Hệ thống hướng dẫn đỗ xe trong bãi

Bài tập lớn môn Hệ thống nhúng và thiết kế giao tiếp.

| Mục | Nội dung |
|---|---|
| Lớp | CTTT HT Nhúng và IoT 02 K69 |
| Nhóm trưởng | Lê Tuấn Minh, 202414936 |
| Phương án đề bài | Phương án 1, tham chiếu sản phẩm thương mại có sẵn |
| Quy mô trình diễn | Mô hình tỉ lệ 1:64, xe Hot Wheels |
| Kho mã nguồn | park-pilot (cần tạo và mời thành viên) |

## Một câu về đề tài

Bãi đỗ xe tự biết ô nào trống, tự chỉ cho xe vào ô hợp lý nhất bằng đèn và biển chỉ hướng, và dẫn người lái dừng đúng vị trí trong ô.

## Các tệp trong thư mục này

| Tệp | Nội dung |
|---|---|
| Bao-cao-ParkPilot-202414936-Le-Tuan-Minh.docx | Báo cáo chính, 43 trang, 8 chương, 7 hình |
| Bao-cao-ParkPilot-202414936-Le-Tuan-Minh.pdf | Bản PDF của báo cáo |
| ParkPilot-slide.pptx | Bộ slide trình bày, 27 trang |
| ParkPilot-slide.pdf | Bản PDF của slide |
| 01-TIEN-DO.md | Nhật ký tiến độ, cập nhật theo ngày |
| 02-KE-HOACH.md | Kế hoạch công việc, phân công, mốc thời gian |
| 03-PHAN-CUNG.md | Linh kiện, sơ đồ chân, cách đấu nối, mã nguồn khung |

## Cấu trúc báo cáo theo quy trình 9 giai đoạn

| Giai đoạn | Chương |
|---|---|
| 1. Ý tưởng | Chương 1 |
| 2. Chỉ tiêu kỹ thuật và ràng buộc | Chương 2 |
| 3. Giải pháp, kiến trúc và thuật toán | Chương 3 và chương 4 |
| 4. Cấu trúc dữ liệu | Chương 5 |
| 5. Sơ đồ mạch | Chương 6 |
| 6. Lập trình | Chương 7 |
| 7. Layout | Không áp dụng, dùng bộ kit phát triển |
| 8. Sản xuất thử và tích hợp | Chương 7, phần kế hoạch |
| 9. Kiểm tra và đánh giá | Chương 7, phần kế hoạch |

## Hai nguồn tham chiếu kỹ thuật

| Nguồn | Vai trò |
|---|---|
| Geng và Cassandras, IEEE Trans. ITS, tập 14 số 3, trang 1129 đến 1139, tháng 9 năm 2013 | Hàm chi phí, cơ chế giữ chỗ, phương án đối chứng G |
| Kho aymanmali/smart-parking-guidance-system, giấy phép MIT | Khung truyền RS-485, mã CRC-16, cấu trúc firmware |
| Kho adwar1209/iot-smart-parking-esp32 | Cấu hình mô phỏng Wokwi, luồng đọc cảm biến |

## Việc cần làm ngay

1. Điền tên và mã số sinh viên 4 thành viên còn lại vào bảng 7.3 của báo cáo.
2. Tạo kho Git park-pilot và mời đủ thành viên.
3. Đặt hàng linh kiện theo danh sách trong 03-PHAN-CUNG.md.
