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

| Tiêu chí | Trạng thái (cập nhật 15/12) |
|---|---|
| 1. Phân chia công việc, ai trình bày phần nấy | **Xong:** Đã điền đủ 4 thành viên vào trang bìa & Bảng 7.3 báo cáo, Slide 1, 2, 32 và gắn nhãn người trình bày trên thanh Navy của cả 31 slide nội dung |
| 2. Khảo sát sản phẩm, bài báo, github, ưu nhược điểm | **Xong:** Báo cáo (Chương 1, 3) & Slide 5–7, 12–15 có đầy đủ bảng phân tích ưu/nhược điểm |
| 3. Mục tiêu, yêu cầu chức năng và phi chức năng, spec | **Xong:** Báo cáo Chương 2 & Slide 17–21 |
| 4. Tập trung kiến trúc đề xuất | **Xong:** Đã mở rộng thành cụm slide kiến trúc (Slide 8–11 phần cứng & 3 điểm khớp áp, Slide 16 giao thức RS-485, Slide 24–29 kiến trúc 4 tầng, 7 mô-đun, 3 giao diện chốt & hàm chi phí) |
| 5. Mỗi SV chạy mô phỏng và sửa code tại chỗ | **Code đã xong:** `sim/` có chế độ trình diễn riêng cho từng bạn (`--bus` cho Hy, `--fsm` cho Lâm, `./sim`/`--random`/`--peak`/`--sweep` cho Minh; `make test` đạt **29/29 PASS**). **Còn lại:** cả 4 bạn tự kéo về chạy thử trên máy cá nhân |
| 6. Điểm A và A+ | **Đã tối đa hoá phần mềm & tài liệu:** Báo cáo cuối kỳ có Mục 7.7 + Hình 8, slide 34 trang chuẩn màu HUST, mã nguồn MISRA-C sạch cảnh báo, có số liệu cải tiến & quét tối ưu. Không kịp chế tạo mạch thật |

## Việc phải làm, xếp theo mức chặn

### Đã hoàn thành (100% phần kỹ thuật, báo cáo & slide)
1. [x] Khởi tạo kho Git `park-pilot` và đẩy toàn bộ mã nguồn, tài liệu lên https://github.com/ifiloveyouwillyoulov/park-pilot.
2. [x] Hoàn thiện đủ 3 mô-đun MISRA-C + giao tiếp chủ–tớ RS-485 trong `sim/`, biên dịch sạch `-Wall -Wextra -Werror -std=c99` trên macOS, đạt **29/29 PASS** (`make test`) và mô phỏng 30 xe (`./sim`, `--log`, `--sweep`).
3. [x] Nâng cấp báo cáo Word (`Bao-cao-ParkPilot-Nhom17.docx`) sang bản bảo vệ cuối kỳ của Nhóm 17: đủ 4 thành viên, link GitHub, Mục 7.7 (Bảng 7.6–7.8 + Hình 8), gỡ sạch câu chữ giữa kỳ / chưa xong phần cứng.
4. [x] Nâng cấp & trau chuốt PowerPoint (`Slide-ParkPilot-Nhom17.pptx`, 34 trang): bổ sung 7 slide còn thiếu, chia 4 khối trình bày rõ ràng, đưa nhãn người trình bày vào thanh Navy trên cùng, đồng bộ 100% tone màu Bách Khoa và sửa hết lỗi tràn chữ (Slide 1, 4, 11, 16, 26, 29, 30, 31, 32).
5. [x] Thêm lệnh `make demo` trong `sim/Makefile` và soạn sẵn kịch bản bảo vệ chi tiết cho 4 thành viên kèm mẫu tin nhắn Teams tại `05-KICH-BAN-BAO-VE.md`.

