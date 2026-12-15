# ParkPilot — Hệ thống hướng dẫn đỗ xe trong bãi

Bài tập lớn môn Hệ thống nhúng và thiết kế giao tiếp.

| Mục | Nội dung |
|---|---|
| Lớp | CTTT HT Nhúng và IoT 02 K69 |
| Nhóm trưởng | Lê Tuấn Minh, 202414936 |
| Thành viên | Võ Phan Phượng Hy (202414919), Vũ Thành Lâm (202414929), Trần Minh Hiệp (202414909) |
| Phương án đề bài | Phương án 1, tham chiếu sản phẩm thương mại có sẵn |
| Quy mô trình diễn | Mô hình tỉ lệ 1:64, xe Hot Wheels |
| Kho mã nguồn | https://github.com/ifiloveyouwillyoulov/park-pilot |

## Một câu về đề tài

Bãi đỗ xe tự biết ô nào trống, tự chỉ cho xe vào ô hợp lý nhất bằng đèn và biển chỉ hướng, và dẫn người lái dừng đúng vị trí trong ô.

## Các tệp trong thư mục này

| Tệp | Nội dung |
|---|---|
| Bao-cao-ParkPilot-202414936-Le-Tuan-Minh.docx | Báo cáo bảo vệ cuối kỳ, 8 chương, 8 hình (đủ 4 thành viên, Mục 7.7 kết quả mô phỏng & 28 ca kiểm thử, Hình 8 chuẩn màu HUST) |
| Bao-cao-ParkPilot-202414936-Le-Tuan-Minh.pdf | Bản PDF cũ (14/12 — cần xuất lại từ `.docx` nếu dùng PDF) |
| ParkPilot-slide.pptx | Bộ slide bảo vệ, 34 trang, đồng bộ 100% tone HUST, chia 4 khối trình bày (đã sửa tràn chữ qua soi Canva) |
| ParkPilot-slide.pdf | Bản PDF cũ (14/12 — cần xuất lại từ `.pptx` nếu dùng PDF) |
| 01-TIEN-DO.md | Nhật ký tiến độ, cập nhật theo ngày |
| 02-KE-HOACH.md | Kế hoạch công việc, phân công, mốc thời gian |
| 03-PHAN-CUNG.md | Linh kiện, sơ đồ chân, cách đấu nối, mã nguồn khung |
| 04-VIEC-CON-LAI.md | Checklist trước buổi bảo vệ 16/12 và Q&A |
| 05-KICH-BAN-BAO-VE.md | Kịch bản thuyết trình 4 thành viên, lệnh demo & sửa code tại chỗ, tin nhắn mẫu Teams |
| sim/ | Mã nguồn C99 chuẩn MISRA-C, mô phỏng 30 xe (`./sim`), 28 ca kiểm thử (`make test`) và `make demo` |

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

## Chạy nhanh mô phỏng và kiểm thử

```bash
cd sim
make          # biên dịch sạch -Wall -Wextra -Werror -std=c99
make demo     # chạy trọn bộ bảo vệ: 28 test + so sánh + đổi trọng số + sweep
make test     # chạy 28 ca kiểm thử (RS-485, slot_fsm, bus_node, allocator)
./sim         # so sánh ParkPilot với phương án đối chứng G (30 xe)
./sim --sweep # quét toàn bộ tổ hợp trọng số
```

## Việc cần làm trước buổi bảo vệ 16/12

1. Mời 3 thành viên còn lại (Hy, Lâm, Hiệp) làm Collaborator trên GitHub và để mỗi bạn tự chạy `make && make test && ./sim` trên máy cá nhân.
2. Nhắn Teams đăng ký xung phong cho thầy trước 19:00 ngày 15/12 (nếu nhóm chọn xung phong).
3. Từng sinh viên turn in file Word (`Bao-cao-ParkPilot-202414936-Le-Tuan-Minh.docx`) và PowerPoint (`ParkPilot-slide.pptx`) lên Teams trước buổi học 16/12.
4. Đặt hàng linh kiện theo danh sách trong `03-PHAN-CUNG.md` cho giai đoạn lắp ráp mô hình.
