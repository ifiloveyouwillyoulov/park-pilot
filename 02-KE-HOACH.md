# Kế hoạch triển khai ParkPilot (Bước 3 — Quy trình thiết kế 9 bước)

> Hồ sơ đầy đủ của cả 9 bước thiết kế (*Bước 1: Nhu cầu & Khảo sát 22 sản phẩm / 25 công trình khoa học / 16 kho GitHub → Bước 2: SPEC → Bước 3: Lập kế hoạch & Phân công → Bước 4: Sơ đồ khối → Bước 5: Tính toán & Chọn linh kiện → Bước 6: Phương án tối ưu → Bước 7: Kiểm thử → Bước 8–9: Thương mại hóa & Bán hàng*) được trình bày chi tiết tại [`06-QUY-TRINH-9-BUOC.md`](06-QUY-TRINH-9-BUOC.md).

## 1. Sáu đầu việc lớn

| Số | Đầu việc | Đầu ra | Kế hoạch | Tiến độ (29/12/2026) |
|---|---|---|---|---|
| 1 | Đặt hàng và nhận linh kiện | Đủ linh kiện theo bảng vật tư | 9–16/12 | ✅ Đã đủ 100% linh kiện cho cấu hình chốt: ESP32, 2 Blue Pill 128 KB (+1 dự phòng), ST-Link V2, ~14–16 IR, bóng WS2812B rời, 2 SG90, OLED `0x3C`, nguồn DC riêng *(đã chốt bỏ mô-đun TTL–RS485 MAX485)* |
| 2 | Dựng nền phần mềm trên mô phỏng | Mã lõi C99 chạy trên máy, bộ kiểm thử qua hết | 10–18/12 | ✅ Hoàn thành (`sim/` 29/29 PASS, `--bus`, `--fsm`, `--random`, `--sweep`) |
| 3 | Chế tạo sàn mô hình | Sàn 6 ô (2 khu × 3 ô), cổng vào và cổng ra | 17–23/12 | 🔧 Sẵn sàng cố định các cụm mạch đã chạy trên bàn lên sàn `400 × 300 mm` |
| 4 | Tích hợp phần cứng với phần mềm | Hệ thống chạy thông từ cảm biến tới đèn | 16–23/12 | ✅ Đã chạy đồng thời 2 nút STM32 trên **bus UART đa điểm Open-Drain 3,3 V** (`~4 ms/vòng`, `0` lỗi), Khu A đủ 3 ô, OLED mũi tên `32×32`, 2 IR cổng + 2 Servo ngược chiều |
| 5 | Cải tiến thuật toán và đo số liệu | Bảng so sánh với phương án đối chứng G | 14–24/12 | ✅ Hoàn thành trên mô phỏng 6 ô (giảm 3,5% tổng quãng đường, 1390/1771 bộ thắng G) |
| 6 | Nghiệm thu và trình diễn | Báo cáo, slide, bảng số liệu, buổi trình diễn | 14–25/12 | 🔄 Có báo cáo Word 75 trang (66 nguồn, BOM `839.000 đ`) và kịch bản slide 54 trang; còn dựng slide, gắn sàn và 4 phép đo |

Đường tới hạn là chuỗi 1, 3, 4, 5, 6, nằm trong lịch kế hoạch 1–25/12/2026. Việc đặt hàng phải làm trước nhất.

## 2. Hai nhánh song song

Nhánh phần mềm chạy độc lập với tiến độ giao hàng, nhờ mô phỏng Wokwi và bộ kiểm thử đơn vị chạy thẳng trên máy tính. Nhánh phần cứng phụ thuộc thời gian giao hàng.

Nguyên tắc: bắt đầu nhánh phần mềm ngay, không chờ linh kiện.

## 3. Bốn vai trò kỹ thuật

