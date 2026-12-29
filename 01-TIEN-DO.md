# Nhật ký tiến độ ParkPilot

Ghi theo ngày, mới nhất ở trên.

## Trạng thái tổng thể

| Nhánh | Tiến độ | Ghi chú |
|---|---|---|
| Khảo sát thị trường | Xong | 22 sản phẩm: 18 hệ hoặc thiết bị dẫn đường, 4 thiết bị báo khoảng cách; có liên kết và thông số |
| Khảo sát bài báo | Xong | **25 công trình khoa học (2004–2026)**: 8 bài phân tích sâu, 17 bài mở rộng, có DOI hoặc liên kết |
| Khảo sát kho mã nguồn | Xong | 16 kho: 2 kho phân tích sâu, 14 kho đọc mã để đối chiếu |
| Tái hiện kho tham chiếu | Xong phần kiểm thử đơn vị | Biên dịch sạch, 3 ca kiểm thử đều qua |
| Chốt chỉ tiêu kỹ thuật | Xong | 11 ngưỡng, có đơn vị và lý do chọn |
| Thiết kế kiến trúc | Xong | 4 tầng, 7 mô-đun |
| Cấu trúc dữ liệu | Xong | Sơ đồ lớp 4 lớp |
| Sơ đồ nối dây | Xong | Chốt **bus UART đa điểm Open-Drain 3,3 V** (bỏ mô-đun TTL–RS485 trên mô hình 1:64), Bảng 6.1, Hình 6 & 7 |
| Báo cáo (`.docx`) | Bản 29/12 (75 trang, 52 bảng, 9 hình) | **66 nguồn tham khảo**, kế hoạch 20 việc, phân công mới, BOM `839.000 đ`; đã bỏ dẫn dừng xe |
| Slide | Xong kịch bản 54 trang | `Script-slide-ParkPilot-Nhom17.docx` có đủ bảng và lời nói; slide do người khác dựng. Tệp `Slide-ParkPilot-Nhom17.pptx` 61 trang là bản cũ |
| Bản slide Canva (`.pptx` / `.pdf`) | Bản cũ, không dùng | Còn BOM 974.000 đ và MAX485 |
| Mã nguồn mô phỏng & kiểm thử (`sim/`) | Xong 100% (đã chốt bản 6 ô: 2 khu × 3 ô) | 3 mô-đun theo định hướng MISRA-C + khung giao thức nhị phân CRC-16 + chế độ `--bus`, `--fsm`, `--random`, `--peak`; **29/29 test PASS**, 3240/3240 CRC (khung 10 byte), giảm 3,5% tổng quãng đường |
| Firmware phần cứng (`firmware/`) | Xong mã nguồn & build sạch | `esp32_master` + `node_a_u3`/`node_b_od` (TX Open-Drain `3,3 V`), dùng chung mã lõi `sim/`; WS2812 `TIM4+DMA` trên `PB7` (`3 bóng/nút`); OLED mũi tên `32×32`; khóa 2 Servo cổng ngược chiều; lệnh Serial `1..7`; đã bỏ `guide.cpp` (29/12), bản mới chưa nạp lại lên bo |
| Nạp thử phần cứng | Xong toàn bộ các cụm trên bàn thử | **27–28/12:** 2 nút chạy chung **bus UART Open-Drain** (`nut 1 ONLINE \| nut 2 ONLINE`, `0` lỗi, `~4 ms/vòng`); Khu A đủ 3 ô; `OLED 0x3C` + 2 IR cổng (`D23/25`) + 2 Servo (`D18/19`) đều đã chạy chuẩn |
| Kho Git | Đã đồng bộ lên `main` (28/12) | https://github.com/ifiloveyouwillyoulov/park-pilot — đầy đủ `firmware/`, `sim/`, báo cáo, slide & hồ sơ 9 bước |
| Đặt hàng linh kiện | Đã đủ 100% cho cấu hình chốt | ESP32, 2 Blue Pill 128 KB (+1 bo dự phòng), ST-Link V2, ~14–16 IR, bóng WS2812B rời, 2 SG90, OLED `0x3C`, nguồn DC riêng (**đã chốt bỏ mô-đun TTL–RS485 MAX485**) |
| Lắp ráp mô hình | Xong trên bàn, còn gắn lên sàn 1:64 | Khu A đủ 6 IR + 3 bóng; Khu B chỉnh nốt IR ô 1 rồi cố định toàn bộ lên sàn `400 × 300 mm` |

## 29/12/2026 (chia lại việc, mở rộng khảo sát, kịch bản slide)

