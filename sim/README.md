# sim — Chương trình mô phỏng và kiểm thử ParkPilot

Mô phỏng bãi 8 ô (kịch bản 30 xe), so sánh chính sách chỉ định ô của ParkPilot với phương án đối chứng G, kèm bộ kiểm thử đơn vị & tích hợp cho cả 3 mô-đun MISRA-C (`allocator`, `rs485_protocol`, `slot_fsm`) và giao tiếp chủ-tớ RS-485 (`bus_node`).
Chạy thẳng trên máy tính, không cần phần cứng.

## Chạy

```bash
make          # biên dịch cả sim và test_all (gcc -Wall -Wextra -Werror -std=c99)
make test     # chạy 28 ca kiểm thử đơn vị và tích hợp (RS-485, FSM, bus, allocator)
./sim         # so sánh ParkPilot với phương án đối chứng G
./sim --log   # in nhật ký từng quyết định (30 xe)
./sim --sweep # quét toàn bộ tổ hợp trọng số
./sim --w1 700 --w2 100 --w3 100 --w4 100   # đổi trọng số trực tiếp
./sim --peak  # kịch bản giờ cao điểm, xe tới dồn từng đợt
./sim --random 1000   # 1000 kịch bản ngẫu nhiên, đếm số lần thắng G
./sim --bus   # khung truyền RS-485 và CRC-16
./sim --fsm   # bộ lọc trung vị và máy trạng thái ô
```

Biên dịch bằng `gcc` với `-Wall -Wextra -Werror -std=c99 -O2`. Không một cảnh báo.

## Kết quả hiện tại

Số trung bình in 1 chữ số thập phân. Phần trăm tính trên tổng quãng đường cả
phiên, không tính trên số trung bình đã làm tròn.

| Chính sách | Lái mỗi xe | Đi bộ mỗi xe | Tổng mỗi xe | Lệch tải | Chờ |
|---|---|---|---|---|---|
| ParkPilot | 41,8 cm | 27,7 cm | 69,5 cm | 3 xe | 0 giây |
| Đối chứng G | 44,7 cm | 30,2 cm | 74,9 cm | 3 xe | 0 giây |

- Quãng lái giảm **6,6%**, quãng đi bộ giảm **8,3%**, tổng giảm **7,3%** (tổng cả phiên 2085 cm so với 2248 cm). Lệch tải giữ nguyên 3 xe.
- Bản cũ in 41/27 và 44/30 vì chia nguyên chặt mất phần lẻ, nên ra "giảm 10% đi bộ" và "41 + 27 = 68 nhưng tổng là 69". Cả hai là sai số làm tròn.
- `--sweep`, 1771 bộ trọng số: tổng nhỏ nhất 2070 cm (69,0 cm/xe), do **46** bộ đạt; lớn nhất 2209 cm (73,6 cm/xe). **Cả 1771 bộ đều thắng G** (2248 cm), từ 1,7% đến 7,9%. Bộ mặc định chỉ kém bộ tốt nhất 0,7%. Con số "498 bộ cùng đạt mức nhỏ nhất" ở bản cũ là do so trên số trung bình đã chia nguyên, không phải thật.
- `--random 1000`: ParkPilot thắng 934, hoà 7, thua 59 kịch bản; cộng dồn giảm 2,5%. Kịch bản cố định 30 xe (giảm 7,3%) nằm ở phía thuận lợi của phân bố này. Nói rõ khi bị hỏi.
- `--peak` (xe tới dồn 5 chiếc một lúc): ParkPilot **thua** G 0,9% về tổng quãng đường. Hàm chi phí chọn tham lam cho từng xe, không tối ưu cả đợt. Đặt w4 = 0 thì thua 1,5%, tức w4 có giúp nhưng chưa đủ.
- Ở kịch bản cố định, **w4 không có tác dụng**: xe tới cách nhau trên 30 giây, xe nào cũng tới ô trong 8 giây, nên lúc chọn ô số xe đang trên đường luôn bằng 0. Muốn thấy w4 có tác dụng thì chạy với `--peak`.
- Kiểm thử `make test`: **29/29 PASS** (đã bổ sung ca kiểm thử người đi chậm qua ô).

## Chế độ chạy theo từng người

| Lệnh | Cho ai | Xem gì |
|---|---|---|
| `./sim`, `./sim --log`, `--w1..--w4`, `--sweep`, `--random N`, `--peak` | Minh | Hàm chi phí, so sánh với G |
| `./sim --bus` | Hy | Khung hỏi và trả lời dạng hex, giải nghĩa từng byte, 6 kiểu làm hỏng khung, thử mọi cách đảo 1 và 2 bit |
| `./sim --fsm [--noise 50]` | Lâm | Từng tình huống xe vào, ra, đỗ lệch, người đi qua; 1000 lượt có nhiễu với bộ lọc 3 và 5 mẫu, độ trễ và tỉ lệ báo sai |
| `./sim --sweep --csv` | Vẽ biểu đồ | Bảng số liệu từng bộ trọng số |