| Vai trò | Phạm vi phụ trách | Đầu ra cụ thể | Phụ thuộc |
|---|---|---|---|
| Vai trò A. Truyền thông và giám sát | Khung truyền, hỏi đáp chủ tớ, bus ESP32 với hai STM32, gửi trạng thái qua MQTT | rs485_protocol, bus_node, bus_master, telemetry; phép đo thời gian đổi màu đèn | Không phụ thuộc, bắt đầu được ngay |
| Vai trò B. Cảm biến ô và kiểm thử | Lọc nhiễu, máy trạng thái, phần mềm nút STM32, hồng ngoại và đèn từng ô, bộ kiểm thử | slot_fsm, test_all, sim_demo, bluepill_node; phép đo báo sai và đỗ lệch | Không phụ thuộc, bắt đầu được ngay |
| Vai trò C. Thuật toán và tích hợp | Đồ thị bãi, hàm chi phí, giữ chỗ, mô phỏng, vòng chính ESP32, ghép hệ thống | park_graph, allocator, sim_main, main.cpp; phép đo ô được cấp | Cần cấu trúc trạng thái ô của vai trò B |
| Vai trò D. Phần cứng, cổng và hiển thị | Sơ đồ chân, nguồn, vật tư, hai cổng servo, màn hình, sàn mô hình | config.h, gate.cpp, display.cpp, bảng vật tư, sàn 6 ô; phép đo dòng và sụt áp | Nằm trên đường tới hạn |

Mỗi người có đủ sáu loại việc:

| Loại việc | Minh | Hy | Lâm | Hiệp |
|---|---|---|---|---|
| Khảo sát | 6 sản phẩm, 7 bài báo, 3 kho | 6 sản phẩm, 6 bài báo, 5 kho | 3 sản phẩm, 9 bài báo, 5 kho | 7 sản phẩm, 3 bài báo, 3 kho |
| Tính toán, thiết kế | Hàm chi phí, sơ đồ khối | Khung truyền, thời gian quét bus | Máy trạng thái, 11 ngưỡng | Nguồn 2,43 A, sơ đồ chân, vật tư |
| Viết mã | park_graph, allocator, sim_main, main.cpp | rs485_protocol, bus_node, bus_master, telemetry | slot_fsm, test_all, bluepill_node | config.h, gate.cpp, display.cpp |
| Phần cứng | Ghép và thử cả hệ | Dây bus ESP32 với 2 STM32 | 12 hồng ngoại, 6 bóng đèn | Nguồn, servo, OLED, sàn |
| Phép đo | Ô được cấp | Thời gian đổi đèn | Báo sai, đỗ lệch | Dòng, sụt áp |
| Lệnh chạy khi bảo vệ | ./sim, --sweep, --random 1000 | ./sim --bus | ./sim --fsm, make test | Lệnh 1–7 qua Serial |

Nhóm trưởng phụ trách thêm phần tích hợp, quản lý kho mã nguồn và gộp báo cáo.

## 4. Ba giao diện phải chốt trước khi làm song song

Đây là điều kiện để 4 vai trò không chặn nhau.

1. Định dạng khung truyền trên bus, giữa A và B.
2. Cấu trúc dữ liệu trạng thái một ô đỗ, giữa B và C.
3. Sơ đồ chân kết nối, giữa D với A và B.

Chốt 3 giao diện này trong khoảng 8–11/12 theo kế hoạch, ghi vào kho Git, sau đó mới tách việc.

## 5. Bảng phân công