- **Quyết định của Minh:** không dựng lại slide; chỉ lập kịch bản slide và bảng đầy đủ, slide do người khác làm.
- **Khảo sát:** thêm 6 sản phẩm `[60]`–`[65]` và trang chi phí của Bộ Giao thông Hoa Kỳ `[66]`. Tổng: 22 sản phẩm, 25 bài báo, 16 kho, 66 nguồn. Mỗi sản phẩm ghi cùng một bộ tiêu chí: cảm biến, báo hiệu, ưu, nhược, điểm học được.
- **Chia lại việc để ai cũng có phần chuyên môn:** `telemetry.cpp` từ Hiệp sang Hy; `gate.cpp` từ Minh sang Hiệp. Kế hoạch từ 15 thành 20 việc, mỗi việc kỹ thuật một người phụ trách. Mỗi người khảo sát một phần và làm một phép đo. Đây là phân công trách nhiệm, nhật ký không ghi ai gõ từng tệp.
- **Phép đo 3 → 4:** thêm phép đo ô được cấp có trùng mô phỏng không (20 lượt). Chưa phép nào được đo.
- **Sửa chỗ nói quá hoặc sai nguồn:** Mohandes `[2]` không thử hồng ngoại; tỉ lệ ở Barriga `[24]` là tỉ lệ bài báo; "lọc giảm báo sai" và 3.200 ô ở trang `[11]` là của Circontrol, không phải Entry2Exit; kho `[46]` chỉ lấy trung bình khi hiệu chỉnh; kho `[50]` dùng ngưỡng 20 cm; bỏ "tuân thủ MISRA-C" vì chưa chạy công cụ kiểm; trễ đổi trạng thái ghi rõ trung bình 2005 ms, lớn nhất 4000 ms.
- **Lọc ô theo loại xe:** mã chưa có, nên chuyển từ yêu cầu sang hướng phát triển.
- **Báo cáo** 75 trang, 52 bảng, 9 hình. **Kịch bản slide** 54 trang. Không sửa mã nguồn trong đợt này.

## 29/12/2026 (bỏ phần dẫn dừng xe)

- **Quyết định của Minh:** bỏ chức năng dẫn dừng xe trong ô, gồm đèn giao thông 3 màu (`D14/D13/D33`) và cảm biến khoảng cách `VL53L0X`. Giữ đèn WS2812B từng ô, OLED có mũi tên, 2 cổng servo và IR cổng. Các mục nhật ký cũ bên dưới giữ nguyên vì là việc đã làm thật.
- **Firmware ESP32:** xoá `guide.cpp`, thư viện `VL53L0X` và cấu hình liên quan. Biên dịch lại sạch: RAM `22.572 B` (`6,89%`), Flash `313.417 B` (`23,91%`). **Chưa nạp lại lên bo;** khi nạp thì tháo luôn `VL53L0X` và mô-đun đèn. Heap `344.888 B` là số đo 28/12 với bản cũ.
- **Chỉ tiêu:** bỏ `FR07` nhưng không đánh số lại, còn 9 yêu cầu chức năng; yêu cầu bậc cao 5 → 4; ngưỡng 12 → 11; phép đo vật lý 4 → 3 (đáp ứng đèn; tỉ lệ sai và đỗ lệch; dòng và sụt áp); phương án phần cứng đã loại 7 → 6.
- **Vật tư:** `880.000 đ` → `839.000 đ` (bỏ `VL53L0X` 41.000 đ), thấp hơn trần 30,1%.
- **Khảo sát giữ nguyên số lượng** (16 sản phẩm, 25 công trình, 16 kho, 59 nguồn). Swann, Hella, Mazda 3, Laković `[19]` và tài liệu ST `[38]` chỉ còn là phần khảo sát, ParkPilot không áp dụng.

## 29/12/2026 (cô đọng khảo sát)

- **Báo cáo thêm mục 3.8** (Bảng 3.4 điểm chung, 3.5 ba phân khúc, 3.6 nguồn gốc từng phần); nay 71 trang, 49 bảng. **Slide thêm trang 18–20**, nay 61 trang; các trang sau dời 3 số.
- **Sửa để khớp mục mới:** Park Agility và INDECT UMS chuyển sang tầm trung ở Bảng 1.2; bỏ Mohandes `[2]` khỏi luận cứ chọn hồng ngoại ở mục 3.7 của báo cáo.
- **Tài liệu học bảo vệ cho 4 người** (`Tai-lieu-hoc-ParkPilot.pdf`, 15 trang): phần chung và phần riêng từng người, kèm câu thầy có thể hỏi. Cách chia phần là đề xuất, nhóm đổi được.
- **Lưu bản mới vào thư mục trên máy:** 9 tệp (báo cáo, slide, tài liệu học, `README.md`, `01`, `02`, `04`, `05`, `06`). Lúc ghi mục này chưa đẩy lên GitHub.

## 28/12/2026 (mở rộng khảo sát, lịch kế hoạch 1–25/12)

