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
```

Biên dịch bằng `gcc` với `-Wall -Wextra -Werror -std=c99 -O2`. Không một cảnh báo.

## Kết quả hiện tại

| Chính sách | Lái mỗi xe | Đi bộ mỗi xe | Lệch tải | Chờ |
|---|---|---|---|---|
| ParkPilot | 41 cm | 27 cm | 3 xe | 0 giây |
| Đối chứng G | 44 cm | 30 cm | 3 xe | 0 giây |

- Quãng lái giảm **6%**, quãng đi bộ giảm **10%**, tổng hai quãng giảm **8%**, lệch tải giữa hai nhánh không xấu đi (3 xe).
- Quét trọng số (`--sweep`): 498 bộ trọng số khác nhau cho cùng tổng quãng đường nhỏ nhất (69 cm/xe theo phép chia tổng gộp `(drive_total + walk_total) / 30`). Nghĩa là trọng số phân phối lại giữa quãng lái và quãng đi bộ; lợi thế chính đến từ việc thay thế hoàn toàn chính sách chọn khu cứng của đối chứng G.
- Kiểm thử `make test`: **28/28 PASS** (CRC-16 vector chuẩn `0x4B37`, mã hoá/giải mã khung RS-485, phát hiện lỗi bit, lọc trung vị 3/5 mẫu, trễ ổn định 5 giây, phát hiện đỗ lệch, tự sửa lệnh đèn `CMD_SET_LED`, cơ chế an toàn mất liên lạc > 15 giây, và kiểm tra `alloc_cost`/`choose_g`/`pg_tick`).

## Các tệp

| Tệp | Nội dung | Vai trò phụ trách |
|---|---|---|
| `slot_state.h` | Giao diện dùng chung: 5 trạng thái ô đỗ (`FREE`, `RESERVED`, `OCCUPIED`, `MISPARKED`, `OFFLINE`) | Chung cả nhóm |
| `rs485_protocol.h`, `rs485_protocol.c` | CRC-16 MODBUS (`0xA001`), mã hoá & giải mã khung RS-485 | A — Võ Phan Phượng Hy |
| `slot_fsm.h`, `slot_fsm.c` | Bộ lọc trung vị 3/5 mẫu, trễ ổn định 5 giây, phát hiện đỗ lệch | B — Vũ Thành Lâm |
| `bus_node.h`, `bus_node.c` | Giao tiếp chủ-tớ RS-485, gói trạng thái `0x11`, lệnh đèn `0x02`, watchdog 15 giây | Tích hợp A + B |
| `park_graph.h`, `park_graph.c` | Mặt bằng bãi 8 ô, 2 nhánh, giữ chỗ & hết hạn | C — Lê Tuấn Minh |
| `allocator.h`, `allocator.c` | Hàm chi phí 4 thành phần số nguyên và 2 chính sách (`ParkPilot` vs `G`) | C — Lê Tuấn Minh |
| `scenario.h`, `sim_main.c` | Kịch bản cố định 30 xe, vòng mô phỏng, `--log`, `--sweep` | C — Lê Tuấn Minh |
| `test_all.c` | Bộ 28 ca kiểm thử đơn vị và tích hợp | Chung cả nhóm |
| `Makefile` | Biên dịch `sim` và `test_all` | Chung cả nhóm |

Toàn bộ mô-đun cốt lõi chỉ dùng số nguyên (`stdint.h`), không cấp phát động, không đệ quy — đưa thẳng sang firmware ESP32/STM32 không cần viết lại.

## Phương án đối chứng G là gì

Lấy từ bài báo Geng và Cassandras (IEEE Trans. ITS 2013), trùng với cách làm thực tế trong `backend/state.py` của kho `aymanmali/smart-parking-guidance-system`: chọn nhánh đang mở có nhiều ô trống nhất theo thứ tự ưu tiên viết cứng, rồi lấy ô trống đầu tiên trong nhánh đó. Không xét khoảng cách, không hàm chi phí, không đồ thị.

## Ghi chú về mô hình (cần nói rõ khi bảo vệ)

- Mặt bằng trong `park_graph.c` là kích thước thiết kế trên bản vẽ sàn mô hình (18 đến 80 cm), chưa đo trên sàn thật.
- Cửa ra cho người nằm giữa sàn, khoảng cách không theo cấp số cộng; nhánh 0 tốt hơn nhánh 1 trên cả hai mặt nên bài toán phải cân giữa dồn xe vào nhánh tốt và giữ cân tải.
- Thời gian đỗ trong `scenario.h` chọn sao cho bãi không bão hoà liên tục, giúp phép so sánh có ý nghĩa.