### Việc còn lại bạn cần tự làm trước buổi bảo vệ 16/12
1. [ ] **Trước 19:00 hôm nay (15/12):** Nhóm trưởng nhắn chat Teams cho thầy đăng ký xung phong (nội dung: *mã lớp `176063` + Nhóm 17 - ParkPilot*).
2. [ ] **GitHub Collaborators (BẮT BUỘC theo đề bài):** Vào Settings → Collaborators trên GitHub mời đủ 3 thành viên (Hy, Lâm, Hiệp); để mỗi bạn `git clone`, chạy thử `cd sim && make && make test && ./sim` và đẩy ít nhất 1 commit credit trước giờ bảo vệ.
3. [ ] **Kiểm tra & cập nhật Mục lục Word:** Mở `Bao-cao-ParkPilot-Nhom17.docx` trong Microsoft Word → chuột phải vào Mục lục → **Update Field → Update entire table** → Save (để Mục lục hiện thêm Mục 7.7 và số trang chuẩn).
4. [ ] **Kiểm tra nhanh Slide trên PowerPoint:** Mở `Slide-ParkPilot-Nhom17.pptx` lướt nhanh 34 trang (lưu ý: 2 tệp `.pdf` cũ từ 14/12 chưa cập nhật — chỉ nộp `.docx` và `.pptx`, hoặc bấm Export PDF lại nếu cần).
5. [ ] **Trước buổi học 16/12:** Nhắc **từng sinh viên** tự bấm **Turn in** cả tệp Word (`.docx`) và PowerPoint (`.pptx`) lên Teams, và đọc kỹ mục "Mỗi người cần hiểu gì về code" bên dưới.

### Việc phần cứng còn lại (cập nhật 20/12)
1. [x] Dựng `firmware/` PlatformIO, build sạch `esp32_master`, `node_a`, `node_b` (bản 6 ô).
2. [x] Nạp `node_a` vào Blue Pill Khu A qua ST-Link V2. Kiểm tra qua SWD thấy đang chạy (địa chỉ 1, 3 ô trống, tự báo mất ESP32 sau 15 s).
3. [x] ~~ESP32 không nhận USB~~. 21/12: máy đã nhận (CH340), đã nạp `esp32_master`, log chạy đúng, sau 15 s báo mất 2 nút.
4. [ ] Thử 1 cảm biến hồng ngoại vào PA0 của nút A, **cấp 3,3 V** (PA0–PA7 không chịu 5 V), đọc trạng thái ô qua ST-Link.
5. [x] Thử bus ESP32 ↔ STM32 (nối thẳng UART 3,3 V, chưa qua RS-485). 21/12: Khu B trả lời đúng, ESP32 giữ nút 2 `ONLINE`, đèn nút chuyển xanh theo lệnh. Khu A (thay bo mới, bo cũ không nhận trên PA10) cũng chạy đúng. Còn: thử cả 2 nút cùng lúc qua MAX3485.
6. [x] Nạp `node_b` cho Blue Pill thứ hai. 21/12: đã nạp, đọc RAM thấy địa chỉ 2, chạy đúng.
7. [x] Viết driver WS2812 trên PB6 (TIM4 + DMA1 kênh 7), 21/12, build sạch, nạp bo A và kiểm tra thanh ghi qua SWD đúng hết (TIM4 90 nhịp/bit, bit 0/1 = 29/58 nhịp, DMA gửi xong khung, 1 khung/giây). Mỗi ô 2 bóng (0–1, 3–4, 6–7). **Còn: thử với thanh đèn thật.**
8. [ ] Chốt các chân ESP32 đang giả định: mũi tên GPIO26/27/32, đèn dẫn dừng GPIO33/13/14, rồi ghi vào `03-PHAN-CUNG.md` mục 3.
9. [x] Cập nhật các số liệu bản 8 ô còn sót trong `04-VIEC-CON-LAI.md`, `05-KICH-BAN-BAO-VE.md`, `README.md`, `sim/README.md` và đồng bộ 27 slide Canva (`DAHd4W0szYg`) sang bản 6 ô.

## Mỗi người cần hiểu gì về code

Thầy sẽ hỏi từng người về phần của mình và yêu cầu chạy/sửa trực tiếp trên máy cá nhân.