- **Khảo sát thêm nguồn có thật, có liên kết:** 7 sản phẩm (`[39]`–`[45]`), 17 công trình khoa học (`[21]`–`[37]`), tài liệu ST của `VL53L0X` (`[38]`), 14 kho GitHub (`[46]`–`[59]`). Tổng: 16 sản phẩm, 25 công trình, 16 kho. 14 kho mới chỉ đọc mã, chưa biên dịch.
- **Sửa số liệu không khớp nguồn gốc:** giá hệ dẫn đường theo Winsparking là siêu âm 300–500 và camera 400–800 USD/ô; ngưỡng đèn 3 giây là chỉ tiêu nhóm tự đặt (2 giây ổn định + tối đa 1 giây lọc và truyền), không phải số của Park Agility; kết quả các bài Mohandes, Bo Li, Qin, Messina, Lin, Laković ghi lại theo bài gốc.
- **Bài Zhou & Li 2016 `[20]`:** chưa đọc được toàn văn, đã ghi rõ và không trích số liệu.
- **Lịch kế hoạch 1–25/12/2026** thay khung 7 tuần. Bảng kế hoạch và thực tế để riêng hai cột, cột thực tế lấy từ nhật ký này.
- **Báo cáo Word** 68 trang, 46 bảng, 9 hình. **Slide** 58 trang.
- **Rà soát nguồn tham khảo và báo cáo:** không thấy nguồn nào bịa. Có 6 chỗ sai chính và khoảng hai chục lỗi nhỏ, phần lớn chưa sửa (29/12 đã sửa chỗ Mohandes `[2]` ở mục 3.7). Chưa kiểm được trang Hikvision `[12]` và toàn văn `[2]`, `[19]`, `[20]`. Chạy lại mô phỏng khớp báo cáo: 29/29 ca đạt, tổng quãng đường giảm 3,5%.
- **Thư mục `tai-lieu-tham-khao/`:** 8 PDF bài báo có giấy phép cho chia sẻ lại và mục lục 25 công trình, đã đưa lên GitHub.

## 27/12/2026 (đủ 3 ô Khu A, 2 nút chung bus)

Sơ đồ dây và cách phân biệt 2 bo: `03-PHAN-CUNG.md` mục 0.2.

