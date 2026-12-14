# Việc còn lại trước buổi bảo vệ 16/12

Thầy yêu cầu nộp file word và power point lên Teams trước buổi học 16/12.
Hạn nhắn thầy xin xung phong: 19:00 ngày 15/12, nhắn qua chat Teams, nội dung
gồm tên lớp và tên nhóm.

Xung phong được cộng điểm nếu trình bày tốt, không bị trừ nếu chưa hoàn thiện
100 phần trăm. Nhóm đang mạnh thiết kế, yếu phần cứng, nên điều khoản này có lợi.

## Phân công trình bày

| Thành viên | MSSV | Vai trò | Trình bày phần |
|---|---|---|---|
| Lê Tuấn Minh | 202414936 | Nhóm trưởng, thuật toán điều phối | Kiến trúc, hàm chi phí, kết quả so sánh |
| Võ Phan Phượng Hy | 202414919 | Truyền thông | Bus RS-485, khung truyền, CRC-16 |
| Vũ Thành Lâm | 202414929 | Cảm biến và lớp lõi | Máy trạng thái, lọc nhiễu, MISRA-C |
| Trần Minh Hiệp | 202414909 | Phần cứng và mô hình | Khảo sát thị trường, linh kiện, sơ đồ mạch |

Hiệp nhận thêm phần khảo sát thị trường vì phần cứng chưa có gì để demo.

## Đối chiếu 6 tiêu chí của thầy

| Tiêu chí | Trạng thái |
|---|---|
| 1. Phân chia công việc, ai trình bày phần nấy | Đã có bảng trên, cần điền vào báo cáo và slide |
| 2. Khảo sát sản phẩm, bài báo, github, ưu nhược điểm | Báo cáo đủ. Slide cần thêm trang phân tích ưu nhược |
| 3. Mục tiêu, yêu cầu chức năng và phi chức năng, spec | Đủ, chương 2 |
| 4. Tập trung kiến trúc đề xuất | Slide mới có 1 trang, thiếu so với trọng số thầy đặt |
| 5. Mỗi SV chạy mô phỏng và sửa code tại chỗ | Đã có thư mục sim chạy được. Cả 4 người phải chạy thử trước |
| 6. Điểm A và A+ | Cải tiến và tối ưu: có số liệu. Demo trên mạch và chế tạo hardware: không kịp |

## Việc phải làm, xếp theo mức chặn

1. [x] Tạo kho Git `park-pilot` và đẩy toàn bộ thư mục ParkPilot lên https://github.com/ifiloveyouwillyoulov/park-pilot.
   - [ ] **Còn lại:** Mời đủ 3 thành viên (Hy, Lâm, Hiệp) làm Collaborator trên GitHub và cho mỗi bạn tự commit/push phần việc của mình.
2. [x] Điền tên 4 thành viên vào trang bìa, bảng 7.3 của báo cáo và slide bìa/phân công.
3. [ ] **Còn lại:** Mỗi người clone kho về máy cá nhân, chạy `cd sim && make && make test && ./sim`, thử sửa trọng số (`--w1..--w4`) và đọc kỹ phần code của mình trước khi lên bảo vệ.
4. [x] Thêm slide kiến trúc đề xuất (7 mô-đun & 3 giao diện chốt, phần cứng & 3 điểm khớp áp, giao thức RS-485 & CRC-16, hàm chi phí số nguyên).
5. [x] Thêm slide phân tích ưu nhược điểm các giải pháp tham khảo (Slide 7).
6. [x] Chia toàn bộ 34 slide thành 4 khối rõ ràng theo người trình bày (Mở đầu: Minh 1–4; Phần 1: Hiệp 5–11; Phần 2: Hy 12–16; Phần 3: Lâm 17–23; Phần 4: Minh 24–34), gắn nhãn tên người trình bày trên từng slide.
7. [x] Thêm slide kết quả so sánh kèm biểu đồ từ `--log` (Slide 30) và slide khảo sát trọng số `--sweep` (Slide 31).
8. [ ] **Còn lại:** Mở kiểm tra nhanh 2 file `.docx` và `.pptx` trong Word/PowerPoint, nhắn Teams đăng ký xung phong trước **19:00 ngày 15/12** (nếu chọn xung phong), và nhắc cả 4 thành viên tự Turn in `.docx` + `.pptx` lên Teams trước buổi học 16/12.

## Mỗi người cần hiểu gì về code

Thầy sẽ hỏi từng người về phần của mình.

Minh: hàm alloc_cost trong sim/allocator.c. Vì sao nhân 1000 rồi giữ số nguyên.
Vì sao phải chuẩn hoá từng thành phần trước khi cộng có trọng số. Hàm choose_g
khác choose_parkpilot ở chỗ nào.

Hy: hàm spg_crc16_modbus và spg_encode_frame trong 03-PHAN-CUNG.md mục 8.
Vì sao đa thức là 0xA001. Vì sao byte thấp của mã kiểm tra đi trước. Kho tham
chiếu thiếu hàm mã hoá nên nút không trả lời được.

Lâm: hàm slot_tick trong 03-PHAN-CUNG.md mục 8.4. Vì sao cần bộ lọc trung vị
trước máy trạng thái. Vì sao cần thêm bộ đếm thời gian ổn định 5 giây. Ba mô-đun
nào nằm trong phạm vi MISRA-C và vì sao.

Hiệp: bảng chân ESP32 và STM32 trong 03-PHAN-CUNG.md mục 3 và 4. Ba chỗ không
khớp mức điện áp ở mục 6. Vì sao chọn bộ kit thay vì làm mạch in.

## Số liệu để trình bày

Chạy `./sim` trong thư mục sim cho ra:

| Chính sách | Lái mỗi xe | Đi bộ mỗi xe | Lệch tải |
|---|---|---|---|
| ParkPilot | 41 cm | 27 cm | 3 xe |
| Đối chứng G | 44 cm | 30 cm | 3 xe |

Quãng lái giảm 6 phần trăm, đi bộ giảm 10 phần trăm, tổng giảm 8 phần trăm,
lệch tải không xấu đi.

Chạy `./sim --sweep` cho ra: 498 bộ trọng số khác nhau cùng cho tổng quãng đường
nhỏ nhất. Nghĩa là trọng số phân phối lại giữa quãng lái và quãng đi bộ chứ
không làm giảm tổng. Cái ăn điểm là bỏ hẳn cách chọn của đối chứng G.

## Câu hỏi khó có thể gặp, và câu trả lời thật

Hỏi: sao chưa có phần cứng.
Trả lời: nhóm chọn làm xong thiết kế và kiểm chứng phần lô-gic trước, vì nhánh
phần mềm không phụ thuộc thời gian giao hàng. Bảng 7.5 trong báo cáo đã tách rõ
phần nào kiểm được trên máy và phần nào phải đo trên mô hình.

Hỏi: số liệu so sánh lấy ở đâu ra.
Trả lời: từ chương trình mô phỏng, kịch bản cố định 30 xe, chạy lại bao nhiêu
lần cũng ra cùng một số. Mặt bằng là bản vẽ thiết kế, chưa đo trên sàn thật.

Hỏi: đối chứng G có phải nhóm tự nghĩ ra cho dễ thắng không.
Trả lời: không. Lấy từ bài báo Geng và Cassandras 2013, và trùng với cách làm
thật trong tệp backend/state.py của kho aymanmali.
