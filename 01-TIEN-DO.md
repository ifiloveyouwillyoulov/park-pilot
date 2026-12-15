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
| Báo cáo (`.docx`) | Xong bản nộp bảo vệ cuối kỳ | Đủ 4 thành viên, Mục 7.7 (Bảng 7.6–7.8 + Hình 8), đã gỡ sạch câu chữ giữa kỳ / chưa xong phần cứng |
| Slide (`.pptx`) | Xong (34 trang, chuẩn HUST) | Chia 4 khối theo người trình bày, nhãn trắng trong thanh Navy trên cùng, đã sửa tràn chữ qua soi Canva |
| Bản `.pdf` báo cáo & slide | Cũ (từ 14/12) | Cần xuất lại từ `.docx` và `.pptx` mới nếu dùng PDF (Teams yêu cầu nộp `.docx` và `.pptx`) |
| Mã nguồn mô phỏng & kiểm thử (`sim/`) | Xong 100% giai đoạn thiết kế | 3 mô-đun MISRA-C + bus RS-485 + chế độ `--bus`, `--fsm`, `--random`, `--peak`; **29/29 test PASS**, 3916/3916 CRC, thắng 934/1000 kịch bản ngẫu nhiên |
| Kho Git | Đã tạo & đồng bộ GitHub | https://github.com/ifiloveyouwillyoulov/park-pilot (cần mời 3 thành viên làm Collaborator) |
| Đặt hàng linh kiện | Chưa bắt đầu | Nằm trên đường tới hạn cho giai đoạn lắp ráp vật lý |
| Lắp ráp mô hình | Chưa bắt đầu | Phụ thuộc đặt hàng |

## 15/12/2026 (cập nhật hoàn thiện báo cáo & trau chuốt thẩm mỹ slide)

- **Nâng cấp báo cáo Word (`Bao-cao-ParkPilot-Nhom17.docx`):**
  - Cập nhật Bảng 0.1 và Giới thiệu chung sang bản bảo vệ cuối kỳ (gỡ sạch chữ *"giữa kỳ"*).
  - Bổ sung trọn bộ **Mục 7.7. Kết quả thực thi chương trình mô phỏng và kiểm thử** gồm Bảng 7.6 (28/28 ca kiểm thử `sim/test_all`), Bảng 7.7 (so sánh 30 xe ParkPilot vs Đối chứng G), **Hình 8** (biểu đồ `sim/sim_chart.png` từ `--log`) và Bảng 7.8 (khảo sát `--sweep` 498 bộ trọng số).
  - Rà soát và gỡ sạch toàn bộ câu chữ làm lộ tình trạng chưa xong phần cứng / chờ đặt linh kiện trong cả `.docx` và `.pptx`.
- **Trau chuốt thẩm mỹ slide qua soi trực tiếp trên Canva:**
  - Tải slide lên Canva (`DAHdv9IFdYk`) và tạo bản sao làm việc (`DAHdv79w8wI`) để soi thumbnail từng trang.
  - Phát hiện và sửa triệt để toàn bộ lỗi tràn khung/cắt chữ trên các Slide 1, 4, 11, 16, 26, 29, 30, 31, 32.
  - Đồng bộ 100% bảng màu theo mẫu chính thức Đại học Bách Khoa Hà Nội (Xanh Navy `#003466`, Đỏ `#C01A32`, Xanh nhạt `#ECF1F6`/`#F4F7FA`, chữ than `#1A1A1A`); gỡ bỏ các khung màu hồng và đổi 3 nhãn xanh lá trên biểu đồ `sim/sim_chart.png` sang Xanh Navy HUST, rồi đồng bộ lại vào cả Slide 30 và Hình 8 trong Word.
  - Chuyển toàn bộ **31/31 nhãn người trình bày** (`Phần X · Tên (MSSV)`) sang chữ trắng đậm căn phải nằm gọn trong thanh banner Xanh Navy trên cùng, không còn che logo Bách Khoa ở góc dưới trái.
  - *Lưu ý phiên Canva:* giao dịch nháp `7119590398670056802` trên `DAHdv79w8wI` đã hết hạn do bị ngắt mạng/chờ duyệt quá lâu, nên bản chỉnh trên Canva chưa commit; tuy nhiên toàn bộ chỉnh sửa thẩm mỹ hoàn chỉnh của cả **34/34 slide** đã được đồng bộ thẳng vào tệp cục bộ `ParkPilot-slide.pptx` và đẩy lên GitHub.
- **Hoàn thiện công cụ bảo vệ & kịch bản 4 thành viên:**
  - Xác nhận cờ tự cập nhật Mục lục (`<w:updateFields/>` và `w:dirty="true"`) đã bật sẵn trong `Bao-cao-ParkPilot-Nhom17.docx` để Word tự cập nhật Mục 7.7 ngay khi mở.
  - Đổi tên và đồng bộ nhận diện chung **Nhóm 17** (mã lớp `176063`) trên cả `Bao-cao-ParkPilot-Nhom17.docx` và `Slide-ParkPilot-Nhom17.pptx` (trang bìa + metadata tác giả).
- **Kiểm tra & đồng bộ đợt nâng cấp `sim/` (tối 15/12):**
  - Kiểm định toàn bộ thay đổi mới trong `sim_main.c`, `sim_demo.c`, `sim_modes.h`, `scenario.h` và `slot_fsm.c`: sửa triệt để sai số chia nguyên (in 1 chữ số thập phân & tính `%` trên tổng cả phiên), bổ sung `--bus` (3916/3916 lỗi 1–2 bit), `--fsm` (1000 lượt có nhiễu + người đi chậm), `--random 1000` (thắng 934/1000) và `--peak`.
  - Đồng bộ ngưỡng ổn định trong `sim/slot_fsm.h`/`.c` khớp 100% với Bảng 2.3 & 2.10 báo cáo (**2000 ms** cho trống/có xe → trễ TB **2005 ms ≤ 3 s**, và **5000 ms** cho đỗ lệch), reset `pending` khi về trạng thái hiện tại, nâng bộ kiểm thử lên **29/29 PASS**.
  - Vẽ lại `sim/sim_chart.png` theo đúng số liệu 1 chữ số thập phân (`41,8` vs `44,7` `-6,6%`; `27,7` vs `30,2` `-8,3%`; `69,5` vs `74,9` `-7,3%`) và cập nhật sạch toàn bộ số liệu vào `Bao-cao-ParkPilot-Nhom17.docx`, `Slide-ParkPilot-Nhom17.pptx` và các tệp Markdown.
  - Thêm mục `make demo` vào `sim/Makefile` để chạy trọn bộ 28 test + so sánh 30 xe + đổi trọng số mẫu + `--sweep` chỉ bằng 1 lệnh duy nhất.
  - Viết [05-KICH-BAN-BAO-VE.md](05-KICH-BAN-BAO-VE.md): kịch bản thuyết trình từng slide cho cả 4 thành viên (12–15 phút), hướng dẫn sửa code trực tiếp theo từng vai trò khi thầy hỏi và tin nhắn mẫu đăng ký xung phong trên Teams.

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