- **Có lại ST-Link.** Nạp bảng đèn 3 bóng/nút (`WS2812_NLED 3`, 1 bóng/ô). Khu A che từng ô ra đủ trống (`F`) / có xe (`B`) / đỗ lệch (`M`), bóng của từng ô đổi màu theo.
- **Bo đầu tiên trên bàn: IR ô 1 lỗi.** Đọc thanh ghi `GPIOA_IDR` qua ST-Link 40 lần: `PA0` không bao giờ thấy, `PA1` luôn thấy → ô 1 kẹt đỗ lệch (vàng `R40 G24` trông gần đỏ). Code không sai. Bo này giờ làm **Khu B**, cảm biến ô 1 cần chỉnh/thay.
- **Đổi sang bo 128 KB còn lại cho Khu A: ESP32 báo OFFLINE.** Kiểm qua ST-Link: USART1 cấu hình đúng (115200, bật thu/ngắt), nhưng bộ đệm nhận trống, chân nhận không bao giờ xuống 0. Đã thử chuyển bus sang USART3 (`B10/B11`), vẫn không có gì.
- **Thêm lệnh `5` cho ESP32:** lái tay `GPIO17` lên/xuống 1 Hz trong 20 s để đo phía nút. Qua mô-đun MAX485: chân nhận của nút toàn 1. Cắm thẳng `GPIO17 → B11`: thấy 0/1 xen kẽ, nút **ONLINE** ngay. **Kết luận:** một mô-đun MAX485 đặt giữa đường chặn tín hiệu (cần 1 con mỗi đầu); STM32 và ESP32 đều tốt.
- **2 nút chung bus nối thẳng UART:** thêm open-drain cho TX trên USART3; 2 bản build mới `node_a_u3` (địa chỉ 1, bus `B10/B11`) và `node_b_od` (địa chỉ 2, bus `A9/A10`). Kết quả: `nut 1 ONLINE | nut 2 ONLINE`, số lỗi bus đứng yên, vòng hỏi 2 nút ~4 ms (trước 40 ms do chờ nút vắng).
- **Kiểm lại ESP32 + Khu A (cuối ngày):** ESP32 chạy ổn, heap đứng yên 344888. Khu A ONLINE, không gây lỗi bus, không reset trong lúc đo; lần reset gần nhất là POR (mất nguồn), khớp với hiện tượng 3 bóng thỉnh thoảng nháy đỏ/xanh lá/xanh dương (màn tự kiểm lúc khởi động) → nghi nguồn/cáp, không phải code. Khu B lúc đó OFFLINE (chưa cắm/hở dây), tạm gác.
- **Mũi tên chỉ hướng lên OLED:** khi vừa chỉ định ô, nửa dưới màn hiện mũi tên lớn TRAI/THANG/PHAI + "vao o N" trong 15 s (`display.cpp`). Build OK, **chưa nạp thử**.
- **Chia việc màn hình / đèn (cuối ngày):** VL53L0X chỉ lái **đèn giao thông 3 màu** (ngưỡng nhóm chốt: bù −12 mm, đỏ ≤ 2,2 cm, vàng ≤ 4,2 cm, xanh > 4,2 cm; trễ 4 mm + 3 lần đo liên tiếp). **OLED** chỉ báo **số chỗ còn lại** và **gợi ý rẽ trái (Khu A) / phải (Khu B)** theo ô hàm chi phí sẽ chọn. Nhánh 1 đổi từ "thẳng" sang "phải" cho khớp thiết kế.
- **Thử trên bàn (ESP32 chưa nối nút):** I2C thấy `0x29` (VL53L0X) + `0x3C` (OLED). Đèn giao thông chạy đủ 4 vùng (16 mm đỏ, 27–36 mm vàng, 63 mm xanh tiến vào, 81 mm xanh sẵn sàng), không nháy loạn. Dây đỏ/xanh của mô-đun đèn bị cắm đảo (đỏ phải vào D14, xanh D33). Lệnh `4` OLED chạy đủ. Servo quay không làm ESP32 reset.
- **Servo đổi chiều riêng:** cổng vào quay 90° theo chiều kim đồng hồ (nghỉ 1667 → mở 667 µs), cổng ra 90° ngược chiều (667 → 1667 µs), 2 s sau về nghỉ (`GATE_CLOSE_DELAY_MS` 1500 → 2000). Servo cổng vào đổi vị trí nghỉ nên phải gắn lại cánh tay. Xe đứng chờ lúc hết chỗ: cứ 2 s thử chỉ định lại.
- **IR cổng vào D23 + servo:** thêm lệnh `6` (chế độ thử cổng, bỏ qua chọn ô vì chưa có nút). Che IR → `THAY XE` → servo mở; bỏ tay → `het xe` → 2 s sau đóng; che lại trong 2 s thì vẫn giữ mở. Chạy đúng 3 lượt.
- **Không có nút nào trên bus thì cổng vào tự mở thẳng theo IR** (barie thường), không cần gõ `6` sau mỗi lần khởi động. Có nút thì vẫn chọn ô, hết chỗ giữ đóng. Thử 3 lượt đúng.
- **Servo cổng vào bị ngược đóng/mở** khi thử thật → tráo lại: nghỉ 667 µs, mở 1667 µs.
- **IR cổng ra D25:** lúc đầu báo có xe liên tục, đèn mô-đun không sáng → lỗi dây nguồn mô-đun (đọc thô bằng lệnh mới `7`), sửa dây xong chạy đúng; mức tín hiệu giữ như D23. **Servo cổng ra cũng ngược đóng/mở** → tráo: nghỉ 1667 µs, mở 667 µs. Hai servo giờ quay ngược chiều nhau. **Chốt servo cổng ra D19 (theo IR D25):** chỉ 2 trạng thái, đóng 1667 µs ↔ mở 667 µs (90° theo chiều kim đồng hồ). **Chốt servo cổng vào D18 (theo IR D23):** đóng 667 µs ↔ mở 1667 µs (90° ngược chiều kim đồng hồ), thử lệnh `1` quay đúng.

## 22–26/12/2026 (lắp phần cứng Khu A trên bàn thử)

Bảng chân và tình trạng từng dây: `03-PHAN-CUNG.md` mục 0, 3, 4.