| Thành viên | MSSV | Vai trò | Phụ trách |
|---|---|---|---|
| Lê Tuấn Minh | 202414936 | Nhóm trưởng, vai trò C: thuật toán và tích hợp | `sim/park_graph`, `sim/allocator`, `sim/sim_main.c`, `esp32_master/main.cpp`; ghép hệ thống; phép đo 1 |
| Võ Phan Phượng Hy | 202414919 | Vai trò A: truyền thông và giám sát | `sim/rs485_protocol`, `sim/bus_node`, `esp32_master/bus_master.cpp`, `telemetry.cpp`; phép đo 2 |
| Vũ Thành Lâm | 202414929 | Vai trò B: cảm biến ô và kiểm thử | `sim/slot_fsm`, `sim/test_all.c`, `sim/sim_demo.c`, `bluepill_node/`; 12 hồng ngoại, 6 bóng; phép đo 3 |
| Trần Minh Hiệp | 202414909 | Vai trò D: phần cứng, cổng và hiển thị | `03-PHAN-CUNG.md`, `esp32_master/config.h`, `gate.cpp`, `display.cpp`; nguồn, sàn; phép đo 4 |

Bản phân công này chốt lại ngày 29/12/2026, thay cho bản 28/12. Nhật ký ghi việc và ngày, không ghi ai gõ từng tệp.

### Kế hoạch 20 việc và thực tế theo nhật ký

Lịch 1–25/12/2026 là khung kế hoạch, lập ngày 28/12/2026 và chia lại thành 20 việc ngày 29/12/2026. Cột thực tế lấy từ `01-TIEN-DO.md`.

| Số | Việc | Phụ trách | Kế hoạch | Kết quả | Thực tế theo nhật ký | Tình trạng 29/12 |
|---|---|---|---|---|---|---|
| 1.1 | Xác định nhu cầu, chọn đề tài | Minh | 1–3/12 | Đề tài, phạm vi | Chốt đề tài 11/12 | Xong |
| 1.2 | Khảo sát 22 sản phẩm | Cả nhóm | 2–6/12 | Bảng sản phẩm theo 3 phân khúc | 12–14/12, thêm 28 và 29/12 | Xong |
| 1.3 | Khảo sát 25 bài báo | Cả nhóm | 3–8/12 | Bảng học được, áp dụng | 13/12, thêm 28/12 | Xong |
| 1.4 | Khảo sát 16 kho GitHub | Cả nhóm | 5–9/12 | Bảng so sánh, tái hiện kho [5] | 13/12, thêm 28/12 | Xong |
| 2.1 | Chỉ tiêu FR, NFR và 11 ngưỡng | Lâm | 8–11/12 | Bảng 2.0 đến 2.10 | 12–14/12, chốt 6 ô 20/12 | Xong |
| 2.2 | Sơ đồ chân, nguồn, vật tư, đặt mua | Hiệp | 9–16/12 | Bảng chân, BOM 839.000 đ | Có bo từ 20/12 | Xong |
| 2.3 | Sơ đồ khối và 3 giao diện | Minh | 8–11/12 | Kiến trúc 4 tầng | 12–14/12 | Xong |
| 3.1 | Khung truyền, CRC-16, hỏi đáp | Hy | 10–16/12 | rs485_protocol, bus_node | 14–15/12 | Xong |
| 3.2 | Lọc nhiễu, máy trạng thái, 29 ca thử | Lâm | 10–16/12 | slot_fsm, test_all | 14–15/12 | Xong |
| 3.3 | Đồ thị bãi, hàm chi phí, giữ chỗ | Minh | 10–16/12 | park_graph, allocator | 14–15/12 | Xong |
| 3.4 | Mô phỏng 30 xe, quét trọng số | Minh | 14–18/12 | sim_main, 1.771 bộ trọng số | 14–20/12 | Xong |
| 3.5 | Phần mềm nút STM32, WS2812B | Lâm | 16–20/12 | bluepill_node | 20–27/12 | Xong |
| 3.6 | Vòng chính ESP32 | Minh | 16–20/12 | main.cpp | 20–27/12 | Xong |
| 3.7 | Thông bus ESP32 với 2 nút | Hy | 18–21/12 | bus_master, khoảng 4 ms mỗi vòng | 20–27/12 | Xong |
| 3.8 | OLED và 2 cổng servo | Hiệp | 19–23/12 | display.cpp, gate.cpp | 21–28/12 | Xong |
| 3.9 | MQTT | Hy | 19–23/12 | telemetry.cpp | Mã đã viết | Chưa thử broker |
| 3.10 | Lắp cảm biến và đèn 6 ô | Lâm | 19–23/12 | 12 hồng ngoại, 6 bóng | Từ 22/12, Khu A xong 27/12 | Còn Khu B |
| 3.11 | Làm sàn, gắn mạch | Hiệp | 17–23/12 | Sàn 400 × 300 mm | Chưa gắn | Chưa xong |
| 4.1 | Bốn phép đo nghiệm thu | Cả nhóm | 23–24/12 | Bảng số liệu đo | Chưa đo | Chưa làm |
| 4.2 | Báo cáo, slide, tập bảo vệ | Cả nhóm | 14–25/12 | Hồ sơ nộp, Minh gộp | 14–29/12 | Bản 29/12 |