## Ghi chú về máy trạng thái ô

- Đã sửa lỗi trong `slot_tick`: bộ đếm ổn định cộng dồn thời gian qua các trạng thái chờ khác nhau. Ví dụ người đi chậm qua ô che S1 trong 3 giây rồi S2 trong 3 giây: không trạng thái nào giữ đủ 5 giây nhưng ô vẫn bị báo đỗ lệch. Giờ mỗi khi trạng thái chờ đổi thì đếm lại từ đầu (trường `pending`). `./sim --fsm` có tình huống "Nguoi di cham qua o" để xem.
- Đã đồng bộ ngưỡng thời gian trong `slot_fsm.h` khớp 100% với Bảng 2.3 và 2.10 của báo cáo: **2 giây (`2000 ms`)** cho trạng thái trống/có xe và **5 giây (`5000 ms`)** cho trạng thái đỗ lệch. Khi chạy `./sim --fsm` với nhiễu 2%, độ trễ trung bình vào/ra đạt **2005 ms** (lọc 3 mẫu) và **2503 ms** (lọc 5 mẫu), đều đạt chỉ tiêu đổi đèn ≤ 3 giây và tỉ lệ báo sai **0,0%**.

## Các tệp

| Tệp | Nội dung | Vai trò phụ trách |
|---|---|---|
| `slot_state.h` | Giao diện dùng chung: 5 trạng thái ô đỗ (`FREE`, `RESERVED`, `OCCUPIED`, `MISPARKED`, `OFFLINE`) | Chung cả nhóm |
| `rs485_protocol.h`, `rs485_protocol.c` | CRC-16 MODBUS (`0xA001`), mã hoá & giải mã khung RS-485 | A — Võ Phan Phượng Hy |
| `slot_fsm.h`, `slot_fsm.c` | Bộ lọc trung vị 3/5 mẫu, trễ ổn định 5 giây, phát hiện đỗ lệch | B — Vũ Thành Lâm |
| `bus_node.h`, `bus_node.c` | Giao tiếp chủ-tớ RS-485, gói trạng thái `0x11`, lệnh đèn `0x02`, watchdog 15 giây | Tích hợp A + B |
| `park_graph.h`, `park_graph.c` | Mặt bằng bãi 8 ô, 2 nhánh, giữ chỗ & hết hạn | C — Lê Tuấn Minh |
| `allocator.h`, `allocator.c` | Hàm chi phí 4 thành phần số nguyên và 2 chính sách (`ParkPilot` vs `G`) | C — Lê Tuấn Minh |
| `scenario.h`, `sim_main.c` | Kịch bản cố định 30 xe và giờ cao điểm, vòng mô phỏng, `--log`, `--sweep`, `--random`, `--peak` | C — Lê Tuấn Minh |
| `sim_demo.c`, `sim_modes.h` | Chế độ `--bus` và `--fsm` | A và B |
| `test_all.c` | Bộ 28 ca kiểm thử đơn vị và tích hợp | Chung cả nhóm |
| `Makefile` | Biên dịch `sim` và `test_all` | Chung cả nhóm |

Toàn bộ mô-đun cốt lõi chỉ dùng số nguyên (`stdint.h`), không cấp phát động, không đệ quy — đưa thẳng sang firmware ESP32/STM32 không cần viết lại.

## Phương án đối chứng G là gì

Lấy từ bài báo Geng và Cassandras (IEEE Trans. ITS 2013), trùng với cách làm thực tế trong `backend/state.py` của kho `aymanmali/smart-parking-guidance-system`: chọn nhánh đang mở có nhiều ô trống nhất theo thứ tự ưu tiên viết cứng, rồi lấy ô trống đầu tiên trong nhánh đó. Không xét khoảng cách, không hàm chi phí, không đồ thị.

## Ghi chú về mô hình (cần nói rõ khi bảo vệ)

- Mặt bằng trong `park_graph.c` là kích thước thiết kế trên bản vẽ sàn mô hình (18 đến 80 cm), chưa đo trên sàn thật.
- Cửa ra cho người nằm giữa sàn, khoảng cách không theo cấp số cộng; nhánh 0 tốt hơn nhánh 1 trên cả hai mặt nên bài toán phải cân giữa dồn xe vào nhánh tốt và giữ cân tải.
- Thời gian đỗ trong `scenario.h` chọn sao cho bãi không bão hoà liên tục, giúp phép so sánh có ý nghĩa.