- **Đổi linh kiện đèn:** thanh WS2812 8 bóng → **bóng WS2812B rời** (mạch nhỏ 6 chân `GND DIN 5V` / `GND DOUT 5V`), dự kiến 1 bóng/ô, 3 bóng nối tiếp mỗi nút.
- **Chân dữ liệu đèn PB6 → PB7.** Trên PB6 bóng luôn trắng. Đo dạng xung ở chế độ chậm thấy cả PB6 và PB7 đều đúng (bit 0 ~22 %, bit 1 ~57 %). Chuyển sang PB7 và chạy lệnh thử qua SWD: bóng nháy đúng 3 lần đỏ, 3 lần xanh lá, 3 lần xanh dương. Nối thẳng không cần 74AHCT125. Màu "trắng" thấy trước đó là trạng thái **trắng mờ đúng thiết kế** sau 15 s không có ESP32 hỏi.
- **Cảm biến IR ô 1** (`PA0/PA1`, cấp 3,3 V): che 2 cái thì báo có xe, che 1 cái thì đỗ lệch, bỏ ra thì trống, sau khoảng 2,5 s.
- **Chạy trọn vòng** cảm biến → STM32 → ESP32 → lệnh đèn → bóng đổi màu, bus **nối thẳng UART** (`GPIO17→A10`, `GPIO16←A9`, `GND`), không dùng mô-đun RS-485. Nhóm mới có 1 mô-đun MAX485, chạy RS-485 thật cần thêm 2.
- **Bo trên bàn là địa chỉ 2:** log ESP32 hiện cảm biến ở ô 4–6, tức bo đang chạy firmware `node_b`. Phải nạp `node_a` khi có lại ST-Link (đang cho mượn).
- **Độ trễ đèn:** ESP32 hạ chu kỳ hỏi bus 500 → 100 ms (`BUS_PERIOD_MS`). Phần trễ chính vẫn ở nút: lọc 3 mẫu × 500 ms + chờ ổn định 2 s (đỗ lệch 5 s).
- **Servo:** 2 SG90 lấy điện từ **nguồn DC riêng** (GND chung với ESP32), không reset. Quy ước: tải nào lấy được từ nguồn DC thì lấy từ nguồn, không lấy từ chân 5V/3V3 của bo.
- **23/12, OLED SSD1306 0,96"** (`GND VDD SCK SDA`) nối `3V3`, `GPIO22`, `GPIO21`: ESP32 nhận ở `0x3C`. Thêm lệnh Serial `4` thử riêng màn hình (sáng hết, chữ to, đảo màu, đếm 3-2-1), chạy đủ. Phần hiển thị do Trần Minh Hiệp (vai trò D) phụ trách.
- **Đang lắp:** 4 IR ô 2–3 (`PA2–PA5`) và bóng 2–3. 27/12: code nút đã đổi sang 3 bóng/nút, 1 bóng/ô (`WS2812_NLED 3`); chờ ST-Link để nạp.

## 23–24/12/2026 (chuẩn hóa cấu trúc dự án & đồng bộ 2 bộ Slide theo Quy trình thiết kế 9 bước)

- **Biên soạn hồ sơ chuẩn Quy trình 9 bước (`06-QUY-TRINH-9-BUOC.md`):**
  - Tổ chức lại toàn bộ lập luận kỹ thuật theo đúng 9 bước chuẩn (*Bước 1: Nhu cầu & Khảo sát → Bước 2: SPEC → Bước 3: Lập kế hoạch & Phân công → Bước 4: Sơ đồ khối → Bước 5: Tính toán & Chọn linh kiện → Bước 6: Chọn phương án tối ưu → Bước 7: Chế tạo & Kiểm thử → Bước 8–9: Thương mại hóa & Bán hàng*).
  - Đào sâu **2 trọng tâm chấm điểm**: (1) Khảo sát đầy đủ **3 phân khúc sản phẩm thương mại**, **3 bài báo quốc tế** và **2 kho GitHub** bằng các bảng so sánh kỹ lưỡng (*làm gì, thông số đạt được, ưu/nhược điểm, áp dụng vào đồ án*); (2) **Phân công công việc chi tiết cho 4 thành viên** gắn trực tiếp tới từng tệp mã nguồn, khối phần cứng và lệnh kiểm chứng độc lập.
- **Tái cấu trúc đồng bộ cả 2 bộ Slide thuyết trình & Kịch bản bảo vệ:**
  - `Slide-ParkPilot-Nhom17.pptx` (**36 trang**, chuẩn màu Navy HUST) và `Slide-ParkPilot-Nhom17-Canva.pptx` / `.pdf` (**31 trang**, xuất từ bản Canva `DAHejZEXs-A`): sắp xếp lại đúng mạch Bước 1 → Bước 9, bổ sung các slide bảng so sánh 3 bài báo, bảng so sánh 2 kho GitHub, bảng phân công Bước 3, kết quả thực nghiệm 3 bo MCU thật (Bước 7) và định hướng Bước 8–9; đồng thời sửa chuẩn thông số **`PA0–PA7` không chịu 5 V (cấp `3,3 V` cho cả 14 cảm biến IR)** trên toàn bộ slide.
  - Cập nhật `05-KICH-BAN-BAO-VE.md` và `README.md` khớp với cấu trúc 9 bước mới.

## 21/12/2026 (nạp xong cả 3 bo, bus ESP32 ↔ từng nút chạy đúng)

**Danh sách bo sau ngày 21/12:**