### Bàn giao của từng người

| Thành viên | Sản phẩm bàn giao | Tệp hoặc kết quả | Hạn kế hoạch | Tình trạng 29/12 |
|---|---|---|---|---|
| Lê Tuấn Minh<br>202414936 | Tổng hợp khảo sát, 4 yêu cầu bậc cao | 06-QUY-TRINH-9-BUOC.md | 9/12 | Xong |
| Minh | Đồ thị bãi, hàm chi phí, giữ chỗ 60 s | sim/park_graph, sim/allocator | 16/12 | Xong, 6/6 ca |
| Minh | Mô phỏng 30 xe, 1.000 kịch bản, 1.771 bộ trọng số | sim/scenario.h, sim/sim_main.c | 18/12 | Xong, giảm 3,5% quãng đường |
| Minh | Vòng điều khiển chính ESP32 | esp32_master/main.cpp | 20/12 | Xong |
| Minh | Phép đo 1: ô được cấp có trùng mô phỏng | Bảng số liệu 20 lượt | 24/12 | Chưa đo |
| Võ Phan Phượng Hy<br>202414919 | Khung truyền, CRC-16 | sim/rs485_protocol | 16/12 | Xong, 8/8 ca, 3.240/3.240 lỗi bit |
| Hy | Hỏi đáp chủ tớ, mất liên lạc 15 s | sim/bus_node, esp32_master/bus_master.cpp | 16/12 | Xong, 8/8 ca |
| Hy | Thông bus ESP32 với 2 STM32 | Dây bus 3,3 V trên mạch thật | 21/12 | Xong, khoảng 4 ms mỗi vòng |
| Hy | Gửi trạng thái qua MQTT | esp32_master/telemetry.cpp | 23/12 | Mã xong, chưa thử broker |
| Hy | Phép đo 2: thời gian đổi màu đèn | Video 60 khung/giây | 24/12 | Chưa đo |
| Vũ Thành Lâm<br>202414929 | Lọc trung vị, máy trạng thái 5 trạng thái | sim/slot_state.h, sim/slot_fsm | 16/12 | Xong, 7/7 ca |
| Lâm | Bộ 29 ca kiểm thử | sim/test_all.c, sim/sim_demo.c | 16/12 | Xong, 29/29 |
| Lâm | Phần mềm nút STM32, đèn WS2812B | firmware/src/bluepill_node/ | 20/12 | Xong |
| Lâm | Lắp 12 hồng ngoại và 6 bóng đèn | Ô đỗ trên sàn | 23/12 | Khu A xong, còn Khu B |
| Lâm | Phép đo 3: báo sai và đỗ lệch | 100 lượt vào ra, 50 lượt đỗ lệch | 24/12 | Chưa đo |
| Trần Minh Hiệp<br>202414909 | Sơ đồ chân, nguồn, vật tư | 03-PHAN-CUNG.md, esp32_master/config.h | 16/12 | Xong, 839.000 đ |
| Hiệp | Hai cổng servo và hồng ngoại cổng | esp32_master/gate.cpp | 23/12 | Xong |
| Hiệp | Màn hình OLED, mũi tên | esp32_master/display.cpp | 23/12 | Xong |
| Hiệp | Sàn 400 × 300 mm, gắn mạch | Mô hình 6 ô | 23/12 | Chưa gắn |
| Hiệp | Phép đo 4: dòng và sụt áp khi servo chạy | Bảng số đo đồng hồ | 24/12 | Chưa đo |

