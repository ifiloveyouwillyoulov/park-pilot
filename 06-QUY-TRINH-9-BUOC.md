# QUY TRÌNH THIẾT KẾ HỆ THỐNG NHÚNG 9 BƯỚC — DỰ ÁN PARKPILOT

**Học phần:** Hệ thống nhúng và thiết kế giao tiếp — Trường Điện - Điện tử, Đại học Bách Khoa Hà Nội  
**Đề tài:** Hệ thống điều phối chỗ đỗ và hỗ trợ đỗ xe trong bãi đỗ thông minh trên mô hình thu nhỏ (**ParkPilot**)  
**Mã lớp:** `176063` — **Nhóm thực hiện:** Nhóm 17 (4 thành viên)  
**Kho mã nguồn dự án:** https://github.com/ifiloveyouwillyoulov/park-pilot  

---

## Tổng quan ánh xạ quy trình 9 bước trong dự án ParkPilot

| Bước | Tên bước theo quy trình chuẩn | Phạm vi thực hiện trong đồ án | Đầu ra cốt lõi của bước |
|---|---|---|---|
| **Bước 1** | **Xác định nhu cầu & Khảo sát hiện trạng** | **Trọng tâm 1** — Thực hiện đầy đủ | Khảo sát **16 sản phẩm thương mại**, **25 công trình khoa học (`2004–2026`: 8 phân tích sâu, 17 mở rộng)**, **16 kho mã nguồn mở GitHub (2 phân tích sâu, 14 đối chiếu)** kèm liên kết gốc; lập **Bảng kết luận tổng hợp sau khảo sát** (kế thừa – loại bỏ – tự thiết kế) và chốt 5 HLR |
| **Bước 2** | **Xác định yêu cầu kỹ thuật (SPEC)** | Thực hiện đầy đủ | Hệ thống hóa **10 yêu cầu chức năng (`FR01–FR10`)** và **8 yêu cầu phi chức năng (`NFR01–NFR08`)**, đặc tả I/O, bảng chân lý ô đỗ và **12 ngưỡng định lượng** truy vết xuyên suốt |
| **Bước 3** | **Lập kế hoạch & Phân công công việc** | **Trọng tâm 2** — Thực hiện đầy đủ | Ràng buộc SMART, lịch kế hoạch 1–25/12/2026 với 2 nhánh song song, 3 giao diện chốt sớm, checklist từng người và **bảng bàn giao tệp cụ thể kèm hạn hoàn thành** |
| **Bước 4** | **Thiết kế sơ đồ khối** | Thực hiện đầy đủ | Sơ đồ khối phần cứng phân tán trên **bus UART đa điểm Open-Drain `3,3 V`** (bỏ mạch trung gian `TTL–RS485`), kiến trúc 4 tầng / 7 mô-đun, dung lượng `.elf`, khung nhị phân `CRC-16/MODBUS`, API MQTT & FSM |
| **Bước 5** | **Tính toán thiết kế & Chọn linh kiện** | Thực hiện đầy đủ | Tính toán hình học 1:64, nguồn `5 V–3 A` tách nhánh, thời gian quét bus `~4 ms` (`115.200 bps` Open-Drain), xử lý 3 giao diện điện áp `5 V/3,3 V`, định thời `TIM4+DMA` (`WS2812B`), `VL53L0X` chống nháy, Servo đối xứng & BOM **`880.000 đ`** |
| **Bước 6** | **Đánh giá & Chọn phương án tối ưu** | Thực hiện đầy đủ | Bảng so sánh đa tiêu chí các phương án phần cứng/truyền thông/cảm biến đã xét (bao gồm lý do tối giản `TTL–RS485` trên mô hình `1:64`) và khảo sát vét cạn **1.771 bộ trọng số (`--sweep`)** |
| **Bước 7** | **Chế tạo mẫu & Kiểm thử** | Đang thực hiện (Điểm dừng học phần): còn Khu B ô 1 và đèn, MQTT, gắn sàn, 4 phép đo | Kiểm thử C99 MISRA-C (**29/29 PASS**), vét cạn lỗi CRC (**3.240/3.240**), chống nhiễu FSM (**1.000 lượt**), mô phỏng (**30 xe & 1.000 kịch bản**), chạy thật **3 bo MCU chung bus `~4 ms`** + đủ ngoại vi (`27–28/12`) & **bảng dự phòng sự cố** |
| **Bước 8** | **Thương mại hóa sản phẩm** | Ngoài phạm vi học phần *(nêu định hướng)* | Lộ trình chuyển từ bộ kit mô hình lên PCB công nghiệp `12–24 V`, gắn transceiver vi sai `SN65HVD72DR` + TVS ESD/EMC cho cáp dài, vỏ `IP54/IP65` và tối ưu giá thành SMT |
| **Bước 9** | **Bán hàng, Triển khai & Bảo trì** | Ngoài phạm vi học phần *(nêu định hướng)* | Định vị phân khúc B2B bãi đỗ quy mô vừa, gói giải pháp phần cứng + phần mềm giám sát, quy trình thi công bus RS-485 và bảo trì thay nóng theo cụm nút |

---

# BƯỚC 1. XÁC ĐỊNH NHU CẦU VÀ KHẢO SÁT HIỆN TRẠNG

## 1.1. Phân tích bối cảnh thực tiễn và ranh giới bài toán

Tại các bãi đỗ xe kín trong nhà hoặc tầng hầm (trung tâm thương mại, tòa nhà văn phòng, chung cư, bệnh viện) có quy mô từ vài chục chỗ trở lên và tỉ lệ lấp đầy giờ cao điểm vượt **80%**, sóng định vị vệ tinh (GPS) không hoạt động và vùng phủ sóng không dây thường suy hao mạnh do kết cấu bê tông cốt thép. Người lái không nắm được vị trí ô trống phải lái xe đi lòng vòng giữa các nhánh hành lang, gây ùn tắc cục bộ, kéo dài thời gian đỗ xe và tăng khí thải trong hầm kín. Đồng thời, tình trạng xe đỗ đè vạch (đỗ lệch sang ô bên cạnh) hoặc tiến quá sâu va quệt tường làm giảm số chỗ đỗ hữu dụng của đơn vị vận hành.

| Câu hỏi phân tích | Nội dung xác định nhu cầu |
|---|---|
| **Vấn đề cốt lõi (What)** | Thiếu thông tin trạng thái từng ô đỗ theo thời gian thực, thiếu cơ chế phân bổ đích danh ô hợp lý cho từng xe ngay từ cổng vào, và thiếu cảnh báo đỗ sai vị trí / hỗ trợ dẫn dừng trong ô hẹp |
| **Nguyên nhân & Hệ quả (Why)** | Tài xế tự phán đoán theo cảm tính khiến các nhánh gần cổng bị quá tải trong khi nhánh trong còn trống; xe đỗ lệch chiếm mất không gian của 2 ô liền kề |
| **Đối tượng thụ hưởng (Who)** | Đơn vị quản lý vận hành bãi đỗ xe trong nhà (cần giám sát tập trung, tối ưu công suất khai thác) và người lái xe (cần chỉ dẫn trực quan, đỗ nhanh và an toàn) |
| **Điều kiện vận hành (Where & When)** | Tầng hầm / nhà để xe nhiều nhánh lối đi, mất GPS, nhiễu điện từ công nghiệp cao, đặc biệt cấp thiết vào khung giờ cao điểm (tỉ lệ chiếm chỗ > 80%) |
| **Rào cản hiện tại (How)** | Các hệ thống thương mại nhập khẩu có chi phí lắp đặt rất cao (**300 – 800 USD/ô** tùy công nghệ, theo Winsparking `[10]`), kiến trúc đóng kín và phần lớn chỉ dừng ở mức "báo đèn ô trống" chứ chưa tự động tính toán chỉ định & giữ chỗ tối ưu cho từng xe vào cổng |

> **Phân định rõ ranh giới đề tài:** Trong thực tế tại Việt Nam, thuật ngữ *"bãi đỗ xe thông minh"* thường bị dùng lẫn cho **hệ thống đỗ xe cơ khí tự động** (Automated Parking System — dùng pallet, thang nâng, robot đưa xe vào khoang, người lái rời xe ngay tại buồng nhận). **ParkPilot KHÔNG thuộc nhóm cơ khí tự động**, mà thuộc nhóm **Hệ thống dẫn đường và điều phối bãi đỗ (Parking Guidance & Slot Allocation System — PGS)**: người lái vẫn tự điều khiển xe, còn hệ thống nhúng đảm nhiệm phát hiện trạng thái từng ô, tính toán chỉ định ô tối ưu, giữ chỗ tạm thời, dẫn hướng bằng đèn/biển báo và dẫn dừng đúng cự ly trong ô.

---

## 1.2. Khảo sát sản phẩm thương mại theo 3 phân khúc thị trường

Để có bức tranh toàn diện và tránh thiết kế trùng lặp hoặc phi thực tế, nhóm khảo sát **16 sản phẩm thương mại**: 9 sản phẩm phân tích kỹ theo **3 phân khúc** dưới đây và 7 sản phẩm bổ sung ở mục 1.2.3. Mức giá hệ dẫn đường lấy theo Winsparking `[10]`: siêu âm 300–500 USD/ô, camera 400–800 USD/ô.
- **Phân khúc 1 (Cao cấp / Quy mô lớn — Enterprise PGS):** Giải pháp đồng bộ cho sân bay, trung tâm thương mại lớn (hệ camera 400 – 800 USD/ô).
- **Phân khúc 2 (Tầm trung / Mô-đun công nghiệp cho bãi vừa — Mid-range Modular PGS):** Giải pháp cảm biến nối bus phân tầng cho tòa nhà văn phòng, chung cư (hệ siêu âm 300 – 500 USD/ô).
- **Phân khúc 3 (Phổ thông / Thiết bị phụ trợ đỗ xe dân dụng & cá nhân — Consumer / Single-bay & On-board Parking Aid):** Thiết bị dẫn dừng đơn lẻ cho gara gia đình hoặc gắn trên xe (Swann niêm yết 19,99 USD/bộ).

### 1.2.1. Phân tích chi tiết từng phân khúc sản phẩm

#### A. Phân khúc 1 — Hệ thống PGS thương mại cao cấp (Quy mô sân bay / TTTM lớn)

1. **Park Agility — Bay Sensors & Parking Guidance System (Úc) `[6]`**
   - **Liên kết sản phẩm:** https://www.parkagility.com/technologies/bay-sensors/
   - **Nội dung & Công nghệ:** Hệ thống dẫn đường bãi đỗ đa công nghệ (cảm biến hồng ngoại chủ động, siêu âm gắn trần, LiDAR và camera), mỗi ô đỗ có một đầu đo riêng kết hợp đèn LED RGB độ sáng cao hiển thị mã màu theo loại chỗ đỗ (ô tiêu chuẩn, ô người khuyết tật, ô VIP, ô sạc xe điện), nối mạng về máy chủ quản trị tập trung.
   - **Thông số kỹ thuật công bố:** Trang hãng không nêu thời gian đổi đèn; nhánh cảm biến hồng ngoại hoạt động hoàn toàn độc lập với cường độ chiếu sáng đèn hầm, màu sơn xe và kiểu dáng hãng xe, nhà sản xuất công bố không sinh báo động giả (false positive) do ánh sáng đèn nền.
   - **Ưu điểm:** Độ phân giải tới từng ô đỗ đơn lẻ; phân loại được nhiều nhóm đối tượng đỗ xe bằng màu đèn.
   - **Nhược điểm:** Cấu hình hồng ngoại cắt tia của hãng đòi hỏi bộ phận phát/phản xạ đặt dưới nền nên thi công phức tạp, tầm đo giới hạn ở trần thấp – trung bình; chi phí đầu tư ban đầu và bản quyền phần mềm rất cao (mặt bằng chung hệ PGS thương mại từ **300 – 800 USD/ô** theo **Winsparking `[10]`** — https://winsparking.com/build/guidance-system).
   - **Áp dụng cho ParkPilot:** Mỗi ô một đèn; kế thừa cách dùng **cảm biến hồng ngoại cho từng ô đỗ** để không phụ thuộc màu xe mô hình, nhưng chuyển vị trí lắp về vách sau ô đỗ ở chế độ phản xạ để không phải đục sàn.

2. **INDECT — Ultrasonic & Camera Overhead PGS (Đức) `[8]`**
   - **Liên kết sản phẩm:** https://www.parking.net/parking-industry/parking-guidance-systems
   - **Nội dung & Công nghệ:** Hệ thống dẫn đường bãi đỗ cao cấp có dòng siêu âm gắn trần từng ô (UMS) và dòng camera (Upsolut).
   - **Thông số kỹ thuật công bố:** Dòng camera Upsolut theo dõi tới **6 ô đỗ** mỗi thiết bị; dòng siêu âm UMS lắp từng ô.
   - **Ưu điểm:** Tối ưu chi phí thi công cơ điện cho các bãi xe hàng nghìn chỗ; độ bền công nghiệp cao.
   - **Nhược điểm:** Dòng gộp 6 ô phải dùng camera; trang hãng không nêu độ chính xác và không nêu phát hiện đỗ lệch.
   - **Áp dụng cho ParkPilot:** Rút ra bài học thiết kế quan trọng là **không gộp nhiều ô vào một đầu cảm biến/đèn chung**; ParkPilot bắt buộc giám sát độc lập từng ô và hiển thị 1 bóng WS2812B riêng cho mỗi ô đỗ.

3. **Hikvision — Smart Video Parking Guidance System (Camera AI / ANPR) `[12]`**
   - **Liên kết sản phẩm:** https://www.hikvision.com/vn/solutions/solutions-by-scenario/parking-lots
   - **Nội dung & Công nghệ:** Giải pháp bãi đỗ cao cấp dùng camera gắn trần tích hợp đèn LED 7 màu và thuật toán học sâu nhận diện biển số (ANPR/LPR), kết nối qua mạng cáp quang / Switch PoE về máy chủ lưu trữ và màn hình tra cứu vị trí xe tại sảnh.
   - **Thông số kỹ thuật công bố:** Mỗi camera trần giám sát đồng thời **3 – 6 ô đỗ**, vừa phát hiện trạng thái trống/đầy, vừa nhận dạng biển số và phát hiện lỗi **xe đỗ đè vạch phân cách (misparking)** bằng thị giác máy tính; hỗ trợ tìm xe theo biển số tại kiosk.
   - **Ưu điểm:** Tích hợp cả dẫn đường, giám sát an ninh hình ảnh, phát hiện đỗ sai vạch và tìm xe khi ra về.
   - **Nhược điểm:** Đòi hỏi hạ tầng mạng băng thông lớn (Switch PoE, Server GPU/NVR), công suất tiêu thụ cao, nhạy cảm với góc khuất cột bê tông hoặc bụi bẩn ống kính; hoàn toàn vượt quá khả năng xử lý và ngân sách của hệ thống vi điều khiển nhúng giá rẻ.
   - **Áp dụng cho ParkPilot:** Giữ lại tính năng giá trị cao của phân khúc này là **phát hiện và cảnh báo xe đỗ lệch (misparking)**, nhưng thay thế thị giác máy tính đắt đỏ bằng giải pháp nhúng thuần vật lý: đặt **2 cảm biến hồng ngoại song song cách nhau 24 mm trên mỗi ô** kết hợp máy trạng thái trễ 5 giây.

#### B. Phân khúc 2 — Hệ thống PGS tầm trung theo mô-đun (Quy mô tòa nhà / bãi vừa)

4. **Entry2Exit — Single-Space Ultrasonic PGS `[11]`**
   - **Liên kết sản phẩm:** https://entry2exit.com/blog/best-parking-guidance-systems/
   - **Nội dung & Công nghệ:** Hệ thống dẫn đường tầm trung dùng cấu trúc chuẩn 1 cảm biến siêu âm + 1 đèn chỉ thị cho mỗi ô đỗ, nối chuỗi theo từng nhánh hành lang về bộ tập trung dữ liệu tầng.
   - **Thông số kỹ thuật công bố:** Đã triển khai vận hành thương mại thực tế quy mô **3.200 ô đỗ trên 7 tầng** tại bãi xe Toulouse (Pháp); bên trong firmware cảm biến tích hợp sẵn **bộ lọc số (digital filtering)** để triệt nhiễu phản xạ giả từ người đi bộ hoặc vật thể thoáng qua.
   - **Ưu điểm:** Kiến trúc phân tầng theo nhánh có tính mở rộng (scalability) rất tốt; kiểm soát nhiễu ngay tại nút cảm biến trước khi báo về trung tâm.
   - **Nhược điểm:** Mật độ dây và thiết bị dày (1 module/ô); không công bố thuật toán chỉ định ô cụ thể cho từng xe ở cổng mà chỉ cập nhật đèn và bảng đếm.
   - **Áp dụng cho ParkPilot:** Kế thừa hai nguyên lý cốt lõi: (1) Kiến trúc **xử lý lọc nhiễu phân tán ngay tại nút khu vực (STM32 Blue Pill)** bằng bộ lọc trung vị 3/5 mẫu + bộ đếm ổn định để đạt mục tiêu **tỉ lệ báo sai < 1%**; (2) Gom nhiều cảm biến khu vực vào một nút nối trên **1 trục bus vi sai duy nhất** về trung tâm.

5. **Kyosis — Automated Parking Guidance System `[7]`**
   - **Liên kết sản phẩm:** https://kyosis.com/solutions/automated-parking-guidance-system/
   - **Nội dung & Công nghệ:** Hệ thống dẫn đường mô-đun hỗ trợ tùy chọn đầu đo siêu âm hoặc quang học, trang bị đèn đa màu nhìn dọc hành lang và hệ thống biển LED phân cấp.
   - **Thông số kỹ thuật công bố:** Hệ thống ghi nhận **thời lượng chiếm chỗ (dwell time)** của từng ô đỗ theo thời gian thực và tổng hợp số đếm phân cấp qua 3 tầng hiển thị: *Đèn tại ô → Biển chỉ hướng đầu lối đi (nhánh) → Biển tổng hợp tại tầng và cổng vào*. Một dự án của hãng dùng **1 đèn cho cụm tới 6 ô**.
   - **Ưu điểm:** Luồng thông tin dẫn đường từ cổng → nút giao → ô đỗ rất mạch lạc; cung cấp dữ liệu thống kê thời gian đỗ cho nhà quản lý.
   - **Nhược điểm:** Cách gộp cụm ô vào 1 đèn làm mất khả năng chỉ định chính xác từng vị trí đỗ; vẫn để người lái tự chọn ô trong nhánh.
   - **Áp dụng cho ParkPilot:** Kế thừa trọn vẹn **chuỗi hiển thị dẫn đường 3 cấp**: (1) Biển OLED/LCD tại cổng báo số ô trống từng khu, (2) Đèn mũi tên tại nút giao chỉ nhánh rẽ Khu A / Khu B, (3) Đèn WS2812 nhấp nháy xanh lá ngay tại đúng ô vừa được chỉ định; đồng thời đẩy sự kiện thay đổi trạng thái qua MQTT để thống kê thời gian chiếm chỗ.

6. **Omnitec — Ultrasonic Parking Guidance System `[9]`**
   - **Liên kết sản phẩm:** https://www.omnitecgroup.com/solutions/ultrasonic-parking-guidance-system/
   - **Nội dung & Công nghệ:** Hệ thống hướng dẫn đỗ xe siêu âm tầm trung dành cho khách sạn, chung cư và tòa nhà thương mại, kết hợp đèn báo từng ô với bảng hiển thị cổng theo phân khu.
   - **Thông số kỹ thuật công bố:** Hỗ trợ cấu hình phần mềm để **phân quyền nhóm ô đỗ riêng biệt** (ví dụ: nhóm ô cố định của cư dân và nhóm ô lưu động cho khách vãng lai), tự động trừ số chỗ đã cấp riêng khỏi bảng đếm công cộng.
   - **Ưu điểm:** Phù hợp thực tế vận hành chung cư/văn phòng hỗn hợp; cấu trúc đơn giản, dễ bảo trì.
   - **Nhược điểm:** Tài liệu kỹ thuật không công bố các ngưỡng định lượng về độ trễ hay sai số phát hiện; chưa có cơ chế giữ chỗ tạm thời cho xe vừa qua cổng nên khi chỉ còn 1–2 ô trống, nhiều xe cùng rẽ vào một nhánh dễ gây tranh chấp.
   - **Áp dụng cho ParkPilot:** Bổ sung trường phân loại xe/ô (`loại 1: xe thường`, `loại 2: xe ưu tiên`, `loại 3: xe dài`) trong đặc tả đầu vào và giải quyết triệt để điểm yếu tranh chấp chỗ trống bằng **cơ chế giữ chỗ tạm thời 60 giây (`SLOT_RESERVED`)** ngay khi xe qua cổng.

#### C. Phân khúc 3 — Thiết bị phổ thông / Phụ trợ đỗ xe dân dụng & cá nhân

7. **Swann — Garage Parking Sensor (Thiết bị dẫn dừng gắn tường dân dụng) `[14]`**
   - **Liên kết sản phẩm:** https://ca.swann.com/swads-garsen
   - **Nội dung & Công nghệ:** Bộ cảm biến hỗ trợ đỗ xe đơn lẻ lắp trên tường hậu của gara gia đình (tầm ngang cản xe) nối với cụm đèn chỉ thị 3 màu kiểu đèn giao thông gắn ngang tầm kính lái.
   - **Thông số kỹ thuật công bố:** Cho phép gạt chọn ngưỡng dừng an toàn ở một trong **3 mức cố định: 30 cm, 60 cm hoặc 90 cm** tính từ tường hậu. Quy tắc hiển thị 3 vùng khoảng cách:
     - **Đèn Xanh lá:** Xe đã lọt vào vùng phát hiện nhưng còn xa, tiếp tục tiến bình thường.
     - **Đèn Cam (Vàng):** Xe đi vào vùng giảm tốc, cần rà phanh tiến chậm.
     - **Đèn Đỏ:** Đuôi/mũi xe đã chạm ngưỡng giới hạn an toàn (30/60/90 cm), bắt buộc dừng hẳn.
   - **Ưu điểm:** Giá rẻ (19,99 USD/bộ trên trang hãng), trực quan tuyệt đối với mọi tài xế mà không cần nhìn màn hình số, hoạt động độc lập không phụ thuộc xe đời cũ hay mới.
   - **Nhược điểm:** Thiết bị hoàn toàn độc lập cho 1 chỗ đỗ lẻ, không có giao tiếp bus/mạng, không biết phân biệt xe đỗ lệch ngang và không thể mở rộng thành hệ thống điều phối nhiều ô.
   - **Áp dụng cho ParkPilot:** Kế thừa nguyên mẫu **thuật toán dẫn dừng 3 vùng màu (Xanh lá – Cam – Đỏ)** cùng bộ ngưỡng tham chiếu gốc **90 cm và 30 cm** (quy đổi theo tỉ lệ tấm trình diễn và đo chính xác đến từng milimét bằng cảm biến laser Time-of-Flight `VL53L0X` qua giao tiếp I2C).

8. **Hella — Park Distance Control (PDC) `[13]` & Hệ cảm biến đỗ xe OEM trên Mazda 3**
   - **Liên kết tài liệu kỹ thuật:** https://www.hella.com/forvia-us/assets/documents/BI_Park_Distance_Control_2026.pdf
   - **Nội dung & Công nghệ:** Hệ thống cảm biến siêu âm thu–phát tích hợp trực tiếp trên cản trước/sau của ô tô con, đo thời gian bay của xung siêu âm phản xạ từ chướng ngại vật về ECU trên xe và phát âm thanh bíp ngắt quãng tăng dần tần số.
   - **Thông số kỹ thuật công bố:**
     - **Hella PDC:** Bộ điều khiển lấy khoảng cách cực tiểu `min()` từ mảng nhiều đầu siêu âm trên cản; bắt đầu phát cảnh báo âm thanh ở cự ly **160 cm** và tự động ngắt hệ thống khi vận tốc xe vượt quá **15 km/h** để tránh báo giả khi lưu thông trên đường.
     - **Cảm biến đỗ xe Mazda 3:** Chia thành 3 vùng cảnh báo khoảng cách quanh xe lần lượt ở **150 cm, 100 cm và 55 cm**.
   - **Ưu điểm:** Đi theo xe ở mọi nơi, hỗ trợ tốt khi lùi chuồng hẹp có cột hoặc tường vây.
   - **Nhược điểm:** Phụ thuộc hoàn toàn vào trang bị của từng phương tiện (nhiều xe phổ thông bản tiêu chuẩn không có hoặc hỏng cảm biến); chỉ báo khoảng cách tới vật cản chứ không đồng bộ với quy chuẩn vạch dừng tối ưu của bãi đỗ và không kết nối được với hạ tầng quản lý bãi.
   - **Áp dụng cho ParkPilot:** Khẳng định hướng thiết kế **đặt cảm biến dẫn dừng cố định trên hạ tầng ô đỗ** thay vì phụ thuộc cảm biến trên xe, đồng thời tham chiếu dải đo dưới **200 cm (2.000 mm)** để chọn cảm biến `VL53L0X` (dải đo chuẩn **30 – 2.000 mm**, chu kỳ đọc **30 ms**).

---

### 1.2.2. Bảng tổng hợp so sánh kỹ thuật 3 phân khúc sản phẩm thương mại (kèm liên kết gốc)

| Phân khúc & Mức giá tham khảo | Sản phẩm / Hãng & Liên kết gốc | Công nghệ cảm biến & Hạ tầng | Thông số kỹ thuật đạt được | Ưu điểm nổi bật | Nhược điểm / Hạn chế | Nội dung áp dụng & Mã yêu cầu (`FR/NFR`) |
|---|---|---|---|---|---|---|
| **2. Tầm trung**<br>*(cảm biến từng ô; trang hãng không ghi giá)* | **Park Agility** `[6]`<br>https://www.parkagility.com/technologies/bay-sensors/ | Hồng ngoại, siêu âm, LiDAR, camera; 1 đèn RGB/ô; mạng tập trung | IR không phụ thuộc ánh sáng hầm hay màu sơn xe | Giám sát độc lập từng ô; phân loại ô bằng mã màu | IR cắt tia cần bộ phận dưới sàn; giá thành & bản quyền rất cao | Mỗi ô một đèn; dùng **IR phản xạ gắn vách sau** từng ô (`FR01`) |
| **Hai dòng**<br>*(UMS siêu âm: tầm trung; camera Upsolut: cao cấp)* | **INDECT** `[8]`<br>https://www.parking.net/parking-industry/parking-guidance-systems | Siêu âm từng ô (UMS) hoặc camera (Upsolut) | Dòng camera theo dõi **tới 6 ô** mỗi thiết bị | Giảm số đầu thiết bị và chi phí đi máng cáp trên trần lớn | Dòng gộp 6 ô phải dùng camera; không nêu phát hiện đỗ lệch | **Không gộp ô**: mỗi ô có cảm biến và 1 bóng WS2812B riêng (`FR01, FR06`) |
| **1. Cao cấp**<br>*(hệ camera 400–800 USD/ô)* | **Hikvision Video PGS** `[12]`<br>https://www.hikvision.com/vn/solutions/solutions-by-scenario/parking-lots | Camera AI (ANPR/LPR) tích hợp đèn LED 7 màu; mạng Switch PoE + Server | 1 camera quét **3 – 6 ô**; nhận diện biển số + phát hiện **đỗ đè vạch** | Vừa dẫn đường vừa tìm xe theo biển số, bắt được lỗi đỗ lệch vạch | Đòi hỏi Server/PoE đắt đỏ, nhạy góc khuất cột, vượt quá tài nguyên MCU | Giữ tính năng **bắt xe đỗ lệch** nhưng hiện thực bằng **2 cảm biến IR/ô** + trễ 5 s (`FR02, NFR02`) |
| **2. Tầm trung**<br>*(hệ siêu âm 300–500 USD/ô)* | **Entry2Exit** `[11]`<br>https://entry2exit.com/blog/best-parking-guidance-systems/ | Siêu âm đơn điểm (1 cảm biến + 1 đèn/ô); bus phân tầng | Đã vận hành **3.200 ô / 7 tầng** (Toulouse); có **bộ lọc số** chống báo giả | Mở rộng tốt theo nhánh; lọc nhiễu ngay tại đầu đo giảm tải trung tâm | Mật độ phần cứng dày; chỉ báo đèn, chưa tự động chỉ định ô tối ưu cho xe vào | Đặt **lọc trung vị 3/5 mẫu + FSM** tại nút STM32; đặt chỉ tiêu **báo sai < 1%** (`FR01, NFR02`) |
| **2. Tầm trung**<br>*(hệ siêu âm 300–500 USD/ô)* | **Kyosis** `[7]`<br>https://kyosis.com/solutions/automated-parking-guidance-system/ | Siêu âm / quang học; biển LED 3 cấp; một dự án dùng 1 đèn cho cụm tới 6 ô | Đo thời gian chiếm chỗ từng ô; dồn số đếm *Ô → Nhánh → Tầng/Cổng* | Phân cấp thông tin hiển thị trực quan từ cổng tới hành lang; có thống kê | Cách gộp cụm mất độ phân giải từng ô; không có giữ chỗ cho xe đang di chuyển | Áp dụng **hiển thị 3 cấp** (OLED cổng → Mũi tên nút giao → WS2812 tại ô) + MQTT (`FR06, FR10`) |
| **2. Tầm trung**<br>*(hệ siêu âm 300–500 USD/ô)* | **Omnitec** `[9]`<br>https://www.omnitecgroup.com/solutions/ultrasonic-parking-guidance-system/ | Siêu âm từng ô + bảng hiển thị cổng theo khu/tầng | Hỗ trợ tách nhóm **ô cư dân** và **ô khách vãng lai** | Quản lý linh hoạt nhiều loại đối tượng đỗ xe trong cùng tòa nhà | Không công bố sai số/độ trễ định lượng; dễ xảy ra tranh chấp khi còn ít chỗ | Đưa mã **loại xe / loại ô (1, 2, 3)** vào thuật toán lọc ứng viên + **giữ chỗ 60 s** (`FR04, FR05`) |
| **3. Phổ thông**<br>*(19,99 USD/bộ)* | **Swann Garage Sensor** `[14]`<br>https://ca.swann.com/swads-garsen | Cảm biến khoảng cách gắn tường hậu + đèn 3 màu ngang kính lái | 3 mốc dừng **30 / 60 / 90 cm**; 3 vùng màu **Xanh – Cam – Đỏ** | Cực kỳ trực quan, rẻ, dùng được cho mọi xe không cần màn hình | Hoạt động rời rạc 1 ô đơn lẻ, không có giao tiếp mạng hay quản lý bãi | Kế thừa nguyên lý **dẫn dừng 3 vùng Xanh – Cam – Đỏ** với ngưỡng **90 / 30 cm** (`FR07`) |
| **3. Phổ thông**<br>*(OEM theo xe)* | **Hella PDC `[13]` & Mazda 3**<br>https://www.hella.com/forvia-us/assets/documents/BI_Park_Distance_Control_2026.pdf | Mảng cảm biến siêu âm thu–phát gắn cản xe nối ECU | Hella: báo từ **160 cm**, tắt khi **> 15 km/h**; Mazda 3: vùng **150 / 100 / 55 cm** | Đo chính xác cự ly cản xe tới vật cản gần nhất (`min`) | Phụ thuộc trang bị riêng của từng xe, không đồng bộ hạ tầng bãi đỗ | Đưa cảm biến laser **VL53L0X (30–2000 mm, I2C)** gắn cố định tại vách ô phục vụ mọi xe (`FR07`) |

> **Nhận xét tổng hợp từ khảo sát 3 phân khúc sản phẩm:**  
> Thị trường hiện bị phân cực thành hai thái cực: **(1) Phân khúc 1 & 2** giải quyết tốt việc đếm chỗ và bật đèn báo trống/đầy cho bãi lớn nhưng chi phí rất cao (300–800 USD/ô) và đa số **vẫn để tài xế tự chọn ô** (dẫn tới dồn ứ tại nhánh gần cổng và tranh chấp khi còn ít ô trống); **(2) Phân khúc 3** giải quyết rẻ và hiệu quả bài toán dẫn dừng trong ô nhưng hoàn toàn đơn lẻ, không có mạng truyền thông. Khoảng trống thực tế cho đồ án là thiết kế một hệ thống nhúng chi phí thấp trên nền vi điều khiển và bus RS-485 công nghiệp, kết hợp đồng thời **giám sát từng ô + phát hiện đỗ lệch + thuật toán chỉ định & giữ chỗ tối ưu từng ô + dẫn dừng 3 vùng**.

### 1.2.3. Bảy sản phẩm dẫn đường khảo sát bổ sung (`[39]`–`[45]`)

| Sản phẩm và liên kết | Thông số hãng công bố | Đối chiếu với ParkPilot |
|---|---|---|
| **SWARCO USS350E/D** `[39]`<br>https://swarco.com/products/detection-sensors/parking-data-acquisition/indoor-parking-data-acquisition/single | Siêu âm 41 kHz, chùm 30°, RS-485 2 dây, 24 V, đèn xanh/đỏ liền cảm biến, IP43 | Một cảm biến cho một ô, nối bus RS-485: cùng cấu trúc với nút của ParkPilot |
| **Bosch Parking Lot Sensor** `[40]`<br>https://lora-alliance.org/wp-content/uploads/2019/07/parking-lot-sensor-datasheet.pdf | Từ kế kết hợp radar, LoRaWAN 868 MHz, pin tới 5 năm, công bố đúng 96%, IP67 | Ghép hai cảm biến để giảm báo sai; ParkPilot ghép 2 IR mỗi ô |
| **Elefine PGS** `[41]`<br>https://www.elefinetech.com/ultrasonic-sensor-parking-guidance-system/ | Siêu âm 0,3–4,5 m, chùm ±15°, RS-485 9.600 bps, 32 cảm biến mỗi bus, tầng trên CAN tới 3.000 m | Mốc quy mô thật cho bus chủ – tớ; khung ParkPilot chạy 115.200 bps |
| **Keytop Zone Controller** `[42]`<br>https://made-in-china.com/showroom/amylyn89/product-detailRBCmztVcbhWk/China-Keytop-Parking-Guidance-Zone-Controller.html | Bộ điều khiển vùng RS-485 và TCP/IP, tới 60 cảm biến, 24 V, 1.000 m | Kiến trúc bộ trung tâm theo vùng, giống vai trò ESP32 |
| **Nedap SENSIT** `[43]`<br>https://www.parking.net/parking-showcases/nedap-identification-systems/nedap-wireless-vehicle-detection-system-sensit-accurate-parking-occupancy-detection-system | Hồng ngoại kết hợp từ trường, không dây; trang đã đọc không ghi số liệu | Hồng ngoại cũng được dùng ở sản phẩm thật khi ghép với cảm biến thứ hai |
| **TKH Park Assist M5** `[44]`<br>https://tkhsecurity.com/us/park-assist-parking-guidance-system-m5-smart-sensor/ | Camera, tới 6 ô mỗi thiết bị, công bố trên 99%, đèn RGB, IP66 | Chính xác cao nhưng cần camera; ngoài khả năng vi điều khiển của đề tài |
| **KPS (Khai Phát, Việt Nam)** `[45]`<br>https://kps.com.vn/tin-tuc/he-thng-bao-ch-trng-bai-xe-thong-minh-261.html | Siêu âm, từ trường hoặc camera; nối RS-485; nêu dự án Deutsches Haus và Malibu Hotel | Nhà cung cấp trong nước đã làm hệ báo chỗ trống nối RS-485 |

---

## 1.3. Khảo sát 25 công trình khoa học: 8 bài phân tích sâu và 17 bài mở rộng

Để giải quyết trọn vẹn cả phần "trí tuệ điều phối" lẫn phần "cơ sở vật lý cảm biến và kiến trúc truyền thông nhúng", nhóm khảo sát **25 công trình (`2004 – 2026`)**: 17 công trình mở rộng ở mục 1.3.3 và **8 bài phân tích sâu (IEEE, MDPI, IET, PLOS, `2013 – 2025`)**, bao phủ 6 khía cạnh kỹ thuật của ParkPilot:
1. **Phân bổ tài nguyên động & giữ chỗ có thời hạn** (*Geng & Cassandras, IEEE T-ITS 2013* `[1]`);
2. **Đối sánh thực nghiệm cảm biến vật lý từng ô với Camera** (*Mohandes et al., IET ITS 2019* `[2]`);
3. **Ra quyết định đa thuộc tính (MADM) cân bằng tải khu đỗ** (*Bo Li et al., PLOS ONE 2017* `[3]`);
4. **Chọn đích danh từng ô đỗ tối ưu bằng MADM (AHP + Entropy) theo quãng đi bộ và loại ô** (*Zhaobo Qin et al., MDPI Electronics 05/2024* `[16]`);
5. **Kiến trúc nút vi điều khiển ESP32 tự hành cục bộ kết hợp đồng bộ MQTT tùy chọn** (*Fabrizio Messina et al., MDPI Applied Sciences 09/2025* `[17]`);
6. **Khung phân loại bãi đỗ thông minh, cảm biến laser ToF `VL53L0X` và bãi đỗ nối bus RS-485** (*Lin et al., IEEE T-ITS 2017* `[18]`; *Laković et al., IEEE INFOTEH 2019* `[19]`; *Zhou & Li, IEEE CyberC 2016* `[20]`).

### 1.3.1. Phân tích chi tiết từng bài báo

#### 1. Bài báo chính về phân bổ ô đỗ và cơ chế giữ chỗ: Geng & Cassandras (IEEE Trans. ITS, 2013) `[1]`
- **Thông tin xuất bản & DOI:** Yanfeng Geng và Christos G. Cassandras, *"New 'Smart Parking' System Based on Resource Allocation and Reservations"*, đăng trên tạp chí *IEEE Transactions on Intelligent Transportation Systems*, Tập 14, Số 3, trang 1129–1139, tháng 9/2013 (tạp chí Q1 hàng đầu ngành Giao thông thông minh) — **Liên kết DOI:** https://doi.org/10.1109/TITS.2013.2252428.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Giải quyết tình trạng "mù thông tin" hoặc "tranh chấp chỗ trống" (nhiều tài xế cùng nhìn thấy một bảng báo còn chỗ trống rồi cùng lái tới một điểm gây tắc nghẽn).
  - Mô hình hóa bãi đỗ như một hệ sự kiện rời rạc theo hàng đợi (queueing model). Tại mỗi điểm quyết định (decision point) theo chu kỳ, hệ thống thu thập tập xe đang yêu cầu chỗ đỗ và tập ô đỗ đang trống, sau đó tối ưu hóa hàm chi phí cá nhân hóa cho người lái thứ $i$ đối với ô đỗ thứ $j$:
    $$J(i, j) = (1 - \lambda_i)\,\frac{M_i(j)}{M_{\max}} + \lambda_i\,\frac{D_i(j)}{D_{\max}}$$
    trong đó $M_i(j)$ là chi phí đỗ xe kỳ vọng (chuẩn hóa theo $M_{\max}$), $D_i(j)$ là quãng đường đi bộ từ ô đỗ $j$ tới điểm đích của người lái (chuẩn hóa theo $D_{\max}$), và $\lambda_i \in [0, 1]$ là trọng số ưu tiên của người lái. Hàm mục tiêu toàn cục cực tiểu hóa tổng $\sum J(i,j)$ đồng thời cộng mức phạt $1$ đơn vị cho mỗi xe phải chờ chưa được cấp chỗ.
  - Giải bài toán gán cặp xe–ô bằng **Quy hoạch tuyến tính nguyên hỗn hợp (MILP — Mixed-Integer Linear Programming)** kèm ràng buộc **đảm bảo chất lượng tăng đơn điệu**: ô giữ chỗ của tài xế ở bước lặp sau có thể được nâng cấp sang ô tốt hơn nhưng không bao giờ bị đẩy sang ô tệ hơn.
  - Thiết lập **cơ chế giữ chỗ có thời hạn (Reservation with Expiration)**: chỉ cho phép xe cách đích **< 10 phút** gửi yêu cầu; ô đã gán được khóa giữ riêng cho xe đó, và nếu quá **1 giờ** xe không vào ô thì hệ thống tự động hủy giữ chỗ để thu hồi tài nguyên.
  - Xây dựng **2 phương án đối chứng chuẩn** để đo lường hiệu quả:
    - **NG (No Guidance):** Không có dẫn đường, xe tìm ngẫu nhiên.
    - **G (Guidance-only):** Hệ thống chỉ báo vị trí/khu vực đang có ô trống (giống các hệ PGS thương mại thông thường), không giữ chỗ riêng và để người lái tự chọn.
- **Thông số & Kết quả định lượng đạt được trong bài báo:**
  - Đánh giá trên mô phỏng mạng lưới giao thông mật độ cao theo 3 chỉ số: *chi phí người dùng trung bình*, *tỉ lệ xe đi lòng vòng tìm chỗ (cruising rate)* và *thời gian đỗ xe trung bình*.
  - Trong kịch bản tải giao thông nặng, hệ thống đề xuất giúp **giảm thời gian đỗ xe trung bình từ 70,85 phút xuống còn 35,34 phút (giảm 50,1%)** so với phương án chỉ dẫn thông thường **G**, đồng thời loại bỏ hiện tượng nhiều xe tranh chấp cùng một chỗ trống.
- **Ưu điểm:**
  - Phương pháp chuẩn hóa từng đại lượng vật lý khác đơn vị về thang không thứ nguyên $[0, 1]$ trước khi cộng trọng số rất chặt chẽ về mặt toán học.
  - Cơ chế giữ chỗ có thời hạn giải quyết tận gốc bài toán tranh chấp chỗ trống giữa lúc xe vừa qua cổng và đang di chuyển trên hành lang.
  - Định nghĩa tường minh phương án đối chứng **G** giúp việc kiểm chứng thuật toán có mốc so sánh khách quan.
- **Nhược điểm / Hạn chế khi đưa xuống hệ thống nhúng:**
  - Bộ giải MILP yêu cầu tính toán ma trận số thực dấu phẩy động (`float`/`double`) và cấp phát bộ nhớ lớn trên máy chủ, không phù hợp với vi điều khiển nhúng giá rẻ và xung đột với các quy tắc an toàn mã nguồn **MISRA-C** (hạn chế số thực và cấp phát động).
  - Hàm chi phí của bài báo xét ở quy mô đô thị nên chỉ có *phí đỗ xe* và *đi bộ*, chưa xét các yếu tố đặc thù bên trong một bãi đỗ kín như: *quãng đường lái xe nội bộ từ cổng vào ô*, *độ khó hình học khi lùi vào ô sát cột/góc*, và *mức độ dồn tải tức thời trên từng nhánh hành lang*.
- **Áp dụng & Cải tiến trong đồ án ParkPilot:**
  1. **Kế thừa nguyên tắc chuẩn hóa + trọng số**, nhưng chuyển toàn bộ sang **số học số nguyên 32-bit (`int32_t`) nhân hệ số `1000`** để loại bỏ hoàn toàn số thực `float`, tuân thủ nghiêm ngặt chuẩn **MISRA-C**.
  2. **Thay bộ giải MILP bằng thuật toán duyệt trực tiếp $\mathcal{O}(N)$** tại thời điểm từng xe qua cổng: với quy mô bãi $N = 6$ ô (hoặc mở rộng vài chục ô), phép duyệt toàn bộ tập ô hợp lệ để tìm `argmin` vẫn cho **nghiệm tối ưu chính xác 100% cho xe đó** chỉ với vài chục phép tính số nguyên (thời gian thực thi `< 0,1 ms` trên ESP32 240 MHz, thấp hơn nhiều chỉ tiêu `10 ms`).
  3. **Kế thừa cơ chế giữ chỗ có thời hạn (`SLOT_RESERVED`)**, quy đổi thời hạn hết hiệu lực từ **1 giờ** (quy mô đô thị) xuống **60 giây** (quy mô xe đi từ cổng tới ô xa nhất trên sàn mô hình).
  4. **Sử dụng trực tiếp phương án đối chứng G** của bài báo làm đường cơ sở (baseline) để đo mức cải thiện phần trăm quãng đường lái, đi bộ và thời gian chờ trong chương trình mô phỏng `./sim`.

---

#### 2. Bài báo về đánh giá thực nghiệm lớp cảm biến: Mohandes et al. (IET ITS, 2019) `[2]`
- **Thông tin xuất bản & DOI:** Mohamed Mohandes, Mohamed Deriche, Muhammad T. Abuelma'atti và Noman Tasadduq, *"Preference-based smart parking system in a university campus"*, đăng trên tạp chí *IET Intelligent Transport Systems*, Tập 13, Số 2, trang 376–384, năm 2019 — **Liên kết DOI:** https://doi.org/10.1049/iet-its.2018.5207.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Thiết kế hệ thống đỗ xe thông minh xét tới sở thích vị trí của người dùng trong khuôn viên trường đại học.
  - Điểm đóng góp thực nghiệm quan trọng nhất của bài báo là **xây dựng và đo kiểm song song hai nhánh phần cứng phát hiện chỗ đỗ**:
    - *Nhánh 1 (Cảm biến vật lý từng ô):* Sử dụng nền tảng vi điều khiển **Arduino (ATmega328)** nối với các cảm biến siêu âm **HC-SR04**; mỗi ô đỗ được gán cứng một mã định danh (Slot ID) riêng biệt.
    - *Nhánh 2 (Thị giác máy tính):* Sử dụng **Camera** quan sát bãi xe kết hợp thuật toán xử lý ảnh để phân loại vùng ô trống/có xe.
- **Thông số & Kết quả định lượng đạt được trong bài báo:**
  - Cấu hình cảm biến siêu âm HC-SR04 đạt dải đo **2 – 450 cm** với độ chính xác khoảng cách **3 mm** trên nền vi điều khiển 8-bit ATmega328.
  - Kết quả bài báo công bố: nhánh **siêu âm nhận đúng 100%**, nhánh **camera nhận đúng 98%**.
- **Ưu điểm:**
  - Cung cấp bằng chứng thực nghiệm trực tiếp để so sánh hai trường phái công nghệ (cảm biến điểm trên MCU vs. xử lý ảnh camera) trong cùng một bài toán bãi đỗ.
  - Khẳng định kiến trúc gán mã định danh cứng cho từng ô ngay từ tầng nút vi điều khiển giúp phần mềm điều phối phía trên đơn giản và chính xác.
- **Nhược điểm / Hạn chế khi áp dụng vào mô hình thu nhỏ:**
  - Module siêu âm **HC-SR04** có chiều rộng mạch in khoảng **45 mm** và góc mở búp sóng âm khá rộng (~15°–30°). Khi thu nhỏ bãi đỗ xuống tỉ lệ **1:64** (xe Hot Wheels, bề rộng mỗi ô đỗ chỉ **38 – 42 mm**), bản thân cảm biến HC-SR04 đã rộng hơn cả một ô đỗ và chùm sóng siêu âm sẽ phủ trùm sang hai ô liền kề, gây **nhiễu chéo (crosstalk)** nghiêm trọng.
  - Việc dùng vi điều khiển ATmega328 (tương tự Arduino Uno/Nano) chỉ có **1 bộ UART phần cứng duy nhất** gắn liền với chip nạp USB, gây xung đột nếu muốn ghép nhiều nút lên mạng truyền thông nối tiếp RS-485.
  - Mỗi ô chỉ có 1 cảm biến nên chỉ trả về 1 bit nhị phân (có/không), không thể phát hiện trường hợp xe đỗ lệch vạch.
- **Áp dụng & Cải tiến trong đồ án ParkPilot:**
  1. Dựa vào kết quả 100% so với 98% của bài báo và việc camera cần máy tính xử lý ảnh để **chốt hướng dùng cảm biến vật lý từng ô, loại bỏ hướng camera xử lý ảnh** (dù kho mã mở tham chiếu thứ hai có module camera).
  2. Khắc phục giới hạn kích thước & nhiễu chéo của HC-SR04 ở tỉ lệ 1:64 bằng cách chuyển sang **module cảm biến hồng ngoại phản xạ chỉnh khoảng cách MH-IR01 (LM393)** có bề rộng chỉ **14 mm** (< 42 mm của ô), cho phép lắp vừa **2 cảm biến/ô** (cách nhau 24 mm) để phát hiện cả xe đỗ lệch.
  3. Khắc phục giới hạn 1 UART của ATmega328 bằng cách nâng cấp nút khu vực lên **STM32F103C8T6 Blue Pill** (có 3 bộ USART độc lập).

---

#### 3. Bài báo về xây dựng hàm chi phí đa thuộc tính: Bo Li et al. (PLOS ONE, 2017) `[3]`
- **Thông tin xuất bản & DOI:** Bo Li, Yijian Pei, Hao Wu và Dijiang Huang, *"MADM-based smart parking guidance algorithm"*, đăng trên tạp chí *PLOS ONE*, Tập 12, Số 12, mã bài `e0188283`, tháng 12/2017 — **Liên kết DOI:** https://doi.org/10.1371/journal.pone.0188283.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Chỉ ra nhược điểm của các thuật toán dẫn đường đỗ xe đơn tiêu chí truyền thống (chỉ chọn điểm đỗ gần nhất hoặc nhiều chỗ trống nhất): thường đẩy toàn bộ luồng xe dồn về một khu vực "tốt nhất trên lý thuyết", gây tắc nghẽn cục bộ trong khi các khu lân cận bị bỏ trống.
  - Áp dụng lý thuyết **Ra quyết định đa thuộc tính (MADM — Multiple Attributes Decision Making)** để đánh giá đồng thời **3 yếu tố có đơn vị đo khác nhau**:
    1. *Thời lượng đi bộ* từ vị trí đỗ tới đích của người lái.
    2. *Mức phí đỗ xe*.
    3. *Số lượng ô đỗ còn trống* tại điểm đỗ (đại diện cho mức độ thông thoáng / xác suất không bị nghẽn).
  - Thực hiện chuẩn hóa ma trận thuộc tính về miền giá trị đồng nhất $[0, 1]$, sau đó nhân với vector trọng số ưu tiên $w = (w_1, w_2, w_3)$ thỏa mãn $\sum w_k = 1$ để xếp hạng và chọn phương án có tổng chi phí quy đổi tốt nhất.
- **Thông số & Kết quả định lượng đạt được trong bài báo:**
  - Mô phỏng trên vùng 1 × 1 km ở Houston: khi đông xe, **tỉ lệ đỗ thất bại giảm từ 25,95% xuống 11,46%**.
- **Ưu điểm:**
  - Khung toán học MADM rất linh hoạt, dễ mở rộng thêm hoặc bớt thuộc tính theo đặc thù công trình mà không làm thay đổi cấu trúc bộ giải (chỉ cần chuẩn hóa về $[0, 1]$ và giữ tổng trọng số cố định).
  - Đưa yếu tố **tải / độ trống của khu vực** vào trực tiếp hàm quyết định để tự động phân tán luồng xe khi một khu bắt đầu đông.
- **Nhược điểm / Hạn chế:**
  - Bài báo giải bài toán chọn bãi/khu đỗ (zone-level) có mức giá vé khác nhau; trong khi ở bên trong cùng một bãi đỗ tầng hầm, giá vé mọi ô thường như nhau nhưng các ô lại khác biệt mạnh về *quãng đường lái từ cổng vào*, *độ khó lùi chuồng (sát cột bê tông / góc tường)* và *số xe đang cùng di chuyển vào một nhánh lối đi*.
- **Áp dụng & Cải tiến trong đồ án ParkPilot:**
  - Dùng phương pháp luận MADM của Bo Li et al. để mở rộng hàm 2 thành phần của Geng & Cassandras thành **hàm chi phí MADM 4 thành phần cấp từng ô đỗ nội bộ**:
    1. Quãng đường lái xe chuẩn hóa: $d_{\text{lái}}(j) / D_{\text{lái}}$ (trọng số $w_1$).
    2. Quãng đường đi bộ tới cửa ra chuẩn hóa: $d_{\text{bộ}}(j) / D_{\text{bộ}}$ (trọng số $w_2$).
    3. Hệ số độ khó hình học khi vào ô (ô sát cột / cuối góc): $k_{\text{khó}}(j) \in \{0, 1\}$ (trọng số $w_3$).
    4. Tải tức thời của nhánh hành lang (số xe đã được cấp vào nhánh nhưng chưa đỗ xong): $L(\text{nhánh}(j)) / L_{\max}$ (trọng số $w_4$).

---

#### 4. Bài báo về chọn đích danh từng ô đỗ bằng MADM kết hợp AHP, Entropy và TOPSIS: Zhaobo Qin et al. (MDPI Electronics, 05/2024) `[16]`
- **Thông tin xuất bản & DOI:** Zhaobo Qin, Mulin Han và cộng sự, *"Optimal Parking Space Selection and Vehicle Driving Decision for Autonomous Parking System Based on Multi-Attribute Decision"*, đăng trên tạp chí *MDPI Electronics*, Tập 13, Số 9, mã bài `1760`, tháng 5/2024 — **Liên kết DOI:** https://doi.org/10.3390/electronics13091760.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Chỉ ra rằng phần lớn các hệ thống đỗ xe hiện nay bỏ qua tầng ra quyết định bậc cao mà chỉ tìm *"bất kỳ một ô nào đang trống"*, dẫn đến việc gán xe vào ô hẹp khó lùi hoặc quá xa lối đi bộ.
  - Xây dựng mô hình **MADM cấp từng ô đỗ** với **2 thuộc tính**: *(1) quãng đường đi bộ tới lối ra* và *(2) loại ô* (vuông góc, song song, xiên). Các ô được xếp hạng bằng **TOPSIS**, quãng lái tính bằng **Dijkstra**.
  - Xác định trọng số bằng **phương pháp kết hợp Chủ quan – Khách quan (Subjective–Objective Combination Weighting)**: kết hợp vector trọng số chủ quan từ phân tích thứ bậc **AHP (Analytic Hierarchy Process)** với vector trọng số khách quan từ **phương pháp Entropy (Entropy Weight Method)** để giảm phụ thuộc vào đánh giá chủ quan.
- **Thông số & Kết quả định lượng đạt được trong bài báo:**
  - Bài báo trình bày ma trận 2 thuộc tính và ví dụ xếp hạng ô trên bản đồ bãi. Nhóm chỉ dùng phần chọn ô, không dùng phần quyết định lái của xe tự hành.
- **Ưu điểm:**
  - Là nghiên cứu rất mới (`05/2024`) nâng cấp bài toán MADM từ chọn *"phân khu"* (như Bo Li 2017 `[3]`) xuống chọn **đích danh từng ô đỗ cụ thể** và đưa **loại ô** (gắn với độ khó khi vào ô) vào bảng điểm.
- **Nhược điểm / Hạn chế khi đưa xuống hệ thống nhúng:**
  - Việc tính giá trị riêng ma trận AHP, hàm logarit $\ln(p_{ij})$ của Entropy trực tuyến bằng số thực dấu phẩy động (`float`/`double`) kết hợp mạng học máy dự đoán quỹ đạo xe tự hành tiêu tốn tài nguyên tính toán lớn, vi phạm quy tắc số học tĩnh của **MISRA-C** và chỉ nhắm tới xe tự hành (AV).
- **Áp dụng & Cải tiến trong đồ án ParkPilot (`FR04`, `NFR01`, `NFR05`):**
  - Là ví dụ đã công bố cho việc chấm điểm tới từng ô bằng **quãng đi bộ** và **độ khó theo loại ô** (ParkPilot dùng `d_walk` và `hard[j]`). Hai thành phần **quãng lái (`d_drive`)** và **tải nhánh (`branch_load`)** là phần nhóm bổ sung, tham khảo Bo Li `[3]` và Abdeen `[27]`.
  - Thay vì tính lại AHP/Entropy bằng `float` lúc chạy thực, ParkPilot thực hiện **tối ưu hóa trọng số ngoại tuyến bằng vét cạn `1.771` tổ hợp (`./sim --sweep`)** để chốt bộ trọng số nguyên `350/350/150/150`, giúp ESP32 chấm điểm chọn ô trong `< 0,1 ms` cho mọi phương tiện do người lái thông thường.

---

#### 5. Bài báo về kiến trúc vi điều khiển ESP32 tự hành cục bộ kết hợp lớp đồng bộ MQTT tùy chọn: Fabrizio Messina et al. (MDPI Applied Sciences, 09/2025) `[17]`
- **Thông tin xuất bản & DOI:** Fabrizio Messina, Miriana Russo, Corrado Santoro, Federico Fausto Santoro và Alessio Tudisco, *"Evaluation of a Lightweight IoT Protocol for Intelligent Parking Management in Urban Environments"*, đăng trên tạp chí *MDPI Applied Sciences*, Tập 15, Số 17, mã bài `9621`, tháng 9/2025 — **Liên kết DOI:** https://doi.org/10.3390/app15179621.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Giải quyết điểm yếu chí tử của nhiều hệ thống bãi đỗ IoT phụ thuộc đám mây: khi mất kết nối Internet hoặc sập máy chủ trung tâm, toàn bộ hoạt động phát hiện và cấp phát chỗ đỗ bị tê liệt.
  - Thiết kế giao thức phân tán gọn nhẹ (`ChirpPark`) và xây dựng **bàn thử phần cứng thực tế dựa trên các vi điều khiển `ESP32`** với triết lý kiến trúc tách bạch 2 lớp:
    1. **Lớp điều phối tự hành cục bộ (Autonomous Local Operation):** Toàn bộ việc phát hiện trạng thái ô đỗ và phân bổ chỗ đỗ thời gian thực vận hành hoàn toàn tự chủ tại hiện trường mà **không cần kết nối Internet liên tục**.
    2. **Lớp đồng bộ giám sát tùy chọn dựa trên MQTT (Optional MQTT Synchronization Layer):** Chỉ đảm nhận trao đổi bản tin telemetry, thống kê phân tích và giám sát trạng thái hệ thống giữa gateway và máy chủ khi có mạng.
- **Thông số & Kết quả định lượng đạt được trong bài báo:**
  - Thử trên **25 thiết bị ESP32**: nhận khoảng **98% gói tin**, **95% lượt có trễ không quá 2,3 giây**; mô phỏng tới 312 thiết bị; hệ **khôi phục trong 5 phút** sau khi sập cổng.
- **Ưu điểm:**
  - Là công trình mới (`09/2025`) có số đo trên phần cứng ESP32 thật cho kiến trúc **ESP32 Local-First Autonomy + Optional Non-blocking MQTT Telemetry**, giảm phụ thuộc vào điểm đơn (Single-Point-of-Failure) từ hạ tầng Wi-Fi/Internet.
- **Nhược điểm / Hạn chế khi áp dụng vào bãi đỗ tầng hầm kín:**
  - Tầng truyền thông nội bộ giữa các nút trong bài báo dùng sóng vô tuyến tầm xa **LoRa** (phù hợp bãi đỗ đường phố đô thị ngoài trời), nhưng trong tầng hầm bê tông cốt thép nhiều vách ngăn sẽ chịu suy hao đa đường, nhiễu phản xạ và bị giới hạn chu kỳ phát sóng (duty-cycle `1%`), không đáp ứng được vòng quét mili-giây liên tục.
- **Áp dụng & Cải tiến trong đồ án ParkPilot (`FR08`, `FR10`, `NFR06`):**
  - Kế thừa nguyên vẹn triết lý kiến trúc `2025` của Messina et al.: bộ trung tâm **Vietduino ESP32 điều phối cổng, chọn ô, giữ chỗ, lái OLED và đèn ô tự chủ 100% tại chỗ khi mất Wi-Fi/MQTT**, còn mô-đun `telemetry.cpp` (MQTT JSON `< 256 B`, *report-on-change*, *Last Will*) chạy hoàn toàn không chặn (`socket timeout`, thử nối lại mỗi `5 s`).
  - Thay thế kênh vô tuyến LoRa ngoài trời bằng **đường bus nối tiếp có dây đa điểm (`115.200 bps`, Open-Drain `3,3 V` trên mô hình `1:64` / vi sai ở Bước 8)** để đạt thời gian vòng quét tất định chỉ **`~4 ms`** cho cả 2 nút STM32.

---

#### 6. Bài báo tổng quan về bãi đỗ thông minh: Lin, Rivano & Le Mouël (IEEE Trans. ITS, 12/2017) `[18]`
- **Thông tin xuất bản & DOI:** Trista Shuenying Lin, Hervé Rivano và Frédéric Le Mouël, *"A Survey of Smart Parking Solutions"*, đăng trên tạp chí *IEEE Transactions on Intelligent Transportation Systems* (Q1), Tập 18, Số 12, trang 3229–3253, tháng 12/2017 — **Liên kết DOI:** https://doi.org/10.1109/TITS.2017.2685143.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Thực hiện khảo sát học thuật toàn diện trên **25 trang** tạp chí IEEE T-ITS, xây dựng khung phân loại chuẩn cho toàn bộ hệ thống đỗ xe thông minh theo **3 trụ cột vĩ mô**: *(1) Thu thập thông tin (Information Collection — công nghệ đầu đo)*, *(2) Triển khai hệ thống (System Deployment — mạng truyền thông có dây/không dây & xử lý biên/đám mây)*, và *(3) Phân phối dịch vụ (Service Dissemination — biển dẫn đường, giữ chỗ, điều phối)*.
- **Nội dung dùng được và phần lấy từ nguồn khác:**
  - Bài báo cho **khung phân loại 3 trụ cột**, không có số đo riêng về cảm biến. So sánh dưới đây lấy từ bài tổng quan của Fahim và cộng sự 2021 `[25]` và thống kê của Barriga và cộng sự 2019 `[24]`:
    - **Hồng ngoại:** rẻ; loại chủ động hợp trong nhà.
    - **Siêu âm:** gắn trần, hợp trong nhà; chiếm khoảng 35% các công trình được thống kê `[24]`.
    - **Từ trường:** hay dùng ngoài đường phố, thường ghép với cảm biến khác ở sản phẩm thật (Bosch `[40]`, Nedap `[43]`).
    - **Camera:** đắt và bị che khuất; chiếm khoảng 26% các công trình được thống kê `[24]`.
- **Ưu điểm:** Khung phân loại rõ, bao quát từ cảm biến, mạng truyền tới dịch vụ.
- **Nhược điểm:** Là công trình khảo sát phân loại hệ thống nên không đi kèm firmware nhúng hay mạch nguyên mẫu cụ thể.
- **Áp dụng vào đồ án ParkPilot (`FR01`, `FR02`, `NFR02`, `NFR07`):**
  - Dùng làm khung cho phần khảo sát. Việc chọn **hồng ngoại phản xạ (`MH-IR01`)** dựa thêm vào Fahim `[25]` (hợp trong nhà) và vào kích thước ô mô hình 42 mm; ràng buộc tránh nắng trực tiếp ghi ở `NFR07`. Hai mắt IR mỗi ô để bắt đỗ lệch là thiết kế của nhóm.

---

#### 7. Bài báo thực nghiệm đặc tính đo lường và sai số cảm biến Laser ToF `VL53L0X`: Nikola M. Laković et al. (IEEE INFOTEH, 03/2019) `[19]`
- **Thông tin xuất bản & DOI:** Nikola M. Laković và cộng sự, *"Application of low-cost VL53L0X ToF sensor for robot environment detection"*, Kỷ yếu Hội nghị quốc tế IEEE *2019 18th International Symposium INFOTEH-JAHORINA (INFOTEH)*, trang 1–4, tháng 3/2019 — **Liên kết DOI:** https://doi.org/10.1109/INFOTEH.2019.8717779.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Thử cảm biến khoảng cách **`VL53L0X`** (laser `940 nm`, giao tiếp `I2C`) trên nhiều vật liệu, màu và điều kiện sáng để dùng cho robot.
- **Thông số & Kết quả định lượng đạt được trong bài báo:**
  - Đo được tới khoảng **2 m**. Nhóm không trích phần trăm sai số từ bài này.
  - Số liệu nhiễu lấy từ **tài liệu ST DS11555 `[38]`**: góc nhìn `25°`, độ lệch chuẩn khi đo trong nhà **3–4%** với bề mặt trắng và **6–7%** với bề mặt xám.
- **Ưu điểm:** Cảm biến nhỏ, rẻ, xuất thẳng khoảng cách theo `mm` qua `I2C`.
- **Nhược điểm / Thách thức kỹ thuật khi dùng:** Nếu phần mềm vi điều khiển dùng giá trị thô `raw_mm` để so sánh trực tiếp với một ngưỡng cứng duy nhất, độ lệch điểm 0 và nhiễu đo sẽ làm đèn báo chuyển trạng thái sai điểm dừng và **nhấp nháy loạn (chattering)** khi xe dừng sát ranh giới hai vùng màu.
- **Áp dụng & Cải tiến trực tiếp trong Firmware ParkPilot (`FR07` — `esp32_master/guide.cpp` ngày `27/12`):**
  - Là cơ sở cho **3 bước xử lý tín hiệu `VL53L0X (0x29)`** mà nhóm đã cài đặt và kiểm chứng thành công ngày `27/12`:
    1. **Trừ bù độ lệch mặt gần thực nghiệm:** `d = raw_mm - OFFSET_MM` với **`OFFSET_MM = 12 mm`**, đưa mốc đo sát cản xe về đúng khoảng cách cơ khí thực trên mô hình (chốt 3 vùng đèn giao thông `D14/D13/D33`: **Đỏ `≤ 22 mm`**, **Vàng `22..42 mm`**, **Xanh `> 42 mm`**).
    2. **Vùng trễ không gian (Spatial Hysteresis):** Đặt **`HYST_MM = 4 mm`** quanh mỗi ngưỡng chuyển màu (`t ± 4 mm`, bằng khoảng 6–7% của `65 mm`, là mức nhiễu lớn nhất ST nêu cho đo trong nhà).
    3. **Lọc bền vững theo thời gian (Temporal Persistence):** Yêu cầu **`STABLE_COUNT_NEED = 3` mẫu `30 ms` liên tiếp (`~90 ms`)** cùng xác nhận vùng mới rồi mới đổi màu đèn — khi thử trên bàn 27/12 đèn không còn nháy ở biên.

---

#### 8. Bài báo về kiến trúc bãi đỗ phân tán dùng bus truyền thông nối tiếp có dây đa điểm: Hua-Yu Zhou & Zhi-Hua Li (IEEE CyberC, 10/2016) `[20]`
- **Thông tin xuất bản & DOI:** Hua-Yu Zhou và Zhi-Hua Li, *"An Intelligent Parking Management System Based on RS485 and RFID"*, Kỷ yếu Hội nghị quốc tế IEEE *2016 International Conference on Cyber-Enabled Distributed Computing and Knowledge Discovery (CyberC)*, trang 355–359, tháng 10/2016 — **Liên kết DOI:** https://doi.org/10.1109/CyberC.2016.74.
- **Bài báo giải quyết bài toán gì & Phương pháp thực hiện:**
  - Theo tên và thông tin thư mục: hệ quản lý bãi đỗ dùng **bus RS-485** và thẻ **RFID**. **Nhóm chưa đọc được toàn văn**, nên không trích số liệu hay kết luận của bài.
- **Thông số & Kết quả đạt được trong bài báo:**
  - Chưa đọc được toàn văn nên không ghi.
- **Ưu điểm:** Là ví dụ đã công bố về bãi đỗ nối bus RS-485.
- **Nhược điểm / Hạn chế:**
  - Cần thẻ RFID cho từng xe; các phần khác chưa đánh giá được.
- **Áp dụng & Cải tiến linh hoạt trên đồ án ParkPilot (`FR03`, `FR08`, `FR09`, `NFR01`, `NFR03`):**
  - Đi cùng hướng dùng bus nối tiếp có dây: mô hình **phân tán theo nút khu vực (`2 × STM32F103`) nối chung 1 trục bus nối tiếp về bộ trung tâm quản lý cổng (`Vietduino ESP32`)** nhưng bỏ yêu cầu gắn thẻ RFID cho từng xe (dùng trực tiếp cặp `IR cổng D23/D25 + 2 Servo SG90` tự động cấp ô tối ưu ngay khi xe tới cổng).
  - **Tối ưu hóa tầng vật lý thông minh theo quy mô (Scale-aware Physical Layer):** Giữ nguyên 100% **tầng liên kết dữ liệu chuẩn khung công nghiệp RS-485/MODBUS** (`0xAA 0x55`, địa chỉ nút, `CRC-16 0xA001`, hỏi–đáp tuần tự chủ–tớ, hồi tiếp 3 bit đèn, cô lập nút `15 s`), nhưng trên **mô hình `1:64` (`40 × 30 cm`, cáp `< 0,5 m`)** nhóm **loại bỏ các mô-đun chuyển đổi trung gian `TTL ↔ RS-485` (`MAX485`)** để chạy trực tiếp trên **bus dây đơn UART đa điểm cực máng hở (`Open-Drain Multi-Drop UART 3,3 V`)** — vừa tránh áp `5 V` từ `RO` làm hỏng ESP32, vừa loại bỏ điểm lỗi phần cứng và đạt tốc độ quét trọn 2 nút **`~4 ms` (`0` lỗi khung)**, đồng thời giữ sẵn chân `DE/RE` để gắn thẳng IC vi sai `SN65HVD72DR` khi kéo cáp hàng trăm mét ở Bước 8.

---

### 1.3.2. Bảng tổng hợp so sánh siêu chi tiết 8 bài báo khoa học quốc tế (`2013 – 2025`, kèm liên kết DOI & mã `FR/NFR`)

| Mã & Công trình (Năm, Nơi công bố, Liên kết DOI) | Bài toán giải quyết & Phương pháp / Kiến trúc thực hiện | Thông số kỹ thuật & Kết quả định lượng đạt được | Ưu điểm nổi bật | Nhược điểm / Hạn chế khi áp vào hệ nhúng 1:64 | Nội dung Kế thừa, Cải tiến cụ thể trên ParkPilot & Mã `FR/NFR` |
|---|---|---|---|---|---|
| **Bài 1 `[1]`**<br>**Geng & Cassandras (2013)**<br>*IEEE Trans. ITS* (Q1), 14(3):1129–1139<br>https://doi.org/10.1109/TITS.2013.2252428 | Chống tranh chấp chỗ trống bằng mô hình hàng đợi sự kiện rời rạc; tối ưu hàm $J=(1-\lambda)M/M_{\max}+\lambda D/D_{\max}$ qua quy hoạch nguyên hỗn hợp (**MILP**) + **giữ chỗ có hạn** | Giảm thời gian đỗ TB từ **`70,85` xuống `35,34` phút (`-50,1%`)** so với chỉ dẫn thông thường (**Đối chứng G**) ở tải cao; xin chỗ `< 10 phút`, hạn giữ chỗ **`1 giờ`** | Chuẩn hóa `[0, 1]` chặt chẽ; triệt tiêu tranh chấp nhờ khóa giữ chỗ; định nghĩa tường minh baseline **G** | Bộ giải MILP dùng số thực `float`/ma trận nặng RAM & CPU máy chủ, trái chuẩn **MISRA-C**; thiếu yếu tố góc hẹp & tải nhánh nội bộ | Kế thừa **chuẩn hóa, giữ chỗ** (co về **`60 s`** — `FR05`) & **mốc G**; thay MILP bằng duyệt $\mathcal{O}(N)$ **số nguyên `int32_t ×1000`** chuẩn MISRA-C `< 0,1 ms` (`FR04, NFR01, NFR05`) |
| **Bài 2 `[2]`**<br>**Mohandes et al. (2019)**<br>*IET Intell. Transp. Syst.*<br>https://doi.org/10.1049/iet-its.2018.5207 | Thiết kế bãi đỗ đại học xét sở thích vị trí; **đo kiểm thực nghiệm song song** nhánh MCU **`ATmega328 + HC-SR04`** gán ID từng ô đối sánh với nhánh **Camera** xử lý ảnh | `HC-SR04` đo **`2 – 450 cm`**, độ chính xác **`±3 mm`**; nhận đúng **100% với siêu âm**, **98% với camera** | Có bằng chứng phần cứng thực tế đối chứng trực tiếp MCU vs. Camera; kiến trúc gán Slot ID cứng tại nút rất rõ ràng | `HC-SR04` rộng **`45 mm > ô 1:64` (`38–42 mm`)** gây nhiễu chéo; `ATmega328` chỉ có **1 UART** trùng USB; 1 cảm biến/ô không bắt được đỗ lệch | Chốt hướng **cảm biến điểm từng ô** thay Camera (`FR01`); đổi sang **`2 × IR MH-IR01` (`14 mm`, nuôi `3,3 V`)** bắt đỗ lệch (`FR02, NFR03`) + nâng nút lên **`STM32F103` (`3 USART` — `NFR04`)** |
| **Bài 3 `[3]`**<br>**Bo Li et al. (2017)**<br>*PLOS ONE*, 12(12): `e0188283`<br>https://doi.org/10.1371/journal.pone.0188283 | Khắc phục hiện tượng dồn ứ của thuật toán 1 tiêu chí bằng **Ra quyết định đa thuộc tính (MADM)** chuẩn hóa `[0, 1]` 3 yếu tố: thời gian đi bộ, phí đỗ, số chỗ trống | Mô phỏng vùng 1 × 1 km ở Houston: khi đông xe, **tỉ lệ đỗ thất bại giảm từ 25,95% xuống 11,46%** | Cấu trúc cộng trọng số $\sum w_k = 1$ tính toán cực nhẹ, dễ mở rộng thêm tiêu chí và tự động phân tán tải khi một khu đông | Mới giải ở cấp chọn **bãi/phân khu** có giá vé khác nhau, chưa đi sâu vào quãng lái nội bộ và hình học từng ô đỗ trong cùng 1 hầm | Mở rộng thành **hàm chi phí MADM 4 thành phần cấp từng ô nội bộ**: quãng lái, quãng đi bộ, độ khó sát cột và tải tức thời của nhánh (`FR04`) |
| **Bài 4 `[16]`** *(Mới)*<br>**Zhaobo Qin et al. (05/2024)**<br>*MDPI Electronics*, 13(9): `1760`<br>https://doi.org/10.3390/electronics13091760 | Chọn **đích danh từng ô đỗ tối ưu** trên bản đồ bãi bằng **MADM kết hợp trọng số chủ quan AHP + khách quan Entropy** xét 2 thuộc tính là quãng đi bộ và loại ô, xếp hạng bằng TOPSIS | Ma trận 2 thuộc tính, quãng lái tính bằng Dijkstra; nhóm không trích số cải thiện | Nghiên cứu mới (`2024`) đưa bài toán MADM xuống **từng ô đơn lẻ** và xếp hạng **độ khó theo loại ô** | Tính ma trận riêng AHP, logarit Entropy bằng `float` + học máy quỹ đạo quá nặng cho MCU giá rẻ và chỉ xét xe tự hành | Ví dụ đã công bố cho **số hạng độ khó ô `hard[j]` + đi bộ `d_walk`** trong `alloc_cost`; thay tính AHP/Entropy runtime bằng **quét ngoại tuyến `1.771` bộ trọng số** chốt `350/350/150/150` (`FR04, NFR05`) |
| **Bài 5 `[17]`** *(Mới)*<br>**Messina et al. (09/2025)**<br>*MDPI Applied Sciences*, 15(17): `9621`<br>https://doi.org/10.3390/app15179621 | Thiết kế giao thức nhẹ & **bàn thử phần cứng `ESP32`** (`ChirpPark`) vận hành **tự chủ cục bộ không cần Internet**, tách riêng **lớp đồng bộ `MQTT` tùy chọn** ở tầng cổng | **25 thiết bị ESP32 thật**: nhận khoảng **98% gói**, 95% lượt trễ không quá **2,3 s**; mô phỏng 312 thiết bị; khôi phục trong **5 phút** sau khi sập cổng | Kiến trúc `2025` *Local-First Autonomy + Optional MQTT* giảm phụ thuộc điểm đơn (SPOF) từ đám mây/Wi-Fi | Liên kết giữa các nút dùng sóng **LoRa** ngoài trời (dưới hầm bê tông bị suy hao đa đường & giới hạn duty-cycle `1%`, trễ cao) | Ví dụ đã công bố cho kiến trúc **ESP32 tự chủ ngoại tuyến 100% + `telemetry.cpp` MQTT không chặn (*Last Will*)** (`FR10, NFR06`); thay LoRa bằng **bus dây nối tiếp `115.200 bps`** quét `~4 ms` (`FR08`) |
| **Bài 6 `[18]`** *(Mới)*<br>**Lin, Rivano & Le Mouël (2017)**<br>*IEEE Trans. ITS* (Q1), 18(12):3229–3253<br>https://doi.org/10.1109/TITS.2017.2685143 | Tổng quan chuẩn IEEE Q1 (**25 trang**) phân loại PGS theo 3 trụ cột (*Thu thập – Triển khai – Dịch vụ*)  | Bài tổng quan, không có số đo riêng; so sánh cảm biến xem `[24]`, `[25]` ở mục 1.3.3 | Khung phân loại rõ, bao quát từ cảm biến tới dịch vụ | Bài tổng quan hệ thống nên không cung cấp sẵn mạch phần cứng hay mã nguồn máy trạng thái lọc nhiễu trên MCU | Dùng làm khung khảo sát; việc chọn **IR phản xạ** dựa thêm vào `[25]` (`FR01, NFR07`) |
| **Bài 7 `[19]`** *(Mới)*<br>**Laković et al. (03/2019)**<br>*IEEE INFOTEH-JAHORINA*, pp. 1–4<br>https://doi.org/10.1109/INFOTEH.2019.8717779 | Thử trên nhiều vật liệu, màu và điều kiện sáng với cảm biến laser ToF **`VL53L0X`** (`940 nm` VCSEL, giao tiếp `I2C`) | Đo tới khoảng **2 m**. Theo tài liệu ST `[38]`: góc nhìn **`25°`**, độ lệch chuẩn trong nhà **3–4%** (trắng), **6–7%** (xám) | Cảm biến nhỏ, rẻ, xuất thẳng khoảng cách theo `mm` | Nhiễu đo và độ lệch điểm 0 làm lệch mốc dừng và gây **nháy đèn loạn ở biên ngưỡng** nếu so sánh cứng | Cơ sở trực tiếp cho thuật toán `guide.cpp` (`27/12`): chọn **`VL53L0X (0x29)`**, **trừ bù mặt gần `OFFSET_MM = 12 mm` + vùng trễ `HYST_MM = 4 mm` + lọc bền vững `3 mẫu (~90 ms)`** (`FR07`) |
| **Bài 8 `[20]`** *(Mới)*<br>**Zhou & Li (10/2016)**<br>*IEEE CyberC*, 2016<br>https://doi.org/10.1109/CyberC.2016.74 | Hệ quản lý bãi đỗ dựa trên **bus RS-485** và thẻ **RFID** | **Chưa đọc được toàn văn** nên không trích số liệu | Ví dụ đã công bố về bãi đỗ nối bus RS-485 | Cần thẻ RFID cho từng xe; phần khác chưa đánh giá được | Cùng hướng **bus nối tiếp đa điểm chủ–tớ**: ParkPilot dùng khung **`0xAA 0x55` + `CRC-16/MODBUS` + cô lập nút `15 s`**, tối giản lớp vật lý mô hình `1:64` sang **UART Open-Drain `3,3 V` (`~4 ms`)** không cần `MAX485` & RFID (`FR03, FR08, FR09`) |

### 1.3.3. Khảo sát mở rộng 17 công trình (`2004 – 2026`, mã `[21]`–`[37]`)

Nhóm đọc thêm 17 công trình để đối chiếu nhu cầu, cảm biến, thuật toán và truyền thông. Bài nào mới đọc phần tóm tắt hoặc chỉ là bản thảo đều ghi rõ.

| Nhóm | Công trình và liên kết | Nội dung và kết quả | Ý nghĩa với ParkPilot |
|---|---|---|---|
| Nhu cầu và cảm biến | **Shoup (2006)** `[21]`<br>https://doi.org/10.1016/j.tranpol.2006.05.005 | Tổng hợp các khảo sát đường phố: trung bình 30% xe trên đường đang đi tìm chỗ đỗ (dao động 8–74%), thời gian tìm trung bình 8,1 phút (3,5–14 phút). | Số liệu nền cho phần "Tại sao" ở Bảng 1.1. |
| Nhu cầu và cảm biến | **Weinberger và cộng sự (2020)** `[22]`<br>https://doi.org/10.1016/j.trc.2020.102781 | Dùng vết GPS: dưới 5–6% chuyến xe có đi vòng tìm chỗ và phần này chiếm dưới 1% quãng đường. | Bằng chứng ngược chiều với [21]. Vì vậy nhóm không dùng con số 30% để suy ra lợi ích của ParkPilot, chỉ so với đối chứng G. |
| Nhu cầu và cảm biến | **Idris và cộng sự (2009)** `[23]`<br>https://doi.org/10.3923/itj.2009.101.113 | Bài tổng quan về các loại hệ thống bãi đỗ thông minh và công nghệ phát hiện xe. | Đối chiếu cách phân loại công nghệ ở mục 1.2. |
| Nhu cầu và cảm biến | **Barriga và cộng sự (2019)** `[24]`<br>https://doi.org/10.3390/app9214569 | Thống kê các công trình đã công bố: siêu âm khoảng 35%, camera khoảng 26%, điện thoại 23%; Wi-Fi chiếm 31% về kết nối. | Cho thấy siêu âm phổ biến nhất ở bãi thật; nhóm chọn hồng ngoại vì ô mô hình chỉ rộng 42 mm, không phải vì siêu âm kém. |
| Nhu cầu và cảm biến | **Fahim và cộng sự (2021)** `[25]`<br>https://doi.org/10.1016/j.heliyon.2021.e07050 | So sánh cảm biến: hồng ngoại rẻ, loại chủ động hợp trong nhà; siêu âm gắn trần hợp trong nhà; camera đắt và bị che khuất. | Căn cứ chọn hồng ngoại phản xạ và loại camera (FR01, NFR07). |
| Nhu cầu và cảm biến | **Almeida và cộng sự (2015)** `[31]`<br>https://doi.org/10.1016/j.eswa.2015.02.009 | Bộ 695.899 ảnh ô đỗ. Nhận đúng trên 99% khi cùng góc camera, còn khoảng 89% khi đổi sang bãi khác. | Cho thấy hướng camera phải huấn luyện lại theo từng bãi; lý do nhóm không chọn. |
| Nhu cầu và cảm biến | **Amato và cộng sự (2017)** `[32]`<br>https://doi.org/10.1016/j.eswa.2016.10.055 | Mạng mAlexNet chạy trên Raspberry Pi 2: đúng 98,07% trên PKLot, khoảng 15 giây cho 50 ô. | Xử lý ảnh tại chỗ làm được nhưng cần máy tính nhúng, vượt tài nguyên STM32F103 và chỉ tiêu 3 giây (NFR01, NFR04). |
| Thuật toán chọn ô, đỗ lệch | **Abdeen và cộng sự (2021)** `[27]`<br>https://doi.org/10.3390/s21093148 | Hàm điểm có trọng số 5 yếu tố, chuẩn hoá min-max, mô phỏng hàng đợi M/M/c/c với 6 bãi, mỗi bãi 600 chỗ; mục tiêu là cân bằng tải. | Cùng cách làm với hàm chi phí: chuẩn hoá rồi cộng trọng số, có thành phần tải nhánh (FR04). |
| Thuật toán chọn ô, đỗ lệch | **Pham và cộng sự (2015)** `[28]`<br>https://doi.org/10.1109/ACCESS.2015.2477299 | Hàm chi phí gồm khoảng cách và số chỗ trống giữa nhiều bãi; bãi đầy thì chuyển xe sang bãi khác. | Tương tự ở mức bãi; ParkPilot đưa cùng ý tưởng xuống mức ô (FR04). |
| Thuật toán chọn ô, đỗ lệch | **Almawgani và cộng sự (2021)** `[33]`<br>https://doi.org/10.11591/eei.v10i4.2634 | Phát hiện xe đỗ sai bằng camera và MATLAB, đúng 48/50 lượt (96%). | Mốc so sánh cho chỉ tiêu phát hiện đỗ lệch trên 90% trong 50 lần thử (FR02). |
| Truyền thông và mô hình IoT | **Vera-Gómez và cộng sự (2016)** `[26]`<br>https://doi.org/10.3390/s16060931 | Cặp cảm biến quang ở lối vào và lối ra, truyền 6LoWPAN: nhận đủ 168/168 gói, sai số đếm dưới 1%. Chỉ đếm xe, không biết từng ô. | Căn cứ cho IR cổng vào/ra (FR03); lý do vẫn cần cảm biến tại từng ô (FR01). |
| Truyền thông và mô hình IoT | **Ji và cộng sự (2014)** `[29]`<br>https://doi.org/10.3390/s141222372 | Phần mềm trung gian trên đám mây cho dịch vụ đỗ xe, thử tải khoảng 833 yêu cầu/giây. | Tham khảo tầng vận hành; ParkPilot giữ phần quyết định tại ESP32 (NFR06). |
| Truyền thông và mô hình IoT | **Sarker và cộng sự (2020)** `[30]`<br>https://doi.org/10.3390/s20174669 | Bốn tầng: nút cảm biến AVR, cổng biên Raspberry Pi, cổng LoRa, đám mây; ước tính nút chạy hơn 20 tháng với pin 10.000 mAh. | Cùng kiểu chia tầng nút – trung tâm – giám sát; ParkPilot dùng dây nên bỏ bài toán pin. |
| Truyền thông và mô hình IoT | **Koopman và Chakravarty (2004)** `[34]`<br>https://doi.org/10.1109/DSN.2004.1311885 | Cách chọn đa thức CRC cho mạng nhúng theo độ dài khung và số bit lỗi cần bắt. | Căn cứ kiểm vét cạn lỗi 1–2 bit trên đúng độ dài khung 10 byte (3.240/3.240) thay vì chỉ tin vào tên đa thức (FR08). |
| Truyền thông và mô hình IoT | **Al Mamun và cộng sự (2024)** `[35]`<br>https://arxiv.org/abs/2412.10774 | Arduino UNO và Raspberry Pi, mỗi ô một cảm biến IR, gửi MQTT. Tác giả nêu IR giảm chính xác khi ánh sáng môi trường mạnh và hệ phụ thuộc mạng. | Cùng loại cảm biến nên cùng rủi ro: tránh nắng trực tiếp (NFR07), chạy được khi mất mạng (NFR06). Đây là bản thảo, chưa thấy ghi nơi xuất bản. |
| Truyền thông và mô hình IoT | **Phạm Thành Nam và cộng sự (2021)** `[36]`<br>https://doi.org/10.34238/tnu-jst.4518 | Mạng nhiều bãi đỗ có phần cứng, ứng dụng người dùng và dẫn đường; cập nhật giá và số chỗ trống theo thời gian thực. Nhóm mới đọc phần tóm tắt. | Công trình trong nước cùng chủ đề; dừng ở mức bãi và đặt chỗ, chưa thấy nêu chỉ định từng ô. |
| Truyền thông và mô hình IoT | **Saenong và cộng sự (2026)** `[37]`<br>https://doi.org/10.47065/tin.v6i12.9504 | ESP32, cảm biến siêu âm và servo cổng: đúng 94,16%, web cập nhật sau 2–3 giây. | Mô hình gần nhất về linh kiện; mốc tham khảo cho đáp ứng 3 giây (NFR01). |

---

## 1.4. Khảo sát và kiểm chứng thực nghiệm các kho mã nguồn mở (GitHub)

Nhóm khảo sát **16 kho mã nguồn mở trên GitHub**: 14 kho đối chiếu ở mục 1.4.3 và **2 kho phân tích sâu** gắn trực tiếp với nền tảng ESP32, truyền thông RS-485 và giám sát bãi đỗ IoT, đồng thời tải mã về biên dịch kiểm chứng thực tế để phát hiện chính xác các lỗ hổng kỹ thuật bên trong mã nguồn.

### 1.4.1. Phân tích chi tiết từng kho mã nguồn

#### 1. Kho mã nguồn 1: `adwar1209/iot-smart-parking-esp32` `[4]`
- **Liên kết & Quy mô:** `https://github.com/adwar1209/iot-smart-parking-esp32` — gồm **7 tệp**, tệp mã nguồn chính dài **380 dòng ngôn ngữ C**, phát triển trên framework chính hãng **ESP-IDF (FreeRTOS)** của Espressif, kèm tệp mô tả mạch mô phỏng **Wokwi**.
- **Nội dung kho mã làm gì:**
  - Dùng **1 vi điều khiển ESP32** nối dây hình sao trực tiếp tới **4 cảm biến siêu âm HC-SR04** để giám sát 4 ô đỗ xe.
  - Tự viết trình đo độ rộng xung phản hồi (`Echo`) dựa trên bộ đếm thời gian hệ thống µs thay vì dùng thư viện ngoài, chuyển đổi sang khoảng cách (cm) và so sánh ngưỡng cứng để phán định ô trống/có xe.
  - Khởi tạo kết nối Wi-Fi và chạy một tác vụ FreeRTOS định kỳ đẩy chuỗi trạng thái lên máy chủ MQTT công cộng **EMQX**.
- **Thông số kỹ thuật cụ thể đọc từ mã nguồn:**
  - Ngưỡng phát hiện có xe: khoảng cách đo được **< 50 cm**.
  - Giới hạn thời gian chờ xung siêu âm (Echo timeout): **30.000 µs (30 ms)** nhằm chống treo tác vụ khi mất xung phản xạ.
  - Cấu hình tác vụ FreeRTOS giám sát: kích thước ngăn xếp (stack size) **4.096 byte**, mức ưu tiên (priority) **5**, chu kỳ lặp và gửi MQTT cố định **2.000 ms (2 giây)**.
  - Giấy phép (License): **Không đính kèm tệp giấy phép** (theo luật bản quyền mặc định là *All Rights Reserved* — tác giả giữ toàn quyền, không được phép sao chép nguyên văn mã nguồn vào sản phẩm khác).
- **Ưu điểm:**
  - Minh họa rất rõ cấu trúc ứng dụng ESP-IDF + FreeRTOS + MQTT client gọn nhẹ trên ESP32.
  - Có tư duy phòng vệ phần mềm tốt ở tầng đọc phần cứng (cơ chế timeout 30 ms khi đọc cảm biến) và có cấu hình Wokwi để thử nghiệm luồng logic không cần mạch thật.
- **Nhược điểm & Khoảng trống kỹ thuật (đối chiếu từ mã nguồn và mục *Future Enhancements* của chính tác giả):**
  1. **Kiến trúc nối sao trực tiếp không mở rộng được:** Mỗi cảm biến chiếm 2 chân GPIO của ESP32 và đi dây dài về trung tâm; lên hàng chục ô sẽ hết chân GPIO và suy hao tín hiệu.
  2. **Không có bộ lọc nhiễu và không có độ trễ xác nhận trạng thái:** Chỉ cần 1 phép đo nhiễu tức thời vọt qua ngưỡng 50 cm (người đi bộ lướt qua) là trạng thái ô đổi ngay lập tức.
  3. **Truyền tin định kỳ gây lãng phí:** Cứ mỗi 2.000 ms lại bắn bản tin MQTT dù cả bãi không có xe nào ra vào (thiếu cơ chế *report-on-change*).
  4. **Thiếu hoàn toàn nghiệp vụ điều phối:** Không có cảm biến/thanh chắn cổng vào ra, không cảnh báo bãi đầy, không có hàm chi phí chọn ô và chưa được tác giả kiểm chứng trên phần cứng thực tế.
  5. **Rào cản bản quyền:** Không có giấy phép mã mở nên không thể tái sử dụng mã nguồn.
- **Áp dụng cho đồ án ParkPilot:**
  - **Không chép mã nguồn** (đảm bảo tuân thủ bản quyền); chỉ tham khảo kiến trúc phân tách luồng đọc cảm biến có timeout và kết nối MQTT trên ESP32.
  - Biến chính 4 thiếu sót mà tác giả kho này liệt kê thành **danh sách tính năng bắt buộc của ParkPilot**: (1) Lọc trung vị 3/5 mẫu + bộ đếm ổn định 2 s / 5 s, (2) Nguyên tắc **chỉ gửi bản tin MQTT / cập nhật I2C / gửi lệnh LED khi có thay đổi trạng thái**, (3) Quản lý cổng vào/ra + khóa thanh chắn khi hết chỗ, (4) Nạp và đo kiểm trực tiếp trên bo mạch thật.

---

#### 2. Kho mã nguồn 2: `aymanmali/smart-parking-guidance-system` `[5]`
- **Liên kết & Quy mô:** `https://github.com/aymanmali/smart-parking-guidance-system` — dự án toàn diện gồm **63 tệp**, phát hành theo **giấy phép mã mở MIT** (cho phép tự do sử dụng, sửa đổi và tích hợp hợp pháp khi giữ thông báo bản quyền).
- **Nội dung kho mã làm gì:**
  - Bao phủ trọn vẹn các tầng của một hệ thống PGS:
    - **Firmware vi điều khiển (C / ESP-IDF):** Nhận khung lệnh điều khiển qua bus RS-485 (`firmware/main/rs485_protocol.c`) và điều khiển bảng LED hiển thị (`display_driver.c`), kèm bộ kiểm thử đơn vị C chạy độc lập trên PC (`firmware/tests/test_protocol.c`).
    - **Máy chủ điều khiển trung tâm (Python):** Nhận kết quả phát hiện chỗ trống từ khối thị giác máy tính (camera), quản lý trạng thái các khu đỗ (`backend/state.py`), đóng gói khung lệnh nhị phân đẩy xuống bus RS-485 và cung cấp giao diện Web giám sát.
    - **Thiết kế phần cứng sản xuất (PCB & BOM):** Bản vẽ mạch in 2 lớp hoàn chỉnh kèm danh mục linh kiện bảo vệ công nghiệp.
- **Thông số kỹ thuật cụ thể & Kết quả tái hiện thực tế của nhóm:**
  - **Đặc tả giao thức truyền thông RS-485:** Bán song công (half-duplex), tốc độ **115.200 bps**, cấu hình **8N1**; khung nhị phân dài `7 + LEN` byte gồm: `SOF (0xAA, 0x55)` [2B] + `ADDR (1..247, 0xFF broadcast)` [1B] + `CMD` [1B] + `LEN (0..64)` [1B] + `PAYLOAD` [LEN B] + `CRC-16/MODBUS` [2B, little-endian, đa thức `0xA001`, khởi tạo `0xFFFF`]; cơ chế fallback an toàn khi mất gói quá **15 giây**.
  - **Thông số PCB & cây nguồn công nghiệp trong kho:** Bo mạch 2 lớp vật liệu **FR-4 dày 1,6 mm**, lớp đồng **1 oz**, kích thước **80 × 55 mm**; đầu vào công nghiệp **12 – 24 V DC** → IC hạ áp xung `MP1584EN` ra **5 V – 3 A** → LDO `AMS1117-3.3` ra **3,3 V – 1 A**; dùng IC thu phát RS-485 mức 3,3 V `SN65HVD72DR`, TVS chống tĩnh điện đường bus `SM712-02HTG`, TVS nguồn `SMBJ28A`, diode Schottky chống ngược cực `SS34`, trở kết cuối `120 Ω` chọn qua cầu nối (jumper), và 6 MOSFET `AO3400A` lái đèn 12/24 V.
  - **Kết quả biên dịch & chạy tái hiện trên máy tính của nhóm:**
    ```bash
    clang -Wall -Wextra -Werror -std=c99 \
      firmware/main/rs485_protocol.c \
      firmware/main/display_driver.c \
      firmware/tests/test_protocol.c -o test && ./test
    ```
    - Biên dịch **sạch tuyệt đối (0 warning, 0 error, `exit code = 0`)** ngay cả khi bật cờ nghiêm ngặt `-Wall -Wextra -Werror -std=c99`.
    - Vượt qua **3/3 ca kiểm thử đơn vị (`exit code = 0`)**: (1) Kiểm tra hàm CRC-16 MODBUS trên chuỗi vector chuẩn `"123456789"` ra đúng **`0x4B37`**; (2) Giải mã khung hợp lệ rồi cố tình đảo 1 byte xác nhận bộ giải mã bắt lỗi CRC chính xác; (3) Kiểm chứng hành vi dự phòng khi mất liên lạc.
- **Ưu điểm:**
  - Giấy phép **MIT** rõ ràng, hợp pháp để kế thừa đặc tả giao thức và cấu trúc kiểm thử.
  - Mã C viết rất sạch, không cảnh báo trình biên dịch, là nền móng lý tưởng để siết chặt lên chuẩn công nghiệp **MISRA-C**.
  - Có sẵn bộ thiết kế PCB & linh kiện bảo vệ thực tế để làm chuẩn đối chiếu kỹ thuật giữa "sản phẩm thương mại" và "mô hình học tập".
  - Sử dụng sẵn tính năng `UART_MODE_RS485_HALF_DUPLEX` của ESP-IDF giúp phần cứng UART tự động điều khiển chân hướng truyền `DE/RE` qua tín hiệu `RTS`.
- **Nhược điểm & 3 khoảng trống cốt lõi phát hiện khi đọc sâu mã nguồn:**
  1. **Thiếu chiều truyền từ Nút về Trung tâm (thiếu hàm `encode` trong C):** Tệp `rs485_protocol.h` của kho gốc chỉ có 2 hàm công khai là tính CRC-16 và giải mã khung (`decode`), **hoàn toàn không có hàm mã hóa đóng gói khung (`encode`)**. Lý do là trong kiến trúc gốc, chỉ có máy chủ Python phát lệnh một chiều xuống bảng đèn, còn vi điều khiển chỉ nghe mà không bao giờ trả lời. Với kiến trúc nút cảm biến phân tán của ParkPilot, đây là lỗ hổng chặn đứng giao tiếp hai chiều.
  2. **Thuật toán điều hướng chỉ chọn khu tham lam, không chọn ô cụ thể:** Kiểm tra tệp `backend/state.py` cho thấy hàm điều khiển biển cổng chỉ chọn ra **khu đang mở có nhiều ô trống nhất** dựa trên một danh sách khu ưu tiên viết cứng — không có mô hình đồ thị khoảng cách lái/đi bộ, không có hàm chi phí, không có cơ chế giữ chỗ tạm thời. Đối chiếu với bài báo Geng & Cassandras (2013) `[1]`, logic của kho này **trùng khớp chính xác với phương án đối chứng G**.
  3. **Phụ thuộc máy chủ PC và Camera:** Việc nhận biết ô trống đặt trên máy tính chạy Python + OpenCV thay vì xử lý tự chủ trên mạng vi điều khiển nhúng.
- **Áp dụng & Cải tiến trong đồ án ParkPilot:**
  1. **Kế thừa định dạng khung RS-485 `0xAA 0x55` + CRC-16 MODBUS (115.200 bps) + ngưỡng watchdog 15 giây**, giúp tận dụng chuẩn khung đã kiểm chứng.
  2. **Tự phát triển hàm mã hóa `spg_encode_frame()` chuẩn MISRA-C** và bổ sung cơ chế hỏi–đáp chủ–tớ hai chiều (`CMD_POLL` / `CMD_STATUS 0x11` đóng gói 2 bit cảm biến + 2 bit trạng thái FSM + **3 bit màu đèn thực tế của nút** để trung tâm tự động phát hiện và gửi lại `CMD_SET_LED 0x02` nếu gói đặt đèn trước đó bị nhiễu đường dây).
  3. **Loại bỏ máy chủ Python/Camera**, đưa toàn bộ đồ thị bãi và hàm chi phí 4 thành phần (`allocator`) chạy trực tiếp trên vi điều khiển trung tâm ESP32, đồng thời lấy chính logic chọn khu nhiều ô trống nhất trong `backend/state.py` của kho này làm **phương án đối chứng G** khi đo kiểm.

---

### 1.4.2. Bảng tổng hợp so sánh chi tiết 2 kho mã nguồn mở GitHub (kèm liên kết kho mã)

| Hạng mục đối chiếu | Kho 1: `adwar1209/iot-smart-parking-esp32` `[4]` | Kho 2: `aymanmali/smart-parking-guidance-system` `[5]` | Giải pháp tổng hợp & nâng cấp trên **ParkPilot (Nhóm 17)** |
|---|---|---|---|
| **Liên kết kho Git (URL)** | https://github.com/adwar1209/iot-smart-parking-esp32 | https://github.com/aymanmali/smart-parking-guidance-system | https://github.com/ifiloveyouwillyoulov/park-pilot |
| **Quy mô & Giấy phép** | **7 tệp** (~380 dòng C); **Không có License** (không được chép mã) | **63 tệp** (C ESP-IDF + Python + Web + PCB/BOM); **Giấy phép MIT** (được kế thừa hợp pháp) | Tự viết kho mới `park-pilot` (C99/MISRA-C + PlatformIO), kế thừa hợp pháp đặc tả khung của kho 2 |
| **Kiến trúc phần cứng** | 1 ESP32 nối dây trực tiếp tới **4 cảm biến siêu âm HC-SR04** (mô hình sao) | Máy chủ PC + Camera → Bus **RS-485** một chiều xuống các bảng hiển thị ESP32 (PCB 2 lớp 12–24 V) | Phân tán 2 tầng MCU: **1 ESP32 trung tâm ↔ Bus RS-485 hai chiều ↔ 2 nút STM32 Blue Pill** (12 IR cho 6 ô + WS2812) |
| **Phương thức đo & Xử lý tín hiệu** | Đếm độ rộng xung Echo siêu âm, ngưỡng **< 50 cm**, timeout **30.000 µs**; **không có lọc nhiễu hay trễ** | Phát hiện chỗ trống bằng thị giác máy tính trên PC; phía MCU không đọc cảm biến ô đỗ | Đọc 2 IR/ô mỗi 100 ms → **Lọc trung vị 3/5 mẫu** → **FSM trễ ổn định 2 s (vào/ra) & 5 s (đỗ lệch)** |
| **Giao thức truyền thông** | Chỉ có Wi-Fi + **MQTT (broker EMQX)** gửi định kỳ mỗi **2.000 ms** (task stack 4096 B, prio 5) | **RS-485 115.200 bps 8N1**, khung `0xAA 0x55`, **CRC-16 MODBUS (`0xA001`)**, watchdog **15 s**; **thiếu hàm `encode` ở MCU** | Kết hợp cả hai: **RS-485 hai chiều** (`FR08, FR09`: `spg_encode_frame` + phản hồi màu đèn tự sửa lỗi) & **MQTT chỉ gửi khi đổi trạng thái** (`FR10, NFR06`) |
| **Thuật toán chọn chỗ đỗ** | **Không có** (chỉ hiển thị trạng thái 4 ô) | `backend/state.py` chỉ **chọn khu đang mở có nhiều ô trống nhất** (= **Đối chứng G**), không chọn ô lẻ | **Hàm chi phí số nguyên 4 thành phần** chọn đích danh từng ô tối ưu + **giữ chỗ 60 s** + khóa cổng khi đầy (`FR03, FR04, FR05`) |
| **Kết quả kiểm chứng của nhóm** | Đọc kiểm tra cấu trúc mã & cấu hình mô phỏng Wokwi | Biên dịch `clang -Wall -Wextra -Werror -std=c99` **0 cảnh báo**, chạy đạt **3/3 unit test** (`0x4B37`) | Mở rộng lên **29/29 unit & integration test**, vét cạn **3.240/3.240** lỗi 1–2 bit (`NFR02, NFR05`), nạp chạy thật trên 3 bo MCU |

### 1.4.3. Đối chiếu thêm 14 kho GitHub (`[46]`–`[59]`)

Nhóm đọc mã của 14 kho này để so cách lọc nhiễu, chọn ô và truyền tin; **chưa biên dịch lại**. Ngày là ngày cập nhật cuối của kho, xem ngày 28/12/2026. Kho không có giấy phép thì chỉ tham khảo, không chép mã.

| Kho và liên kết | Cập nhật, giấy phép | Phần cứng | Đọc được từ mã | Đối chiếu với ParkPilot |
|---|---|---|---|---|
| `[46]` https://github.com/aveklan/smart-parking | 11/10/2023<br>Không có | ESP32 Heltec, RIOT OS, cặp laser cho 4 ô, OLED, MQTT | Lọc trung bình mẫu ADC | ParkPilot dùng trung vị nên một mẫu nhiễu đơn lẻ không kéo lệch kết quả |
| `[47]` https://github.com/giordano95/SmartPark | 08/06/2019<br>Không có | STM32F401 (Mbed), HC-SR04, đèn giữ chỗ, Firebase | Bỏ phiếu 5 mẫu theo đa số | Gần với trung vị 3/5 mẫu; có đèn báo ô đã giữ như ParkPilot |
| `[48]` https://github.com/Muhaiminul-Hasan/RFID-based-Smart-Parking-System-using-ESP32 | 09/10/2023<br>Không có | ESP32 (FreeRTOS), RFID, 3 siêu âm, 2 servo, cập nhật qua web | Một tệp .ino 620 dòng | Hai servo cổng giống ParkPilot; ParkPilot tách mô-đun để kiểm thử được |
| `[49]` https://github.com/PedemonteGiacomo/SmartParking | 02/11/2023<br>Không có | ESP32 trên Wokwi, 4 siêu âm và 2 cổng, MQTT, InfluxDB, Grafana | So ngưỡng cứng dưới 10 cm | Mẫu tham khảo cho tầng giám sát; thiếu trễ trạng thái |
| `[50]` https://github.com/ahmedanwar1/ACP_IOT | 07/08/2022<br>Không có | ESP8266 cho từng ô và thanh chắn, MQTT | Gửi đều mỗi 5 giây, ngưỡng 50 cm | ParkPilot chỉ gửi khi đổi trạng thái (FR10) |
| `[51]` https://github.com/Hamedius/smart-parking-arduino | 05/12/2025<br>Không có | Arduino UNO, 4 IR, LCD | Đếm chỗ trống, không có bus | Mức tối thiểu của loại đề tài này |
| `[52]` https://github.com/ManashaYoges/Smart-parking-System | 15/12/2026<br>Không có | STM32F401, ESP32, IR 3 ô, RFID, OLED, servo | STM32 và ESP32 trao đổi qua UART bằng chuỗi chữ, giữ ô 60 giây cho xe vừa vào | Cùng cặp chip và cùng mức 60 giây; chuỗi chữ không có mã kiểm lỗi, ParkPilot dùng khung nhị phân CRC-16 |
| `[53]` https://github.com/shakilahmedemon/stm32-smart-parking-system | 17/12/2025<br>MIT | STM32F103C8T6, 4 ô, đèn LED, USART | Đọc chân vào trực tiếp, không lọc nhiễu | Cùng chip với nút ParkPilot; cho thấy phần lọc và máy trạng thái là phần nhóm thêm |
| `[54]` https://github.com/vavilalamohanvamsikrishna-crypto/smart-parking-stm32 | 26/08/2026<br>Không có | Nucleo-C031C6, IR, servo, LCD | README nêu 2 tầng × 3 ô; mã đọc được xử lý 2 ô mỗi tầng | Có chia khu nhưng chỉ tìm ô trống đầu tiên, không có hàm chi phí |
| `[55]` https://github.com/17shravani/Embedded-systems--Smart-Parking-System-using-Ultrasonic-Sensors | 18/08/2026<br>README ghi MIT, không có tệp LICENSE | ESP32 (FreeRTOS), siêu âm, OLED, servo | Bỏ mẫu lớn nhất và nhỏ nhất rồi lấy trung bình 3 mẫu giữa; chờ ổn định 600 ms | Lọc hai lớp giống ParkPilot; ParkPilot chờ 2 giây và 5 giây |
| `[56]` https://github.com/adarshsrivastav23905/Smart-Parking-System-Using-Ultrasonic-Sensors | 28/12/2026<br>Không có | ESP32 trên Wokwi (PlatformIO), 4 HC-SR04, OLED, SG90 | So ngưỡng cứng 35 cm | Cùng công cụ PlatformIO; không có lọc trung vị hay trễ |
| `[57]` https://github.com/fabiocarrara/deep-parking | 23/04/2019<br>Không ghi nhận | Mã Caffe của bài báo [32] | Huấn luyện và chạy mạng nhận ô từ ảnh | Đối chiếu cho hướng camera đã loại |
| `[58]` https://github.com/tassnemo/Smart-Parking-System-NTI | 02/10/2026<br>Không có | ATmega32A, 6 ô, 2 làn, 2 servo, LCD (mô phỏng SimulIDE) | Mỗi làn một máy trạng thái, chạy mỗi 10 ms, không dùng hàm chờ; trạng thái ô chống rung bằng 5 mẫu | Cùng quy mô 6 ô và cùng nguyên tắc không chặn vòng lặp |
| `[59]` https://github.com/DK2406/Smart-Parking-System | 16/09/2026<br>Không có | STM32F030, RFID, IR, HC-SR04, nhật ký UART | Tự gán ô khi quẹt thẻ | Có gán ô nhưng chỉ 2 ô, không xét quãng đường |

Trong 14 kho, bốn kho có lọc nhiễu nhiều mẫu (`[46]`, `[47]`, `[55]`, `[58]`). Các kho có gán ô chỉ lấy ô trống đầu tiên hoặc số ô rất nhỏ, không có hàm chi phí theo quãng đường.

---

## 1.5. Kết luận tổng hợp sau khảo sát (Góc nhìn Hệ thống nhúng & Thiết kế giao tiếp) và Chốt 5 HLR

Sau khi khảo sát toàn diện **16 sản phẩm thương mại**, **25 công trình khoa học** và **16 kho mã nguồn mở GitHub (đã biên dịch và chạy kiểm thử 1 kho, 15 kho đọc mã)**, nhóm rút ra **kết luận định vị kỹ thuật cốt lõi** để chuyển sang thiết kế hệ thống nhúng ParkPilot như sau:

### 1.5.1. Ba kết luận kỹ thuật trọng tâm về kiến trúc nhúng, giao tiếp và thuật toán

1. **Kết luận từ khảo sát 3 phân khúc sản phẩm thương mại (Định vị khoảng trống chức năng & chi phí):**
   - Các hệ thống PGS thương mại ở **Phân khúc 1 & 2** (`300 – 800 USD/ô`, Winsparking `[10]`) giải quyết tốt việc đếm chỗ và bật đèn báo trống/đầy quy mô lớn, nhưng hoặc **gộp cụm tới 6 ô vào một thiết bị hoặc một đèn** (`INDECT` Upsolut, một dự án `Kyosis`), hoặc **chỉ báo khu vực còn trống rồi để tài xế tự chọn ô** gây dồn ứ tại nhánh gần cổng và tranh chấp khi còn ít chỗ (`Entry2Exit`, `Omnitec`), hoặc phải dùng **Camera AI + Switch PoE + Server đắt đỏ** mới bắt được lỗi xe đỗ đè vạch (`Hikvision`). Ngược lại, **Phân khúc 3** (`Swann`, `Hella`) dẫn dừng 3 vùng trực quan với chi phí thấp nhưng hoạt động hoàn toàn rời rạc, không có mạng giao tiếp.
   - **Định hướng cho ParkPilot:** Xây dựng hệ thống **vi điều khiển nhúng phân tán chi phí thấp (`880.000 VNĐ < 1,2 triệu VNĐ` cho nguyên mẫu 6 ô)** nối trên **1 trục bus nối tiếp đa điểm chủ–tớ**, tích hợp trọn vẹn trong một kiến trúc thống nhất: *giám sát độc lập từng ô + bắt lỗi đỗ lệch bằng cảm biến vật lý + tự động chỉ định & giữ chỗ đích danh từng ô ngay tại cổng + dẫn dừng 3 vùng khoảng cách*.

2. **Kết luận từ khảo sát các công trình khoa học (Chuyển hóa mô hình toán học, cảm biến & giao thức xuống MCU):**
   - **Về lớp cảm biến hiện trường & xử lý tín hiệu dẫn dừng** (*Fahim et al. 2021* `[25]`, *Mohandes et al. 2019* `[2]`, *Laković et al. 2019* `[19]`): Cảm biến từng ô nhận đúng 100% so với 98% của camera `[2]`, và **hồng ngoại chủ động** hợp với bãi trong nhà không có nắng trực tiếp `[25]`. Trên mô hình **1:64** (lòng ô `75 × 42 mm`), nhóm loại `HC-SR04` (`45 mm`) và `ATmega328` (1 UART), nâng nút khu vực lên **STM32F103C8T6 Blue Pill** (`3 USART`, `TIM4 + DMA` WS2812B) kết hợp **2 mắt IR `MH-IR01` (`14 mm`, nuôi `3,3 V`) cách nhau `24 mm`/ô** bắt lỗi đỗ lệch; đồng thời tại ô dẫn dừng dùng laser ToF **`VL53L0X (0x29)`** kèm thuật toán **trừ bù mặt gần `OFFSET_MM = 12 mm` + vùng trễ `HYST_MM = 4 mm` + lọc bền vững `3 mẫu (~90 ms)`** để giảm ảnh hưởng của nhiễu 3–7% (tài liệu ST `[38]`) và độ lệch điểm 0.
   - **Về thuật toán điều phối nhúng chuẩn MISRA-C** (*Geng & Cassandras 2013* `[1]`, *Bo Li et al. 2017* `[3]`, *Zhaobo Qin et al. 05/2024* `[16]`): Chuẩn hóa đa thuộc tính (**MADM**) cấp từng ô xét quãng đi bộ và loại ô `[16]` có thể kết hợp với **giữ chỗ có thời hạn**, vốn giảm `50,1%` thời gian đỗ so với **Đối chứng G** trong mô phỏng của Geng `[1]`. Để tuân thủ **MISRA-C** và tránh giải MILP/AHP–Entropy bằng `float` lúc chạy thực, nhóm chốt trọng số bằng vét cạn ngoại tuyến `1.771` tổ hợp (`350/350/150/150`) và duyệt trực tiếp $\mathcal{O}(N)$ bằng **100% số nguyên 32-bit (`int32_t × 1000`)** dưới `0,1 ms` trên ESP32, giữ chỗ **`60 giây`**.
   - **Về kiến trúc truyền thông phân tán & tự chủ ngoại tuyến** (*Zhou & Li 2016* `[20]`, *Messina et al. 09/2025* `[17]`): Kế thừa kiến trúc **ESP32 tự hành cục bộ 100% không phụ thuộc Internet + lớp đồng bộ MQTT tùy chọn không chặn** `[17]` kết hợp **mạng các nút cảm biến khu vực trên 1 trục bus dây nối tiếp đa điểm** `[20]` (thay thế sóng LoRa ngoài trời bằng bus dây `115.200 bps` quét `~4 ms`).

3. **Kết luận từ 2 kho GitHub phân tích sâu & Tối ưu tầng vật lý mô hình `1:64`:**
   - **Từ kho `adwar1209` `[4]` & `aymanmali` (MIT) `[5]`:** Tuyệt đối không chép mã kho `adwar1209` (không License), áp dụng nguyên tắc **chỉ gửi khi đổi trạng thái (*report-on-change*)**; kế thừa hợp pháp khung nhị phân chuẩn công nghiệp của kho MIT `aymanmali` (`0xAA 0x55` + `CRC-16/MODBUS 0xA001` + fallback `15 s`) và tự phát triển mới hàm `spg_encode_frame()`, giao thức hỏi–đáp 2 chiều `0x01/0x11` kèm 3 bit hồi tiếp màu đèn tự sửa lỗi, đồng thời lấy `backend/state.py` làm **Đối chứng G**.
   - **Tối giản thông minh tầng vật lý trên mô hình `1:64` (Bỏ mô-đun trung gian `TTL ↔ RS-485`):** Trên mặt sàn `40 × 30 cm` (dây `< 0,5 m`), nhóm **loại bỏ hoàn toàn các mạch chuyển đổi trung gian `TTL ↔ RS-485` (`MAX485/MAX3485`) và IC đệm `74AHCT125`**, chạy nguyên vẹn khung giao thức nhị phân `CRC-16/MODBUS` trực tiếp trên **bus dây đơn UART đa điểm cực máng hở (`Open-Drain Multi-Drop UART 3,3 V`)** — vừa triệt tiêu nguy cơ áp `5 V` từ chân `RO` đốt hỏng `GPIO16` ESP32, vừa tránh lỗi đứt mạch khi thiếu/lỏng transceiver ở một đầu, đạt vòng quét thực đo **`~4 ms` (`0` lỗi khung)** và giữ sẵn chân `DE/RE` để gắn thẳng IC vi sai `SN65HVD72DR` khi kéo cáp hàng trăm mét ở Bước 8.

### 1.5.2. Bảng tổng hợp Kết luận sau khảo sát: Kế thừa – Loại bỏ – Tự thiết kế trên hệ thống nhúng ParkPilot

| Nguồn khảo sát & Liên kết | Phát hiện cốt lõi & Khoảng trống kỹ thuật | Quyết định KẾ THỪA / LỰA CHỌN | Quyết định LOẠI BỎ *(Lý do kỹ thuật nhúng)* | Hạng mục NHÓM TỰ THIẾT KẾ & Thông số dẫn sang Bước 2 (SPEC) |
|---|---|---|---|---|
| **1. Mười sáu sản phẩm thương mại**<br>*(9 sản phẩm phân tích kỹ: `parkagility.com`, `parking.net`, `hikvision.com`, `entry2exit.com`, `kyosis.com`, `omnitecgroup.com`, `swann.com`, `hella.com`; 7 sản phẩm bổ sung `[39]`–`[45]`)* | Phân khúc 1–2 đắt (`300–800 USD/ô`), có dòng gộp cụm tới 6 ô hoặc chỉ báo khu trống gây tranh chấp; Phân khúc 3 dẫn dừng rẻ nhưng rời rạc 1 ô, không có mạng | - Mỗi ô một đèn (`Park Agility`); đáp ứng **≤ 3 s** do nhóm đặt<br>- Lọc số tại nút, báo sai **< 1%** (`Entry2Exit`)<br>- Hiển thị **3 cấp** (`Kyosis`) & phân loại ô (`Omnitec`)<br>- Dẫn dừng **3 vùng 90/60/30 cm** (`Swann`) | - **Loại** cách gộp tới 6 ô bằng camera (`INDECT`) vì cần xử lý ảnh<br>- **Loại** hạ tầng Camera AI + Switch PoE (`Hikvision`) vì vượt tài nguyên MCU & ngân sách `< 1,2 triệu đ` | - Ghép **2 cảm biến IR `MH-IR01`/ô** (cách nhau `24 mm`, nuôi `3,3 V`) bắt lỗi **đỗ lệch > 90%** trên MCU<br>- Tích hợp laser ToF **`VL53L0X` (`30–2000 mm`, I2C)** gắn cố định tại ô trình diễn |
| **2. Hai mươi lăm công trình khoa học**<br>*(`Geng 2013 [1]`, `Mohandes 2019 [2]`, `Bo Li 2017 [3]`, `Qin 2024 [16]`, `Messina 2025 [17]`, `Lin 2017 [18]`, `Laković 2019 [19]`, `Zhou 2016 [20]` và 17 bài mở rộng `[21]`–`[37]`)* | IR hợp hầm kín; giữ chỗ giảm `50,1%` thời gian đỗ trong mô phỏng `[1]`; `VL53L0X` có nhiễu 3–7% trong nhà `[38]`; ESP32 cần tự chủ khi mất mạng | - Chuẩn hóa **MADM cấp ô** (`Geng, Bo Li, Qin 2024`), **giữ chỗ** & mốc **G**<br>- **ESP32 tự chủ cục bộ + MQTT tùy chọn** (`Messina 2025`) & **bus dây đa điểm** (`Zhou 2016`)<br>- **IR hầm kín** (`Fahim 2021`) & **`VL53L0X`** (`Laković 2019`) | - **Loại** **MILP / AHP–Entropy số thực `float`** lúc chạy thực (nặng, trái **MISRA-C**)<br>- **Loại** **`HC-SR04`** (`45 mm > ô 42 mm`), **`ATmega328`** (1 UART), **LoRa** (suy hao hầm) & **RFID** từng xe | - **Hàm chi phí `int32_t` (`×1000`) 4 thành phần**, duyệt $\mathcal{O}(N) < 0,1\text{ ms}$, giữ chỗ **`60 s`**<br>- Nút **`STM32F103`** (`3 USART`, `TIM4+DMA`)<br>- Thuật toán **`VL53L0X` bù `-12 mm` + trễ `4 mm` + lọc `3 mẫu`** chống nháy |
| **3. Mười sáu kho GitHub (2 kho phân tích sâu)**<br>*(`github.com/adwar1209/...` & `github.com/aymanmali/...` — MIT)* | `adwar1209`: nối sao 4 cảm biến vào 1 ESP32, không lọc nhiễu, bắn MQTT định kỳ `2 s`, không License.<br>`aymanmali`: thiếu hàm `encode` ở MCU, chỉ truyền 1 chiều từ PC, chọn khu tham lam (= **G**) | - Khung nhị phân **`115.200 bps 8N1`** (`0xAA 0x55`, **CRC-16 MODBUS `0xA001`**) & timeout **`15 s`** (`aymanmali` MIT)<br>- Cơ chế timeout đọc cảm biến & kết nối **MQTT** (`adwar1209`) | - **Không sao chép mã** kho `adwar1209` (rào cản bản quyền) và loại đấu dây hình sao<br>- **Loại** máy chủ PC Python/OpenCV; **bỏ mô-đun trung gian `TTL–RS485 MAX485` & `74AHCT125`** trên mô hình `1:64` | - Tự viết **`spg_encode_frame()`** & hỏi–đáp 2 chiều (`0x01/0x11` kèm 3 bit hồi tiếp đèn) trên **bus UART đa điểm Open-Drain `3,3 V`** (`~4 ms/vòng`)<br>- **Lọc trung vị 3/5 mẫu + FSM `2 s / 5 s`** & *report-on-change* |
| **4. Tổng hợp giải pháp ParkPilot**<br>*(https://github.com/ifiloveyouwillyoulov/park-pilot)* | Kết nối liền mạch từ cảm biến hiện trường → bus nối tiếp đa điểm → điều phối nhúng thời gian thực → giám sát IoT | Mạng đa MCU khác kiến trúc: **`1 × Vietduino ESP32` (Chủ) ↔ `UART Open-Drain 3,3 V (CRC-16)` ↔ `2 × STM32F103` (6 ô / 12 IR / 6 bóng WS2812B rời)** | Loại bỏ sự phụ thuộc vào máy tính trung tâm, mạch chuyển áp trung gian dễ hỏng, `malloc` và `float` | Mã lõi C99 tuân thủ **MISRA-C** (`< 300 B` RAM), nguồn **`5 V – 3 A` tách 2 nhánh**, BOM **`880.000 đ`**, **`29/29` test PASS** & chạy đồng thời **3 bo + đủ ngoại vi** |

---

### 1.5.3. Chốt 5 Yêu cầu bậc cao (High-Level Requirements — HLR) dẫn sang Bước 2

Từ bảng kết luận tổng hợp sau khảo sát ở trên, nhóm chính thức khóa **5 yêu cầu bậc cao (HLR)** làm đầu vào trực tiếp để định lượng hóa thành bộ chỉ tiêu kỹ thuật (SPEC) tại Bước 2:
1. **HLR-1 (Giám sát độc lập từng ô):** Hệ thống phải nhận biết độc lập trạng thái của từng ô đỗ bằng cảm biến vật lý tại chỗ, không gộp cụm nhiều ô như `INDECT` hay bản rút gọn của `Kyosis` *(dẫn sang chỉ tiêu 12 kênh IR cho 6 ô, lọc trung vị + trễ 2 s, báo sai `< 1%`, đáp ứng đèn `≤ 3 s`)*.
2. **HLR-2 (Chỉ định đích danh ô tối ưu):** Khi có xe vào cổng, hệ thống phải tự động tính toán và chỉ định một ô đỗ cụ thể tối ưu đa tiêu chí (quãng lái, quãng đi bộ, độ khó vào ô, cân bằng tải nhánh) bằng số học số nguyên chuẩn MISRA-C, vượt qua mức chỉ báo khu vực của `Omnitec` và kho `aymanmali` *(dẫn sang hàm chi phí 4 thành phần `w = 350/350/150/150`, thực thi `≤ 10 ms`)*.
3. **HLR-3 (Giữ chỗ tạm thời có thời hạn):** Ô vừa chỉ định phải được khóa giữ riêng (`SLOT_RESERVED`, đèn xanh nháy 2 Hz) trong khoảng thời gian xác định để tránh xe sau tranh chấp, và tự động giải phóng nếu xe không tới — kế thừa *Geng & Cassandras (2013)* *(dẫn sang ngưỡng giữ chỗ `60 s`)*.
4. **HLR-4 (Phát hiện và cảnh báo xe đỗ lệch):** Hệ thống phải phân biệt được xe đỗ đúng trong lòng ô với xe đỗ lệch vạch bằng cặp cảm biến vật lý trên MCU mà không cần dùng camera AI đắt tiền như `Hikvision` *(dẫn sang 2 mắt IR cách nhau `24 mm`/ô + trễ FSM `5 s`, bắt đúng `> 90%`)*.
5. **HLR-5 (Dẫn dừng 3 vùng an toàn trong ô):** Hỗ trợ người lái tiến/lùi dừng xe đúng cự ly theo chiều sâu ô đỗ bằng tín hiệu đèn 3 vùng trực quan — kế thừa `Swann` & `Hella` *(dẫn sang cảm biến laser `VL53L0X` I2C dải `30–2.000 mm` với 3 vùng Xanh – Cam – Đỏ tương ứng mốc gốc `90 / 30 cm`)*.

### 1.5.4. Cô đọng khảo sát: điểm chung, ba phân khúc và nguồn gốc thiết kế

(Báo cáo mục 3.8, slide 18–20.)

**Điểm chung**

Sản phẩm dẫn đường, bài báo và kho mã đều đi theo một chuỗi ba khâu: cảm biến phát hiện xe, bộ điều khiển gộp dữ liệu, rồi đèn hoặc biển báo cho người lái. Khác biệt nằm ở chỗ hệ thống biết thêm điều gì và có ra quyết định thay người lái hay không.

| Mảng | Điểm chung | Dẫn chứng | ParkPilot theo hay khác |
|---|---|---|---|
| Sản phẩm: báo hiệu | Đèn màu ngay tại ô: xanh là trống, đỏ là có xe | SWARCO [39], Elefine [41], Kyosis [7], Omnitec [9], KPS [45] | Theo: 6 bóng WS2812B, thêm màu vàng cho đỗ lệch và trắng mờ khi mất liên lạc |
| Sản phẩm: kết nối | Cảm biến nối dây về bộ điều khiển, phổ biến là RS-485 | SWARCO [39], Elefine [41], Keytop [42], KPS [45] | Theo: khung nhị phân kiểu RS-485, một chủ hỏi hai nút tớ |
| Sản phẩm: hiển thị | Biển số chỗ trống theo khu hoặc tầng, đặt ở cổng và nút giao | Kyosis [7], Omnitec [9], Elefine [41], KPS [45] | Theo: OLED hiện số chỗ từng khu và mũi tên |
| Sản phẩm: phần còn thiếu | Trang đã đọc không mô tả việc tính chi phí để chọn một ô cho từng xe | 16 sản phẩm ở Bảng 1.2, 1.3 và 1.3b | Khác: có hàm chi phí và giữ chỗ 60 giây |
| Bài báo: chọn chỗ | Đưa các tiêu chí về cùng thang rồi cộng theo trọng số | Geng [1], Bo Li [3], Abdeen [27] | Theo: 4 tiêu chí, tính bằng số nguyên |
| Kho mã: cách làm | Phần lớn dùng một vi điều khiển, so ngưỡng cứng; kho có gán ô thì lấy ô trống phù hợp đầu tiên | 14 kho ở Bảng 3.2b; gán ô ở [52], [59] | Khác: 3 vi điều khiển, lọc nhiễu hai lớp, chọn ô theo chi phí |

*Bảng 3.4. Điểm chung rút ra từ ba mảng khảo sát*

**Ba phân khúc**

Bảng 3.5 xếp sản phẩm theo chức năng. Giá mỗi ô lấy từ Winsparking [10]; trang của các hãng đã đọc không ghi giá, trừ Swann [14]. Hãng có nhiều dòng thì từng dòng được xếp riêng, ví dụ INDECT có dòng siêu âm UMS và dòng camera Upsolut.

| Tiêu chí | Ít tiền: chỉ báo | Tầm trung: biết từng ô | Cao cấp: camera và AI | ParkPilot |
|---|---|---|---|---|
| Sản phẩm | Swann [14], Hella [13], cảm biến lùi Mazda 3 | SWARCO [39], Elefine [41], Omnitec [9], Entry2Exit [11], Park Agility [6], INDECT UMS [8] | INDECT Upsolut [8], TKH M5 [44], Hikvision [12] | Mô hình 6 ô, tỉ lệ 1:64 |
| Giá | 19,99 USD một bộ (Swann); hai loại còn lại đi theo xe | 300–500 USD/ô (hệ siêu âm) | 400–800 USD/ô (hệ camera) | 880.000 đ linh kiện cho cả mô hình |
| Cảm biến | Đo khoảng cách tại một chỗ | Một cảm biến siêu âm hoặc hồng ngoại mỗi ô | Một camera nhìn tới 6 ô | 2 hồng ngoại mỗi ô và 1 laser VL53L0X |
| Hệ thống biết gì | Xe còn cách bao xa | Ô nào trống, khu nào còn mấy chỗ | Thêm: biển số, xe nào ở ô nào | Ô trống, đỗ lệch, ô nào nên cấp |
| Báo bằng gì | Đèn 3 màu hoặc tiếng kêu | Đèn từng ô, biển số chỗ ở cổng, phần mềm | Thêm: tìm xe, video, cảnh báo vi phạm | Đèn từng ô, OLED, mũi tên, đèn dẫn dừng |
| Kết nối | Không nối mạng | Bus dây và bộ điều khiển vùng | Mạng IP và xử lý ảnh | Bus dây; MQTT đã viết, chưa thử với broker |
| Hơn bậc dưới ở | Mốc so sánh | Quản lý cả bãi, người lái biết đi về khu nào | Nhận dạng được từng xe, ít thiết bị hơn trên trần | Thêm chọn ô và giữ chỗ so với tầm trung |

*Bảng 3.5. So sánh ba phân khúc và vị trí của ParkPilot*

Từ ít tiền lên tầm trung, phần trả thêm mua được tầm nhìn cả bãi: mỗi ô có cảm biến và địa chỉ, dữ liệu về bộ điều khiển, và biển ở cổng cho biết khu nào còn chỗ. Màn hình OLED của ParkPilot đóng vai trò của biển này.

Từ tầm trung lên cao cấp, phần trả thêm mua được khả năng nhận dạng: camera đọc biển số nên tìm được xe, lưu được video và phát hiện vi phạm. Đắt hơn không có nghĩa là phát hiện ô trống đúng hơn: Winsparking [10] nêu siêu âm đạt 98–99,5%, camera AI đạt 95–99%.

ParkPilot nằm ở tầm trung về cảm biến và kết nối. Nhóm lấy thêm đèn dẫn dừng của phân khúc ít tiền, lấy ý tưởng phát hiện đỗ sai của phân khúc cao cấp nhưng làm bằng hai cảm biến hồng ngoại, rồi bổ sung phần chọn ô và giữ chỗ từ bài báo. Đề tài không dùng AI và không nhận biển số. Bảng không xếp Bosch [40], Nedap [43] (không dây, chưa rõ giá), Keytop [42] (bộ điều khiển vùng), KPS [45] và Kyosis [7] (có cả hai loại cảm biến).

**Nguồn gốc từng phần**

Cột cuối Bảng 3.6 ghi ba mức. Kế thừa: dùng lại đặc tả hoặc công thức. Ý tưởng: học tính năng, làm cách khác. Tự làm: không lấy cách làm từ nguồn đã đọc. Nguồn ghi “đối chiếu” được đọc thêm sau khi chốt thiết kế, dùng để kiểm tra lại lựa chọn.

| Phần của ParkPilot | Nguồn | Lấy điểm gì | Nhóm làm khác | Mức |
|---|---|---|---|---|
| Mỗi ô một cảm biến, một đèn | Park Agility [6] | Hồng ngoại và đèn màu riêng cho từng ô | Hồng ngoại phản xạ gắn vách sau, không cần bộ phận dưới nền | Ý tưởng |
| Phát hiện đỗ lệch | Hikvision [12]; đối chiếu Almawgani [33] | Tính năng báo xe đỗ sai | 2 hồng ngoại cách nhau 24 mm, chờ 5 giây, không dùng camera | Ý tưởng |
| Lọc nhiễu tại nút | Kho adwar1209 [4] tự nêu còn thiếu; đối chiếu [47], [55] | Bài toán cần giải: lọc và trễ trạng thái | Trung vị 3 hoặc 5 mẫu, chờ ổn định 2 giây và 5 giây | Tự làm |
| Hiển thị ba cấp | Kyosis [7] | Ô, rồi lối đi, rồi cổng | Đèn từng ô, mũi tên và số chỗ trên một OLED | Ý tưởng |
| Dẫn dừng ba màu | Swann [14] | Xanh, cam, đỏ theo khoảng cách | Laser VL53L0X, bù 12 mm, trễ 4 mm, lọc 3 mẫu | Ý tưởng |
| Khung truyền, CRC-16, mốc 15 giây | Kho aymanmali [5], giấy phép MIT | Khung 0xAA 0x55, địa chỉ, lệnh, độ dài, CRC | Viết thêm hàm mã hoá, hỏi đáp hai chiều, 3 bit báo lại màu đèn | Kế thừa |
| Hàm chi phí | Geng [1], Bo Li [3]; đối chiếu Qin [16] | Chuẩn hoá rồi cộng có trọng số | 4 thành phần, số nguyên, chọn tới từng ô; quét 1.771 bộ trọng số | Kế thừa |
| Giữ chỗ có hạn | Geng [1] | Giữ ô cho xe, hết hạn thì trả lại | Rút từ 1 giờ xuống 60 giây; không đổi ô sau khi cấp | Kế thừa |
| Đối chứng G | Geng [1] và tệp state.py của kho [5] | Mốc so sánh: chỉ dẫn mà không tính chi phí | Viết theo cách của kho [5]: chọn khu nhiều ô trống nhất | Kế thừa |
| Gửi MQTT | Kho adwar1209 [4]; đối chiếu Messina [17] | ESP32 gửi trạng thái ô qua MQTT | Chỉ gửi khi có thay đổi, mất mạng vẫn chạy, có Last Will | Ý tưởng |
| Bus UART Open-Drain 3,3 V | Nhóm chốt khi thử mạch ngày 27/12 | Không lấy từ nguồn khảo sát | Bỏ MAX485 vì dây dưới 0,5 m, một vòng khoảng 4 ms | Tự làm |

*Bảng 3.6. Nguồn gốc từng phần của ParkPilot*

Tóm lại, ParkPilot kế thừa trực tiếp từ hai nguồn chính là bài báo của Geng và Cassandras [1] (chi phí, giữ chỗ, đối chứng) và kho aymanmali [5] (khung truyền). Các sản phẩm thương mại cho ý tưởng tính năng. Phần nhóm tự làm là lọc nhiễu hai lớp, phát hiện đỗ lệch bằng hai hồng ngoại, chiều trả lời của nút và việc ghép tất cả lên ba vi điều khiển.

---

# BƯỚC 2. XÁC ĐỊNH YÊU CẦU KỸ THUẬT (SPECIFICATION)

Toàn bộ yêu cầu kỹ thuật dưới đây được dẫn xuất trực tiếp từ 5 yêu cầu bậc cao (HLR) và các thông số tham chiếu đã kiểm chứng ở Bước 1, được mã hóa tường minh thành **10 yêu cầu chức năng (`FR01–FR10`)** và **8 yêu cầu phi chức năng (`NFR01–NFR08`)** để truy vết xuyên suốt tới sơ đồ chân, mô-đun phần mềm và bài kiểm thử ở Bước 4–7.

## 2.0. Danh mục mã hóa Yêu cầu Chức năng (`FR01–FR10`) và Truy vết Nguồn khảo sát

| Mã YC | Tên yêu cầu chức năng | Đặc tả hành vi & Ngưỡng định lượng cốt lõi | Nguồn khảo sát dẫn xuất | Mô-đun hiện thực |
|---|---|---|---|---|
| **`FR01`** | **Giám sát độc lập từng ô đỗ** | Đọc 2 kênh IR (`S1, S2`, cấp `3,3 V`) mỗi `500 ms`, lọc trung vị `3/5 mẫu`, xác nhận `SLOT_FREE ↔ SLOT_OCCUPIED` khi ổn định `≥ 2.000 ms` | `Park Agility [6]`, `Entry2Exit [11]`, `Mohandes [2]` *(loại gộp ô `INDECT [8]`)* | `slot_fsm.c`, `bluepill_node/main.cpp` |
| **`FR02`** | **Phát hiện & cảnh báo đỗ lệch** | Khi `S1 ≠ S2` duy trì liên tục `≥ 5.000 ms`, chuyển `SLOT_MISPARKED`, bật đèn **Vàng** tại ô và đẩy sự kiện lên `parkpilot/alert` | Thay Camera AI của `Hikvision [12]` bằng `2 × IR MH-IR01` cách nhau `24 mm` | `slot_fsm.c`, `telemetry.cpp` |
| **`FR03`** | **Kiểm soát cổng vào/ra & khóa đầy** | Đọc `IR_IN (D23)`, `IR_OUT (D25)`; lái 2 Servo SG90 lắp đối xứng (`PWM 50 Hz`: vào `667→1.667 µs`, ra `1.667→667 µs`), tự hạ sau `2,0 s`; khóa cổng khi `0` ô trống & tự thử cấp lại mỗi `2,0 s` khi xe chờ | Khắc phục thiếu cổng của kho `adwar1209 [4]` & không cần thẻ RFID của `Zhou [20]` | `esp32_master/gate.cpp` |
| **`FR04`** | **Chỉ định đích danh ô tối ưu (MADM)** | Lọc ô hợp lệ theo loại xe `car_type ∈ {1, 2, 3}` và tìm `argmin` hàm chi phí 4 thành phần (`d_lái, d_bộ, k_khó, L_nhánh`, trọng số `350/350/150/150`) bằng số nguyên `int32_t × 1000` | `Geng [1]`, `Bo Li [3]`, `Zhaobo Qin 2024 [16]`, `Omnitec [9]` | `allocator.c`, `park_graph.c` |
| **`FR05`** | **Giữ chỗ tạm thời có thời hạn `60 s`** | Ngay khi cấp ô `j*`, khóa trạng thái `SLOT_RESERVED` (đèn **Xanh nháy 2 Hz**), cộng tải nhánh; tự động giải phóng về `SLOT_FREE` nếu quá `60 s` xe chưa vào | Quy đổi hạn giữ chỗ 1 giờ của `Geng & Cassandras [1]` về sàn mô hình | `park_graph.c` (`pg_reserve`, `pg_tick`) |
| **`FR06`** | **Hiển thị dẫn đường phân cấp 3 tầng** | (1) `OLED 0,96" (0x3C)` tại cổng báo số chỗ trống; (2) Vẽ **mũi tên lớn `32×32` (`TRAI / PHAI`)** ngay trên OLED gợi ý ô tiếp theo & ô vừa cấp (`15 s`); (3) **6 bóng `WS2812B` rời** (`PB7 TIM4+DMA 800 kHz`, 5 chế độ) | Chuỗi hiển thị 3 cấp của `Kyosis [7]` | `display.cpp`, `ws2812.cpp` |
| **`FR07`** | **Dẫn dừng an toàn 3 vùng chống nháy** | Laser ToF `VL53L0X` (`I2C 0x29`, `30 ms`) lái đèn giao thông 3 màu (`D14/13/33`): bù `-12 mm`, ngưỡng `22 / 42 / 65 mm` (quy từ `30/60/90 cm`), trễ `4 mm` + lọc bền vững `3 mẫu (~90 ms)` | `Swann [14]`, `Hella [13]`, `VL53L0X`: `Laković [19]`, tài liệu ST `[38]` | `esp32_master/guide.cpp` |
| **`FR08`** | **Giao tiếp bus đa điểm 2 chiều tự sửa đèn** | Hỏi–đáp chủ–tớ `115.200 bps 8N1` (`0xAA 0x55` + `CRC-16 MODBUS`) trên **bus UART đa điểm Open-Drain `3,3 V`** (bỏ `MAX485` trên mô hình `1:64`, sẵn `DE/RE` lên vi sai Bước 8); 3 bit hồi tiếp `led_actual` tự phát bù `0x02` | Kế thừa khung MIT `aymanmali [5]` & mạng bus dây `Zhou [20]` | `rs485_protocol.c`, `bus_node.c`, `bus_master.cpp` |
| **`FR09`** | **Cô lập nút mất liên lạc sau `15 s`** | Quá `15.000 ms` mất khung hợp lệ: nút tự bật đèn **Trắng mờ** + nháy `PC13 5 Hz`; ESP32 chuyển riêng 3 ô nút đó sang `SLOT_OFFLINE` mà vẫn vận hành bình thường khu còn lại; tự phục hồi khi nối lại dây | Cơ chế fallback 15 giây của kho `aymanmali [5]` | `bus_node.c` (`node_watchdog`, `master_watchdog`) |
| **`FR10`** | **Giám sát MQTT sự kiện & Chẩn đoán** | Phát JSON `< 256 B` lên `parkpilot/status` **chỉ khi đổi trạng thái**, phát tức thời `parkpilot/alert`, cờ sống `parkpilot/online` (*Last Will*), kèm tập lệnh Serial (`i, o, 1..7, s, r, h`) để chẩn đoán nóng | Kiến trúc ESP32 + MQTT không chặn `Messina 2025 [17]`, cải tiến `adwar1209 [4]` | `telemetry.cpp`, `esp32_master/main.cpp` |

## 2.1. Yêu cầu kỹ thuật chức năng chi tiết (Đặc tả I/O & Hành vi)

### 2.1.1. Đặc tả tín hiệu Đầu vào (Inputs)

| Nhóm tín hiệu đầu vào | Ký hiệu / Số lượng | Đơn vị | Miền giá trị & Mức điện áp | Dạng tín hiệu & Giao tiếp | Ý nghĩa thông tin |
|---|---|---|---|---|---|
| **Cảm biến hiện diện tại ô đỗ** | `S1`, `S2` cho mỗi ô (tổng **12 kênh** cho 6 ô) | Mức logic | `0` hoặc `1` (`0 V` / `3,3 V` — cấp nguồn 3,3 V cho LM393) | Tín hiệu số nhị phân tích cực mức thấp (`ACTIVE_LOW`), đọc qua GPIO nút STM32 (`PA0–PA5`) mỗi `500 ms` | Phát hiện có vật cản trong cự ly ~7 cm tại nửa trái (`S1`) và nửa phải (`S2`) của ô đỗ |
| **Cảm biến xe qua cổng vào / ra** | `IR_IN`, `IR_OUT` (**2 kênh**) | Mức logic | `0` hoặc `1` (`0 V` / `3,3 V`) | Tín hiệu số nhị phân đọc trực tiếp tại GPIO bộ trung tâm ESP32 (`GPIO23`, `GPIO25`) | Kích hoạt quy trình cấp phát ô + mở cổng vào, hoặc ghi nhận xe rời bãi ở cổng ra |
| **Cảm biến khoảng cách dẫn dừng** | `d_tof` (**1 kênh** tại ô trình diễn) | `mm` | `30` đến `2.000 mm` | Số nguyên không dấu 16-bit (`uint16_t`), đọc qua bus **I2C** (`0x29`, `VL53L0X`), chu kỳ `30 ms` | Khoảng cách thực từ vách sau ô trình diễn tới đuôi xe để phân vùng dẫn dừng |
| **Mã phân loại xe vào cổng** | `car_type` | Mã số | `1`, `2` hoặc `3` | Số nguyên 8-bit (`uint8_t`) nhận qua giao diện điều khiển / giả lập cổng nối tiếp | Phân biệt xe tiêu chuẩn (`1`), xe ưu tiên (`2`) hoặc xe thân dài (`3`) để lọc ô tương thích |

### 2.1.2. Đặc tả tín hiệu Đầu ra (Outputs)

| Nhóm tín hiệu đầu ra | Số lượng / Quy mô | Đơn vị | Miền giá trị / Độ lớn | Dạng tín hiệu & Giao tiếp | Ý nghĩa hiển thị / Chấp hành |
|---|---|---|---|---|---|
| **Đèn trạng thái từng ô đỗ** | **6 bóng WS2812B rời** (1 bóng/ô, nối tiếp 3 bóng/nút) | Mã màu RGB | 5 chế độ: Xanh lá, Xanh nháy 2 Hz, Đỏ, Vàng, Trắng mờ | Chuỗi xung nối tiếp 1 dây chuẩn **WS2812 (800 kbps)** phát bằng `TIM4 + DMA` trên nút STM32 | Báo trực quan tại chỗ trạng thái từng ô đỗ cho tài xế trên hành lang |
| **Biển báo số chỗ trống tại cổng** | **1 màn hình** (OLED `0,96"` hoặc LCD `16×2`) | `Ô` | `0` đến `3` ô trống cho mỗi Khu A, Khu B (tổng `0..6`) | Chuỗi ký tự truyền qua giao tiếp **I2C** (`0x3C` hoặc `0x27`), chỉ cập nhật khi đổi số đếm | Giúp tài xế biết số chỗ còn trống của từng khu và trạng thái `FULL` ngay trước cổng |
| **Đèn mũi tên chỉ hướng nút giao** | **3 kênh** chỉ hướng + **3 kênh** đèn dẫn dừng | Mức logic | Trái (Khu A) / Phải (Khu B) / Thẳng; Dẫn dừng Xanh / Cam / Đỏ | Mức logic `3,3 V` từ GPIO của ESP32 lái đèn LED chỉ thị | Dẫn hướng xe rẽ đúng nhánh chứa ô được cấp và báo vùng phanh dừng trong ô |
| **Góc quay thanh chắn cổng (Barrier)** | **2 động cơ** Servo SG90 (cổng vào & cổng ra) | `Độ (°)` | `0°` (Đóng chắn) đến `90°` (Mở thông xe) | Xung **PWM 50 Hz** (chu kỳ `20 ms`), độ rộng xung hiệu chỉnh thực tế `667 µs` (đóng) – `1.667 µs` (mở) | Chấp hành đóng/mở cổng tự động; giữ khóa cổng vào khi bãi hết chỗ (`0` ô trống) |
| **Bản tin giám sát vận hành** | Topic `parkpilot/status`, `alert`, `online` | `Byte` | Chuỗi bản tin `< 256 byte` | Chuỗi **JSON qua MQTT / Wi-Fi** kèm cơ chế *Last Will*, chỉ phát khi có sự kiện thay đổi | Cập nhật bản đồ trạng thái 6 ô, cảnh báo đỗ lệch hoặc đứt kết nối nút lên bảng giám sát |

### 2.1.3. Quy tắc ánh xạ hành vi Đầu vào – Đầu ra

1. **Bảng chân lý và điều kiện thời gian của một ô đỗ:**

| Sau lọc trung vị `S1` | Sau lọc trung vị `S2` | Điều kiện duy trì thời gian | Trạng thái ô công nhận (`slot_state_t`) | Hiển thị đèn WS2812 tại ô | Hành động hệ thống |
|---|---|---|---|---|---|
| `0` | `0` | Liên tục **≥ 2.000 ms (2 s)** | `SLOT_FREE (0)` — Ô trống *(nếu không đang giữ chỗ)* | **Xanh lá tĩnh** | Đưa ô vào tập ứng viên cấp phát; cộng vào số ô trống của khu |
| `0` | `0` | Đang trong hạn **≤ 60 s** từ lúc cấp | `SLOT_RESERVED (1)` — Đã giữ chỗ | **Xanh lá nhấp nháy 2 Hz** | Khóa ô khỏi tập ứng viên cho xe sau; nếu quá **60 s** xe chưa vào → trả về `SLOT_FREE` |
| `1` | `1` | Liên tục **≥ 2.000 ms (2 s)** | `SLOT_OCCUPIED (2)` — Có xe đỗ đúng | **Đỏ tĩnh** | Xóa cờ giữ chỗ (nếu có), giảm tải xe đang đi trên nhánh, trừ số ô trống |
| `1` | `0` | Liên tục **≥ 5.000 ms (5 s)** | `SLOT_MISPARKED (3)` — Xe đỗ lệch trái | **Vàng tĩnh** | Phát bản tin cảnh báo đỗ lệch lên `parkpilot/alert` |
| `0` | `1` | Liên tục **≥ 5.000 ms (5 s)** | `SLOT_MISPARKED (3)` — Xe đỗ lệch phải | **Vàng tĩnh** | Phát bản tin cảnh báo đỗ lệch lên `parkpilot/alert` |
| Thay đổi ngắn | Thay đổi ngắn | Chưa đủ ngưỡng **2 s** hoặc **5 s** | Giữ nguyên trạng thái ổn định liền trước | **Giữ nguyên màu cũ** | Bộ lọc trung vị + bộ đếm `settle_ms` chặn nhiễu thoáng qua (người đi bộ) |
| Mất phản hồi bus | Mất phản hồi bus | Nút im lặng **> 15.000 ms (15 s)** | `SLOT_OFFLINE (4)` — Mất liên lạc nút | **Trắng mờ** *(nút tự bật)* | Loại toàn bộ 3 ô của nút đó khỏi bảng đếm cổng & thuật toán cấp phát; phát cảnh báo lỗi nút |

2. **Hàm mục tiêu chỉ định ô đỗ:**
   $$C(i, j) = w_1 \frac{d_{\text{lái}}(j)}{D_{\text{lái}}} + w_2 \frac{d_{\text{bộ}}(j)}{D_{\text{bộ}}} + w_3 \, k_{\text{khó}}(j) + w_4 \frac{L(\text{nhánh}(j))}{L_{\max}}, \qquad j^* = \arg\min_{j \in \mathcal{F}(i)} C(i, j)$$
   *(Khi cài đặt trên vi điều khiển theo chuẩn MISRA-C: chuẩn hóa từng phân số bằng phép nhân nguyên `1000` và dùng bộ trọng số nguyên $w_1 + w_2 + w_3 + w_4 = 1000$, mặc định `350 / 350 / 150 / 150`; nếu hai ô đồng chi phí thì chọn chỉ số ô nhỏ hơn để đảm bảo tính tất định).*

3. **Quy tắc phân vùng dẫn dừng trong ô (theo khoảng cách quy chuẩn $d$):**
   - $d > 90\text{ cm}$ (quy chuẩn thực tế): **Đèn Xanh lá** — còn xa, tiếp tục lùi/tiến đều.
   - $30\text{ cm} < d \le 90\text{ cm}$: **Đèn Cam** — vùng giảm tốc, rà phanh.
   - $d \le 30\text{ cm}$: **Đèn Đỏ** — đã tới vạch dừng an toàn, dừng hẳn.

---

## 2.2. Yêu cầu kỹ thuật phi chức năng (`NFR01–NFR08` — Non-Functional Specifications)

| Mã YC | Nhóm yêu cầu | Chỉ tiêu kỹ thuật cụ thể & Ngưỡng yêu cầu | Cơ sở lựa chọn & Kết quả kiểm chứng thực tế |
|---|---|---|---|
| **`NFR01`** | **Hiệu năng & Thời gian thực** | Đổi màu đèn ô **≤ 3,0 s**; chu kỳ quét bus **≤ 500 ms**; 1 vòng hỏi–đáp 2 nút **≤ 50 ms**; tính hàm chi phí **≤ 10 ms** | Nhóm tự đặt: 2 s chờ ổn định + tối đa 1 s lọc và truyền; mô hình ESP32 ở `[37]` cập nhật sau 2–3 s; đo thực tế: trễ FSM **`2.005 ms`**, vòng quét đồng thời 2 nút trên bus Open-Drain **`~4 ms`**, tính `alloc_cost` **`< 0,1 ms`** |
| **`NFR02`** | **Độ chính xác & Toàn vẹn bus** | Báo sai trống/đầy **< 1%**; phát hiện đỗ lệch **> 90%**; phát hiện lỗi khung truyền 1–2 bit trên bus **100%** | Lượng hóa từ `Entry2Exit [11]` & `CRC-16 MODBUS (0xA001, d_min = 4)`; đạt **`0,0%`** báo sai (1.000 lượt nhiễu 2%), **`3.240/3.240`** lỗi bit & `err_frames = 0` trên mạch thật |
| **`NFR03`** | **Nguồn nuôi, Khớp áp & Sụt áp** | Nguồn **`5,0 V DC ± 5%` – `≥ 3,0 A (15 W)`**, **tách 2 nhánh 5 V độc lập chung Star-GND**; an toàn tuyệt đối cả 3 giao diện `5 V ↔ 3,3 V` | Đỉnh tải `I_peak ≈ 2,43 A` (2 Servo khởi động `1,4 A` → dự phòng `1,23×`); **bỏ `MAX485 5 V` sang bus UART Open-Drain `3,3 V`**, WS2812B nối thẳng `PB7` (bỏ `74AHCT125`), nuôi 14 IR ở `3,3 V` bảo vệ `PA0–PA7` (`0` lần `BROWNOUT_RST`) |
| **`NFR04`** | **Tối ưu tài nguyên RAM / Flash** | Dữ liệu trạng thái lõi **`< 300 byte` RAM**; chiếm dụng tổng thể **`< 30%`** bộ nhớ Flash & SRAM trên cả 3 vi điều khiển | Đo từ tệp biên dịch `.elf`: **STM32 Node A/B** dùng **`2.016–2.020 B` RAM (`9,85%`)** & **`17,6–17,9 KB` Flash (`13,5%`/128 KB)**; **ESP32** dùng **`22.460 B` RAM tĩnh (`6,85%`, Heap rảnh `344.888 B`)** & **`317,7 KB` Flash (`24,2%`)** |
| **`NFR05`** | **Chất lượng mã & MISRA-C** | Mã lõi C99 biên dịch sạch `-Wall -Wextra -Werror`, tuân thủ **MISRA-C** (thuần `int32_t`, không `float`, không `malloc`, không đệ quy) | 5 mô-đun lõi trong `sim/` được liên kết trực tiếp sang `firmware/` qua `add_core.py` (0 bản sao dư thừa), đạt **`29/29`** unit & integration test |
| **`NFR06`** | **Tự chủ ngoại tuyến & Watchdog** | Điều phối tại chỗ **100% không phụ thuộc Wi-Fi / MQTT / PC** (`Messina 2025 [17]`); tự khởi động lại khi treo bằng `TWDT 8 s` & `IWDG 4 s` | Đảm bảo bãi xe tầng hầm mất Internet vẫn mở cổng, cấp chỗ và dẫn đường bình thường; nút STM32 vừa reset tự đồng bộ lại màu đèn sau `≤ 500 ms` |
| **`NFR07`** | **Cơ khí mô hình & Môi trường** | Tỉ lệ **1:64**, sàn **`400 × 300 mm`** nền xám đậm + thành chắn sáng `20 mm` + ô dẫn dừng `300 × 150 mm`, nặng **`< 1,5 kg`**, nhiệt độ `15–35 °C` | Vừa xe chuẩn Hot Wheels, gọn nhẹ cho 1 sinh viên mang đi bảo vệ; tránh nắng trực tiếp theo `Lin et al. [18]`, nền tối tôn đèn WS2812B |
| **`NFR08`** | **Ngân sách & Linh kiện sẵn có** | Tổng chi phí vật tư (BOM) **`< 1.200.000 VNĐ`**, 100% linh kiện phổ thông mua được trong nước | Nhờ tối giản bỏ mạch trung gian `TTL–RS485`, tổng BOM trọn bộ 6 ô + ô trình diễn giảm còn **`880.000 VNĐ`** (tiết kiệm `26,7%` ngân sách trần) |

### 2.3. Bảng tổng hợp 12 ngưỡng tham số kỹ thuật cốt lõi và nguồn gốc lựa chọn

| STT | Tham số kỹ thuật | Giá trị chốt | Đơn vị | Nguồn gốc / Lý do kỹ thuật |
|---|---|---|---|---|
| 1 | Thời gian đáp ứng đổi màu đèn tối đa | `3` | `giây` | Nhóm tự đặt: 2 giây chờ ổn định cộng tối đa 1 giây lọc mẫu và truyền lệnh; mô hình ESP32 ở `[37]` cập nhật sau 2–3 giây |
| 2 | Chu kỳ quét bus chuẩn (`POLL_MS`) | `500` *(100 trên FW)* | `ms` | Nhỏ hơn 6 lần ngưỡng 3 s; bản firmware ESP32 cho phép hạ xuống `100 ms` để đèn mượt hơn |
| 3 | Tốc độ truyền bus RS-485 | `115.200` | `bps` | Kế thừa kho `aymanmali` `[5]`, hỗ trợ phần cứng chuẩn trên cả ESP32 và STM32F103 |
| 4 | Điện trở kết cuối đường dây RS-485 | `120` | `Ω` | Phối hợp trở kháng đặc tính dây xoắn đôi theo chuẩn **TIA/EIA-485-A** (đặt đúng ở 2 đầu mút bus) |
| 5 | Số mẫu cửa sổ lọc trung vị (`win`) | `3` *(hỗ trợ `5`)* | `mẫu` | Triệt toàn bộ xung nhiễu đơn lẻ mà chỉ tốn `2` nhịp lấy mẫu, cấu hình tăng lên `5` được nếu nhiễu nặng |
| 6 | Trễ xác nhận trạng thái Trống / Có xe | `2.000` | `ms` | Đủ lọc người đi bộ cắt ngang mà vẫn giữ tổng trễ trung bình `~2.005 ms ≤ 3.000 ms` |
| 7 | Trễ xác nhận trạng thái Đỗ lệch | `5.000` | `ms` | Dài hơn ngưỡng 2 s để trong lúc xe đang lùi chéo vào ô (chỉ che 1 mắt IR) không bị báo đỗ lệch nhầm |
| 8 | Ngưỡng mất liên lạc nút (`OFFLINE_MS`) | `15.000` | `ms` | Kế thừa cơ chế an toàn khi đứt dây / mất nguồn nút từ kho `aymanmali` `[5]` |
| 9 | Thời hạn giữ chỗ tạm thời | `60` | `giây` | Quy đổi từ hạn giữ chỗ 1 giờ của Geng & Cassandras `[1]` về thời gian di chuyển trên sàn mô hình |
| 10 | Tầm phát hiện chỉnh cho cảm biến IR ô đỗ | `~7,0` | `cm` | Chiều sâu lòng ô mô hình 1:64 là `7,5 cm`, cảm biến gắn vách sau nên chỉnh `7,0 cm` phủ trọn thân xe |
| 11 | Ba ngưỡng khoảng cách dẫn dừng gốc | `90 / 60 / 30` | `cm` | Kế thừa bộ 3 mốc khoảng cách an toàn công bố của thiết bị dẫn dừng Swann `[14]` |
| 12 | Bộ trọng số hàm chi phí (`w1/w2/w3/w4`) | `350/350/150/150` | Phần nghìn | Ưu tiên cân bằng quãng lái và đi bộ, kiểm chứng đạt cực tiểu toàn cục qua quét 1.771 bộ (`--sweep`) |

---

# BƯỚC 3. LẬP KẾ HOẠCH DỰ ÁN VÀ PHÂN CÔNG CÔNG VIỆC

## 3.1. Xác lập ràng buộc dự án theo khung SMART

| Tiêu chí SMART | Nội dung cam kết của dự án ParkPilot |
|---|---|
| **S — Specific (Cụ thể)** | Thiết kế, chế tạo phần mềm lõi chuẩn MISRA-C, firmware vi điều khiển và mô hình bãi đỗ thu nhỏ tỉ lệ **1:64 gồm 6 ô chia 2 khu (Khu A: 3 ô, Khu B: 3 ô)** sử dụng 1 trung tâm ESP32 nối bus RS-485 với 2 nút STM32 Blue Pill, thực hiện đủ 5 chức năng HLR-1 đến HLR-5 |
| **M — Measurable (Đo được)** | Đánh giá bằng 6 thước đo định lượng: (1) Thời gian đáp ứng đèn `≤ 3 s`; (2) Tỉ lệ báo sai `< 1%`; (3) Phát hiện đỗ lệch `> 90%`; (4) Vượt qua `100%` bộ kiểm thử đơn vị & lỗi CRC 1–2 bit; (5) Giảm quãng đường trung bình so với đối chứng **G**; (6) Không sụt áp reset MCU khi 2 servo khởi động đồng thời |
| **A — Achievable (Khả thi)** | Toàn bộ linh kiện phổ thông sẵn có trong nước với tổng ngân sách vật tư **< 1.200.000 VNĐ** (thực tế BOM **880.000 VNĐ**); nhánh phần mềm có trình mô phỏng C99 trên máy tính chạy song song không phụ thuộc thời gian chờ giao linh kiện |
| **R — Relevant (Phù hợp)** | Bám sát đề cương học phần *Hệ thống nhúng và thiết kế giao tiếp*: kết hợp lập trình nhúng nhiều vi điều khiển khác kiến trúc (Xtensa ESP32 + ARM Cortex-M3 STM32), thiết kế giao tiếp có dây công nghiệp (RS-485, I2C, PWM/DMA), giao tiếp không dây (Wi-Fi/MQTT) và áp dụng chuẩn mã an toàn **MISRA-C** |
| **T — Time-bound (Có thời hạn)** | Hoàn thành toàn bộ từ khảo sát đến nghiệm thu trình diễn theo **lịch kế hoạch 25 ngày, từ 1/12 đến 25/12/2026**; việc chưa xong được ghi rõ ở cột thực tế của mục 3.2.3 |

---

## 3.2. Cấu trúc phân rã công việc (WBS), Hai nhánh song song và Lộ trình 1–25/12/2026

### 3.2.1. Chiến lược phát triển 2 nhánh song song và 3 giao diện chốt sớm

Để nhóm 4 người làm việc đồng thời trên cùng kho Git (`https://github.com/ifiloveyouwillyoulov/park-pilot`) mà không chặn tiến độ của nhau và không bị tê liệt trong thời gian chờ linh kiện về:
- **Nhánh Phần mềm & Mô phỏng (`sim/`):** Bắt đầu ngay từ Tuần 1 trên máy tính cá nhân, viết toàn bộ 5 mô-đun lõi bằng C99 thuần số nguyên và bộ kiểm thử tự động без phần cứng.
- **Nhánh Phần cứng, Firmware & Mô hình (`firmware/` + cơ khí):** Đặt mua linh kiện ngay đầu dự án (nằm trên **Đường tới hạn — Critical Path**), kiểm tra từng bo vi điều khiển, viết lớp trình điều khiển ngoại vi (HAL/Driver) dùng chung trực tiếp mã lõi từ `sim/`, sau đó lắp ghép lên sàn mô hình 1:64.

**Ba hợp đồng giao diện (Interface Contracts) bắt buộc chốt cứng ở cuối Tuần 1 trước khi tách 4 người làm song song:**
1. **Giao diện 1 — Khung truyền trên bus RS-485 (`sim/rs485_protocol.h`):** Thống nhất cấu trúc khung `7 + LEN` byte, mã lệnh `0x01 / 0x02 / 0x11`, thứ tự bit trong mỗi byte trạng thái ô và CRC-16 MODBUS (kết nối giữa mảng Truyền thông và mảng Nút cảm biến).
2. **Giao diện 2 — Kiểu dữ liệu trạng thái ô đỗ (`sim/slot_state.h`):** Thống nhất `enum slot_state_t` gồm 5 giá trị cố định `0..4` (`FREE`, `RESERVED`, `OCCUPIED`, `MISPARKED`, `OFFLINE`) dùng chung xuyên suốt từ FSM nút STM32 lên đồ thị điều phối trên ESP32.
3. **Giao diện 3 — Bảng quy hoạch chân GPIO & Mức điện áp (`03-PHAN-CUNG.md` & `config.h`):** Thống nhất sơ đồ chân ESP32, chân STM32 (`PA0–PA5`, `PA8–PA10`, `PB7`) và quy tắc cấp áp `3,3 V / 5 V` để mảng viết Firmware và mảng hàn/đấu dây khớp nhau 100%.

### 3.2.2. Kế hoạch tiến độ tổng thể theo tuần (4 tuần, 1–25/12/2026)

Lịch dưới đây là **khung kế hoạch** nhóm tổng hợp khi hoàn thiện hồ sơ ngày 28/12/2026. Ngày làm thật lấy từ nhật ký `01-TIEN-DO.md`, ghi riêng ở mục 3.2.3.

| Tuần kế hoạch | Đầu việc trọng tâm | Đầu ra | Tình trạng 28/12/2026 |
|---|---|---|---|
| **Tuần 1** (1–6/12) | Chọn đề tài; khảo sát song song sản phẩm, bài báo và kho GitHub | Danh sách nguồn có liên kết, 5 yêu cầu bậc cao | Xong |
| **Tuần 2** (7–13/12) | Chốt chỉ tiêu, 3 giao diện, bảng vật tư; đặt linh kiện; bắt đầu viết mã lõi | `rs485_protocol.h`, `slot_state.h`, sơ đồ chân (`03-PHAN-CUNG.md`) | Xong |
| **Tuần 3** (14–20/12) | Hoàn thành mã lõi, mô phỏng 30 xe, firmware ESP32 và 2 nút STM32; bắt đầu báo cáo | 29/29 ca kiểm thử, bảng so sánh với đối chứng **G**, 3 bản nạp | Xong |
| **Tuần 4** (21–25/12) | Thông bus, lắp cảm biến, đèn, cổng; gắn sàn; đo bốn chỉ tiêu; hoàn thiện báo cáo và slide | Mô hình chạy thông, số liệu đo, hồ sơ bảo vệ | Còn Khu B ô 1 và 3 bóng, MQTT, gắn sàn, 4 phép đo |

### 3.2.3. Kế hoạch từng việc và thực tế theo nhật ký

| Số | Việc | Người chính | Phối hợp | Kế hoạch | Thực tế theo nhật ký | Tình trạng 28/12 |
|---|---|---|---|---|---|---|
| 1 | Xác định nhu cầu, chọn đề tài | **Minh** | Hy, Lâm, Hiệp | 1–3/12 | Chốt đề tài 11/12 | Xong |
| 2 | Khảo sát sản phẩm thương mại | **Hiệp** | Minh | 2–6/12 | 12–14/12, bổ sung 28/12 | Xong |
| 3 | Khảo sát bài báo khoa học | **Minh** | Hy, Lâm | 3–8/12 | 13/12, bổ sung 28/12 | Xong |
| 4 | Khảo sát, tái hiện kho GitHub | **Hy** | Lâm | 5–9/12 | 13/12, bổ sung 28/12 | Xong |
| 5 | Chốt chỉ tiêu, 3 giao diện, bảng vật tư | **Lâm** | Minh, Hy, Hiệp | 8–11/12 | 12–14/12, chốt 6 ô 20/12 | Xong |
| 6 | Đặt mua, nhận linh kiện | **Hiệp** | Minh | 9–16/12 | Có bo để nạp từ 20/12 | Xong |
| 7 | Viết mã lõi và 29 ca kiểm thử | **Lâm** | Hy, Minh | 10–16/12 | 14–15/12 | Xong |
| 8 | Mô phỏng, quét trọng số | **Minh** | Lâm | 14–18/12 | 14–20/12 | Xong |
| 9 | Firmware ESP32 và 2 nút STM32 | **Minh** | Hy, Lâm, Hiệp | 16–20/12 | 20–27/12 | Xong |
| 10 | Nạp bo, thông bus nhiều nút | **Hy** | Minh | 18–21/12 | 20–27/12 | Xong |
| 11 | Lắp cảm biến và đèn từng ô | **Lâm** | Hiệp | 19–23/12 | Từ 22/12; Khu A xong 27/12 | Còn Khu B |
| 12 | OLED, cổng servo, dẫn dừng, MQTT | **Hiệp** | Lâm, Minh | 19–23/12 | 21–28/12 | Còn thử MQTT |
| 13 | Làm sàn 400 × 300 mm, gắn mạch | **Hiệp** | Hy, Lâm | 17–23/12 | Chưa gắn sàn | Chưa xong |
| 14 | Bốn phép đo trên mô hình | **Lâm** | Minh, Hy, Hiệp | 23–24/12 | Chưa đo | Chưa làm |
| 15 | Báo cáo, slide, kịch bản bảo vệ | **Minh** | Hy, Lâm, Hiệp | 14–25/12 | 14–28/12 | Xong bản 28/12 |

---

## 3.3. Phân công công việc chi tiết cho từng thành viên

> **Nguyên tắc phân công:** Biên giới phân công giữa 4 thành viên được thiết kế **trùng khít với biên giới kiến trúc mô-đun phần mềm và khối phần cứng** để mỗi thành viên làm chủ trọn vẹn một phân hệ từ khảo sát → tính toán thiết kế → viết mã / đấu mạch → viết ca kiểm thử và demo độc lập khi bảo vệ.

### 3.3.1. Bảng tổng hợp 4 gói công việc theo thành viên

| Vị trí / Gói việc | Họ và tên — MSSV *(điền chốt)* | Chức danh / Mảng phụ trách chính | Mô-đun phần mềm & Khối phần cứng chịu trách nhiệm | Công cụ / Lệnh kiểm chứng độc lập |
|---|---|---|---|---|
| **Thành viên 1** | **Lê Tuấn Minh** — `202414936` *(Nhóm trưởng)* | **Điều phối thuật toán, Kiến trúc tổng thể & Tích hợp hệ thống** *(Vai trò C)* | `sim/park_graph.c/.h`, `sim/allocator.c/.h`, `sim/sim_main.c`, `sim/scenario.h`, `firmware/src/esp32_master/main.cpp`, `gate.cpp`; quản trị kho Git | `./sim`, `./sim --random 1000`, `./sim --peak`, `./sim --sweep`, điều khiển cổng vào/ra ESP32 |
| **Thành viên 2** | **Võ Phan Phượng Hy** — `202414919` | **Giao thức truyền thông nối tiếp & Mạng chủ–tớ RS-485** *(Vai trò A)* | `sim/rs485_protocol.c/.h`, `sim/bus_node.c/.h`, `firmware/src/esp32_master/bus_master.cpp`; bus UART đa điểm Open-Drain 3,3 V | `make test` (nhóm RS-485 & bus_node: 16/16 ca), `./sim --bus` (vét cạn 3.240 lỗi bit), log bus thật |
| **Thành viên 3** | **Vũ Thành Lâm** — `202414929` | **Xử lý tín hiệu cảm biến, Máy trạng thái FSM, Driver định thời & MISRA-C** *(Vai trò B)* | `sim/slot_state.h`, `sim/slot_fsm.c/.h`, `sim/test_all.c`, `firmware/src/bluepill_node/*` (`main.cpp`, `ws2812.cpp/.h`), `firmware/src/esp32_master/guide.cpp` (VL53L0X) | `make test` (nhóm FSM: 7/7 ca), `./sim --fsm --noise 20`, kiểm tra SWD/ST-Link & thanh đèn WS2812 |
| **Thành viên 4** | **Trần Minh Hiệp** — `202414909` | **Thiết kế phần cứng, Nguồn & Khớp mức áp, Mô hình cơ khí 1:64, Hiển thị & MQTT** *(Vai trò D)* | `03-PHAN-CUNG.md`, `firmware/src/esp32_master/config.h`, `display.cpp` (OLED/LCD I2C), `telemetry.cpp` (Wi-Fi/MQTT); mạng nguồn 5 V tách nhánh & sàn mô hình 6 ô | Đo đồng hồ vạn năng (nguồn/sụt áp/chia áp), quét bus I2C, kiểm tra bản tin JSON trên MQTT Broker |

---

### 3.3.2. Danh sách gạch đầu việc cụ thể của từng thành viên (Checklist chi tiết)

#### 1. Gói công việc Thành viên 1 — **Lê Tuấn Minh (`202414936` — Nhóm trưởng · Vai trò C)**
*(Mảng: Kiến trúc hệ thống, Đồ thị bãi đỗ, Thuật toán phân bổ & giữ chỗ, Điều khiển cổng trung tâm và Quản lý tích hợp)*

- **Khảo sát & Yêu cầu kỹ thuật (Bước 1 – 2):**
  - [ ] Phân tích chuyên sâu bài báo chính *Geng & Cassandras (IEEE Trans. ITS 2013)* `[1]` và bài báo *Bo Li et al. (PLOS ONE 2017)* `[3]`; rút trích cấu trúc chuẩn hóa đa thuộc tính, cơ chế giữ chỗ có thời hạn và định nghĩa chính xác phương án đối chứng **G**.
  - [ ] Tổng hợp 5 yêu cầu bậc cao (HLR-1 đến HLR-5), xây dựng công thức hàm chi phí 4 thành phần và bảng ràng buộc dự án theo khung SMART.
- **Thiết kế & Tính toán (Bước 4 – 6):**
  - [ ] Thiết kế sơ đồ khối kiến trúc 4 tầng / 7 mô-đun, lưu đồ vòng lặp chính của bộ điều khiển trung tâm và lưu đồ thuật toán cấp phát chỗ đỗ + giữ chỗ 60 giây.
  - [ ] Đo đạc mặt bằng bản vẽ sàn 6 ô (2 khu × 3 ô) để lập ma trận khoảng cách số nguyên `D_DRIVE = {18, 28, 38, 54, 66, 78} cm`, `D_WALK = {44, 30, 18, 16, 30, 48} cm`, mảng độ khó sát cột `HARD = {1, 0, 0, 0, 0, 1}` và phân nhánh `BRANCH = {0, 0, 0, 1, 1, 1}`.
  - [ ] Thực hiện khảo sát tối ưu hóa toàn cục `./sim --sweep` trên **1.771 tổ hợp trọng số** (bước 50/1000) để lựa chọn và chứng minh tính tối ưu của bộ trọng số mặc định `350 / 350 / 150 / 150`.
- **Triển khai mã nguồn & Phần cứng/Firmware (Bước 5 – 7):**
  - [ ] Viết mô-đun đồ thị bãi đỗ `sim/park_graph.h/.c` (`pg_init`, `pg_reserve`, `pg_drop_reservation`, `pg_tick` đếm lùi hạn giữ chỗ mỗi giây).
  - [ ] Viết mô-đun điều phối `sim/allocator.h/.c` tuân thủ chuẩn **MISRA-C** (`alloc_cost` nhân hệ số `1000` thuần `int32_t`, `alloc_choose` cài đặt song song cả `POLICY_PARKPILOT` và `POLICY_G`).
  - [ ] Xây dựng khung mô phỏng đánh giá `sim/sim_main.c`, `sim/scenario.h` (kịch bản cố định 30 xe, `--random 1000`, `--peak`, `--sweep`, xuất nhật ký vẽ biểu đồ `sim/sim_chart.png`).
  - [ ] Viết logic điều phối trung tâm và điều khiển 2 servo thanh chắn cổng vào/ra trên ESP32 (`firmware/src/esp32_master/main.cpp`, `gate.cpp`, xung LEDC PWM 50 Hz `667 µs / 1.667 µs`).
  - [ ] Quản trị kho Git chung (`main`, phân nhánh, review gộp code không xung đột) và điều phối tích hợp liên thông giữa 3 bo vi điều khiển.
- **Kiểm thử & Nghiệm thu bàn giao (Bước 7):**
  - [ ] Viết và chạy đạt **6/6 ca kiểm thử** nhóm `allocator & park_graph` trong `sim/test_all.c`.
  - [ ] Xuất bảng đối sánh định lượng ParkPilot vs. Đối chứng G và kiểm chứng đóng/mở thanh chắn cổng tự động (khóa cổng khi bãi đầy).

---

#### 2. Gói công việc Thành viên 2 — **Võ Phan Phượng Hy (`202414919` — Vai trò A)**
*(Mảng: Giao thức khung nhị phân RS-485, Kiểm lỗi CRC-16 MODBUS, Cơ chế hỏi đáp Chủ–Tớ và An toàn mất liên lạc)*

- **Khảo sát & Yêu cầu kỹ thuật (Bước 1 – 2):**
  - [ ] Khảo sát sâu kho mã nguồn mở `aymanmali/smart-parking-guidance-system` (MIT) `[5]`; tải mã gốc, biên dịch kiểm chứng với `clang -Wall -Wextra -Werror -std=c99` và chạy bộ 3 ca test gốc.
  - [ ] Phát hiện và lập hồ sơ kỹ thuật cho lỗ hổng thiếu chiều truyền ngược (thiếu hàm `encode` đóng gói khung tại nút) và cơ chế fallback mất liên lạc 15 giây; đặc tả tốc độ bus `115.200 bps`, trở kết cuối `120 Ω` và thời gian vòng quét `≤ 50 ms`.
- **Thiết kế & Tính toán (Bước 4 – 6):**
  - [ ] Thiết kế đặc tả khung truyền nhị phân `7 + LEN` byte (`0xAA 0x55 | ADDR | CMD | LEN | PAYLOAD | CRC_LO | CRC_HI`) và quy ước đóng gói bit trong khung trả lời `CMD_STATUS (0x11)` (2 bit cảm biến thô + 2 bit trạng thái FSM + 3 bit phản hồi màu đèn hiện tại).
  - [ ] Tính toán ngân sách thời gian truyền khung ở `115.200 bps` (8N1), xác định ngưỡng timeout chờ phản hồi mỗi nút (`20 ms`) và cơ chế tự động phát lại lệnh `CMD_SET_LED (0x02)` khi màu đèn nút báo về lệch với màu trung tâm yêu cầu.
  - [ ] So sánh lựa chọn giao tiếp nội bộ **RS-485 vi sai bán song công** với các phương án Wi-Fi từng nút, I2C kéo dài và UART TTL đơn cực.
- **Triển khai mã nguồn & Phần cứng/Firmware (Bước 5 – 7):**
  - [ ] Viết mô-đun giao thức `sim/rs485_protocol.h/.c` tuân thủ chuẩn **MISRA-C**: hàm tính `spg_crc16_modbus` (đa thức `0xA001`), hàm tự bổ sung `spg_encode_frame` và bộ giải mã kiểm lỗi `spg_decode_frame` (`SPG_ERR_MAGIC`, `SPG_ERR_LEN`, `SPG_ERR_CRC`).
  - [ ] Viết mô-đun giao tiếp chủ–tớ `sim/bus_node.h/.c`: xử lý khung tại nút (`node_on_frame`), vòng nhận phản hồi tại trung tâm (`master_on_reply`, bảo toàn trạng thái `SLOT_RESERVED` khi nút báo trống), tự đồng bộ lại đèn (`master_led_frame_needed`) và cặp hàm giám sát mất liên lạc 15 giây (`node_watchdog`, `master_watchdog`).
  - [ ] Viết trình điều khiển chủ bus RS-485 trên ESP32 (`firmware/src/esp32_master/bus_master.cpp`, điều khiển UART2 `GPIO17/16` + chân hướng `DE/RE GPIO4`) và luồng trả lời khung trên STM32 (`USART1 PA9/PA10 + PA8`).
  - [ ] Đấu nối và kiểm tra lớp vật lý bus UART đa điểm Open-Drain `3,3 V`: `GPIO17` → `PB11` (Khu A) + `PA10` (Khu B), gộp `PB10` + `PA9` → `GPIO16` (bật kéo lên), chung `GND`; không lắp `MAX485` và trở `120 Ω` trên mô hình 1:64.
- **Kiểm thử & Nghiệm thu bàn giao (Bước 7):**
  - [ ] Viết và chạy đạt **16/16 ca kiểm thử** (`8/8` cho `rs485_protocol` + `8/8` cho `bus_node`) trong `sim/test_all.c`.
  - [ ] Xây dựng chế độ kiểm chứng `./sim --bus` quét vét cạn toàn bộ tổ hợp đảo 1 bit và 2 bit trên khung 10 byte (đạt **3.240/3.240 = 100%**), đồng thời đo kiểm chu kỳ hỏi đáp thực tế (~4 ms khi đủ 2 nút) và thử rút cáp kiểm chứng báo `OFFLINE` sau đúng 15 giây trên mạch thật.

---

#### 3. Gói công việc Thành viên 3 — **Vũ Thành Lâm (`202414929` — Vai trò B)**
*(Mảng: Xử lý cảm biến hồng ngoại, Lọc nhiễu trung vị, Máy trạng thái ô đỗ FSM, Driver định thời WS2812/VL53L0X và Tuân thủ MISRA-C)*

- **Khảo sát & Yêu cầu kỹ thuật (Bước 1 – 2):**
  - [ ] Phân tích bài báo lớp cảm biến *Mohandes et al. (IET ITS 2019)* `[2]` và các bài về cảm biến `[18]`, `[19]`, `[23]`–`[25]`, `[31]`–`[33]`, khảo sát nhóm sản phẩm dẫn dừng *Swann / Hella / Mazda 3* `[13, 14]` và phân tích thiếu sót lọc nhiễu của kho `adwar1209/iot-smart-parking-esp32` `[4]`.
  - [ ] Xác lập bộ quy tắc chuyển trạng thái 5 trạng thái của ô đỗ, các ngưỡng lọc nhiễu (`win = 3/5` mẫu, trễ ổn định `2.000 ms` cho vào/ra, `5.000 ms` cho đỗ lệch), ngưỡng dẫn dừng 3 vùng và phạm vi áp dụng chuẩn **MISRA-C**.
- **Thiết kế & Tính toán (Bước 4 – 6):**
  - [ ] Thiết kế sơ đồ chuyển trạng thái hữu hạn (FSM 5 trạng thái) của một ô đỗ kèm cơ chế xóa bộ đếm `pending` chống cộng dồn nhiễu khi người đi bộ đi chậm qua ô.
  - [ ] Tính toán hình học bố trí 2 cảm biến IR trên một ô đỗ tỉ lệ 1:64 (chiều sâu `7,5 cm`, tầm chỉnh `~7,0 cm`, khoảng cách tâm `24 mm`, góc mở `35°` → tính độ chồng vùng quét `4,7 cm` và giải pháp ống thu hẹp chùm tia `15 mm`).
  - [ ] Tính toán thanh ghi định thời `TIM4` + `DMA1_Channel7` ở xung nhịp `72 MHz` trên STM32F103 để phát chuỗi xung **WS2812 800 kHz** (`ARR = 89`, độ rộng bit `0` / bit `1` tương thích cả WS2812B lẫn WS2818, thời gian chốt `RESET ≥ 300 µs`).
- **Triển khai mã nguồn & Phần cứng/Firmware (Bước 5 – 7):**
  - [ ] Định nghĩa giao diện chung `sim/slot_state.h` và viết mô-đun `sim/slot_fsm.h/.c` (`slot_init`, bộ lọc biểu quyết trung vị `median_win`, máy trạng thái `slot_tick`) đạt chuẩn **MISRA-C**.
  - [ ] Tổng hợp và duy trì bộ kiểm thử tự động `sim/test_all.c` (**29 ca kiểm thử**) cùng chế độ mô phỏng nhiễu cảm biến `./sim --fsm` trong `sim/sim_demo.c`.
  - [ ] Viết toàn bộ firmware nút khu vực STM32 Blue Pill (`firmware/src/bluepill_node/main.cpp`, `ws2812.h/.cpp`): đọc 6 kênh IR `PA0–PA5` mỗi 500 ms (`SLOT_TICK_MS`), chạy FSM 3 ô, phát DMA ra chuỗi bóng WS2812B trên `PB7` (5 hiệu ứng màu + tự kiểm tra R–G–B khi khởi động), đèn nhịp tim `PC13` (1 Hz / 5 Hz) và Independent Watchdog `IWDG 4 s`.
  - [ ] Viết mô-đun đọc cảm biến laser `VL53L0X` qua I2C và điều khiển đèn dẫn dừng 3 vùng (`firmware/src/esp32_master/guide.cpp`).
- **Kiểm thử & Nghiệm thu bàn giao (Bước 7):**
  - [ ] Kiểm tra rà soát tuân thủ **MISRA-C** trên 3 mô-đun lõi (không số thực, không cấp phát động, không đệ quy, ép kiểu tường minh, biên dịch sạch `-Wall -Wextra -Werror -std=c99`).
  - [ ] Chạy kiểm chứng `./sim --fsm` trên 1.000 lượt có nhiễu 2% (xác nhận trễ TB `2.005 ms ≤ 3 s`, báo sai `0,0%`), kiểm tra thanh ghi `TIM4/DMA1` qua ST-Link SWD và căn chỉnh biến trở thực tế cho 12 cảm biến IR ở cự ly 7 cm.

---

#### 4. Gói công việc Thành viên 4 — **Trần Minh Hiệp (`202414909` — Vai trò D)**
*(Mảng: Khảo sát sản phẩm & linh kiện, Tính toán nguồn & khớp mức áp, Lắp ráp cơ khí mô hình 1:64, Màn hình cổng I2C và Giám sát MQTT)*

- **Khảo sát & Yêu cầu kỹ thuật (Bước 1 – 2):**
  - [ ] Thực hiện khảo sát chi tiết **3 phân khúc sản phẩm thương mại** (Park Agility, INDECT, Hikvision, Entry2Exit, Kyosis, Omnitec, Swann, Hella/Mazda 3) và 7 sản phẩm bổ sung `[39]`–`[45]`; lập bảng đối sánh công nghệ, thông số và chi phí.
  - [ ] Khảo sát bảng vật tư (BOM) và thiết kế PCB công nghiệp của kho `aymanmali` `[5]`; xây dựng chỉ tiêu năng lượng, cơ khí ngoại quan (`400 × 300 mm`, `< 1,5 kg`) và môi trường hoạt động.
- **Thiết kế & Tính toán (Bước 4 – 6):**
  - [ ] Tính toán ngân sách dòng tiêu thụ toàn hệ thống ở chế độ tĩnh và chế độ đỉnh tải (`~2,4 A` khi 2 servo khởi động đồng thời), chọn nguồn `5 V – 3 A` (dự phòng `1,25×`), thiết kế sơ đồ tách **2 nhánh nguồn 5 V độc lập chung GND** và tính chọn hệ thống tụ lọc (`470 µF`, `1.000 µF`, `100 nF`).
  - [ ] Phân tích và tính toán **3 mạch khớp mức điện áp logic 5 V ↔ 3,3 V**: (1) đường `RO` từ RS-485 về ESP32 (dùng `MAX3485 3,3 V` hoặc cầu chia áp `1 kΩ / 2 kΩ`), (2) đường dữ liệu `3,3 V` từ STM32 lên bóng WS2812B `5 V` (dự phòng đệm `74AHCT125` hoặc open-drain + trở 1 kΩ; thực nghiệm 22/12 nối thẳng `PB7` chạy đúng), (3) cấp nguồn `3,3 V` cho toàn bộ 14 cảm biến IR LM393 do `PA0–PA7` của STM32F103 không chịu được 5 V.
  - [ ] Quy hoạch bảng sơ đồ chân chi tiết cho Vietduino ESP32 và 2 bo STM32 Blue Pill (loại trừ các chân cấm: chân Flash `GPIO6–11`, chân Strapping `GPIO0/2/12/15`, chân chỉ vào `GPIO34–39`, chân JTAG `PA13–15/PB3–4`); lập bảng đối chiếu linh kiện bảo vệ công nghiệp vs. mô hình học tập.
- **Triển khai mã nguồn & Phần cứng/Firmware (Bước 5 – 7):**
  - [ ] Mua sắm, kiểm tra thông số linh kiện đầu vào và biên soạn tài liệu kỹ thuật phần cứng `03-PHAN-CUNG.md` cùng tệp cấu hình chân `firmware/src/esp32_master/config.h`.
  - [ ] Viết mô-đun hiển thị biển báo cổng tự động nhận diện màn hình OLED `SSD1306 (0x3C)` hoặc `LCD 16×2 (0x27)` trên bus I2C (`firmware/src/esp32_master/display.cpp`), chỉ làm tươi khi số ô trống thay đổi.
  - [ ] Viết mô-đun giám sát từ xa `firmware/src/esp32_master/telemetry.cpp`: đóng gói bản tin JSON trạng thái toàn bãi (`parkpilot/status`), cảnh báo đỗ lệch/mất nút (`parkpilot/alert`) và cờ sống *Last Will* (`parkpilot/online`) qua Wi-Fi/MQTT theo nguyên tắc *chỉ gửi khi có thay đổi*.
  - [ ] Chế tạo sàn mô hình cơ khí tỉ lệ 1:64 (nền xám đậm, vạch kẻ ô trắng, thành chắn sáng 20 mm, tấm trình diễn dẫn dừng riêng), đi dây nguồn/bus gọn gàng và gắn nhãn định danh phần cứng cho 2 bo STM32 Khu A / Khu B.
- **Kiểm thử & Nghiệm thu bàn giao (Bước 7):**
  - [ ] Đo kiểm thực tế bằng đồng hồ vạn năng mức áp tại tất cả các nhánh nguồn và 3 điểm khớp áp trước và trong khi cho 2 servo quay toàn tải.
  - [ ] Kiểm chứng hiển thị I2C tại cổng, bản tin JSON trên MQTT Broker và phối hợp thực hiện bộ 4 phép đo vật lý nghiệm thu trên mô hình hoàn chỉnh.

---

### 3.3.3. Ma trận trách nhiệm (RACI) của 4 thành viên xuyên suốt các bước

*(Quy ước: **R — Responsible**: Trực tiếp thực hiện chính; **A — Accountable**: Chịu trách nhiệm rà soát/chốt đầu ra; **C — Consulted**: Phối hợp cung cấp thông số; **I — Informed**: Nhận kết quả để dùng)*

| Hạng mục công việc theo quy trình | Lê Tuấn Minh (C) | Võ Phan Phượng Hy (A) | Vũ Thành Lâm (B) | Trần Minh Hiệp (D) |
|---|---|---|---|---|
| **Bước 1:** Khảo sát 3 phân khúc sản phẩm thương mại & BOM tham chiếu | C | I | C | **R / A** |
| **Bước 1:** Khảo sát 25 công trình khoa học & 16 kho mã nguồn mở (biên dịch tái hiện kho `[5]`) | **R / A** *(điều phối)* | **R** *(16 kho, bài về truyền thông)* | **R** *(bài về cảm biến)* | C |
| **Bước 2:** Chốt đặc tả I/O, 12 ngưỡng SPEC & ràng buộc dự án | **A / R** | C *(Thông số bus)* | **R** *(FSM, MISRA-C)* | **R** *(Nguồn, Cơ khí)* |
| **Bước 3:** Lập kế hoạch, chốt 3 giao diện (`slot_state`, `rs485`, `pinout`) & kho Git | **R / A** | **R** *(Giao diện 1)* | **R** *(Giao diện 2)* | **R** *(Giao diện 3)* |
| **Bước 4:** Thiết kế sơ đồ khối phần cứng, kiến trúc 4 tầng & cấu trúc dữ liệu | **R / A** | C | C | **R** *(Sơ đồ khối HW)* |
| **Bước 5:** Tính toán nguồn, khớp áp 5V/3,3V, định thời Timer/DMA & chọn linh kiện | C | **R** *(Tính bus)* | **R** *(Hình học IR, DMA)* | **R / A** *(Nguồn, BOM)* |
| **Bước 6:** So sánh phương án phần cứng tối ưu & quét 1.771 bộ trọng số (`--sweep`) | **R / A** *(Thuật toán)* | C | C | **R** *(Phần cứng)* |
| **Bước 7:** Kiểm thử mô phỏng (`29/29 test`, `--bus`, `--fsm`, `--random`) | **R / A** (`allocator`) | **R** (`rs485`, `bus`) | **R** (`fsm`, `test_all`) | I |
| **Bước 7:** Nạp firmware 3 bo, lắp ráp mô hình 1:64 & đo kiểm thực nghiệm vật lý | **R** *(Cổng, tích hợp)* | **R** *(Bus RS-485 thật)* | **R** *(12 IR, WS2812, ToF)* | **R / A** *(Nguồn, Sàn, MQTT)* |

---

### 3.3.4. Bảng bàn giao sản phẩm theo tệp cụ thể, hạn hoàn thành và trạng thái nghiệm thu

> **Quy tắc phối hợp khảo sát & bàn giao:** Cả **4 thành viên** đều trực tiếp tham gia khảo sát sản phẩm thương mại và bài báo/kho mã nguồn mở gắn với phân hệ mình phụ trách ở Bước 1, sau đó chịu trách nhiệm bàn giao **tệp mã nguồn / hồ sơ cụ thể** trên kho Git chung (`https://github.com/ifiloveyouwillyoulov/park-pilot`) theo hạn trong lịch kế hoạch 1–25/12:

| Thành viên — MSSV | Hạng mục sản phẩm bàn giao | Tệp bàn giao cụ thể trong kho `park-pilot` | Hạn theo kế hoạch | Trạng thái & Kết quả nghiệm thu |
|---|---|---|---|---|
| **Lê Tuấn Minh**<br>`202414936`<br>*(Nhóm trưởng · Vai trò C)* | 1. Khảo sát thuật toán & Tổng hợp quy trình 9 bước<br>2. Đồ thị bãi 6 ô, Hàm chi phí MADM `int32_t` & Giữ chỗ 60 s<br>3. Khung mô phỏng 30 xe / 1.000 kịch bản / 1.771 sweep<br>4. Firmware trung tâm ESP32, cổng Servo & Quản trị Git | - `06-QUY-TRINH-9-BUOC.md`, `01-TIEN-DO.md`<br>- `sim/park_graph.h/.c`, `sim/allocator.h/.c`<br>- `sim/scenario.h`, `sim/sim_main.c`, `sim/sim_chart.png`<br>- `firmware/src/esp32_master/main.cpp`, `gate.cpp`, `app.h` | 8/12<br>16/12<br>16/12<br>23/12 | **Hoàn thành** (Chốt 5 HLR, `FR/NFR`)<br>**Hoàn thành** (`6/6` unit test PASS)<br>**Hoàn thành** (`-3,5%` quãng đường vs G)<br>**Hoàn thành** (Đã nạp ESP32 & cân Servo) |
| **Võ Phan Phượng Hy**<br>`202414919`<br>*(Vai trò A)* | 1. Khảo sát & biên dịch tái hiện kho `aymanmali` (MIT)<br>2. Giao thức RS-485 (`spg_encode_frame`, CRC-16 `0xA001`)<br>3. Giao tiếp chủ–tớ 2 chiều, tự sửa lỗi đèn & watchdog 15 s<br>4. Driver chủ bus ESP32 & bus UART đa điểm Open-Drain `3,3 V` | - `01-TIEN-DO.md`, `03-PHAN-CUNG.md`<br>- `sim/rs485_protocol.h/.c`<br>- `sim/bus_node.h/.c`<br>- `firmware/src/esp32_master/bus_master.cpp` | 9/12<br>16/12<br>16/12<br>21/12 | **Hoàn thành** (`3/3` test gốc `0x4B37`)<br>**Hoàn thành** (`8/8` test + `3.240/3.240` lỗi bit)<br>**Hoàn thành** (`8/8` test tích hợp chủ–tớ)<br>**Hoàn thành** (2 nút chung bus `~4 ms`) |
| **Vũ Thành Lâm**<br>`202414929`<br>*(Vai trò B)* | 1. Khảo sát cảm biến (`Mohandes`, `adwar1209`, `Swann/Hella`)<br>2. Lọc trung vị `3/5 mẫu` & FSM 5 trạng thái (`2 s / 5 s`)<br>3. Bộ kiểm thử tự động 29 ca & mô phỏng nhiễu cảm biến<br>4. Firmware nút STM32, DMA WS2812 `800 kHz` & ToF `VL53L0X` | - `06-QUY-TRINH-9-BUOC.md` (Mục FSM & MISRA-C)<br>- `sim/slot_state.h`, `sim/slot_fsm.h/.c`<br>- `sim/test_all.c`, `sim/sim_demo.c`<br>- `firmware/src/bluepill_node/main.cpp`, `ws2812.h/.cpp`, `guide.cpp` | 8/12<br>16/12<br>16/12<br>23/12 | **Hoàn thành** (Chốt `FR01, FR02, FR07`)<br>**Hoàn thành** (`7/7` test FSM, 100% MISRA-C)<br>**Hoàn thành** (`29/29 PASS`, `0,0%` báo sai)<br>**Hoàn thành** (Nạp 2 bo 128 KB & đo SWD) |
| **Trần Minh Hiệp**<br>`202414909`<br>*(Vai trò D)* | 1. Khảo sát 16 sản phẩm & đối chiếu PCB/BOM<br>2. Thiết kế nguồn `5V–3A` tách 2 nhánh, 3 mạch khớp áp & sơ đồ chân<br>3. Firmware tự nhận màn hình I2C & Telemetry MQTT (*Last Will*)<br>4. Gia công sàn mô hình 1:64 (`400 × 300 mm`) & đo kiểm nguồn | - `03-PHAN-CUNG.md`, `esp32_master/config.h`<br>- `firmware/src/esp32_master/display.cpp`, `telemetry.cpp`<br>- Mô hình vật lý 6 ô + ô trình diễn dẫn dừng | 6/12<br>11/12<br>23/12<br>24/12 | **Hoàn thành** (Đủ 16 sản phẩm + link)<br>**Hoàn thành** (BOM `880.000 đ`, bảo vệ `PA0–5`)<br>**Hoàn thành** phần OLED; MQTT đã viết mã, chưa thử với broker<br>**Đang thực hiện** (servo trên bàn thử `0` lần `BROWNOUT_RST`; chưa gắn sàn, chưa đo sụt áp) |

### 3.3.5. Phân công theo người và theo tuần

| Thành viên | Tuần 1 (1–6/12) | Tuần 2 (7–13/12) | Tuần 3 (14–20/12) | Tuần 4 (21–25/12) | Tệp chịu trách nhiệm |
|---|---|---|---|---|---|
| **Lê Tuấn Minh**<br>`202414936`<br>Nhóm trưởng, vai trò C | Chốt đề tài; bài báo về điều phối [1], [3], [16], [21], [22], [27], [28] | Giao diện dữ liệu ô; viết park_graph, allocator | Mô phỏng 30 xe, quét 1.771 bộ trọng số; firmware ESP32 | Tích hợp; đo 100 lượt vào ra; gộp báo cáo và slide | `sim/park_graph, allocator, sim_main; esp32_master/main.cpp, gate.cpp` |
| **Võ Phan Phượng Hy**<br>`202414919`<br>Vai trò A, truyền thông | Tìm kho GitHub [4], [5], [46]–[59]; bài [17], [20], [26], [29], [30], [34] | Tái hiện kho MIT; chốt khung truyền; viết rs485_protocol | Viết bus_node, vòng hỏi đáp; nạp bo | Thông bus 2 nút; đo độ trễ đèn bằng video 60 khung/giây | `sim/rs485_protocol, bus_node; esp32_master/bus_master.cpp` |
| **Vũ Thành Lâm**<br>`202414929`<br>Vai trò B, cảm biến | Bài báo cảm biến [2], [18], [19], [23]–[25], [31]–[33], [38] | Bảng chỉ tiêu; viết slot_fsm, bộ lọc trung vị | 29 ca kiểm thử, hồ sơ MISRA-C; firmware nút STM32 | Lắp IR và đèn từng ô; đo sai số dừng xe bằng thước kẹp | `sim/slot_fsm, test_all; bluepill_node/*, guide.cpp` |
| **Trần Minh Hiệp**<br>`202414909`<br>Vai trò D, phần cứng | Khảo sát 16 sản phẩm [6]–[14], [39]–[45]; mô hình tương tự [35]–[37] | Bảng vật tư, sơ đồ chân; đặt mua linh kiện | Nhận hàng; bắt đầu làm sàn; nguồn 5 V hai nhánh | OLED, cổng servo, MQTT; gắn sàn; đo dòng và sụt áp | `03-PHAN-CUNG.md; display.cpp, telemetry.cpp; sàn mô hình` |

---

# BƯỚC 4. THIẾT KẾ SƠ ĐỒ KHỐI VÀ KIẾN TRÚC HỆ THỐNG

## 4.1. Sơ đồ khối phần cứng phân tán tổng thể

Hệ thống sử dụng kiến trúc điều khiển phân tán hai cấp nối qua **1 trục bus nối tiếp đa điểm cực máng hở (`Open-Drain Multi-Drop UART 3,3 V`, `115.200 bps` — bỏ mô-đun trung gian `TTL ↔ RS-485` trên mô hình `1:64`, mang nguyên vẹn khung nhị phân chuẩn `CRC-16/MODBUS`)**:
- **Cấp nút hiện trường (2 bo STM32F103C8T6 Blue Pill — Khu A `addr = 1`, Khu B `addr = 2`):** Thu thập trực tiếp 12 cảm biến hồng ngoại của 6 ô đỗ (6 kênh/nút), chạy lọc nhiễu trung vị và máy trạng thái cục bộ, đồng thời phát xung DMA điều khiển 3 bóng WS2812B rời mỗi nút (1 bóng/ô).
- **Cấp điều khiển trung tâm (1 bo Vietduino ESP32 — Chủ bus):** Thực hiện vòng quét hỏi–đáp các nút trên bus nối tiếp đa điểm (`~4 ms/vòng`), quản lý đồ thị bãi đỗ, chạy hàm chi phí chỉ định ô + giữ chỗ 60 giây, điều khiển cụm cổng vào/ra (2 cảm biến IR cổng + 2 servo SG90 đối xứng), hiển thị biển báo + mũi tên lớn `32×32` trên `OLED I2C`, xử lý dẫn dừng đèn giao thông 3 vùng bằng cảm biến laser `VL53L0X` và đẩy dữ liệu sự kiện lên tầng giám sát qua Wi-Fi/MQTT.

```mermaid
flowchart TB
    subgraph PWR["KHỐI NGUỒN 5V - 3A (TÁCH 2 NHÁNH, CHUNG STAR-GND)"]
        P1["Nhánh 5V #1 (Logic, Cảm biến, WS2812B)<br/>+ Tụ lọc 470µF / 1000µF / 100nF"]
        P2["Nhánh 5V #2 (Cơ cấu chấp hành)<br/>Nuôi riêng 2 động cơ Servo SG90"]
    end

    subgraph NODEA["NÚT KHU A — STM32F103 Blue Pill (ADDR = 1, node_a_u3)"]
        IRA["6 × Cảm biến IR (Ô 0, 1, 2)<br/>Cấp 3,3V → PA0..PA5"] --> MCUA["STM32F103C8T6<br/>Lọc trung vị + FSM 3 ô<br/>IWDG 4s + Nhịp tim PC13"]
        MCUA -->|"PB7 (TIM4_CH2 + DMA), nối thẳng"| LEDA["3 bóng WS2812B rời #1<br/>(1 bóng/ô, 5 V)"]
    end

    subgraph MASTER["BỘ TRUNG TÂM — Vietduino ESP32 (CHỦ BUS)"]
        MCUM["ESP32-WROOM-32E (240 MHz)<br/>Quản lý bus (~4 ms) + Đồ thị bãi 6 ô<br/>Hàm chi phí MADM + Giữ chỗ 60s"]
        IRG["2 × Cảm biến IR Cổng vào/ra<br/>(3,3V → GPIO23, GPIO25)"] --> MCUM
        TOF["Cảm biến Laser ToF VL53L0X<br/>(I2C 0x29 — Bù -12mm, Trễ 4mm)"] -->|"I2C (GPIO21/22)"| MCUM
        MCUM -->|"I2C (GPIO21/22)"| OLED["Màn hình cổng OLED 0x3C<br/>(Số chỗ + Mũi tên 32×32 TRAI/PHAI)"]
        MCUM -->|"GPIO14 / 13 / 33"| SIGN["Đèn giao thông dẫn dừng 3 màu<br/>(Đỏ ≤22mm / Vàng ≤42mm / Xanh)"]
        MCUM -->|"LEDC PWM 50Hz (GPIO18, 19)"| SRV["2 × Servo SG90 đối xứng<br/>(Vào 667→1667µs / Ra 1667→667µs)"]
    end

    subgraph NODEB["NÚT KHU B — STM32F103 Blue Pill (ADDR = 2, node_b_od)"]
        IRB["6 × Cảm biến IR (Ô 3, 4, 5)<br/>Cấp 3,3V → PA0..PA5"] --> MCUB["STM32F103C8T6<br/>Lọc trung vị + FSM 3 ô<br/>IWDG 4s + Nhịp tim PC13"]
        MCUB -->|"PB7 (TIM4_CH2 + DMA), nối thẳng"| LEDB["3 bóng WS2812B rời #2<br/>(1 bóng/ô, 5 V)"]
    end

    subgraph CLOUD["TẦNG VẬN HÀNH & GIÁM SÁT"]
        MQTT["MQTT Broker & Web Dashboard<br/>(parkpilot/status, alert, online)"]
    end

    MCUM <==>|"Bus UART đa điểm Open-Drain 3,3V (D17→PB11, PB10_OD→D16, 115200 bps, CRC-16)"| MCUA
    MCUM <==>|"Bus UART đa điểm Open-Drain 3,3V (D17→PA10, PA9_OD→D16, 115200 bps, CRC-16)"| MCUB
    MCUM -.->|"Wi-Fi / JSON (Report-on-change)"| MQTT
    P1 -.-> NODEA & MASTER & NODEB
    P2 -.-> SRV
```

### Bảng phân bổ chỉ tiêu kỹ thuật cho từng khối chức năng

| Khối hệ thống | Chức năng đảm nhiệm | Chỉ tiêu chức năng của khối | Chỉ tiêu phi chức năng & Tài nguyên |
|---|---|---|---|
| **Khối Nút cảm biến (×2)** | Đọc cảm biến ô đỗ, lọc nhiễu, quản lý FSM cục bộ, phát màu WS2812, trả lời trung tâm | Đọc 6 kênh số mỗi `500 ms`; lọc trung vị 3/5 mẫu; phản hồi khung hỏi trong `< 10 ms` (thực tế `~2,5 ms`); tự chuyển đèn trắng mờ sau `15 s` mất bus | Dòng tiêu thụ `< 50 mA/bo` (chưa tính LED); dùng 6 GPIO vào, 1 USART, 1 kênh `TIM4 + DMA`, `IWDG 4 s` |
| **Khối Bus RS-485** | Truyền nhận khung nhị phân hai chiều giữa ESP32 và các nút khu vực | Hỗ trợ khung tối đa `71 byte` (khung trạng thái thực tế `10 byte`); phát hiện `100%` lỗi 1–2 bit bằng CRC-16 MODBUS | Tốc độ `115.200 bps 8N1`; cáp xoắn đôi A/B + GND chung; mở rộng tối thiểu `8–32 nút`; mô hình 1:64 chạy UART Open-Drain `3,3 V`, trở kết cuối `120 Ω` ở 2 đầu chỉ lắp ở Bước 8 |
| **Khối Trung tâm ESP32** | Chủ bus, cập nhật đồ thị bãi, cấp phát & giữ chỗ, điều khiển cổng, dẫn dừng, đẩy MQTT | Hoàn thành 1 vòng quét 2 nút trong `≤ 50 ms`; tính hàm chi phí 6 ô trong `< 10 ms`; tự thu hồi chỗ giữ sau `60 s` | Dòng đỉnh `< 240 mA` (khi phát Wi-Fi); dùng 1 UART, 1 I2C, 2 kênh LEDC PWM, Wi-Fi STA, `TWDT 8 s` |
| **Khối Hiển thị & Chấp hành** | Biển báo cổng, mũi tên hướng rẽ, đèn dẫn dừng 3 vùng và 2 thanh chắn servo | Cập nhật hiển thị trong `≤ 3 s` từ khi đổi trạng thái; khóa thanh chắn cổng vào khi số ô trống khả dụng `= 0` | Servo chạy trên nhánh 5 V riêng (`667–1.667 µs`); màn hình I2C chỉ ghi lại khi nội dung hiển thị thay đổi |

---

## 4.2. Sơ đồ khối luồng xử lý dữ liệu (Dataflow Diagram)

```mermaid
flowchart LR
    S_SLOT["12 × Cảm biến IR ô đỗ<br/>(Mức thô 0/1 mỗi 500 ms)"] --> MED["Bộ lọc trung vị<br/>(Cửa sổ 3 hoặc 5 mẫu)"]
    MED --> FSM["Máy trạng thái ô đỗ (FSM)<br/>(Ổn định 2s vào/ra, 5s đỗ lệch)"]
    FSM -->|"Đóng gói khung 0x11<br/>(CRC-16 MODBUS)"| BUS["Bus RS-485<br/>(Hỏi vòng & Watchdog 15s)"]
    BUS --> GRAPH["Bảng trạng thái & Đồ thị bãi<br/>(RAM ESP32: 6 ô, 2 nhánh)"]

    S_GATE["Cảm biến IR Cổng vào<br/>+ Loại xe"] --> ALLOC["Bộ chỉ định ô (Allocator)<br/>Hàm chi phí số nguyên 4 thành phần"]
    GRAPH --> ALLOC
    ALLOC -->|"Cấp ô j* & Giữ chỗ 60s"| GRAPH

    GRAPH -->|"Lệnh 0x02 khi lệch màu"| LED_OUT["2 × Thanh đèn WS2812<br/>(5 trạng thái màu)"]
    GRAPH -->|"Khi đổi số đếm"| DISP_OUT["Màn hình I2C Cổng<br/>+ Đèn mũi tên nút giao"]
    ALLOC -->|"Nếu tìm được j*"| GATE_OUT["Mở Servo Cổng vào<br/>(Tự hạ sau khi xe qua)"]
    GRAPH -->|"Chỉ khi có sự kiện đổi"| MQTT_OUT["Bản tin JSON MQTT<br/>(status / alert / online)"]

    S_TOF["Cảm biến VL53L0X<br/>(Khoảng cách mm mỗi 30 ms)"] --> GUIDE["Bộ phân vùng dẫn dừng<br/>(>90 / 30..90 / ≤30 cm quy đổi)"]
    GUIDE --> GUIDE_LED["Đèn dẫn dừng 3 màu<br/>(Xanh – Cam – Đỏ)"]
```

---

## 4.3. Kiến trúc phần mềm 4 tầng và 7 mô-đun chương trình

Phần mềm được phân tách thành **4 tầng trừu tượng** (Hiện trường → Truyền thông → Điều khiển → Vận hành) và hiện thực hóa thành **7 mô-đun độc lập**. Đặc biệt, **5 mô-đun lõi C99** đặt tại thư mục `sim/` được biên dịch chạy trực tiếp trên cả máy tính (để mô phỏng & unit test) lẫn nạp thẳng vào firmware ESP32 và STM32 thông qua script liên kết `firmware/add_core.py` (không sao chép nhân bản mã nguồn).

| STT | Tên mô-đun | Tầng kiến trúc | Tệp mã nguồn hiện thực | Nhiệm vụ kỹ thuật | Áp dụng MISRA-C |
|---|---|---|---|---|---|
| 1 | `rs485_protocol` | Truyền thông | `sim/rs485_protocol.h/.c` | Tính CRC-16 MODBUS, mã hóa (`spg_encode_frame`) và giải mã kiểm lỗi khung nhị phân (`spg_decode_frame`) | **Có (100%)** |
| 2 | `bus_master` / `bus_node` | Truyền thông | `sim/bus_node.h/.c`, `esp32_master/bus_master.cpp` | Quản lý vòng hỏi–đáp chủ tớ, đồng bộ sửa lỗi màu đèn, giám sát mất liên lạc 15 giây (`watchdog`) | Mã lõi C99 thuần số nguyên |
| 3 | `slot_fsm` | Hiện trường / Lõi | `sim/slot_state.h`, `sim/slot_fsm.h/.c` | Bộ lọc biểu quyết trung vị 3/5 mẫu và máy trạng thái 5 trạng thái có trễ xác nhận 2 s / 5 s | **Có (100%)** |
| 4 | `allocator` & `park_graph` | Điều khiển / Lõi | `sim/park_graph.h/.c`, `sim/allocator.h/.c` | Lưu trữ đồ thị bãi 6 ô, tính hàm chi phí số nguyên 4 thành phần, chính sách đối chứng G, giữ chỗ 60 s | **Có (100%)** |
| 5 | `sensor_io` & `guide` | Hiện trường | `bluepill_node/main.cpp`, `esp32_master/guide.cpp`, `gate.cpp` | Đọc GPIO cảm biến IR ô/cổng, đọc khoảng cách I2C `VL53L0X`, điều khiển dẫn dừng 3 vùng và PWM Servo cổng | Lớp HAL ngoại vi |
| 6 | `led_driver` | Hiện trường | `bluepill_node/ws2812.h/.cpp` | Phát chuỗi xung PWM 800 kHz không chặn CPU bằng `TIM4 + DMA1_Channel7` điều khiển chuỗi bóng WS2812B rời | Lớp Driver thanh ghi |
| 7 | `display` & `telemetry` | Điều khiển & Vận hành | `esp32_master/display.cpp`, `telemetry.cpp` | Tự nhận diện màn hình I2C (OLED/LCD), đóng gói JSON và duy trì kết nối Wi-Fi/MQTT (*report-on-change*) | Phụ thuộc SDK hãng |

---

## 4.4. Thiết kế giao thức truyền thông bus RS-485

Kế thừa khung nhị phân của kho `aymanmali` `[5]` và mở rộng thêm chiều trả lời hai chiều Chủ ↔ Tớ trên lớp vật lý RS-485 bán song công (`115.200 bps`, `8N1`):

| Byte | Tên trường | Độ dài | Giá trị / Quy ước | Mô tả chi tiết |
|---|---|---|---|---|
| `0..1` | `SOF` | 2 byte | `0xAA`, `0x55` | Dấu hiệu đồng bộ đầu khung (Start of Frame — mẫu bit xen kẽ `10101010 01010101`) |
| `2` | `ADDR` | 1 byte | `0x01..0xF7` (`0xFF` = Broadcast) | Địa chỉ nút đích hoặc nút nguồn (`0x01` = Khu A, `0x02` = Khu B) |
| `3` | `CMD` | 1 byte | `0x01`, `0x02`, `0x11` | `0x01` (`CMD_POLL`): Trung tâm hỏi nút; `0x02` (`CMD_SET_LED`): Đặt màu đèn 3 ô; `0x11` (`CMD_STATUS`): Nút trả lời trạng thái |
| `4` | `LEN` | 1 byte | `0..64` | Số byte của trường `PAYLOAD` (`0` với `CMD_POLL`; `3` với `CMD_SET_LED` và `CMD_STATUS`) |
| `5..5+LEN-1` | `PAYLOAD` | `LEN` byte | Dữ liệu nhị phân | Với `CMD_STATUS (0x11)` dài **3 byte** (tương ứng 3 ô của nút): mỗi byte đóng gói đủ cả cảm biến, FSM và màu đèn hiện hành |
| `5+LEN..6+LEN` | `CRC16` | 2 byte | `CRC_LO`, `CRC_HI` | Mã **CRC-16/MODBUS** (khởi tạo `0xFFFF`, đa thức đảo `0xA001`) tính từ `ADDR` đến hết `PAYLOAD`, truyền byte thấp trước |

> **Cơ chế tự sửa lỗi hiển thị đèn (Self-healing LED Sync):** Trong mỗi byte `PAYLOAD` của khung trả lời `0x11` (tổng khung dài đúng `7 + 3 = 10 byte`), nút cảm biến gửi kèm **2 bit cảm biến sau lọc (`S1, S2`) + 2 bit trạng thái FSM cục bộ + 3 bit mã màu đèn WS2812 mà nút đang thực sự phát**. Nhờ đó, nếu một khung đặt đèn `0x02` trước đó bị nhiễu đường dây làm nút bỏ qua, ngay ở chu kỳ quét kế tiếp bộ trung tâm đối chiếu `led_seen` với trạng thái chuẩn và **tự động phát lại lệnh `0x02`** cho tới khi màu đèn thực tế khớp 100%.

---

## 4.5. Thiết kế máy trạng thái, lưu đồ điều khiển và cấu trúc dữ liệu

### 4.5.1. Sơ đồ máy trạng thái hữu hạn của một ô đỗ (5 trạng thái)

```mermaid
stateDiagram-v2
    [*] --> SLOT_FREE : Khởi tạo hệ thống

    SLOT_FREE --> SLOT_RESERVED : Xe vào cổng & Allocator chọn ô j*\n(Bắt đầu đếm lùi 60s, Đèn Xanh nháy)
    SLOT_RESERVED --> SLOT_FREE : Hết hạn 60s mà xe chưa vào\n(Thu hồi chỗ giữ, giảm tải nhánh)

    SLOT_FREE --> SLOT_OCCUPIED : (S1=1 & S2=1) liên tục ≥ 2000 ms\n(Đèn Đỏ)
    SLOT_RESERVED --> SLOT_OCCUPIED : (S1=1 & S2=1) liên tục ≥ 2000 ms\n(Xe đã vào đúng ô, xóa cờ giữ chỗ)

    SLOT_FREE --> SLOT_MISPARKED : (S1≠S2) liên tục ≥ 5000 ms\n(Đèn Vàng + Cảnh báo MQTT)
    SLOT_RESERVED --> SLOT_MISPARKED : (S1≠S2) liên tục ≥ 5000 ms\n(Xe đỗ lệch vạch, xóa cờ giữ chỗ)
    SLOT_OCCUPIED --> SLOT_MISPARKED : (S1≠S2) liên tục ≥ 5000 ms

    SLOT_MISPARKED --> SLOT_OCCUPIED : Tài xế chỉnh lại ngay ngắn\n(S1=1 & S2=1) ≥ 2000 ms
    SLOT_OCCUPIED --> SLOT_FREE : Xe rời ô (S1=0 & S2=0) ≥ 2000 ms
    SLOT_MISPARKED --> SLOT_FREE : Xe rời ô (S1=0 & S2=0) ≥ 2000 ms

    SLOT_FREE --> SLOT_OFFLINE : Mất phản hồi nút > 15000 ms (Đèn Trắng mờ)
    SLOT_RESERVED --> SLOT_OFFLINE : Mất phản hồi nút > 15000 ms
    SLOT_OCCUPIED --> SLOT_OFFLINE : Mất phản hồi nút > 15000 ms
    SLOT_MISPARKED --> SLOT_OFFLINE : Mất phản hồi nút > 15000 ms
    SLOT_OFFLINE --> SLOT_FREE : Nút trả lời hợp lệ trở lại (Khôi phục theo FSM)
```

### 4.5.2. Thiết kế cấu trúc dữ liệu tối giản trên vi điều khiển

Hệ thống **không sử dụng cơ sở dữ liệu quan hệ và không dùng cấp phát động (`malloc`/`free`)** mà tổ chức thành 4 cấu trúc dữ liệu tĩnh (`struct`) gọn nhẹ trong SRAM/Flash, tuân thủ chuẩn **MISRA-C**:

| Thực thể dữ liệu (`struct`) | Các trường thành phần chính | Kiểu dữ liệu C99 | Dung lượng bộ nhớ | Vị trí lưu trữ |
|---|---|---|---|---|
| **Ô đỗ cục bộ (`slot_t`)** | `state`, `s1`, `s2`, `s1_hist[5]`, `s2_hist[5]`, `win`, `idx`, `settle_ms`, `pending` | `uint8_t`, `uint16_t`, `enum` | `~20 byte/ô` (`60 B` cho 3 ô/nút) | SRAM của nút STM32 Khu A & Khu B |
| **Nút cảm biến (`node_t` / `master_t`)** | `addr`, `slot[3]`, `led[3]`, `last_rx_ms`; phía chủ: `last_ok_ms[2]`, `online[2]`, `led_seen[6]`, `err_frames` | `uint8_t`, `uint32_t` | `~72 byte` tại nút; `~24 byte` tại chủ | SRAM STM32 & SRAM ESP32 |
| **Đồ thị & Trạng thái bãi (`park_graph_t`)** | `d_drive[6]`, `d_walk[6]`, `hard[6]`, `branch_of[6]`, `state[6]`, `reserve_left[6]`, `branch_load[2]` | `int32_t`, `uint8_t` | `~128 byte` tổng cộng | Hằng số tĩnh trong Flash + bản trạng thái gốc trong SRAM ESP32 |
| **Khung giao thức (`spg_frame_t`)** | `addr`, `cmd`, `len`, `payload[64]` | `uint8_t` | `67 byte/khung` | Bộ đệm tĩnh trên Stack / SRAM của cả ESP32 và STM32 |

> **Tổng dung lượng dữ liệu trạng thái lõi của toàn hệ thống chưa tới `300 byte` RAM**, chứng minh hệ thống không cần vi điều khiển cấu hình lớn hay RTOS phức tạp ở tầng nút, đồng thời loại bỏ hoàn toàn nguy cơ phân mảnh bộ nhớ khi chạy liên tục dài ngày.

---

## 4.6. Trình tự khởi động Firmware, Dung lượng biên dịch thực tế (`.elf`) và Đặc tả Giao tiếp / API

### 4.6.1. Trình tự khởi động, tự kiểm tra phần cứng (Boot Self-Test) và vòng lặp thời gian thực trên 3 bo

1. **Tại mỗi Nút cảm biến `STM32F103C8T6 Blue Pill` (`node_a_u3` địa chỉ `1`, `node_b_od` địa chỉ `2`):**
   - **Bước khởi động & Tự chẩn đoán (`setup`):** Khởi tạo cổng log phụ `USART3 (PB10, 115.200 bps)` và kiểm tra cờ `IWatchdog.isReset()` để phát hiện lỗi treo trước đó → Cấu hình `PC13` (nhịp tim), khóa chân `PA8 (DE/RE = LOW)` ở chế độ lắng nghe mặc định trên bus RS-485 và bật `INPUT_PULLUP` cho 6 kênh cảm biến `PA0–PA5` (đảm bảo nếu tuột dây cảm biến thì đọc mức an toàn `0 = không có xe`) → Khởi tạo `USART1 (115.200 bps)` và ngoại vi **`TIM4 + DMA1_Channel7 (800 kHz)`** → Thực hiện **chuỗi tự kiểm tra đèn WS2812B (`Đỏ 1 s → Xanh lá 1 s → Xanh dương 1 s`)** để xác nhận trực quan thứ tự màu `G-R-B` và định thời DMA ngay khi cấp điện → Gọi `node_init()` và kích hoạt **`IWDG` ngưỡng `4,0 giây`**.
   - **Vòng lặp chính không chặn (`loop`):** Liên tục gom khung và phản hồi tức thời trên `USART1` (`bus_poll`, bỏ khung dở nếu ngắt quãng `> 5 ms`); mỗi **`500 ms`** (`SLOT_TICK_MS`) đọc 6 cảm biến `PA0–PA5` đưa vào `slot_tick()` và kiểm tra mất chủ bus `node_watchdog()` (`> 15 s` tự chuyển 3 ô sang đèn **Trắng mờ** và đổi nhịp đèn `PC13` từ **`1 Hz` sang `5 Hz`**); cập nhật DMA đèn `leds_show()` (nháy `2 Hz` cho ô giữ chỗ, làm tươi dự phòng mỗi `1.000 ms`) và nạp lại `IWDG`.

2. **Tại Bộ điều khiển trung tâm `Vietduino ESP32` (`esp32_master`):**
   - **Bước khởi động (`setup`):** Mở `Serial 115.200 bps`, giải mã và in nguyên nhân khởi động `esp_reset_reason()` (phân biệt rõ `POWERON`, `TASK_WDT`, `BROWNOUT` để giám sát sụt áp nguồn Servo) cùng địa chỉ MAC phần cứng → Khởi tạo đồ thị 6 ô `pg_init()` và bộ chủ `master_init()` → Khởi tạo `UART2 (GPIO17/16 + DE GPIO4)` ở `115.200 bps` → Khởi tạo `LEDC PWM 50 Hz` cho 2 Servo cổng (`gate_begin`), quét bus I2C tự nhận diện màn hình cổng `OLED 0x3C / LCD 0x27` (`display_begin`) và cảm biến laser `VL53L0X 0x29` (`guide_begin`) → Khởi tạo Wi-Fi STA không chặn + cấu hình MQTT *Last Will* (`telemetry_begin`) → Đăng ký **Task Watchdog (`TWDT`) ngưỡng `8,0 giây`**.
   - **Vòng lặp điều phối đa chu kỳ (`loop`):** Đảo đèn nhịp tim `1 Hz`; mỗi **`500 ms`** chạy vòng quét chủ–tớ `bus_cycle()` (hỏi lần lượt nút 1, nút 2, kiểm tra `15 s` offline và tự phát bù lệnh `0x02` nếu 3 bit màu đèn hồi tiếp bị lệch); mỗi **`1.000 ms`** gọi `pg_tick()` thu hồi các ô giữ chỗ quá `60 s`; mỗi **`30 ms`** cập nhật khoảng cách dẫn dừng 3 vùng `guide_update()`; xử lý sự kiện xe qua cổng vào/ra `gate_update()`, cập nhật màn hình I2C `display_update()` và đẩy bản tin MQTT `telemetry_update()` **chỉ khi có sự kiện thay đổi**, đồng thời lắng nghe lệnh chẩn đoán cổng nối tiếp (`i, o, 1..4, s, r, h`) và nạp lại `TWDT`.

### 4.6.2. Thống kê dung lượng bộ nhớ Flash & SRAM biên dịch thực tế (`.pio/build/*/*.elf`)

| Môi trường biên dịch (Vi điều khiển) | RAM tĩnh đã dùng (`.data + .bss`) | Tỉ lệ chiếm RAM | Bộ nhớ Flash chương trình | Tỉ lệ chiếm Flash | Ghi chú vận hành thực tế (`NFR04`) |
|---|---|---|---|---|---|
| **`node_a` — Khu A**<br>*(STM32F103C8T6, 20 KB SRAM / 128 KB Flash)* | **`2.016 byte`**<br>*(`.data` 124 B + `.bss` 1.892 B)* | **`9,84%`**<br>*(trên 20.480 B)* | **`17.628 byte`**<br>*(`.text` 15.864 B + `.rodata` 1.336 B + vector/init)* | **`13,45%`** *(128 KB)*<br>*(`26,90%` trên 64 KB)* | Cấu trúc lõi `node_t` chỉ chiếm `72 B`; không dùng `malloc`, dư `> 86%` tài nguyên |
| **`node_b` — Khu B**<br>*(STM32F103C8T6, 20 KB SRAM / 128 KB Flash)* | **`2.020 byte`**<br>*(`.data` 124 B + `.bss` 1.896 B)* | **`9,86%`**<br>*(trên 20.480 B)* | **`17.908 byte`**<br>*(`.text` 16.116 B + `.rodata` 1.364 B + vector/init)* | **`13,66%`** *(128 KB)*<br>*(`27,33%` trên 64 KB)* | Chạy độc lập hoàn toàn với `node_a`, nạp qua `ST-Link V2` (`Verified OK`) |
| **`esp32_master` — Trung tâm**<br>*(ESP32-D0WD-V3, 320 KB DRAM / 1,25 MB App)* | **`22.460 byte`**<br>*(`.data` 16.804 B + `.bss` 5.656 B)* | **`6,85%`**<br>*(trên 327.680 B)* | **`317.745 byte`**<br>*(gồm cả ngăn xếp Wi-Fi, MQTT, I2C OLED/ToF)* | **`24,24%`**<br>*(trên 1.310.720 B)* | Đồ thị lõi `park_graph_t` chỉ `128 B`; Heap động đứng yên ở **`344.888 byte`** (0 rò rỉ) |

### 4.6.3. Bảng tổng hợp các kênh giao tiếp, đặc tả Topic/Lệnh API và lý do chọn – loại bỏ

| Chặng giao tiếp & Giao thức chọn | Tốc độ & Khuôn dạng bản tin / Topic API | Vì sao chọn phương án này | Các phương án khác không chọn (Lý do loại) |
|---|---|---|---|
| **1. Trung tâm ↔ 2 Nút khu vực**<br>**Bus `UART` đa điểm `Open-Drain 3,3 V` (khung `RS-485/MODBUS`)** (`FR08, FR09`) | `115.200 bps, 8N1`; khung `0xAA 0x55 \| ADDR \| CMD \| LEN \| PAYLOAD \| CRC16`:<br>- `0x01 (CMD_POLL, 7 B)`: ESP32 hỏi nút `1, 2`<br>- `0x11 (CMD_STATUS, 10 B)`: Nút trả 3 byte (`S1,S2` + `FSM` + `3-bit LED`)<br>- `0x02 (CMD_SET_LED, 10 B)`: Đặt màu đèn 3 ô | Trên mô hình `40×30 cm` (`< 0,5 m`), bỏ `MAX485` tránh áp `RO = 5 V` đốt `GPIO16` ESP32, không đụng độ đẩy–kéo, quét trọn 2 nút **`~4 ms` (`0` lỗi)**; giữ sẵn khung `CRC-16` & `DE/RE` để gắn `SN65HVD72DR` khi kéo cáp hầm dài (Bước 8) | - **Không dùng Wi-Fi/LoRa từng nút:** Suy hao dưới hầm, tốn nguồn & trễ cao `[17]`.<br>- **Không dùng 1 `MAX485` lẻ hoặc TX đẩy–kéo chập chung:** Chặn tín hiệu / chập mạch. |
| **2. Nút STM32 → Chuỗi bóng WS2812B**<br>**Chuỗi xung 1 dây `WS2812` bằng `TIM4 + DMA`** (`FR06`) | `800 kbps` (`ARR = 89` @ `72 MHz`); Bit `0 = 0,28 µs`, Bit `1 = 0,75 µs`, `RESET = 300 µs`; nối thẳng `PB7` (thực nghiệm 22/12), dự phòng đệm `74AHCT125` | Chỉ tốn **1 chân GPIO (`PB7`)** điều khiển độc lập từng bóng RGB 5 chế độ; phần cứng DMA tự nạp xung nên **0% jitter** và không khóa ngắt `USART1` | - **Không chọn LED RGB rời:** Tốn 6–9 chân GPIO + mảng trở mỗi nút.<br>- **Không chọn bit-banging bằng CPU:** Phải cấm ngắt làm rơi byte trên bus RS-485. |
| **3. Trung tâm ↔ Màn hình cổng & Dẫn dừng**<br>**Bus `I2C` nội bộ tốc độ chuẩn** (`FR06, FR07`) | `100/400 kHz` trên 2 dây `GPIO21 (SDA) / GPIO22 (SCL)`:<br>- `0x3C` (hoặc `0x27`): Màn hình `OLED 0,96"` / `LCD`<br>- `0x29`: Cảm biến laser ToF `VL53L0X` (`30 ms/lần`) | Hai thiết bị đặt ngay cụm cổng gần ESP32 (`< 25 cm`), dùng chung đúng 2 chân GPIO nhờ khác địa chỉ 7-bit; màn hình chỉ ghi khi đổi số chỗ trống | - **Không chọn SPI cho OLED:** Tốn 5–6 chân GPIO khiến ESP32 thiếu chân cho Servo và đèn mũi tên.<br>- **Không chọn VL53L1X module UART:** Chiếm mất cổng nối tiếp phần cứng. |
| **4. Trung tâm → Tầng vận hành IoT**<br>**`MQTT` qua Wi-Fi + Cổng chẩn đoán `USB-Serial`** (`FR10, NFR06`) | **3 Topic MQTT** (*report-on-change*, JSON `< 256 B`):<br>- `parkpilot/status` *(retain)*: `{"slots":"FRBMX.","free":[a,b],"online":[1,1],"gate_in":0,"gate_out":0,"last_slot":3,"cars":12}`<br>- `parkpilot/alert`: `{"slot":2,"alert":"misparked"}` / `{"node":1,"alert":"offline"}`<br>- `parkpilot/online` *(retain + Last Will)*: `"1"` / `"0"`<br>**Serial CLI (`115.200`):** `i, o, 1, 2, 3, 4, s, r, h` | Header MQTT chỉ `2 byte`, đẩy sự kiện tức thời, có cơ chế **Last Will** giúp Dashboard biết ngay khi ESP32 sập nguồn/mất mạng mà không cần hỏi vòng; Serial CLI cho phép test nóng mọi cơ cấu không cần Broker | - **Không chọn HTTP REST Polling:** Header nặng hàng trăm byte, trễ cao và tốn băng thông khi hỏi lặp.<br>- **Không bắn MQTT định kỳ 2 s** (như kho `adwar1209`): Gây bão gói tin vô ích khi bãi đứng yên. |

---

# BƯỚC 5. TÍNH TOÁN THIẾT KẾ CHI TIẾT VÀ QUÁ TRÌNH CHỌN LINH KIỆN

## 5.1. Tính toán hình học mô hình tỉ lệ 1:64 và vùng phủ cảm biến

1. **Kích thước ô đỗ và tầm phát hiện hồng ngoại:**
   - Ô đỗ tiêu chuẩn thực tế dài $4,8\text{–}5,0\text{ m}$, rộng $2,4\text{–}2,7\text{ m}$; xe con mô hình tỉ lệ **1:64** (chuẩn Hot Wheels) có chiều dài thân khoảng $68\text{–}72\text{ mm}$ và chiều rộng $28\text{–}31\text{ mm}$.
   - Nhóm thiết kế mỗi ô đỗ trên sàn mô hình có **chiều sâu $L_{\text{ô}} = 75\text{ mm}$ ($7,5\text{ cm}$)** và **chiều rộng $W_{\text{ô}} = 42\text{ mm}$ ($4,2\text{ cm}$)** (6 ô chia làm 2 nhánh Khu A và Khu B đặt trên mặt sàn tổng thể **$400 \times 300\text{ mm}$**).
   - Hai cảm biến hồng ngoại `S1`, `S2` gắn tại vách sau của ô nhìn dọc ra lối đi → tầm phát hiện cần hiệu chỉnh bằng biến trở đa vòng là:
     $$d_{\text{detect}} \approx 7,0\text{ cm} < L_{\text{ô}} = 7,5\text{ cm}$$
     *(Đây là phép tính trực tiếp làm cơ sở loại bỏ các module hồng ngoại cố định tầm ngắn $2\text{–}5\text{ cm}$ để chọn module chỉnh được **$2\text{–}30\text{ cm}$** dùng IC so sánh `LM393`).*

2. **Tính toán khoảng cách hai cảm biến và góc mở chùm tia bắt đỗ lệch:**
   - Bề rộng mỗi module cảm biến hồng ngoại MH-IR01 là $w_{\text{mod}} = 14\text{ mm}$. Đặt tâm hai module cách nhau $\Delta x = 24\text{ mm}$ đối xứng qua trục giữa ô → khe hở giữa hai mạch là $24 - 14 = 10\text{ mm}$ (không chạm nhau) và mép ngoài nằm gọn trong bề rộng ô $42\text{ mm}$.
   - Với góc mở chùm tia hồng ngoại điển hình $\theta \approx 35^\circ$, đường kính vùng quét ở cuối chiều sâu ô ($L_{\text{ô}} = 7,5\text{ cm}$) là:
     $$W_{\text{beam}} = 2 \times L_{\text{ô}} \times \tan\left(\frac{\theta}{2}\right) = 2 \times 7,5 \times \tan(17,5^\circ) \approx 4,73\text{ cm} = 47,3\text{ mm}$$
   - Vì $W_{\text{beam}} = 47,3\text{ mm} > \Delta x = 24\text{ mm}$, hai nón quét giao thoa phần lớn ở cự ly xa, giúp phát hiện chắc chắn trường hợp xe đỗ lệch hẳn sang một bên hoặc đè vạch, nhưng khó tách biệt độ lệch nhỏ vài milimét. **Giải pháp kỹ thuật:** lồng ống chắn sáng màu đen dài $15\text{ mm}$ quanh LED phát/thu để thu hẹp góc mở hiệu dụng, ngăn nhiễu chéo sang ô bên cạnh.

3. **Tính toán quy đổi tỉ lệ cho cụm dẫn dừng 3 vùng:**
   - Ba ngưỡng dẫn dừng thực tế của Swann là $90\text{ cm}$, $60\text{ cm}$ và $30\text{ cm}$. Nếu chia thẳng theo tỉ lệ $1:64$, các ngưỡng này chỉ còn $14,1\text{ mm}$, $9,4\text{ mm}$ và $4,7\text{ mm}$ — đều rơi vào **vùng mù dưới ngưỡng đo tối thiểu $30\text{ mm}$** của cảm biến laser `VL53L0X`!
   - Do đó, phép tính này dẫn tới quyết định thiết kế **tách riêng một ô trình diễn dẫn dừng kích thước $300 \times 150\text{ mm}$** (tỉ lệ khoảng $1:5$ đến $1:10$, đặt các ngưỡng chẳng hạn $180\text{ mm} / 120\text{ mm} / 60\text{ mm}$ nằm trọn trong vùng tuyến tính chính xác $\pm 3\%$ của `VL53L0X`).

---

## 5.2. Tính toán công suất, dòng đỉnh và thiết kế mạng nguồn tách nhánh

### 5.2.1. Bảng tính ngân sách dòng điện (Current Budget) ở trường hợp xấu nhất

| Thành phần tải (hệ 5 V DC) | Số lượng | Dòng danh định (tĩnh) | Dòng cực đại (đỉnh tải) | Tổng dòng đỉnh nhánh | Ghi chú chế độ đỉnh tải |
|---|---|---|---|---|---|
| Vietduino ESP32 (ESP-WROOM-32E) | 1 | `~80 mA` | `240 mA` | `240 mA` *(Nhánh 1)* | Khi khối RF Wi-Fi phát gói tin MQTT |
| Nút STM32F103C8T6 Blue Pill | 2 | `~35 mA/bo` | `50 mA/bo` | `100 mA` *(Nhánh 1)* | Chạy 72 MHz, không có khối không dây |
| Module cảm biến IR LM393 (ô + cổng) | 14 | `~20 mA/cái` | `22 mA/cái` | `~308 mA` *(Nhánh 1)* | 12 cảm biến ô + 2 cảm biến cổng cùng sáng LED báo |
| Bóng WS2812B rời (1 bóng/ô) | 6 bóng | `~20 mA/bóng` *(sáng 30%)* | `20 mA/bóng` *(giới hạn FW)* | `120 mA` *(Nhánh 1; tính dư theo 16 bóng là 320 mA)* | Firmware giới hạn PWM độ sáng ~15–30% (nếu 100% trắng tới 60 mA/bóng) |
| Ngoại vi I2C (OLED, VL53L0X) & dự phòng 3 bộ thu phát RS-485 | 1 cụm | `~45 mA` | `~60 mA` | `60 mA` *(Nhánh 1)* | Tính dư cho trường hợp lắp bộ thu phát ở Bước 8 (tải kết cuối `60 Ω`); mô hình 1:64 không lắp |
| **Động cơ Servo SG90 (thanh chắn cổng)** | **2** | `~10 mA/con` *(nghỉ)* | **`~700 mA/con`** *(khởi động/kẹt)* | **`1.400 mA` *(Nhánh 2)*** | Xung dòng tức thời lúc mô-tơ bắt đầu bứt tốc nâng cần |
| **TỔNG CỘNG TOÀN HỆ THỐNG** | — | **`~835 mA`** | — | **`I_peak ≈ 2.428 mA (~2,43 A)`** | Điều kiện xấu nhất mọi tải đạt đỉnh đồng thời |

### 5.2.2. Chọn bộ nguồn và tính chọn mạng tụ lọc chống sụt áp (Brownout)

- **Chọn nguồn cấp:** Với $I_{\text{peak}} \approx 2,43\text{ A}$, chọn bộ nguồn chuyển mạch ổn áp **5 V DC – 3,0 A** ($P = 15\text{ W}$), đạt hệ số dự phòng an toàn:
  $$k_{\text{safe}} = \frac{I_{\text{PSU}}}{I_{\text{peak}}} = \frac{3,0}{2,43} \approx 1,23 \text{ lần } (\ge 20\% \text{ dự phòng chuẩn thiết kế})$$
- **Tách 2 nhánh nguồn 5 V độc lập nối đất hình sao (Star-GND):**
  - *Nhánh 5 V #1:* Nuôi 3 vi điều khiển, 14 cảm biến IR, thu phát RS-485, I2C và 6 bóng WS2812B (lấy từ nguồn DC riêng, không lấy từ chân 5V của bo khi lắp đủ).
  - *Nhánh 5 V #2:* Kéo dây riêng trực tiếp từ cọc ra của nguồn 5 V–3 A tới cực dương của 2 động cơ Servo SG90; dây `GND` của hai nhánh chỉ chụm lại tại một điểm gốc duy nhất ở đầu nguồn. Cách đi dây này triệt tiêu sụt áp rơi trên điện trở dây dẫn $I_{\text{servo}} \times R_{\text{wire}}$ làm reset ESP32 khi thanh chắn nâng lên.
- **Hệ thống tụ lọc khử nhiễu nguồn:**
  - `470 µF / 16 V` (tụ hóa): Đặt tại đầu vào mỗi nhánh nguồn 5 V để bù năng lượng tức thời.
  - `1.000 µF / 10 V` (tụ hóa): Đặt sát chân `5V – GND` của bóng WS2812B đầu chuỗi mỗi nút chống gợn áp khi chuyển màu đồng loạt.
  - `100 nF` (tụ gốm X7R): Đặt sát chân `VDD – GND` của từng vi điều khiển và IC thu phát RS-485 để lọc nhiễu cao tần chuyển mạch số.

---

## 5.3. Tính toán đường truyền bus RS-485 và ngân sách thời gian quét

1. **Tính thời gian truyền khung vật lý ở `115.200 bps` (khung ký tự `8N1` = 10 bit/byte):**
   - Thời gian truyền 1 byte trên đường dây:
     $$T_{\text{byte}} = \frac{10\text{ bit}}{115.200\text{ bit/s}} \approx 86,81\ \mu\text{s}$$
   - Khung hỏi `CMD_POLL` (`LEN = 0` → tổng `7 byte`): $T_{\text{poll}} = 7 \times 86,81\ \mu\text{s} \approx 0,61\text{ ms}$.
   - Khung trả lời `CMD_STATUS 0x11` (`LEN = 3` → tổng `10 byte`): $T_{\text{reply}} = 10 \times 86,81\ \mu\text{s} \approx 0,87\text{ ms}$.
   - Cộng thời gian chuyển chiều thu/phát (`DE/RE`), thời gian ngắt UART và đóng gói CRC trên STM32F103 (72 MHz), tổng thời gian hỏi–đáp 1 nút khi hoạt động bình thường đo được thực tế là **`~2,5 ms`**.
2. **Tính ngưỡng Timeout và chu kỳ quét toàn bus:**
   - Đặt thời gian chờ tối đa mỗi nút `REPLY_TIMEOUT_MS = 20 ms` (lớn gấp 8 lần thời gian đáp ứng thực `2,5 ms`).
   - Trường hợp xấu nhất cả 2 nút đều đứt dây không trả lời, một vòng quét trên ESP32 chỉ tốn:
     $$T_{\text{cycle, max}} = 2 \times (T_{\text{poll}} + 20\text{ ms}) + T_{\text{overhead}} \approx 41,5\text{ ms} < 50\text{ ms (đạt chỉ tiêu SPEC)}$$
   - Khi cả 2 nút đều `ONLINE`, vòng quét hoàn tất chỉ trong `~4 ms` (đo 27/12) (1 nút `ONLINE` + 1 nút `OFFLINE` đo thực tế đúng **`22,5 ms`**), hoàn toàn dư dả cho cả chu kỳ thiết kế `500 ms` lẫn chu kỳ tăng tốc `100 ms` trên firmware.
3. **Phối hợp trở kháng đường dây vi sai:**
   - *(Áp dụng cho PCB Bước 8; mô hình 1:64 không lắp MAX485 và trở 120 Ω.)* Cặp dây xoắn đôi RS-485 có trở kháng đặc tính danh định $Z_0 \approx 120\ \Omega$. Đặt đúng **2 điện trở kết cuối $R_T = 120\ \Omega$ tại hai đầu mút vật lý xa nhất của trục bus** (MAX485 Khu A và MAX485 Khu B); ESP32 nằm ở điểm rẽ giữa trục **tuyệt đối không gắn trở 120 Ω thứ ba** để giữ tổng trở tải vi sai tương đương $R_{\text{eq}} = 120 \parallel 120 = 60\ \Omega \ge 54\ \Omega$ (giới hạn tải chuẩn TIA/EIA-485-A).

---

## 5.4. Tính toán 3 mạch khớp mức điện áp logic (`5 V ↔ 3,3 V`)

Hệ thống pha trộn linh kiện chạy ở mức nguồn **5 V** (WS2812, Servo, và MAX485 nếu lắp) với hai họ vi điều khiển chạy mức logic **3,3 V** (ESP32 và STM32F103). Ba giao diện lệch áp được tính toán xử lý triệt để như sau:

| Điểm giao tiếp lệch áp | Nguy cơ nếu nối thẳng | Phương án thiết kế & Công thức tính kiểm chứng |
|---|---|---|
| **1. Đường truyền Bus nối tiếp giữa 2 Nút STM32 và ESP32 (`GPIO16`)** | Nếu dùng module `TTL ↔ RS-485 MAX485` nuôi `5 V`, chân `RO` xuất `5,0 V` làm hỏng `GPIO16` của ESP32 ($V_{\max} = 3,6\text{ V}$); nếu nối chập 2 chân TX đẩy–kéo (`Push-Pull`) của 2 nút STM32 sẽ gây ngắn mạch dòng cao | **Giải pháp chốt chính thức trên mô hình `1:64` (`27/12`):** **Loại bỏ hoàn toàn module trung gian `MAX485`**, cấu hình chân phát `PB10` (Khu A) và `PA9` (Khu B) ở chế độ **Cực máng hở (`AF_OD — Open-Drain`, cờ `BUS_TX_OPEN_DRAIN=1`)** chập chung về `GPIO16` của ESP32 (bật kéo lên nội `3,3 V`). Toàn bộ đường truyền hoạt động thuần ở mức **`0 V – 3,3 V`**, triệt tiêu tận gốc cả rủi ro quá áp `5 V` lẫn xung đột đẩy–kéo (`~4 ms/vòng`, `0` lỗi khung). *(Khi lên PCB công nghiệp Bước 8 dùng thẳng IC thu phát `SN65HVD72DR 3,3 V`).* |
| **2. Ngõ ra PWM của STM32 (`PB7`, `3,3 V`) → Chân dữ liệu `DIN` bóng `WS2812B` (`5 V`)** | Bóng WS2812B nuôi ở $V_{DD} = 5,0\text{ V}$ yêu cầu ngưỡng nhận mức cao CMOS $V_{IH,\min} = 0,7 \times V_{DD} = 3,50\text{ V}$, cao hơn mức ra `3,3 V` của STM32 → dễ chập chờn hoặc loạn màu khi nguồn 5 V hơi nhích cao | **Cách 1 (Chuẩn công nghiệp):** Đệm qua 1 cổng IC **`74AHCT125`** nuôi ở $V_{CC} = 5,0\text{ V}$. Họ **AHCT** có ngưỡng đầu vào chuẩn TTL ($V_{IH,\min} = 2,0\text{ V} < 3,3\text{ V}$ của STM32) và xuất ngõ ra đẩy–kéo $V_{OH} \approx 4,9\text{–}5,0\text{ V} > 3,5\text{ V}$ với sườn xung nanô-giây sắc nét cho 800 kHz.<br>**Thực nghiệm 22/12:** bóng WS2812B rời nuôi 5 V nối thẳng `PB7` vẫn nhận đúng màu, nên mô hình chưa lắp đệm; giữ Cách 1, 2 làm dự phòng.<br>**Cách 2 (Thay thế nhanh):** Cấu hình chân `PB7` ở chế độ `Open-Drain` (`WS2812_OPEN_DRAIN=1`) (chân FT chịu 5 V) kéo trở `1 kΩ` lên `5 V`, hoặc mắc nối tiếp 1 diode chỉnh lưu hạ $V_{DD}$ đèn xuống `~4,4 V` ($0,7 \times 4,4 = 3,08\text{ V} < 3,3\text{ V}$). |
| **3. Ngõ ra `OUT` của 14 cảm biến hồng ngoại `LM393` → `PA0–PA5` (STM32) & `GPIO23/25` (ESP32)** | Nếu cấp `5 V` cho module IR LM393 thì chân `OUT` kéo lên `5 V`. Không chỉ ESP32 không chịu được 5 V, mà trên STM32F103 các chân **`PA0–PA7` tích hợp bộ ghép kênh ADC nên KHÔNG chịu được 5 V** ($V_{\max} = 4,0\text{ V}$, khác với `PA8–PA15`) | **Giải pháp đồng bộ gọn nhất:** Cấp nguồn **$V_{CC} = 3,3\text{ V}$** cho toàn bộ 14 module cảm biến hồng ngoại (12 cảm biến ô nối `PA0–PA5` STM32 + 2 cảm biến cổng nối `GPIO23/25` ESP32). Theo datasheet Texas Instruments, IC so sánh **`LM393` làm việc ổn định từ `2,0 V` đến `36 V`**, khi nuôi ở `3,3 V` ngõ ra `OUT` dao động chuẩn `0 V – 3,3 V`, an toàn tuyệt đối mà không tốn 28 điện trở chia áp. |

---

## 5.5. Tính toán định thời ngoại vi Vi điều khiển (Timer PWM & DMA)

1. **Tính toán `TIM4 + DMA1_Channel7` trên STM32F103 (`72 MHz`) điều khiển bóng WS2812B / WS2818:**
   - Xung nhịp hệ thống STM32F103 là $f_{\text{SYS}} = 72\text{ MHz}$ (`APB1 = 36 MHz`, hệ số nhân nhánh Timer $\times 2 \Rightarrow f_{\text{TIM4}} = 72\text{ MHz}$). Đặt bộ chia trước `PSC = 0`.
   - Chuẩn truyền nối tiếp 1 dây của WS2812 có tốc độ bit $f_{\text{bit}} = 800\text{ kHz}$ (chu kỳ $T_{\text{bit}} = 1,25\ \mu\text{s}$):
     $$N_{\text{ticks}} = \frac{f_{\text{TIM4}}}{f_{\text{bit}}} = \frac{72 \times 10^6}{800 \times 10^3} = 90 \text{ nhịp} \implies \text{TIM4->ARR} = 90 - 1 = 89$$
   - Chọn độ rộng xung mức cao cho Bit `0` và Bit `1` nằm trong miền giao thoa của cả **WS2812B** lẫn biến thể **WS2818** ($T_{0H} \in [0,22;\, 0,38]\ \mu\text{s}$, $T_{1H} \in [0,58;\, 1,00]\ \mu\text{s}$ — khắc phục hiện tượng xung $0,40\ \mu\text{s}$ làm chip WS2818 hiểu nhầm bit `0` thành bit `1` gây sáng trắng toàn dải):
     $$\text{CCR}_{\text{bit 0}} = 20 \text{ nhịp} \implies T_{0H} = \frac{20}{72\text{ MHz}} \approx 0,278\ \mu\text{s}$$
     $$\text{CCR}_{\text{bit 1}} = 54 \text{ nhịp} \implies T_{1H} = \frac{54}{72\text{ MHz}} = 0,750\ \mu\text{s}$$
   - Khoảng lặng chốt khung (`RESET` mức thấp): đặt `WS2812_RESET_US = 300 µs` ($\ge 280\ \mu\text{s}$ của WS2812B đời mới). Mỗi lần `TIM4` tràn (`UDE`), `DMA1_Channel7` tự động chép giá trị độ rộng bit kế tiếp từ mảng SRAM (`WS2812_NLED × 24 bit`, firmware cấp cho 3 bóng/nút = 72 phần tử, + phần tử `0` khóa đuôi) vào thanh ghi `TIM4->CCRx`, đảm bảo **0% sai lệch định thời (jitter)** ngay cả khi CPU đang xử lý ngắt nhận khung UART RS-485.

2. **Tính toán xung `LEDC PWM` trên ESP32 điều khiển 2 động cơ Servo SG90:**
   - Cấu hình ngoại vi `LEDC` ở tần số $f_{\text{servo}} = 50\text{ Hz}$ (chu kỳ $T = 20.000\ \mu\text{s}$), độ phân giải **16-bit** ($2^{16} = 65.536$ mức).
   - Qua hiệu chỉnh góc cơ khí thực tế của thanh chắn cổng (xoay bù $30^\circ$ cùng chiều kim đồng hồ để cần chắn nằm ngang khít cổng khi đóng và dựng thẳng đứng $90^\circ$ khi mở):
     - Vị trí **Đóng ($0^\circ$)**: $T_{\text{close}} = 667\ \mu\text{s} \implies \text{Duty}_{16} = \left\lfloor \frac{667 \times 65536}{20000} \right\rfloor = 2.185$.
     - Vị trí **Mở ($90^\circ$)**: $T_{\text{open}} = 1.667\ \mu\text{s} \implies \text{Duty}_{16} = \left\lfloor \frac{1667 \times 65536}{20000} \right\rfloor = 5.462$.

---

## 5.6. Quy hoạch sơ đồ chân GPIO và Danh mục vật tư (BOM)

### 5.6.1. Bảng quy hoạch chân kết nối của Bộ trung tâm ESP32 và Nút STM32 Blue Pill

| Khối vi điều khiển | Chân vật lý | Chức năng thiết kế | Thiết bị / Mạch đấu nối | Lưu ý kỹ thuật & Chân cấm đã tránh |
|---|---|---|---|---|
| **Vietduino ESP32**<br>*(Trung tâm)* | `GPIO17` / `GPIO16` | `UART2_TX` / `UART2_RX` | `GPIO17` → `PB11` (Khu A) + `PA10` (Khu B); `PB10` + `PA9` → `GPIO16` (kéo lên 3,3 V) | Không dùng `UART0` (`GPIO1/3`) vì trùng cổng nạp USB & in log |
| | `GPIO4` | Hướng truyền `RS485_DE_RE` | Để trống trên mô hình 1:64 | Dành cho chân `DE` + `/RE` của bộ thu phát RS-485 ở Bước 8 |
| | `GPIO21` / `GPIO22` | `I2C_SDA` / `I2C_SCL` | Màn hình OLED/LCD cổng + `VL53L0X` (`0x29`) | Dùng chung bus I2C khác địa chỉ 7-bit |
| | `GPIO18` / `GPIO19` | `LEDC PWM` 50 Hz | Tín hiệu Servo SG90 Cổng vào / Cổng ra | Nguồn `5 V` của Servo lấy từ **Nhánh 5 V #2 riêng** |
| | `GPIO23` / `GPIO25` | `GPIO_IN` số | Chân `OUT` cảm biến IR Cổng vào / Cổng ra | Module IR cổng cấp `3,3 V`; tránh `GPIO6–11` (Flash), `GPIO34–39` (không pull-up), `GPIO0/2/12/15` (Strapping) |
| | `GPIO26, 27, 32` | `GPIO_OUT` chỉ hướng | Đèn mũi tên nút giao (Trái / Phải / Thẳng) | Các chân I/O đa dụng an toàn lúc khởi động |
| | `GPIO33, 13, 14` | `GPIO_OUT` dẫn dừng | Đèn dẫn dừng 3 vùng (Xanh / Cam / Đỏ) | Đổi theo ngưỡng khoảng cách `VL53L0X` |
| **STM32 Blue Pill**<br>*(×2 nút: Khu A, B)* | `PA0` .. `PA5` | `GPIO_IN` (6 kênh IR) | Ô 1 (`PA0, PA1`), Ô 2 (`PA2, PA3`), Ô 3 (`PA4, PA5`) | **Bắt buộc nuôi IR ở `3,3 V`** (`PA0–PA7` không chịu 5 V); `PA6–PA7` dự phòng mở rộng 8 ô |
| | Khu A: `PB10` / `PB11`<br>Khu B: `PA9` / `PA10` | `USART3_TX / RX` (`node_a_u3`)<br>`USART1_TX / RX` (`node_b_od`) | TX (Open-Drain) chung về `GPIO16`; RX nhận từ `GPIO17` | `PA8` (`DE`) để trống, dành cho bộ thu phát ở Bước 8 |
| | `PB7` *(`WS2812_TIM_CH=2`; `PB6` nếu đặt `=1`)* | `TIM4_CH2` + `DMA1_CH7` | Nối thẳng tới `DIN` bóng WS2812B đầu chuỗi | Tránh các chân JTAG mặc định (`PA13–15`, `PB3–4`) |
| | `PB10` / `PC13` | `USART3_TX` / `LED_BUILTIN` | Cổng log gỡ lỗi phụ / Đèn nhịp tim `1 Hz` (`5 Hz` khi mất bus) | `PC13` chỉ dùng báo trạng thái nội bộ dòng nhỏ |

### 5.6.2. Bảng tổng hợp danh mục linh kiện và dự toán chi phí (BOM — kèm nguồn tham khảo)

| STT | Tên linh kiện / Vật tư | Thông số kỹ thuật chính | Vai trò trong hệ thống | Nguồn / Liên kết tham khảo | SL | Đơn giá (VNĐ) | Thành tiền (VNĐ) |
|---|---|---|---|---|---|---|---|
| 1 | Mạch Vietduino ESP32 (ESP-WROOM-32E) | Dual-core 240 MHz, Wi-Fi, chuẩn chân Uno, USB-C CH340 | Bộ điều khiển trung tâm (Chủ bus) | MakerLab / https://vietduino.vn | 1 | 140.000 | 140.000 |
| 2 | Bo STM32F103C8T6 Blue Pill (+ ST-Link) | ARM Cortex-M3 72 MHz, 128 KB Flash, 20 KB RAM, 3 USART | Nút cảm biến Khu A (`addr=1`) & Khu B (`addr=2`) | Nshop / https://nshopvn.com | 2 | 45.000 | 90.000 |
| 3 | Module thu phát `TTL ↔ RS-485` (`MAX3485 / MAX485 + 120 Ω`) | **Đã chốt bỏ trên mô hình `1:64`** *(thay bằng bus UART đa điểm Open-Drain `3,3 V`; chỉ dùng ở Bước 8 cáp dài)* | Giảm điểm lỗi phần cứng & tránh áp `RO = 5 V` vào ESP32 | Hshop / Nshop *(tham chiếu)* | **0** | — | **0** |
| 4 | Module cảm biến vật cản IR `MH-IR01` (LM393) | Hồng ngoại phản xạ chỉnh cự ly `2 – 30 cm`, rộng `14 mm` | Phát hiện xe & đỗ lệch (2 cái/ô × 6 ô, nuôi `3,3 V`) | Bán Linh Kiện / https://banlinhkien.com | 12 | 17.000 | 204.000 |
| 5 | Module cảm biến hồng ngoại cổng | Cấp nguồn `3,3 V`, ngõ ra số nhị phân | Phát hiện xe tại Cổng vào (`D23`) & Cổng ra (`D25`) | Bán Linh Kiện / https://banlinhkien.com | 2 | 17.000 | 34.000 |
| 6 | Bóng LED địa chỉ `WS2812B` rời (mạch nhỏ 6 chân) | RGB `800 kbps` nối tiếp 1 dây (`PB7`, bỏ `74AHCT125`) | Hiển thị 5 trạng thái màu cho 6 ô (1 bóng/ô, 3 bóng/nút) | Nshop / https://nshopvn.com | 2 cụm | 11.500 | 23.000 |
| 7 | Cảm biến khoảng cách Laser ToF `VL53L0X` | Dải đo `30 – 2.000 mm`, giao tiếp I2C (`0x29`) | Đo khoảng cách dẫn dừng đèn giao thông 3 màu (`D14/13/33`) | Hshop (`HS000201`) / https://hshop.vn | 1 | 41.000 | 41.000 |
| 8 | Màn hình `OLED 0,96"` I2C (`SSD1306`) | Độ phân giải `128 × 64`, giao tiếp I2C (`0x3C`) | Hiển thị số chỗ trống + vẽ mũi tên lớn `32×32` (`TRAI/PHAI`) | Nshop / https://nshopvn.com | 1 | 45.000 | 45.000 |
| 9 | Động cơ Servo `SG90` | Góc quay `0°–180°`, PWM `50 Hz`, dòng đỉnh `~700 mA` | Nâng/hạ thanh chắn Cổng vào (`D18`) & Cổng ra (`D19`) | Nshop (`RK7A`) / https://nshopvn.com | 2 | 34.000 | 68.000 |
| 10 | Bo mở rộng cảm biến chuẩn Arduino (Sensor Shield) | Ra sẵn hàng rào nguồn/tín hiệu, thay breadboard | Đấu dây chắc chắn lên Vietduino ESP32 | Hshop / https://hshop.vn | 1 | 35.000 | 35.000 |
| 11 | Nguồn tổ ong / Adapter `5 V DC – 3 A` + bộ tụ lọc | Công suất `15 W`, kèm tụ `470 µF`, `1.000 µF`, `100 nF` | Cấp nguồn tổng tách 2 nhánh độc lập | Nshop / https://nshopvn.com | 1 | 100.000 | 100.000 |
| 12 | Vật tư cơ khí sàn mô hình 1:64 & cụm đèn giao thông | Tấm Foam PVC / Mica `400 × 300 mm`, mô-đun đèn 3 màu, dây nối | Chế tạo mặt bằng bãi 6 ô + ô dẫn dừng | Gia công nội địa | 1 | 100.000 | 100.000 |
| — | **TỔNG CHI PHÍ DỰ TOÁN (BOM CHỐT)** | **Đạt vượt ràng buộc SMART (< 1.200.000 VNĐ, tiết kiệm 26,7%)** | **Trọn bộ mô hình 6 ô + ô trình diễn (đã bỏ `TTL–RS485`)** | **Kho dự án:** https://github.com/ifiloveyouwillyoulov/park-pilot | — | — | **880.000 VNĐ** |

---

# BƯỚC 6. ĐÁNH GIÁ VÀ CHỌN PHƯƠNG ÁN TỐI ƯU

Bước 6 tổng hợp toàn bộ các phép đánh đổi kỹ thuật (trade-offs) để chứng minh cấu hình phần cứng và thuật toán mà ParkPilot chọn là **điểm tối ưu Pareto** về hiệu năng – độ tin cậy – chi phí – khả năng hoàn thành trong lịch 1–25/12.

## 6.1. So sánh và chọn phương án tối ưu về Phần cứng & Truyền thông

| Hạng mục quyết định | Các phương án ứng viên đã xét | Phân tích lý do loại các phương án khác | Phương án tối ưu được chọn & Ưu thế vượt trội |
|---|---|---|---|
| **1. Vi điều khiển Nút khu vực** | (A) Kéo thẳng 12 dây IR về 1 ESP32 duy nhất<br>(B) Dùng 2 bo **Arduino Nano (ATmega328P)**<br>(C) Dùng 2 bo **STM32F103C8T6 Blue Pill** | - **(A) bị loại:** Tốn GPIO, búi dây hình sao cồng kềnh, không thể hiện kiến trúc mạng công nghiệp.<br>- **(B) bị loại:** Arduino Nano chỉ có **1 UART phần cứng duy nhất** gắn cứng với chip nạp USB-Serial → đấu bus RS-485 sẽ xung đột trực tiếp với nạp code & debug. | **STM32F103C8T6 Blue Pill** (~45.000 đ): Có **3 bộ USART độc lập** (`USART1` chạy bus RS-485, `USART3` log debug, nạp riêng qua `SWD`), 37 GPIO, có `TIM4 + DMA` phần cứng phát xung WS2812 chính xác tới nanô-giây mà không cần khóa ngắt như AVR 16 MHz, không dư thừa Wi-Fi. |
| **2. Vi điều khiển Trung tâm** | (A) Module ESP32 trần<br>(B) Bo ESP32-S3 / Raspberry Pi<br>(C) **Vietduino ESP32 (ESP-WROOM-32E)** | - **(A) bị loại:** Phải hàn thêm mạch nguồn 3,3 V, nút Reset/Boot và cáp USB-UART rời, dễ chạm chập.<br>- **(B) bị loại:** Dư thừa tài nguyên tính toán và đắt tiền, trái nguyên tắc chọn phần cứng vừa đủ (right-sizing). | **Vietduino ESP32 dạng chân Arduino Uno**: Có sẵn Wi-Fi cho MQTT, **3 UART** (tách hoàn toàn `UART2` cho RS-485 khỏi `UART0` nạp/log), cắm vừa khít **Sensor Shield** giúp loại bỏ hoàn toàn breadboard lỏng lẻo khi di chuyển mô hình. |
| **3. Cảm biến phát hiện xe tại ô (1:64)** | (A) Camera + Xử lý ảnh OpenCV<br>(B) Cảm biến siêu âm **HC-SR04**<br>(C) 1 × Hồng ngoại cố định `2–5 cm`<br>(D) **2 × Hồng ngoại chỉnh khoảng cách `MH-IR01` (`2–30 cm`)** | - **(A) bị loại:** Mohandes 2019 `[2]` công bố siêu âm đúng 100%, camera 98%; camera còn cần PC/SBC.<br>- **(B) bị loại:** HC-SR04 rộng **45 mm > chiều rộng ô 1:64 (38–42 mm)**, chùm siêu âm loe rộng gây nhiễu chéo nghiêm trọng giữa các ô sát nhau.<br>- **(C) bị loại:** Tầm cố định `5 cm` không vươn hết ô sâu `7,5 cm`, và 1 cảm biến chỉ có 1 bit nên bất lực trước lỗi đỗ lệch. | **2 × Hồng ngoại phản xạ `MH-IR01 (LM393)` / ô**: Rộng chỉ **14 mm** (lắp vừa 2 mắt cách nhau `24 mm` trong lòng ô `42 mm`), biến trở chỉnh chuẩn về **`~7,0 cm`**, chạy tốt ở `3,3 V` và tổ hợp 2 bit `(S1, S2)` bắt được lỗi **xe đỗ lệch vạch**. |
| **4. Cảm biến dẫn dừng ô trình diễn** | (A) Hồng ngoại ngưỡng số<br>(B) Laser ToF **VL53L1X** (module UART)<br>(C) **Laser ToF VL53L0X (I2C)** | - **(A) bị loại:** Chỉ báo vượt ngưỡng đơn, không đo liên tục được 3 vùng khoảng cách.<br>- **(B) bị loại:** Vùng mù tối thiểu `5 cm` hơi xa và bản module tích hợp sẵn MCU xuất UART làm mất bài toán tự giao tiếp thanh ghi I2C trực tiếp. | **Laser ToF `VL53L0X` (`0x29`)**: Đo trực tiếp thời gian bay photon dải **`30 – 2.000 mm`** với chu kỳ `30 ms`, chùm tia laser hẹp không dội vách bên, dùng chung đúng 2 dây `SDA/SCL` với màn hình cổng. |
| **5. Giao tiếp nội bộ giữa các khu** | (A) Mỗi nút tự phát Wi-Fi / LoRa<br>(B) Dùng module rời `TTL–RS485 MAX485 (5 V)` trên bàn `1:64`<br>(C) **Bus UART đa điểm Open-Drain `3,3 V` chạy khung nhị phân `RS-485/MODBUS`** | - **(A) bị loại:** Dưới hầm bê tông sóng yếu, LoRa trễ duty-cycle `[17]`, tốn điện.<br>- **(B) bị loại trên mô hình `40×30 cm`:** Cần đủ 3 module rời dễ lỏng dây, `RO = 5 V` nguy hiểm cho ESP32 (thử 1 module lẻ ngày `27/12` chặn tín hiệu). | **Bus UART đa điểm Open-Drain `3,3 V` (`115.200 bps` + `CRC-16 MODBUS`)**: Trên dây `< 0,5 m` của mô hình `1:64`, nối trực tiếp `D17 → RX 2 nút` và `TX_OD 2 nút → D16` giúp bỏ hoàn toàn mạch trung gian, an toàn áp `3,3 V`, quét 2 nút **`~4 ms` (`0` lỗi)** và giữ sẵn `DE/RE` để gắn `SN65HVD72DR` ở Bước 8. |
| **6. Đèn báo trạng thái tại ô** | (A) Đèn LED 2 màu rời cho từng ô<br>(B) Dải cuộn WS2812 cắt rời từng bóng<br>(C) Thanh WS2812 8 bóng PCB đúc sẵn<br>(D) **Bóng WS2812B rời gắn sẵn trên mạch nhỏ 6 chân** | - **(A) bị loại:** 3 ô × 2–3 màu cần 6–9 chân GPIO + mảng điện trở hạn dòng mỗi nút.<br>- **(B) bị loại:** Cắt lẻ phải hàn tay **24 mối hàn nhỏ** rất dễ đứt gãy trên mô hình.<br>- **(C) thay bằng (D) từ 22/12:** linh kiện nhóm có sẵn là bóng rời; mỗi bóng đặt riêng được tại từng ô. | **Bóng WS2812B rời có chân cắm sẵn (`GND DIN 5V` / `GND DOUT 5V`)**: vẫn chỉ tốn **1 chân dữ liệu (`PB7`)**, nối tiếp bằng dây cắm không cần hàn, đặt mỗi bóng đúng tại ô, biểu diễn đủ 5 trạng thái màu/nhấp nháy. |
| **7. Phương pháp chế tạo mạch** | (A) Đặt gia công PCB 2 lớp riêng<br>(B) **Ghép nối Dev Kit + Shield + Module chuẩn** | - **(A) bị loại:** Thời gian vẽ layout + chờ xưởng gia công & ship mất 2–3 tuần, phí làm khuôn vượt ngân sách 1,2 triệu, khó sửa nóng khi thử nghiệm. | **Dev Kit + Sensor Shield**: Đúng quy định cho phép của học phần, tập trung tối đa thời gian vào chất lượng mã nguồn MISRA-C, giao thức truyền thông và thuật toán; kèm bảng đối chiếu PCB công nghiệp dưới đây để nắm vững khoảng cách tới sản xuất thật. |

### Bảng đối chiếu có kiểm soát giữa Mô hình học tập (Bước 6–7) và PCB công nghiệp tham chiếu (`aymanmali`)

| Hạng mục linh kiện trên PCB thương mại (`80 × 55 mm`, FR-4 2 lớp) | Trạng thái trên mô hình ParkPilot | Luận cứ kỹ thuật của quyết định giản lược ở giai đoạn nguyên mẫu |
|---|---|---|
| Cây nguồn công nghiệp `12–24 V DC` → Buck `MP1584EN (5V-3A)` → `AMS1117-3.3` | Dùng Adapter `5 V – 3 A` ngoài + LDO `3,3 V` trên kit | Đường dây trên bàn mô hình ngắn `< 1 m`, sụt áp dọc cáp không đáng kể nên chưa cần truyền tải ở mức `24 V DC` |
| Diode TVS chống sét/ESD đường bus `SM712-02HTG` & TVS nguồn `SMBJ28A` | Giản lược trên mô hình trong nhà | Mô hình đặt cố định trong phòng học, không kéo cáp ngoài trời hay gần biến tần công suất lớn |
| Diode Schottky `SS34` chống cắm ngược cực nguồn | Khuyến nghị mắc nối tiếp đầu nguồn | Bảo vệ chi phí thấp chống lỗi thao tác cắm nhầm cực nguồn 5 V khi lắp ráp nhóm |
| Điện trở kết cuối `120 Ω` đóng/ngắt bằng Jumper + IC `SN65HVD72DR (3,3 V)` | Không lắp trên mô hình 1:64 (dây `< 0,5 m`, UART Open-Drain `3,3 V`) | Đưa vào PCB Bước 8 khi kéo cáp xoắn đôi dài; khung truyền giữ nguyên |
| 6 × MOSFET `AO3400A` lái đèn báo công nghiệp `12/24 V` | Không cần (dùng LED địa chỉ `WS2812 5 V`) | Thanh đèn thông minh tích hợp sẵn IC driver dòng hằng bên trong từng bóng LED 5050 |

---

## 6.2. So sánh phương pháp điều phối và Tối ưu hóa bộ trọng số (`./sim --sweep`)

### 6.2.1. Lựa chọn cấu trúc thuật toán điều phối tối ưu cho vi điều khiển

- **So với MILP gốc của Geng & Cassandras (2013):** MILP giải bài toán gán đồng thời hàng trăm xe bằng ma trận số thực, nhưng tại cổng bãi đỗ vật lý có thanh chắn, xe qua cổng **tuần tự từng chiếc một**. Với một xe tại thời điểm cấp phát và $N = 6$ ô, phép duyệt trực tiếp $N$ ô bằng công thức số nguyên:
  $$\text{cost}(j) = \frac{w_1 \cdot \left\lfloor \frac{1000 \cdot d_{\text{lái}}(j)}{D_{\text{lái}}} \right\rfloor + w_2 \cdot \left\lfloor \frac{1000 \cdot d_{\text{bộ}}(j)}{D_{\text{bộ}}} \right\rfloor + w_3 \cdot \big(1000 \cdot k_{\text{khó}}(j)\big) + w_4 \cdot \left\lfloor \frac{1000 \cdot L(\text{nhánh}(j))}{L_{\max}} \right\rfloor}{1000}$$
  đạt độ phức tạp thời gian cố định $\mathcal{O}(N)$ tất định, dùng **100% số nguyên 32-bit có dấu (`int32_t`)**, không sai số làm tròn dấu phẩy động giữa kiến trúc x86 (PC), Xtensa (ESP32) và ARM Cortex-M3 (STM32), thỏa mãn tuyệt đối chuẩn **MISRA-C**.
- **Ví dụ kiểm tra tay trên mặt bằng 6 ô khi bãi trống ($L = 0, D_{\text{lái}}=78, D_{\text{bộ}}=48$, trọng số `350/350/150/150`):**
  - *Ô 0 (gần cổng nhất nhưng xa cửa ra người đi bộ & sát cột `hard = 1`):* $a = \lfloor 18000/78 \rfloor = 230$, $b = \lfloor 44000/48 \rfloor = 916$, $c = 1000$, $d = 0 \implies \text{cost}(0) = \lfloor (350\times 230 + 350\times 916 + 150\times 1000)/1000 \rfloor = \mathbf{551}$.
  - *Ô 2 (Khu A, gần cửa ra người đi bộ & không sát cột `hard = 0`):* $a = \lfloor 38000/78 \rfloor = 487$, $b = \lfloor 18000/48 \rfloor = 375$, $c = 0$, $d = 0 \implies \text{cost}(2) = \lfloor (350\times 487 + 350\times 375)/1000 \rfloor = \mathbf{301}$ *(nhỏ nhất — được chọn đầu tiên thay vì Ô 0 sát cột như Đối chứng G!)*.

### 6.2.2. Khảo sát vét cạn 1.771 tổ hợp trọng số (`./sim --sweep`) chọn bộ tham số tối ưu

Để không chọn trọng số theo cảm tính chủ quan, nhóm viết công cụ `./sim --sweep` quét vét cạn toàn bộ không gian nghiệm $w_1, w_2, w_3, w_4 \in \{0, 50, 100, \dots, 1000\}$ sao cho $w_1 + w_2 + w_3 + w_4 = 1000$ (tổng cộng $\binom{20+3}{3} = \mathbf{1.771}$ bộ trọng số) trên kịch bản chuẩn 30 xe:

| Cấu hình trọng số (`w1 / w2 / w3 / w4`) | Quãng lái TB / xe | Quãng đi bộ TB / xe | Tổng quãng đường / xe *(Tổng 30 xe)* | Lệch tải tối đa | Thời gian chờ cổng | Đánh giá chọn phương án |
|---|---|---|---|---|---|---|
| **Đối chứng G** *(Chọn khu nhiều chỗ trống nhất — không hàm chi phí)* | `47,0 cm` | `31,0 cm` | `78,0 cm` *(`2.340 cm`)* | `2 xe` | `61 s` | Mốc tham chiếu cơ sở (chia cứng 5 lượt vào cả Ô 5 góc xa nhất) |
| Thiên lệch quãng lái (`700 / 100 / 100 / 100`) | `45,0 cm` | `30,9 cm` | `75,9 cm` *(`2.277 cm`)* | `3 xe` *(tệ hơn)* | `41 s` | Dồn xe quá mức vào Khu A làm lệch tải tăng vọt lên 3 xe |
| Thiên lệch đi bộ (`100 / 700 / 100 / 100`) | `47,9 cm` | `30,5 cm` | `78,4 cm` *(`2.352 cm`)* | `2 xe` | `58 s` | Đẩy nhiều xe sang Ô 3 nhánh trong khiến quãng lái tăng vượt cả G |
| Ưu tiên cân bằng tải (`250 / 250 / 100 / 400`) | `44,8 cm` | `30,5 cm` | **`75,3 cm` *(`2.258 cm`)*** | `2 xe` | `54 s` | Đạt mức tối ưu toàn cục nhưng trọng số phạt góc hẹp hơi thấp |
| Cực đoan theo tải (`50 / 50 / 0 / 900`) | `44,8 cm` | `30,5 cm` | **`75,3 cm` *(`2.258 cm`)*** | `2 xe` | `54 s` | Đồng hạng tổng quãng đường nhưng bỏ qua hoàn toàn độ khó `w3 = 0` |
| **Bộ trọng số tối ưu chốt chọn (`350 / 350 / 150 / 150`)** | **`44,8 cm` (-4,7%)** | **`30,5 cm` (-1,7%)** | **`75,3 cm` (-3,5% / `2.258 cm`)** | **`2 xe`** | **`54 s` (-7 s)** | **CHỐT CHỌN:** Đạt đúng cực tiểu toàn cục (`+0,0%` so với tốt nhất trong 1.771 bộ), cân bằng hài hòa cả 4 tiêu chí |

> **Kết luận tối ưu hóa:** Trong toàn bộ **1.771** bộ trọng số khả dĩ, có **1.390/1.771 bộ (78,5%) thắng phương án đối chứng G** và **262 bộ** cùng chạm đáy cực tiểu toàn cục `2.258 cm` (`75,3 cm/xe`). Bộ trọng số **`350 / 350 / 150 / 150`** nằm ngay trong nhóm tối ưu toàn cục này, đồng thời duy trì ý nghĩa vật lý cân đối giữa người lái (70% cho lái + đi bộ) và vận hành bãi (30% cho tránh ô khó + cân tải nhánh).

---

# BƯỚC 7. CHẾ TẠO MẪU VÀ KIỂM THỬ

Quá trình kiểm thử của dự án được tổ chức bài bản qua **3 lớp nối tiếp**: (1) Kiểm thử đơn vị & tích hợp phần mềm lõi trên máy tính, (2) Kiểm thử chịu tải / bơm lỗi chuyên sâu trên mô phỏng, và (3) Nạp kiểm thử trực tiếp trên các bo vi điều khiển thật cùng quy trình đo nghiệm thu mô hình vật lý.

## 7.1. Kết quả kiểm thử đơn vị và tích hợp mã lõi C99 / MISRA-C (`make test`)

- **Liên kết mã nguồn mô phỏng & kiểm thử:** https://github.com/ifiloveyouwillyoulov/park-pilot/tree/main/sim
- Toàn bộ mã nguồn trong `sim/` biên dịch sạch tuyệt đối với `gcc -Wall -Wextra -Werror -std=c99 -O2` (**0 cảnh báo, 0 lỗi**) và vượt qua **29/29 ca kiểm thử tự động (`sim/test_all.c`)**:

| Phân hệ kiểm thử | Số ca test | Nội dung ca kiểm thử tiêu biểu đã thực thi | Kết quả |
|---|---|---|---|
| **1. Giao thức `rs485_protocol`** | `8 / 8` | Vector chuẩn CRC-16 MODBUS `"123456789"` → `0x4B37`; đóng gói & giải mã khung `10 byte` (3 ô/nút); bắt chính xác lỗi sai `SOF`, tràn `LEN > 64`, khung cụt, đảo bit dữ liệu và đảo byte CRC | **PASS (100%)** |
| **2. Máy trạng thái `slot_fsm`** | `7 / 7` | Lọc trung vị cửa sổ `3` và `5` mẫu triệt xung nhiễu đơn/kép; xác nhận đúng `2.000 ms` mới chuyển `FREE ↔ OCCUPIED` và đúng `5.000 ms` mới chuyển `MISPARKED`; xóa `pending` chống cộng dồn khi người đi bộ cắt chậm qua ô | **PASS (100%)** |
| **3. Tích hợp Chủ–Tớ `bus_node`** | `8 / 8` | Chu trình `CMD_POLL` → `CMD_STATUS (0x11)`; trung tâm giữ nguyên `SLOT_RESERVED` khi nút báo cảm biến trống; tự phát hiện lệch màu đèn qua 3 bit phản hồi để gửi lại `CMD_SET_LED (0x02)`; ngắt bus `> 15.000 ms` chuyển cả 2 đầu sang `OFFLINE` / đèn trắng mờ và tự phục hồi khi nối lại | **PASS (100%)** |
| **4. Điều phối `allocator` & `park_graph`** | `6 / 6` | Kiểm tra giá trị số nguyên `alloc_cost` (Ô 2 = `301`, Ô 0 = `551`); Đối chứng G chọn Ô 0 sát cột trong khi ParkPilot chọn Ô 2 tối ưu; khóa giữ chỗ 60 s tăng tải nhánh và tự động thu hồi chỗ giữ khi `pg_tick` đếm hết hạn; trả `NO_SLOT (0xFF)` khi bãi đầy | **PASS (100%)** |
| **TỔNG HỢP BỘ KIỂM THỬ** | **`29 / 29`** | **Hoàn thành 100% kiểm chứng logic phần mềm lõi trước khi nạp xuống vi điều khiển** | **`29/29 PASS`** |

---

## 7.2. Kết quả kiểm thử chuyên sâu từng phân hệ (Bơm lỗi bit, Nhiễu cảm biến & Đa kịch bản xe)

| Bài kiểm thử chuyên sâu (Lệnh chạy) | Quy mô & Điều kiện thử thách | Số liệu kết quả đo được | Đối chiếu chỉ tiêu SPEC (Bước 2) |
|---|---|---|---|
| **Vét cạn lỗi truyền thông RS-485**<br>(`./sim --bus`) | Dựng khung trả lời thực tế `10 byte` (`80 bit`), lần lượt lật vét cạn mọi trường hợp **1 bit** ($\binom{80}{1} = 80$ ca) và mọi cặp **2 bit bất kỳ** ($\binom{80}{2} = 3.160$ ca) | Phát hiện và loại bỏ **`3.240 / 3.240` khung lỗi (`100,0%`)**, không lọt một khung sai nào qua bộ giải mã CRC-16 | **Đạt tuyệt đối** yêu cầu toàn vẹn khung truyền `100%` lỗi 1–2 bit |
| **Chống nhiễu cảm biến & Độ trễ FSM**<br>(`./sim --fsm --noise 20`) | Mô phỏng **1.000 lượt xe vào/ra** dưới nền nhiễu ngẫu nhiên **2%** trên cả 2 kênh `S1, S2` + kịch bản người đi bộ che khuất ngắn | Tỉ lệ báo sai trạng thái có xe/trống: **`0,0%`** (< 1%); thời gian đáp ứng trung bình từ lúc xe đỗ vào ô: **`2.005 ms`** | **Đạt vượt mức** cả 2 chỉ tiêu: báo sai `< 1%` và độ trễ `≤ 3.000 ms` |
| **Hiệu năng điều phối kịch bản chuẩn**<br>(`./sim`) | Kịch bản tất định **30 xe** vào/ra bãi 6 ô trong `1.400 s` (`scenario.h`), so sánh trực tiếp với phương án **Đối chứng G** | Lái TB: **`44,8` vs `47,0 cm` (-4,7%)**; Đi bộ TB: **`30,5` vs `31,0 cm` (-1,7%)**; Tổng: **`75,3` vs `78,0 cm/xe` (-3,5%)**; Thời gian chờ giảm **`61 s → 54 s`**; Lệch tải giữ `2 xe` | Chứng minh cải tiến định lượng rõ rệt trên cả quãng lái, đi bộ và thời gian chờ |
| **Kiểm chứng tính tổng quát ngẫu nhiên**<br>(`./sim --random 1000`) | Chạy **1.000 kịch bản ngẫu nhiên** độc lập với thời điểm xe đến và thời lượng đỗ biến thiên rộng | ParkPilot **thắng `579` kịch bản, hòa `163`, thua `258`** (tỉ lệ không thua đối chứng G đạt **`74,2%`**, tổng quãng cộng dồn giảm `0,3%`, biên độ `-5,8%` đến `+4,8%`) | Khẳng định lợi thế không bị phụ thuộc vào một kịch bản sắp đặt trước |
| **Thử nghiệm giới hạn bão hòa cao điểm**<br>(`./sim --peak`) | Bơm dồn dập từng đợt **5 xe cách nhau chỉ 2 giây** vào bãi 6 ô để kích hoạt tối đa thành phần tải nhánh `w4` | Quãng đi bộ vẫn giảm **`1,5%`**, nhưng tổng quãng đường cao hơn G **`+0,5%`** do bản chất tham lam cục bộ từng xe khi bãi chạm ngưỡng đầy | Nhận diện trung thực biên giới hạn của thuật toán tham lam đơn xe |

---

## 7.3. Chế tạo nguyên mẫu Firmware (`firmware/`) và Kiểm thử trên bo mạch phần cứng thật

- **Liên kết mã nguồn Firmware đa vi điều khiển:** https://github.com/ifiloveyouwillyoulov/park-pilot/tree/main/firmware
- Nhóm đã xây dựng project PlatformIO đa môi trường (`esp32_master`, `node_a_u3` cho Khu A, `node_b_od` cho Khu B) liên kết trực tiếp 5 mô-đun lõi từ `sim/`, nạp xuống phần cứng thật và ghi nhận các kết quả đo kiểm thực nghiệm quan trọng:

| Hạng mục phần cứng đã nạp & đo kiểm | Phương pháp kiểm tra thực tế | Kết quả đo & Phát hiện kỹ thuật trên mạch thật |
|---|---|---|
| **1. Bộ trung tâm Vietduino ESP32** (`ESP32-D0WD-V3 rev 3.1`, 240 MHz, MAC `8C:94:DF:6D:90:D4`) | Nạp qua cổng USB-C CH340, theo dõi Serial Monitor `115.200 bps` liên tục | Khởi động sạch (`POWERON`), tự động nhận diện trạng thái ngoại vi I2C, chạy vòng quét bus đều đặn; khi chưa nối nút đúng **sau `15,0 s` báo `nut 1 MAT LIEN LAC`, `nut 2 MAT LIEN LAC`** và chuyển 6 ô sang `X` (`SLOT_OFFLINE`); bộ nhớ Heap đứng yên ở **`344.888 byte`** (không rò bộ nhớ). |
| **2. Hai nút cảm biến STM32F103 Blue Pill 128 KB** (`node_a_u3` địa chỉ `1` & `node_b_od` địa chỉ `2`) | Nạp qua mạch nạp `ST-Link V2` (`Verified OK`), đọc trực tiếp biến RAM qua giao diện gỡ lỗi **SWD** khi chip đang chạy | `uwTick` tăng đều, `IWDG 4 s` hoạt động ổn định; đọc RAM xác nhận đúng `addr = 1` (bo A) và `addr = 2` (bo B), 3 ô khởi tạo `SLOT_FREE`, đèn `PC13` nháy `1 Hz` khi có chủ bus và tự chuyển nháy nhanh `5 Hz` + trạng thái đèn trắng mờ sau `15 s` ngắt chủ bus.<br>*(Phát hiện phần cứng quan trọng: sàng lọc và loại ra 1 bo Blue Pill 64 KB cũ bị hỏng chân nhận `PA10` không lên cờ `RXNE`, thay bằng bo 128 KB mới; đồng thời phát hiện lô chip clone có thanh ghi `UID = 0` nên áp dụng quy trình dán nhãn cứng **A / B** lên bo).* |
| **3. Bus UART đa điểm Open-Drain `3,3 V`** (`ESP32 ↔ 2 × STM32` chạy đồng thời — `27/12`) | Loại bỏ mô-đun trung gian `MAX485`; nối `ESP32 GPIO17` → `PB11` (Khu A `node_a_u3`) + `PA10` (Khu B `node_b_od`); gộp `PB10 + PA9` (Open-Drain) về `GPIO16` (pull-up) + `GND` chung | **Cả 2 nút `nut 1 ONLINE \| nut 2 ONLINE` đồng thời**, biến đếm lỗi khung `err_frames = 0`, **một vòng hỏi trọn 2 nút chỉ mất `~4 ms`** (`<< 50 ms` chỉ tiêu SPEC); rút dây nút nào sau đúng `15,0 s` báo `OFFLINE XXX` nút đó. Khu A đã đấu đủ `6 IR (PA0–PA5)` + `3 bóng WS2812B` báo chuẩn cả 3 trạng thái Trống / Có xe / Đỗ lệch. |
| **4. Driver đèn WS2812B rời (`TIM4 + DMA1_CH7`, `PB7`, `3 bóng/nút`)** | Đọc thanh ghi `TIM4/DMA1` qua SWD và chạy thật 3 bóng `WS2812B` rời nối tiếp `DOUT → DIN` | `TIM4` chạy chuẩn `800 kHz` (`ARR = 89`), xung **`0,28 µs / 0,75 µs` (`20 / 54` nhịp)**, `RESET = 300 µs` (một khung 3 bóng chỉ mất `~90 µs` nền DMA), nối thẳng `PB7` không cần `74AHCT125`. |
| **5. Cụm `OLED (0x3C)`, `VL53L0X (0x29)` + Đèn giao thông 3 màu & 2 Cổng `IR + Servo` (`27–28/12`)** | Kiểm chứng đồng thời `0x3C + 0x29` trên I2C (`GPIO21/22`), đèn giao thông `D14/13/33` và 2 cổng `IR D23/25 + Servo D18/19` | • **`OLED 0x3C`:** Hiện chữ lớn `CON n cho`, `Khu A/B` và vẽ **mũi tên lớn `32×32` (`TRAI / PHAI`)** gợi ý ô tiếp theo & giữ `Moi vao o N` trong `15 s`.<br>• **`VL53L0X + Đèn giao thông`:** Bù `-12 mm`, ngưỡng `22 / 42 / 65 mm`, vùng trễ `4 mm` + lọc `3 mẫu (~90 ms)` chạy mượt 4 mốc không nháy.<br>• **2 Cổng đối xứng:** Cổng vào `D18` đóng `667` ↔ mở `1.667 µs`; Cổng ra `D19` đóng `1.667` ↔ mở `667 µs`, trễ đóng `2,0 s`, tự thử cấp lại mỗi `2,0 s` khi chờ lúc đầy, `0` reset. |

---

## 7.4. Quy trình 4 bài đo nghiệm thu vật lý trên mô hình hoàn chỉnh 1:64

Sau khi hoàn tất gắn 12 cảm biến IR (cấp `3,3 V`), 6 bóng WS2812B và cụm I2C lên mặt sàn `400 × 300 mm`, toàn hệ thống sẽ được nghiệm thu bằng 4 phép đo vật lý dưới đây (**chưa đo tính đến 28/12**; cột cuối là tiêu chí đạt):

| STT | Chỉ tiêu vật lý cần nghiệm thu | Dụng cụ & Thiết bị đo | Quy trình thực hiện phép đo | Ngưỡng đạt yêu cầu (Pass Criteria) |
|---|---|---|---|---|
| 1 | **Thời gian đáp ứng đổi màu đèn ô đỗ** | Điện thoại quay video tốc độ cao **60 fps** (`16,67 ms/khung hình`) | Đưa xe mô hình 1:64 vào ô và rút xe rời ô 20 lần; đếm số khung hình từ lúc thân xe dừng ổn định trong ô tới khung hình đèn WS2812 đổi sang Đỏ/Xanh | Trung bình và cực đại **≤ 3,0 giây** (`≤ 180 khung hình` ở 60 fps) |
| 2 | **Tỉ lệ báo sai & Phát hiện đỗ lệch** | Xe Hot Wheels 1:64 + bảng ghi đối chiếu quan sát trực tiếp | Chạy **100 lượt** đỗ chuẩn vào/ra trên cả 6 ô (kiểm tra nhiễu chéo giữa 2 ô kề nhau) và **50 lượt** đặt xe đỗ chéo/đè vạch chỉ che 1 mắt IR | Báo sai trạng thái trống/đầy **< 1%** (`0/100` lỗi); bắt đúng đỗ lệch **> 90%** (`≥ 46/50` lượt lên đèn Vàng sau 5 s) |
| 3 | **Độ chính xác dẫn dừng 3 vùng** | **Thước kẹp cơ khí / điện tử** (độ chia `0,1 mm`) | Tiến xe từ xa vào ô trình diễn gắn `VL53L0X`, phanh dừng ngay tại thời điểm đèn dẫn dừng vừa chuyển từ Cam sang **Đỏ**, đo cự ly thực tế tới vách sau trong 20 lượt | Đèn chuyển vùng mượt đúng mốc quy đổi, độ lệch vị trí dừng lặp lại ổn định quanh mốc ngưỡng Đỏ |
| 4 | **Độ ổn định nguồn & Sụt áp tải động** | **Đồng hồ vạn năng số (DMM)** đo áp DC & theo dõi cờ Reset ESP32 | Đặt que đo tại đường `5 V` nhánh Logic (Nhánh 1) và chân `3,3 V` của ESP32 trong lúc kích hoạt đồng thời cả 2 servo cổng quay liên tục + 6 bóng LED sáng | Điện áp Nhánh 1 giữ trong `5,0 V ± 5%` (`4,75 – 5,25 V`), **0 lần** xảy ra `BROWNOUT_RST` trên log ESP32 |

---

## 7.5. Bảng phân tích tình huống sự cố và cơ chế dự phòng an toàn (Fault-Tolerance & Fallback)

Để đảm bảo hệ thống nhúng vận hành bền bỉ trong môi trường thực tế và không bị tê liệt dây chuyền khi một thành phần gặp trục trặc, toàn bộ 7 kịch bản sự cố phần cứng – truyền thông – vận hành đã được thiết kế sẵn cơ chế tự phòng vệ và phục hồi:

| Tình huống sự cố thực tế | Hiện tượng & Tác động tiềm ẩn | Cơ chế tự xử lý, cô lập lỗi & Dự phòng đã hiện thực trên ParkPilot | Mã YC kiểm chứng |
|---|---|---|---|
| **1. Mất sóng Wi-Fi hoặc sập máy chủ MQTT Broker** | Không đẩy được bản tin giám sát từ xa lên Dashboard | Mạng điều khiển nội bộ `ESP32 ↔ RS-485 ↔ 2 × STM32`, cổng Servo, màn hình OLED và đèn WS2812 **vẫn vận hành tự chủ 100% tại chỗ**; ESP32 chỉ thử kết nối lại không chặn mỗi `5 s` (`socket timeout 2 s`), đồng thời Broker tự phát *Last Will* `parkpilot/online = "0"` báo mất kết nối. | `FR10`, `NFR06` |
| **2. Đứt cáp bus RS-485 hoặc mất nguồn 1 nút khu vực** | Trung tâm không đọc được trạng thái 3 ô của nhánh bị sự cố | Sau đúng **`15.000 ms`**, nút mất bus tự chuyển 3 ô sang đèn **Trắng mờ** + nháy nhanh `PC13 5 Hz`; phía ESP32 chuyển riêng 3 ô đó sang `SLOT_OFFLINE`, ngừng cộng vào biển cổng, bắn cảnh báo `parkpilot/alert` nhưng **vẫn tiếp tục cấp chỗ bình thường cho khu còn lại**. Khi nối lại dây, hệ thống tự đồng bộ trở lại ngay ở chu kỳ `500 ms` kế tiếp. | `FR09`, `NFR02` |
| **3. Nhiễu điện từ đảo bit trên bus / Rớt gói đặt màu đèn `0x02`** | Nút có nguy cơ nhận lệnh sai hoặc hiển thị sai màu đèn so với trung tâm | Mã **`CRC-16/MODBUS`** chặn `100%` lỗi 1–2 bit (`3.240/3.240` ca), bỏ khung hỏng và tăng biến đếm `err_frames`; ở chu kỳ `500 ms` tiếp theo, ESP32 đọc **3 bit hồi tiếp màu đèn thực tế** trong khung `0x11`, phát hiện lệch màu và **tự động phát bù khung `0x02`** cho tới khi khớp. | `FR08`, `NFR02` |
| **4. Xe qua cổng vào nhưng không vào ô được cấp (bỏ đi / đỗ nhầm ô)** | Ô được giữ chỗ có nguy cơ bị khóa treo vĩnh viễn làm hao hụt chỗ trống | Bộ đếm lùi **`pg_tick()` mỗi `1 s`** tự động hủy trạng thái `SLOT_RESERVED` sau **`60 giây`**, trả ô về `SLOT_FREE` (đèn Xanh tĩnh) và hoàn lại tải nhánh `branch_load`; trong khi ô bị xe đỗ nhầm vẫn tự động chuyển sang `SLOT_OCCUPIED` (đèn Đỏ) sau `2 s` nhờ cảm biến IR tại chỗ. | `FR01`, `FR05` |
| **5. Người đi bộ cắt ngang ô hoặc xe đang đánh lái chéo vào ô** | Gây nháy đèn báo giả hoặc báo nhầm lỗi xe đỗ lệch vạch | **Bộ lọc trung vị `3/5 mẫu`** cắt đứt gai nhiễu ngắn; FSM yêu cầu duy trì đủ **`2.000 ms`** mới chốt vào/ra và đủ **`5.000 ms`** mới chốt đỗ lệch (`SLOT_MISPARKED`), đồng thời xóa sạch bộ đếm `pending` ngay khi cảm biến về `(0, 0)` để chống cộng dồn nhiễu. | `FR01`, `FR02`, `NFR02` |
| **6. Hai động cơ Servo cổng khởi động cùng lúc hoặc kẹt cơ khí** | Dòng đỉnh vọt lên `~1,4 A` gây sụt áp làm reset vi điều khiển ESP32 | **Tách riêng Nhánh nguồn 5 V #2** kéo thẳng từ nguồn `5 V – 3 A` nuôi 2 Servo (chỉ nối chung tại điểm gốc **Star-GND**) kết hợp cụm tụ bù `470 µF / 1.000 µF / 100 nF`, giữ đường 5 V logic phẳng (`0` lần `BROWNOUT_RST`, có in cờ `esp_reset_reason` để giám sát). | `FR03`, `NFR03` |
| **7. Treo vòng lặp phần mềm cục bộ hoặc tuột dây cảm biến lẻ** | Vi điều khiển đứng máy hoặc chân GPIO nổi gây đọc trạng thái ngẫu nhiên | Kích hoạt Watchdog phần cứng độc lập **`IWDG 4 s`** (STM32) và **`TWDT 8 s`** (ESP32) tự khởi động lại chip khi treo; vì bản gốc trạng thái giữ chỗ nằm ở ESP32 nên nút STM32 vừa reboot sẽ được đồng bộ lại màu đèn sau `≤ 500 ms`; các chân `PA0–PA5` bật `INPUT_PULLUP` nên đứt dây cảm biến sẽ về mức an toàn *"không có xe"*. | `NFR03`, `NFR06` |

---

# BƯỚC 8. THƯƠNG MẠI HÓA SẢN PHẨM *(Định hướng mở rộng ngoài phạm vi học phần)*

> **Ghi chú phạm vi:** Trong khuôn khổ bài tập lớn học phần *Hệ thống nhúng và thiết kế giao tiếp*, dự án dừng lại ở việc hoàn thiện nguyên mẫu phần cứng – phần mềm và kiểm thử đánh giá tại **Bước 7**. Tuy nhiên, theo đúng quy trình thiết kế sản phẩm 9 bước hoàn chỉnh, để chuyển hóa nguyên mẫu ParkPilot thành sản phẩm công nghiệp thương mại hóa được cần thực hiện các hạng mục kỹ thuật sau ở Bước 8:

1. **Thiết kế và gia công bảng mạch in công nghiệp (Custom Industrial PCB):**
   - Chuyển từ kiến trúc ghép nối bộ kit phát triển sang bo mạch in 2–4 lớp FR-4 chuyên dụng cho **Bộ tập trung tầng (Zone Master)** và **Nút điều khiển cụm ô (Bay Controller Node)**, tích hợp đầy đủ khối bảo vệ công nghiệp đã đối chiếu ở Bước 6: cây nguồn hạ áp DC–DC dải rộng **`12 – 24 V DC`** (`MP1584EN` + lọc EMI), diode chống ngược cực (`SS34`), diode TVS triệt xung sét lan truyền / phóng tĩnh điện ESD trên đường RS-485 (`SM712-02HTG`) và trên đường nguồn (`SMBJ28A`).
2. **Chuẩn hóa đầu đo vật lý cho môi trường hầm xe thực tế:**
   - Thay module hồng ngoại học tập `MH-IR01` (nhạy bụi khói và ánh nắng xiên) bằng ** cặp cảm biến siêu âm công nghiệp gắn trần** hoặc **cảm biến laser ToF tầm xa / địa từ âm sàn đạt chuẩn kín bụi–ẩm `IP54 / IP65`**, hoạt động ổn định trong dải nhiệt độ `-10 °C đến +60 °C` và môi trường khói xăng dầu tầng hầm.
3. **Đóng gói vỏ cơ khí, đầu nối chuẩn hóa và chứng nhận hợp chuẩn:**
   - Thiết kế vỏ nhựa ABS chống cháy `UL94-V0` gắn thanh ray tủ điện (`DIN-rail`) cho bộ điều khiển và đế gắn máng cáp nhanh kết nối giắc chống tuột (`RJ45` hoặc domino rời `Phoenix Contact`) cho trục RS-485; thực hiện đo kiểm tương thích điện từ (**EMC/EMI**), an toàn điện hạ áp và tuân thủ RoHS.
4. **Tối ưu giá thành sản xuất loạt (DFM / Cost-down BOM):**
   - Hàn dán bề mặt tự động (**SMT**) toàn bộ chip vi điều khiển (`STM32F103` / `STM32G0`, `ESP32-WROOM-32E`, `SN65HVD72DR`) trực tiếp lên một bo duy nhất, giúp hạ giá thành phần cứng ước tính xuống mức **< 15 – 25 USD / ô đỗ** khi sản xuất quy mô từ 500–1.000 ô (rẻ hơn từ 4 đến 10 lần so với các hệ thống nhập khẩu ở Phân khúc 1 & 2).

---

# BƯỚC 9. BÁN HÀNG, TRIỂN KHAI THỊ TRƯỜNG VÀ BẢO TRÌ *(Định hướng ngoài phạm vi học phần)*

Khi sản phẩm đã hoàn tất đóng gói thương mại ở Bước 8, giai đoạn đưa ra thị trường và vận hành vòng đời sản phẩm (Bước 9) được định hình theo mô hình giải pháp B2B:

1. **Định vị phân khúc khách hàng mục tiêu:**
   - Tập trung vào phân khúc đang bỏ ngỏ tại Việt Nam là **các bãi đỗ tầng hầm quy mô vừa và nhỏ (50 – 300 chỗ đỗ)** tại chung cư nội đô, tòa nhà văn phòng hạng B/C, bệnh viện tư nhân và bãi xe cao tầng — nhóm khách hàng cần tính năng điều phối chỉ định ô chống ùn tắc và cảnh báo đỗ sai vạch nhưng không thể chi trả mức `400 – 800 USD/ô` của hệ thống camera ngoại nhập.
2. **Mô hình cung cấp sản phẩm & dịch vụ tích hợp:**
   - **Gói thiết bị phần cứng theo mô-đun nhánh:** Cung cấp theo từng tủ trung tâm tầng kết hợp số lượng nút mở rộng linh hoạt dọc theo trục cáp xoắn đôi RS-485 (mỗi nút quản lý 3–8 ô lân cận, giảm tối đa khối lượng dây đồng thi công).
   - **Gói phần mềm quản trị & tích hợp cổng vé:** Nền tảng Web Dashboard / Mobile App kết nối trực tiếp với luồng bản tin JSON MQTT sẵn có của ParkPilot, cho phép tích hợp cùng hệ thống thẻ từ / camera LPR có sẵn tại trạm soát vé cổng vào để in hoặc hiển thị mã ô đỗ vừa được chỉ định (`ví dụ: Khu A – Ô A2`) ngay trên màn hình làn vào.
3. **Quy trình lắp đặt, chẩn đoán lỗi từ xa và bảo trì vận hành:**
   - Nhờ cơ chế **Watchdog mất liên lạc 15 giây cô lập theo từng nút** và bản tin cảnh báo `parkpilot/alert` đã thiết kế sẵn từ lõi, khi một nhánh dây hoặc một nút khu vực gặp sự cố, hệ thống tự động bật đèn trắng mờ tại cụm đó và loại các ô lỗi khỏi danh sách cấp phát mà **không làm sập toàn bãi xe**.
   - Kỹ thuật viên bảo trì nhận cảnh báo đích danh địa chỉ nút hỏng qua Dashboard, thực hiện thay nóng bo nút theo địa chỉ định sẵn và hiệu chuẩn tự động trong vài phút, tối thiểu hóa chi phí vận hành sau bán hàng.

---

# TÀI LIỆU THAM KHẢO

1. `[1]` Y. Geng and C. G. Cassandras, *"New 'Smart Parking' System Based on Resource Allocation and Reservations"*, **IEEE Transactions on Intelligent Transportation Systems**, Vol. 14, No. 3, pp. 1129–1139, Sept. 2013, https://doi.org/10.1109/TITS.2013.2252428.
2. `[2]` M. Mohandes, M. Deriche, M. T. Abuelma'atti, and N. Tasadduq, *"Preference-based smart parking system in a university campus"*, **IET Intelligent Transport Systems**, Vol. 13, No. 2, pp. 376–384, 2019, https://doi.org/10.1049/iet-its.2018.5207.
3. `[3]` B. Li, Y. Pei, H. Wu, and D. Huang, *"MADM-based smart parking guidance algorithm"*, **PLOS ONE**, Vol. 12, No. 12, `e0188283`, Dec. 2017, https://doi.org/10.1371/journal.pone.0188283.
4. `[4]` Kho mã nguồn tham chiếu 1: `adwar1209/iot-smart-parking-esp32`, https://github.com/adwar1209/iot-smart-parking-esp32.
5. `[5]` Kho mã nguồn tham chiếu 2: `aymanmali/smart-parking-guidance-system` (Giấy phép MIT), https://github.com/aymanmali/smart-parking-guidance-system.
6. `[6]` Park Agility, *"Parking Guidance Bay Sensors"*, https://www.parkagility.com/technologies/bay-sensors/.
7. `[7]` Kyosis, *"Automated Parking Guidance System"*, https://kyosis.com/solutions/automated-parking-guidance-system/.
8. `[8]` INDECT, *"Parking Guidance Systems powered by INDECT"*, https://www.parking.net/parking-industry/parking-guidance-systems.
9. `[9]` Omnitec Security, *"Ultrasonic Parking Guidance System"*, https://www.omnitecgroup.com/solutions/ultrasonic-parking-guidance-system/.
10. `[10]` Winsparking, *"Parking Guidance System Installation"*, https://winsparking.com/build/guidance-system.
11. `[11]` Entry2Exit, *"Best Parking Guidance Systems"*, https://entry2exit.com/blog/best-parking-guidance-systems/.
12. `[12]` Hikvision, *"Giải pháp bãi đỗ xe thông minh (Smart Parking Solutions)"*, https://www.hikvision.com/vn/solutions/solutions-by-scenario/parking-lots.
13. `[13]` Hella, *"Park Distance Control — Technical Information PDF"*, https://www.hella.com/forvia-us/assets/documents/BI_Park_Distance_Control_2026.pdf.
14. `[14]` Swann, *"Garage Parking Sensor — Product Specification Sheet"*, https://ca.swann.com/swads-garsen.
15. `[15]` Kho mã nguồn chính thức dự án ParkPilot — Nhóm 17 (`176063`), https://github.com/ifiloveyouwillyoulov/park-pilot.
16. `[16]` Z. Qin, M. Han, *et al.*, *"Optimal Parking Space Selection and Vehicle Driving Decision for Autonomous Parking System Based on Multi-Attribute Decision"*, **MDPI Electronics**, Vol. 13, No. 9, Art. 1760, May 2024, https://doi.org/10.3390/electronics13091760.
17. `[17]` F. Messina, M. Russo, C. Santoro, F. F. Santoro, and A. Tudisco, *"Evaluation of a Lightweight IoT Protocol for Intelligent Parking Management in Urban Environments"*, **MDPI Applied Sciences**, Vol. 15, No. 17, Art. 9621, Sept. 2025, https://doi.org/10.3390/app15179621.
18. `[18]` T. S. Lin, H. Rivano, and F. Le Mouël, *"A Survey of Smart Parking Solutions"*, **IEEE Transactions on Intelligent Transportation Systems**, Vol. 18, No. 12, pp. 3229–3253, Dec. 2017, https://doi.org/10.1109/TITS.2017.2685143.
19. `[19]` N. M. Laković, *et al.*, *"Application of low-cost VL53L0X ToF sensor for robot environment detection"*, **2019 18th International Symposium INFOTEH-JAHORINA (INFOTEH)**, IEEE, pp. 1–4, Mar. 2019, https://doi.org/10.1109/INFOTEH.2019.8717779.
20. `[20]` H.-Y. Zhou and Z.-H. Li, *"An Intelligent Parking Management System Based on RS485 and RFID"*, **2016 International Conference on Cyber-Enabled Distributed Computing and Knowledge Discovery (CyberC)**, IEEE, pp. 355–359, Oct. 2016, https://doi.org/10.1109/CyberC.2016.74.
21. `[21]` D. C. Shoup, "Cruising for parking", Transport Policy, tập 13, số 6, trang 479–486, năm 2006, https://doi.org/10.1016/j.tranpol.2006.05.005.
22. `[22]` R. R. Weinberger, A. Millard-Ball và R. C. Hampshire, "Parking search caused congestion: Where's all the fuss?", Transportation Research Part C, năm 2020, https://doi.org/10.1016/j.trc.2020.102781.
23. `[23]` M. Y. I. Idris và cộng sự, "Car Park System: A Review of Smart Parking System and its Technology", Information Technology Journal, tập 8, số 2, trang 101–113, năm 2009, https://doi.org/10.3923/itj.2009.101.113.
24. `[24]` J. J. Barriga và cộng sự, "Smart Parking: A Literature Review from the Technological Perspective", Applied Sciences, tập 9, số 21, bài 4569, năm 2019, https://doi.org/10.3390/app9214569.
25. `[25]` A. Fahim, M. Hasan và M. A. Chowdhury, "Smart parking systems: comprehensive review based on various aspects", Heliyon, tập 7, số 5, bài e07050, năm 2021, https://doi.org/10.1016/j.heliyon.2021.e07050.
26. `[26]` J. A. Vera-Gómez, A. Quesada-Arencibia, C. R. García, R. Suárez Moreno và F. Guerra Hernández, "An Intelligent Parking Management System for Urban Areas", Sensors, tập 16, số 6, bài 931, năm 2016, https://doi.org/10.3390/s16060931.
27. `[27]` M. A. R. Abdeen, I. A. Nemer và T. R. Sheltami, "A Balanced Algorithm for In-City Parking Allocation: A Case Study of Al Madinah City", Sensors, tập 21, số 9, bài 3148, năm 2021, https://doi.org/10.3390/s21093148.
28. `[28]` T. N. Pham, M.-F. Tsai, D. B. Nguyen, C.-R. Dow và D.-J. Deng, "A Cloud-Based Smart-Parking System Based on Internet-of-Things Technologies", IEEE Access, tập 3, trang 1581–1591, năm 2015, https://doi.org/10.1109/ACCESS.2015.2477299.
29. `[29]` Z. Ji, I. Ganchev, M. O'Droma, L. Zhao và X. Zhang, "A Cloud-Based Car Parking Middleware for IoT-Based Smart Cities: Design and Implementation", Sensors, tập 14, số 12, trang 22372–22393, năm 2014, https://doi.org/10.3390/s141222372.
30. `[30]` V. K. Sarker, T. N. Gia, I. Ben Dhaou và T. Westerlund, "Smart Parking System with Dynamic Pricing, Edge-Cloud Computing and LoRa", Sensors, tập 20, số 17, bài 4669, năm 2020, https://doi.org/10.3390/s20174669.
31. `[31]` P. R. L. de Almeida, L. S. Oliveira, A. S. Britto Jr., E. J. Silva Jr. và A. L. Koerich, "PKLot – A robust dataset for parking lot classification", Expert Systems with Applications, tập 42, số 11, trang 4937–4949, năm 2015, https://doi.org/10.1016/j.eswa.2015.02.009.
32. `[32]` G. Amato, F. Carrara, F. Falchi, C. Gennaro, C. Meghini và C. Vairo, "Deep learning for decentralized parking lot occupancy detection", Expert Systems with Applications, tập 72, trang 327–334, năm 2017, https://doi.org/10.1016/j.eswa.2016.10.055.
33. `[33]` A. H. M. Almawgani và cộng sự, "Smart and efficient system for the detection of wrong cars parking", Bulletin of Electrical Engineering and Informatics, tập 10, số 4, trang 1968–1978, năm 2021, https://doi.org/10.11591/eei.v10i4.2634.
34. `[34]` P. Koopman và T. Chakravarty, "Cyclic Redundancy Code (CRC) Polynomial Selection For Embedded Networks", International Conference on Dependable Systems and Networks (DSN), trang 145–154, năm 2004, https://doi.org/10.1109/DSN.2004.1311885.
35. `[35]` A. Al Mamun, A. Hasib, A. S. M. Mussa, R. Hossen và A. Rahman, "IoT-Enabled Smart Car Parking System through Integrated Sensors and Mobile Applications", bản thảo arXiv:2412.10774, năm 2024, https://arxiv.org/abs/2412.10774.
36. `[36]` Phạm Thành Nam, Phạm Xuân Kiên và Đoàn Mạnh Cường, "Xây dựng mô hình hệ thống bãi đỗ xe thông minh tại Việt Nam dựa trên công nghệ Internet of Things và Cloud Server", Tạp chí Khoa học và Công nghệ Đại học Thái Nguyên, năm 2021, https://doi.org/10.34238/tnu-jst.4518.
37. `[37]` Saenong và cộng sự, "Sistem Monitoring Ketersediaan Slot Parkir Berbasis Internet of Things (IoT) Menggunakan ESP32 dan Sensor Ultrasonik", TIN: Terapan Informatika Nusantara, tập 6, số 12, trang 2236–2245, năm 2026, https://doi.org/10.47065/tin.v6i12.9504.
38. `[38]` STMicroelectronics, VL53L0X, World's smallest Time-of-Flight ranging and gesture detection sensor, tài liệu DS11555 bản 6, địa chỉ https://st.com/en/product/vl53l0x.html.
39. `[39]` SWARCO USS350E/D, https://swarco.com/products/detection-sensors/parking-data-acquisition/indoor-parking-data-acquisition/single.
40. `[40]` Bosch Parking Lot Sensor, https://lora-alliance.org/wp-content/uploads/2019/07/parking-lot-sensor-datasheet.pdf.
41. `[41]` Elefine PGS, https://www.elefinetech.com/ultrasonic-sensor-parking-guidance-system/.
42. `[42]` Keytop Zone Controller, https://made-in-china.com/showroom/amylyn89/product-detailRBCmztVcbhWk/China-Keytop-Parking-Guidance-Zone-Controller.html.
43. `[43]` Nedap SENSIT, https://www.parking.net/parking-showcases/nedap-identification-systems/nedap-wireless-vehicle-detection-system-sensit-accurate-parking-occupancy-detection-system.
44. `[44]` TKH Park Assist M5, https://tkhsecurity.com/us/park-assist-parking-guidance-system-m5-smart-sensor/.
45. `[45]` KPS (Khai Phát, Việt Nam), https://kps.com.vn/tin-tuc/he-thng-bao-ch-trng-bai-xe-thong-minh-261.html.
46. `[46]` Kho mã nguồn aveklan/smart-parking, https://github.com/aveklan/smart-parking.
47. `[47]` Kho mã nguồn giordano95/SmartPark, https://github.com/giordano95/SmartPark.
48. `[48]` Kho mã nguồn Muhaiminul-Hasan/RFID-based-Smart-Parking-System-using-ESP32, https://github.com/Muhaiminul-Hasan/RFID-based-Smart-Parking-System-using-ESP32.
49. `[49]` Kho mã nguồn PedemonteGiacomo/SmartParking, https://github.com/PedemonteGiacomo/SmartParking.
50. `[50]` Kho mã nguồn ahmedanwar1/ACP_IOT, https://github.com/ahmedanwar1/ACP_IOT.
51. `[51]` Kho mã nguồn Hamedius/smart-parking-arduino, https://github.com/Hamedius/smart-parking-arduino.
52. `[52]` Kho mã nguồn ManashaYoges/Smart-parking-System, https://github.com/ManashaYoges/Smart-parking-System.
53. `[53]` Kho mã nguồn shakilahmedemon/stm32-smart-parking-system, https://github.com/shakilahmedemon/stm32-smart-parking-system.
54. `[54]` Kho mã nguồn vavilalamohanvamsikrishna-crypto/smart-parking-stm32, https://github.com/vavilalamohanvamsikrishna-crypto/smart-parking-stm32.
55. `[55]` Kho mã nguồn 17shravani/Embedded-systems--Smart-Parking-System-using-Ultrasonic-Sensors, https://github.com/17shravani/Embedded-systems--Smart-Parking-System-using-Ultrasonic-Sensors.
56. `[56]` Kho mã nguồn adarshsrivastav23905/Smart-Parking-System-Using-Ultrasonic-Sensors, https://github.com/adarshsrivastav23905/Smart-Parking-System-Using-Ultrasonic-Sensors.
57. `[57]` Kho mã nguồn fabiocarrara/deep-parking, https://github.com/fabiocarrara/deep-parking.
58. `[58]` Kho mã nguồn tassnemo/Smart-Parking-System-NTI, https://github.com/tassnemo/Smart-Parking-System-NTI.
59. `[59]` Kho mã nguồn DK2406/Smart-Parking-System, https://github.com/DK2406/Smart-Parking-System.

*Các liên kết `[21]`–`[59]` truy cập ngày 28 tháng 12 năm 2026.*