| Nhãn | Flash | Code đã nạp | Thử bus với ESP32 | Ghi chú |
|---|---|---|---|---|
| **A** | 128 KB | `node_a` (địa chỉ 1) | ✅ `nut 1 ONLINE FFF` | Bo mới, thay cho bo 64 KB |
| **B** | 128 KB | `node_b` (địa chỉ 2) | ✅ `nut 2 ONLINE FFF` | |
| Dự phòng | 64 KB | `node_a` (bản cũ) | ❌ PA10 không nhận được byte nào | Chưa rõ do dây hay chân hỏng; không lắp vào mô hình |
| ESP32 | (chưa đọc) | `esp32_master` | ✅ hỏi vòng, đặt đèn, báo mất nút đều đúng | Vietduino, CH340, MAC `8C:94:DF:6D:90:D4` |

- 2 bo A và B **trông giống hệt nhau** và đều là chip clone: thanh ghi UID (`0x1FFFF7E8`) đọc ra toàn 0, nên không phân biệt được bằng số hiệu chip. **Phải dán nhãn A/B lên bo** để không lẫn.
- Lẫn bo thì cắm ST-Link và đọc byte địa chỉ nút (`g_node`, ở `0x20000258` trong bản build hiện tại): `01` là A, `02` là B.

**Chi tiết:**


- Mac nhận bo qua chip CH340 (`/dev/cu.usbserial-120`). esptool đọc được: **ESP32-D0WD-V3 rev 3.1**, 2 nhân, 240 MHz, thạch anh 40 MHz, MAC `8C:94:DF:6D:90:D4`.
- `pio run -e esp32_master -t upload`: SUCCESS, hash verified.
- Log khởi động qua cổng nối tiếp đúng như thiết kế:
  - in lý do khởi động (POWERON) và thông tin chip;
  - không thấy màn hình I2C, không thấy VL53L0X (đúng, vì chưa cắm), nên chỉ in ra cổng nối tiếp và tắt dẫn đỗ;
  - MQTT tắt vì chưa có `secrets.h`;
  - hỏi vòng bus đều, ~40,5 ms/chu kỳ (2 nút × 20 ms chờ, vì chưa có nút nào trả lời), bộ đếm lỗi tăng đều;
  - **sau 15 s báo `nut 1 MAT LIEN LAC`, `nut 2 MAT LIEN LAC`**, 6 ô chuyển `X`: cơ chế phát hiện mất nút chạy đúng;
  - heap ổn định 344888 byte, không rò bộ nhớ.
- Sửa nhỏ: log in MAC bị ngược thứ tự byte, đã sửa cho khớp esptool.
- **STM32F Khu B: đã nạp `node_b`.**
  - `st-info --probe`: STM32F1xx_MD, chipid `0x410`, bo này báo 128 KB flash (Khu A là 64 KB; cả 2 đều đủ vì chương trình ~16 KB), 3254 mV.
  - `pio run -e node_b -t upload`: Programming Finished, **Verified OK**.
  - Đọc RAM qua SWD lúc đang chạy: `uwTick` tăng đều; **địa chỉ nút = 2**; 3 ô *trống*, cửa sổ lọc 3; trước 15 s đèn tắt, sau 15 s không nghe ESP32 thì đèn 3 ô chuyển *trắng mờ* (đúng thiết kế); PC13 nháy nhanh.
- **Thử bus thật lần đầu: ESP32 ↔ STM32 Khu B, nối thẳng UART 3,3 V** (GPIO17→PA10, GPIO16←PA9, GND chung; STM32 lấy nguồn từ ST-Link, chưa qua MAX3485).
  - Chu kỳ hỏi vòng giảm từ ~40,5 ms xuống **~22,5 ms**: nút 2 trả lời trong ~2,5 ms, chỉ còn nút 1 (chưa nối) chờ hết 20 ms.
  - Sau 15 s: **`nut 1 OFFLINE XXX | nut 2 ONLINE FFF`**. Chỉ nút 1 bị báo mất, bộ đếm lỗi tăng 1 lần/chu kỳ (chỉ do nút 1).
  - Phía STM32 (đọc RAM qua SWD): khung gần nhất nhận cách đây ~350 ms (< 500 ms chu kỳ hỏi); đèn 3 ô = `LED_GREEN` (ô trống) theo lệnh `SET_LED` của ESP32, không còn trắng mờ.
  - Kết luận: khung, CRC16, hỏi vòng, lệnh đặt đèn và cơ chế mất liên lạc **chạy đúng trên phần cứng thật**, khớp với mô phỏng.
- **Thử bus ESP32 ↔ Khu A:**
  - Bo Khu A cũ (64 KB) **không nhận được byte nào trên PA10**: sau 30 s, `last_rx` = 0, USART1 không có RXNE, không có lỗi FE/NE/ORE; cấu hình USART1 (115200, TE/RE) và chân PA9/PA10 đều đúng. Chưa rõ do dây hay chân PA10 của bo hỏng. **Đã thay bằng một Blue Pill mới (128 KB)** và để bo cũ riêng ra.
  - Bo Khu A mới: nạp `node_a`, Verified OK. Kết quả ngược đúng với Khu B: **`nut 1 ONLINE FFF | nut 2 OFFLINE XXX`**, chu kỳ ~22,5 ms; phía STM32 nhận khung đều (gần nhất cách ~380 ms), đèn 3 ô xanh theo lệnh ESP32.
  - **Kết luận: cả 2 nút đều giao tiếp được với ESP32 (thử từng nút một, nối thẳng UART).**