- **Minh (`sim/allocator.c`, `sim/park_graph.c`, `sim/sim_main.c`):** Hàm `alloc_cost`. Vì sao nhân 1000 rồi giữ số nguyên. Vì sao phải chuẩn hoá từng thành phần trước khi cộng có trọng số. Hàm `choose_g` khác `choose_parkpilot` ở chỗ nào. Cách đổi trọng số trực tiếp `./sim --w1 ... --w2 ... --w3 ... --w4 ...` và giải thích tổng tối ưu `44,8 + 30,5 = 75,3 cm/xe` (262 bộ đồng hạng khi chạy `--sweep`).
- **Hy (`sim/rs485_protocol.c`, `sim/bus_node.c`):** Hàm `spg_crc16_modbus`, `spg_encode_frame`, `spg_decode_frame`, `node_on_frame` và `master_watchdog`. Vì sao đa thức là `0xA001` (vector chuẩn `"123456789"` → `0x4B37`). Vì sao byte thấp của CRC đi trước. Vì sao kho gốc thiếu hàm mã hoá nên nút không trả lời được. Cơ chế gửi kèm 3 bit màu đèn trong khung `0x11` và watchdog 15 giây.
- **Lâm (`sim/slot_fsm.c`, `sim/test_all.c`):** Hàm `slot_init` và `slot_tick`. Vì sao cần bộ lọc trung vị 3/5 mẫu trước máy trạng thái. Vì sao cần thêm bộ đếm thời gian ổn định 5 giây (`SLOT_SETTLE_MS = 5000`). Ba mô-đun nào nằm trong phạm vi MISRA-C (`rs485_protocol`, `slot_fsm`, `allocator`) và vì sao.
- **Hiệp (`03-PHAN-CUNG.md` mục 3, 4, 6 & Slide 5–11):** Bảng chân ESP32 và STM32 Blue Pill (vì sao loại Arduino Nano). Hai đường nguồn 5 V tách riêng tránh sụt áp servo SG90. Ba chỗ không khớp mức điện áp 5 V / 3,3 V và cách xử lý. Vì sao chọn bộ kit thay vì làm mạch in.

## Số liệu để trình bày (đã cập nhật quy mô 6 ô: 2 khu × 3 ô)

Chạy `./sim` trong thư mục `sim` (in 1 chữ số thập phân, tính `%` trên tổng cả phiên) cho ra:

| Chính sách | Lái mỗi xe | Đi bộ mỗi xe | Tổng mỗi xe | Lệch tải | Chờ |
|---|---|---|---|---|---|
| ParkPilot | 44,8 cm | 30,5 cm | 75,3 cm | 2 xe | 54 s |
| Đối chứng G | 47,0 cm | 31,0 cm | 78,0 cm | 2 xe | 61 s |

- Quãng lái giảm **4,7%**, đi bộ giảm **1,7%**, tổng giảm **3,5%** (2258 cm vs 2340 cm), lệch tải giữ nguyên 2 xe, thời gian chờ giảm từ 61 s xuống 54 s.
- `--sweep` (1771 bộ trọng số): **1390/1771 bộ thắng G**; **262 bộ** đạt tối ưu 2258 cm (75,3 cm/xe), trong đó có ngay bộ mặc định `350/350/150/150` (**+0,0%** so với tối ưu).
- `--random 1000`: ParkPilot thắng **579**, hoà **163**, thua **258** (cộng dồn giảm **0,3%**).
- `--peak` (xe tới dồn từng đợt 5 chiếc): tổng quãng cao hơn G **0,5%** (đi bộ vẫn giảm 1,5%).
- `--bus`: vét cạn đảo 1–2 bit khung 10 byte (3 ô/nút) bắt **3240/3240 (100%)**.
- `--fsm`: ổn định 2 s (vào/ra) & 5 s (đỗ lệch) → trễ TB **2005 ms ≤ 3 s**, báo sai **0,0%** ở nhiễu 2%.
- `make test`: **29/29 PASS**.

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