### Việc của từng người theo tuần

| Thành viên | Tuần 1 (1–6/12) | Tuần 2 (7–13/12) | Tuần 3 (14–20/12) | Tuần 4 (21–25/12) |
|---|---|---|---|---|
| Lê Tuấn Minh<br>Vai trò C | Chốt đề tài. Đọc 6 sản phẩm [6]–[9], [11], [60]; bài [1], [3], [16], [21], [22], [27], [28]; kho [51], [54], [59] | Sơ đồ khối, ba giao diện; viết park_graph, allocator | Mô phỏng 30 xe, quét 1.771 bộ trọng số; main.cpp | Ghép hệ thống; phép đo 1 (ô được cấp); gộp báo cáo |
| Võ Phan Phượng Hy<br>Vai trò A | Đọc 6 sản phẩm [39], [41], [42], [45], [61], [65]; bài [17], [20], [26], [29], [30], [34]; kho [4], [5], [49], [50], [52] | Tái hiện kho [5]; chốt khung truyền; viết rs485_protocol | bus_node, vòng hỏi đáp; bắt đầu thông bus | Thông bus hai nút; MQTT; phép đo 2 (thời gian đổi đèn) |
| Vũ Thành Lâm<br>Vai trò B | Đọc 3 sản phẩm [40], [43], [62]; bài [2], [18], [19], [23]–[25], [31]–[33]; kho [46], [47], [53], [55], [57] | Bảng chỉ tiêu, 11 ngưỡng; viết slot_fsm | 29 ca kiểm thử; phần mềm nút STM32, đèn WS2812B | Lắp hồng ngoại và đèn từng ô; phép đo 3 (báo sai, đỗ lệch) |
| Trần Minh Hiệp<br>Vai trò D | Đọc 7 sản phẩm [12]–[14], [44], [63], [64] và Mazda 3; bài [35]–[37]; kho [48], [56], [58] | Sơ đồ chân, tính nguồn, bảng vật tư, đặt mua | Nhận linh kiện; bắt đầu làm sàn; nguồn hai nhánh | OLED, hai cổng servo; gắn sàn; phép đo 4 (dòng, sụt áp) |

## 6. Bảy mô-đun chương trình

Biên giới mô-đun theo biên giới phân công, để hạn chế xung đột khi cùng làm trên một kho.

| Module | Nội dung | Vai trò | Kiểm chứng được trên mô phỏng |
|---|---|---|---|
| rs485_protocol | Tính CRC-16, mã hoá và giải mã khung | A (Hy) | Có, bằng bộ kiểm thử trên máy tính |
| bus_node, bus_master | Hỏi đáp chủ tớ, khung lỗi, mất liên lạc 15 giây | A (Hy) | Có, bằng hai nút ảo |
| slot_fsm | Máy trạng thái ô, lọc trung vị, bộ đếm ổn định | B (Lâm) | Có, bơm chuỗi giá trị cảm biến giả |
| sensor_io, ws2812 | Đọc hồng ngoại; lái chuỗi 3 bóng qua PB7 bằng TIM4 và DMA | B (Lâm) | Một phần, tín hiệu và định thời phải thử trên mạch |
| park_graph, allocator | Quãng đường, hàm chi phí, giữ chỗ | C (Minh) | Có, hoàn toàn |
| gate, display | Hai cổng servo, màn hình OLED | D (Hiệp) | Không, thử trên bàn bằng lệnh 1 đến 7 |
| telemetry | Đóng gói JSON, gửi MQTT | A (Hy) | Chưa thử với broker |