- **Driver WS2812 (TIM4 + DMA1 kênh 7, PB6)**: viết xong, nạp bo A. Đọc thanh ghi qua SWD: TIM4 chạy PWM 800 kHz (ARR = 89), độ rộng bit 0/1 = 29/58 nhịp (0,40/0,80 µs), DMA chép xong 195 phần tử vào `TIM4->CCR1`, bộ đệm đúng mã GRB (ô 1 xanh = G 40), gửi lại 1 khung/giây. Chưa có thanh đèn thật để xem màu.
- Nạp `node_b` bản có driver WS2812 cho 1 bo 128 KB (trước đó đang chạy `node_a` bản cũ, chưa rõ là bo nào trong số đã dùng). Kiểm tra: địa chỉ 2, TIM4/DMA đúng, 1 khung/giây. **Dán nhãn B cho bo này.** Nếu còn bo nào khác đang mang `node_b` bản cũ (địa chỉ 2) thì không nối chung bus, nạp lại hoặc để dự phòng.
- **Thử 2 servo thanh chắn trên ESP32** (GPIO18 cổng vào, GPIO19 cổng ra, LEDC 50 Hz 16 bit):
  - Thêm lệnh thử qua cổng nối tiếp: `1`/`2` mở thẳng cổng vào/ra (bỏ qua bước chọn ô, vì chưa nối nút thì 6 ô đều `X` và cổng vào coi là hết chỗ), tự hạ sau 1,5 s; `3` quay cả 2 servo hết dải 0° → 180° (500 → 2500 µs).
  - Log: mở/đóng đúng thời gian, quay 2 servo cùng lúc hết dải không làm ESP32 khởi động lại (không sụt áp khi cấp từ USB).
  - **Đổi vị trí đóng (trạng thái ban đầu)**: quay thêm 30° theo chiều kim đồng hồ so với cũ, 1000 → **667 µs**; mở vẫn cách đóng 90°, 2000 → **1667 µs**. Còn: xác nhận chiều quay trên mô hình; sửa Bảng 2.2 báo cáo cho khớp.
- Việc tiếp theo: mua MAX3485 để nối cả 2 nút cùng lúc (nối thẳng UART chỉ được 1 nút, vì 2 chân PA9 sẽ đè nhau; nếu cần thử gấp khi chưa có MAX3485 có thể bật `-DBUS_TX_OPEN_DRAIN=1` trong `firmware/platformio.ini`); gắn 2 cảm biến IR (cấp 3,3 V) vào PA0/PA1 bo A để thử ô 0.
- **Đồng bộ GitHub (`origin/main`):** đã gộp nhánh `hardware-bringup` sang `main`, cập nhật đầy đủ `README.md`, nhật ký tiến độ và checklist bàn giao lên GitHub để các thành viên khác kéo về làm tiếp.

## 20/12/2026 (nạp thử phần cứng: STM32F Khu A chạy, ESP32 chưa nhận USB)

- **Dựng project PlatformIO `firmware/`** dùng chung 5 mô-đun lõi trong `sim/` qua `add_core.py` (không chép mã). 3 môi trường: `esp32_master`, `node_a` (địa chỉ 1), `node_b` (địa chỉ 2). Build sạch, không cảnh báo trong mã của nhóm.
- **Firmware ESP32 viết đủ theo báo cáo Chương 2 và 4:**
  - Chủ bus RS-485, quét 500 ms, watchdog 15 s.
  - Chỉ định ô theo hàm chi phí, giữ chỗ 60 s, servo cổng vào và cổng ra, mũi tên nút giao.
  - Biển cổng tự nhận LCD 16x2 hoặc OLED SSD1306.
  - Dẫn dừng 3 vùng bằng VL53L0X.
  - MQTT JSON gửi khi có thay đổi, cảnh báo đỗ lệch hoặc mất nút, Last Will `parkpilot/online`.
  - Lệnh `i`/`o`/`s` trên cổng nối tiếp để giả xe khi chưa lắp cảm biến.
- **Cách biết bo còn sống:**
  - ESP32: đèn nhịp tim 1 Hz, task watchdog 8 s, in lý do khởi động lại (`BROWNOUT`, `TASK_WDT`...), nhật ký mỗi 5 s.
  - Blue Pill: đèn PC13 nháy 1 Hz khi bình thường, 5 Hz khi quá 15 s không nghe ESP32 hỏi, IWDG 4 s.
- **STM32F Khu A: đã nạp `node_a` qua ST-Link V2, `Verified OK`.**
  - `st-info --probe`: STM32F1xx Medium-density, chip ID `0x410`, 64 KB flash, 20 KB SRAM, 3,24 V.
  - Đọc RAM qua SWD lúc đang chạy: `uwTick` tăng đều (vòng lặp không treo); địa chỉ nút = 1; 3 ô *trống*, cửa sổ lọc 3; đèn 3 ô = *trắng mờ* (đúng, vì chưa có ESP32); PC13 nháy nhanh.
  - Chưa thử: cảm biến hồng ngoại thật, trả lời khung trên bus, WS2812.
- **ESP32 Vietduino (cổng USB-C): chưa nạp được** (21/12: đã nhận USB và nạp xong, xem mục trên).
  - Đèn nguồn đỏ sáng, nhưng Mac không thấy thiết bị USB nào, kể cả khi cắm qua hub mà ST-Link chạy được. Windows báo "USB device not recognized".
  - Kết luận tạm: đường USB trên bo có vấn đề (chip USB-serial hoặc dây D+/D− của cổng USB-C), chip ESP32 có thể vẫn tốt.
  - Hướng xử lý: thử cáp A→C đã chắc truyền dữ liệu, cắm cả 2 chiều. Nếu vẫn lỗi thì nạp qua mạch USB-UART rời (TX→GPIO3, RX→GPIO1, giữ BOOT), hoặc đổi bo.
- **Phát hiện sai sót trong tài liệu:** `03-PHAN-CUNG.md` ghi "chân PA chịu 5 V". Theo datasheet STM32F103, **PA0–PA7 không chịu được 5 V** (chỉ PA8–PA15 chịu được). Đã sửa mục 6: mô-đun hồng ngoại nối vào nút STM32 cũng phải cấp 3,3 V.

## 20/12/2026 (chốt quy mô 6 ô: 2 khu × 3 ô & đồng bộ sơ đồ chân / code / firmware)

- **Chốt mặt bằng 6 ô đỗ xe (Khu A: Ô 0–2, Khu B: Ô 3–5):** giảm từ 8 ô (16 IR) xuống **6 ô (12 cảm biến IR, 6 cái/khu)** cho giai đoạn lắp ráp mô hình thật.
- **Cập nhật sơ đồ chân & đấu dây bus RS-485 (`03-PHAN-CUNG.md`):**
  - Trục bus chung `A–A–A`, `B–B–B`, `GND` nối song song **STM32F Khu A (`addr=1`) ↔ ESP32 (chủ bus) ↔ STM32F Khu B (`addr=2`)**, 2 điện trở kết cuối `120 Ω` đặt ở 2 đầu mút xa nhất (Khu A và Khu B, không gắn ở ESP32).
  - Mỗi nút STM32F dùng `PA0–PA5` cho 6 cảm biến IR (`PA6–PA7` dự phòng), `PA9/PA10/PA8` nối `DI/RO/DE+RE` của MAX485, `PB6` qua `74AHCT125` tới WS2812.
  - Phía ESP32 dùng `GPIO17/16/4` nối `DI/RO/DE+RE` của `MAX3485` (3,3 V) hoặc `MAX485` (5 V + chia áp `1 kΩ / 2 kΩ` trên `RO`).
- **Đồng bộ mã nguồn lõi `sim/` và `firmware/`:**
  - Cập nhật `N_SLOT = 6U`, `SLOT_PER_NODE = 3U`, `load_max = 3`, bảng khoảng cách 6 ô trong `sim/park_graph.c` (`D_DRIVE = {18, 28, 38, 54, 66, 78}`, `D_WALK = {44, 30, 18, 16, 30, 48}`), cập nhật `SENSOR_PIN` (`PA0–PA5`) trong `firmware/src/bluepill_node/main.cpp`.
  - Biên dịch sạch `-Wall -Wextra -Werror -std=c99`, `make test` đạt **29/29 PASS**; `--bus` bắt **3240/3240 (100%)** lỗi 1–2 bit trên khung 10 byte; kịch bản 30 xe giảm **4,7%** quãng lái, **1,7%** đi bộ, **3,5%** tổng quãng đường (`75,3` vs `78,0 cm/xe`), bộ mặc định `350/350/150/150` đạt đúng mức tối ưu toàn cục (`1390/1771` bộ thắng G).
  - Đã vẽ lại `sim/sim_chart.png` cùng 5 hình minh họa liên quan (Hình 1, 2, 3, 5, 6) và đồng bộ 100% số liệu/hình ảnh bản 6 ô vào `Bao-cao-ParkPilot-Nhom17.docx` và `Slide-ParkPilot-Nhom17.pptx`.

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