Ba mô-đun `slot_fsm`, `allocator` và `rs485_protocol` viết theo định hướng MISRA-C: chỉ dùng số nguyên, không cấp phát động, không đệ quy. Nhóm chưa chạy công cụ kiểm tuân thủ.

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

Bốn phép đo, mỗi người một phép. Chưa phép nào được đo tính đến 29/12.

| Phép đo | Người đo | Cách đo | Mức đạt |
|---|---|---|---|
| 1. Cấp đúng ô | Minh | 20 lượt xe vào: ghi trạng thái 6 ô và ô OLED báo, so với ô ./sim tính | Trùng 20/20 |
| 2. Đổi màu đèn | Hy | Quay video 60 khung/giây, 20 lần vào và rời ô, đếm khung | Trung bình không quá 3 s |
| 3. Báo sai, đỗ lệch | Lâm | 100 lượt vào ra trên 6 ô, 50 lượt đỗ lệch | Báo sai dưới 1%; bắt đúng trên 90% |
| 4. Dòng và sụt áp | Hiệp | Đồng hồ đo nhánh 5 V khi 2 servo và 6 đèn cùng chạy | 5 V ± 5%, không khởi động lại |

## 8. Ba chỉ số so sánh với phương án đối chứng

Ba chỉ số này tính thẳng từ đồ thị bãi, không cần đo vật lý, nên có số liệu ngay trong giai đoạn thiết kế.

| Chỉ số | Đơn vị | Ý nghĩa |
|---|---|---|
| Quãng đường lái trung bình | Xen ti mét trên mỗi xe | Từ cổng vào tới ô được chỉ định |
| Quãng đường đi bộ trung bình | Xen ti mét trên mỗi xe | Từ ô tới cửa ra dành cho người |
| Mức lệch tải giữa các nhánh | Xe | Chênh lệch số xe giữa nhánh đông nhất và nhánh vắng nhất |

Phương án đối chứng G lấy từ bài báo Geng và Cassandras 2013, và gần giống cách làm của kho tham chiếu thứ hai: chọn khu đang mở có nhiều ô trống nhất, không xét khoảng cách.

## 9. Mốc kiểm tra

| Mốc kế hoạch | Điều kiện hoàn thành | Trạng thái (29/12/2026) |
|---|---|---|
| 11/12 | Kho Git có đủ thành viên, 3 giao diện đã chốt, linh kiện đã đặt | ✅ Đã tạo kho Git, chốt 3 giao diện, có nhóm MCU chính |
| 18/12 | Mã lõi chạy trên mô phỏng, bộ kiểm thử đơn vị qua hết | ✅ `sim/` đạt 29/29 PASS, viết xong `firmware/` PlatformIO và nạp chạy trên cả 3 bo |
| 23/12 | Sàn mô hình xong, cảm biến và đèn đã gắn | 🔄 Khu A đủ 6 IR + 3 bóng, đúng cả 3 ô (trên bàn). Khu B còn chỉnh IR ô 1 và thử 3 bóng. Chưa gắn lên sàn. Đã chốt không dùng mô-đun RS-485 |
| 23/12 | Hệ thống chạy thông từ cảm biến tới đèn trên mô hình thật | 🔄 Trên bàn đã chạy thông: 2 nút chung bus UART Open-Drain ~4 ms/vòng, 0 lỗi; OLED, 2 cổng IR + servo. Còn thử MQTT và gắn sàn |
| 24/12 | Có bảng số liệu so sánh với phương án đối chứng | ✅ Đã có trọn bộ số liệu mô phỏng 6 ô (30 xe, 1000 kịch bản ngẫu nhiên, 1771 bộ trọng số) |
| 25/12 | Báo cáo cuối kỳ và buổi trình diễn | 🔄 Có báo cáo `.docx` và kịch bản slide; còn dựng slide, gắn sàn và 4 phép đo (Bảng 7.5) |
