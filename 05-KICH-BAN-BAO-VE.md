# Kịch bản bảo vệ ParkPilot, Nhóm 17

Bản này là phần tóm tắt để tập nói. Bản đầy đủ có nội dung từng trang, bảng, hình và ghi chú cho người dựng slide nằm ở `Script-slide-ParkPilot-Nhom17.docx`. Hai bản dùng chung số trang và lời nói.

Tổng 54 trang, đọc hết lời nói khoảng 9 phút 35 giây (tính 3,4 tiếng mỗi giây). Trang ghi "lướt" chỉ nói một câu, để thầy cô mở lại khi hỏi.

## 1. Thứ tự và thời lượng

| Phần | Trang | Thời lượng | Người nói |
|---|---|---|---|
| Mở đầu | 1–3 | 0 phút 25 giây | Minh |
| Bước 1. Khảo sát | 4–20 | 3 phút 25 giây | Minh, Hiệp, Hy, Lâm |
| Bước 2. Chỉ tiêu | 21–25 | 0 phút 45 giây | Lâm |
| Bước 3. Kế hoạch, phân công | 26–29 | 0 phút 35 giây | Minh |
| Bước 4. Thiết kế hệ thống | 30–38 | 1 phút 35 giây | Minh, Hy, Lâm |
| Bước 5. Tính toán, linh kiện | 39–44 | 0 phút 55 giây | Hiệp |
| Bước 6. Chọn phương án | 45–47 | 0 phút 35 giây | Hiệp, Minh |
| Bước 7. Kiểm thử | 48–51 | 0 phút 50 giây | Minh, Lâm, Hy |
| Bước 8, 9 và kết luận | 52–54 | 0 phút 30 giây | Hiệp, Minh, Cả nhóm |

Thời lượng từng người: Minh 3 phút 50 giây; Hiệp 2 phút 15 giây; Hy 1 phút 35 giây; Lâm 1 phút 50 giây.

## 2. Lời nói từng trang

### Mở đầu (trang 1–3)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 1 | Trang bìa | Minh | Em chào thầy cô. Em là Minh, thay mặt nhóm 17 trình bày ParkPilot, hệ thống chỉ cho mỗi xe đúng một ô đỗ, làm trên mô hình sáu ô. |
| 2 | Nội dung trình bày | Minh | *(lướt)* Bài đi theo chín bước của quy trình thiết kế. Nhóm em nói kỹ nhất ở phần khảo sát và phần phân công. |
| 3 | Bốn thành viên, mỗi người một mảng chuyên môn | Minh | Nhóm chia theo chuyên môn. Em lo thuật toán và ghép hệ thống, Hy lo truyền thông, Lâm lo cảm biến và kiểm thử, Hiệp lo phần cứng. Ai làm phần nào thì trả lời câu hỏi phần đó. |

### Bước 1. Khảo sát (trang 4–20)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 4 | Đặt vấn đề: tìm chỗ đỗ trong hầm | Minh | Trong hầm không có định vị, người lái phải tự đi tìm chỗ. Hai xe có thể cùng nhắm một ô, xe đỗ đè vạch thì mất thêm chỗ. Các nguồn về thời gian tìm chỗ trái ngược nhau, nên nhóm em không hứa giảm bao nhiêu phần trăm tắc đường. |
| 5 | Tổng quan sản phẩm: năm cách phát hiện xe | Hiệp | Sản phẩm hiện có dùng năm cách phát hiện xe. Siêu âm phổ biến nhất trong nhà, camera biết nhiều nhất nhưng cần máy chủ. Nhóm em dùng hai hồng ngoại cho mỗi ô vì nhỏ, vừa với ô mô hình rộng bốn mươi hai mi-li-mét. |
| 6 | Phạm vi khảo sát: 22 sản phẩm, 25 bài báo, 16 kho mã | Minh | Nhóm em đọc hai mươi hai sản phẩm, hai mươi lăm bài báo và mười sáu kho mã. Bảng này ghi ai đọc bao nhiêu nguồn. Có ba bài chưa đọc được toàn văn, nhóm em ghi rõ. |
| 7 | Phân khúc thấp: thiết bị báo khoảng cách | Hiệp | *(lướt)* Nhóm rẻ nhất chỉ báo còn cách tường bao xa, cho một xe. Không nối mạng, bãi không biết gì. Nhóm em chỉ dùng làm mốc so sánh. |
| 8 | Tầm trung: sáu hệ dẫn đường trọn gói | Minh | Đây là các hệ trọn gói. Phần lớn có cảm biến và đèn riêng cho mỗi ô, thêm biển báo số chỗ. Từ Park Agility nhóm em học cách gắn cảm biến và đèn cho từng ô, từ Kyosis học cách chỉ đường ba cấp. |
| 9 | Tầm trung: sáu thiết bị có dây | Hy | Em là Hy. Em đọc nhóm thiết bị có dây để xem hãng nối cảm biến thế nào. Năm trong sáu sản phẩm này có nêu RS-485. Elefine nối ba mươi hai cảm biến trên một bus, đó là mốc quy mô thật cho phần truyền thông của em. |
| 10 | Tầm trung: ba cảm biến không dây | Lâm | *(lướt)* Em là Lâm. Ba loại này không cần dây nhưng phải thay pin và không có đèn tại ô. Điểm đáng học là hãng ghép hai loại cảm biến cho một ô để bớt nhầm. |
| 11 | Cao cấp: ba hệ camera | Hiệp | Em là Hiệp. Nhóm cao cấp dùng camera nhìn ba đến sáu ô, đọc được biển số và biết xe đè vạch. Nhóm em lấy ý tưởng báo đè vạch, nhưng làm bằng hai hồng ngoại vì vi điều khiển không xử lý ảnh nổi. |
| 12 | So ba phân khúc: trả thêm tiền thì được gì | Hiệp | Trả thêm tiền thì được gì? Rẻ nhất chỉ báo khoảng cách. Tầm trung biết từng ô. Cao cấp biết thêm biển số. Trong các trang đã đọc, nhóm em không thấy trang nào nêu việc chọn sẵn một ô cho từng xe. Đó là phần nhóm em làm. |
| 13 | Bài báo về nhu cầu, chọn ô và giữ chỗ | Minh | Bảy bài này là gốc của phần thuật toán. Geng cho em ý tưởng giữ chỗ và mốc so sánh G. Bo Li cho cách đưa các tiêu chí về cùng thang rồi cộng trọng số. Qin chọn tới từng ô. |
| 14 | Bài báo về cảm biến và phát hiện đỗ sai | Lâm | *(lướt)* Các bài về cảm biến cho thấy hồng ngoại rẻ và hợp trong nhà, camera chính xác nhưng nặng. Bài của Almawgani bắt đỗ sai đúng chín mươi sáu phần trăm, nên nhóm đặt mức trên chín mươi. |
| 15 | Bài báo về truyền thông và mô hình tương tự | Hy, Hiệp | *(lướt)* Messina cho thấy ESP32 mất mạng vẫn chạy tại chỗ được, nên MQTT của nhóm chỉ là phần thêm. Ba bài cuối do Hiệp đọc là các mô hình gần giống đề tài. |
| 16 | Kho GitHub (1/2): truyền thông và chọn ô | Hy | Kho số năm là kho nhóm em dựa vào nhiều nhất. Em đã biên dịch lại, chạy đúng ba trên ba ca. Kho này thiếu hàm mã hoá ở nút nên nút không trả lời được. Em viết thêm phần đó. |
| 17 | Kho GitHub (2/2): cảm biến, cổng và mô hình | Lâm | *(lướt)* Các kho còn lại phần lớn so ngưỡng cứng. Chỉ ba kho lọc nhiều mẫu khi chạy. Hai kho có gán ô thì đều lấy ô trống đầu tiên. |
| 18 | Điểm chung của các nguồn đã khảo sát | Hy | Đặt các nguồn cạnh nhau thì thấy ba điểm chung: đèn ngay tại ô, cảm biến nối dây về bộ điều khiển và biển báo số chỗ theo khu. Nhóm em làm theo ba điểm này. Phần chọn ô là chỗ nhóm em làm khác. |
| 19 | Từng phần của ParkPilot lấy từ đâu | Hy | Bảng này trả lời câu phần nào lấy từ đâu. Khung truyền kế thừa kho số năm. Hàm chi phí kế thừa Geng và Bo Li. Phần lọc nhiễu hai lớp và bus ba phẩy ba vôn là nhóm em tự làm. |
| 20 | Kết luận khảo sát và bốn yêu cầu bậc cao | Hy | Từ khảo sát, nhóm em chốt bốn yêu cầu. Biết từng ô, chỉ định một ô cho mỗi xe, giữ ô có hạn và phát hiện đỗ lệch. Camera, LoRa và RFID đều bị loại, lý do ghi trong bảng. |

### Bước 2. Chỉ tiêu (trang 21–25)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 21 | Chín yêu cầu chức năng | Lâm | Bốn yêu cầu bậc cao tách thành chín yêu cầu chức năng. Mỗi dòng có mức phải đạt, nguồn dựa vào và người phụ trách. Mã FR07 là phần dẫn dừng xe, nhóm đã bỏ. |
| 22 | Tám yêu cầu phi chức năng và kết quả hiện có | Lâm | Tám yêu cầu phi chức năng, em xin chỉ vào cột tình trạng. Bộ nhớ và chi phí đã đạt. Độ chính xác mới đạt trong mô phỏng. Thời gian đổi đèn trên mạch thật thì chưa đo. |
| 23 | Đầu vào và đầu ra của hệ thống | Lâm | *(lướt)* Hệ có hai nhóm cảm biến và lệnh thử ở đầu vào, năm loại đầu ra. Tất cả hồng ngoại đều cấp ba phẩy ba vôn để không làm hỏng chân STM32. |
| 24 | Trạng thái ô và màu đèn | Lâm | Hai cảm biến cho bốn tổ hợp. Cùng trống thì xanh, cùng thấy xe thì đỏ, lệch nhau quá năm giây thì vàng. Ô đã giữ thì xanh nháy, mất liên lạc thì trắng mờ. |
| 25 | Mười một ngưỡng và lý do chọn | Lâm | *(lướt)* Mười một ngưỡng này đều ghi rõ nguồn gốc. Bốn ngưỡng do nhóm đặt nên sẽ chỉnh lại sau khi đo trên mạch. |

### Bước 3. Kế hoạch, phân công (trang 26–29)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 26 | Kế hoạch 20 việc, 4 giai đoạn, 1–25/12/2026 | Minh | Kế hoạch gồm hai mươi việc trong bốn giai đoạn, từ mồng một đến hai mươi lăm tháng mười hai. Em nói rõ lịch này lập ngày hai mươi tám, cột bên cạnh là ngày làm thật theo nhật ký. Khu B, MQTT, sàn và bốn phép đo chưa xong. |
| 27 | Bàn giao của từng người (1/2) | Minh | Mỗi người có đúng năm sản phẩm bàn giao, có tên tệp, hạn và tình trạng. Đây là phần của em và Hy. |
| 28 | Bàn giao của từng người (2/2) | Minh | *(lướt)* Đây là phần của Lâm và Hiệp, cùng cách ghi. |
| 29 | Ai cũng có đủ sáu loại việc | Minh | Nhìn ngang, ai cũng có khảo sát, tính toán, viết mã, phần cứng, một phép đo và lệnh tự chạy được. Không ai chỉ làm giấy tờ. |

### Bước 4. Thiết kế hệ thống (trang 30–38)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 30 | Sơ đồ khối và vai trò từng khối | Minh | Cảm biến đưa tín hiệu vào nút STM32. Nút tự quyết định trạng thái ô rồi trả lời ESP32 qua bus. ESP32 chọn ô, giữ chỗ, ra lệnh cho đèn, cổng và màn hình. |
| 31 | Kiến trúc bốn tầng | Minh | Hệ chia bốn tầng để hỏng tầng trên thì tầng dưới vẫn chạy. Mất mạng thì bãi vẫn cấp ô. Mất một nút thì chỉ khu đó tắt. |
| 32 | Bảy mô-đun và ba giao diện chốt trước | Minh | *(lướt)* Bảy mô-đun có người phụ trách riêng. Nhóm chốt trước ba giao diện: khung truyền, trạng thái ô và sơ đồ chân, nên bốn người làm song song được. |
| 33 | Vòng lặp chính, mỗi 500 ms | Minh | Mỗi nửa giây hệ thống chạy một vòng: hỏi nút, kiểm lỗi, cập nhật sáu ô, trừ giờ giữ chỗ, có xe thì chọn ô và mở cổng, cuối cùng đổi đèn và màn hình. |
| 34 | Khung truyền giữa ESP32 và nút | Hy | Khung có hai byte đầu, địa chỉ, lệnh, độ dài, dữ liệu và CRC mười sáu bit. Em đã thử hết ba nghìn hai trăm bốn mươi cách sai một đến hai bit, CRC bắt được tất cả. Trên mạch thật, hỏi cả hai nút mất khoảng bốn mi-li-giây. |
| 35 | Máy trạng thái của một ô | Lâm | Mỗi ô có năm trạng thái. Nhiễu bị chặn hai lần: lọc trung vị ba mẫu, rồi chờ hai giây hoặc năm giây. Đang chờ mà tín hiệu đổi thì đếm lại từ đầu. |
| 36 | Cấu trúc dữ liệu | Minh | *(lướt)* Dữ liệu là mảng tĩnh dưới ba trăm byte. Quãng đường tới từng ô đã tính sẵn nên chọn ô chỉ cần duyệt sáu phần tử. |
| 37 | Viết mã theo định hướng MISRA-C | Lâm | *(lướt)* Mã lõi viết theo định hướng MISRA-C: số nguyên, không cấp phát động, không đệ quy. Nhóm chưa chạy công cụ kiểm nên không nói là đạt chuẩn. |
| 38 | Khởi động, lệnh thử và MQTT | Hy | *(lướt)* Khi bật nguồn, nút tự thử đèn, ESP32 dựng lại bãi sáu ô. MQTT chỉ gửi khi trạng thái đổi. Phần này mới xong mã, chưa thử với broker. |

### Bước 5. Tính toán, linh kiện (trang 39–44)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 39 | Linh kiện của nhóm so với sản phẩm thật | Hiệp | Linh kiện của nhóm đặt cạnh loại sản phẩm thật dùng. Ví dụ hãng dùng siêu âm trên trần, nhóm em dùng hồng ngoại vì siêu âm rộng bốn mươi lăm, không lọt ô bốn mươi hai mi-li-mét. |
| 40 | Danh sách vật tư: 839.000 đồng | Hiệp | *(lướt)* Tổng vật tư tám trăm ba mươi chín nghìn, thấp hơn trần một triệu hai khoảng ba mươi phần trăm. |
| 41 | Sơ đồ chân ESP32 | Hiệp | *(lướt)* Đây là chân đang dùng trên ESP32. GPIO bốn để trống cho RS-485 sau này. |
| 42 | Sơ đồ chân hai nút STM32 | Hiệp | *(lướt)* Hai nút dùng cổng bus khác nhau nên nạp hai bản khác nhau. Khu B còn hai cảm biến ô một cần chỉnh và chưa lắp ba bóng đèn. |
| 43 | Bố trí sàn và hai hồng ngoại mỗi ô | Hiệp | Ô đỗ dài bảy mươi lăm, rộng bốn mươi hai mi-li-mét. Hai mắt cách nhau hai mươi bốn mi-li-mét. Vùng quét chồng nhau nhiều nên bắt được xe lệch rõ, chưa bắt được lệch vài mi-li-mét. |
| 44 | Tính nguồn: đỉnh 2,43 A, chọn 5 V–3 A | Hiệp | Cộng dòng lớn nhất của mọi tải là hai phẩy bốn ba ampe, riêng hai servo đã một phẩy bốn. Nhóm chọn nguồn ba ampe và tách servo ra nhánh riêng. Đây là số tính, dòng thật sẽ đo ở phép đo bốn. |

### Bước 6. Chọn phương án (trang 45–47)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 45 | Sáu phương án phần cứng đã loại | Hiệp | Sáu phương án đã loại đều có lý do. Ví dụ Arduino Nano chỉ có một UART, lại trùng cổng nạp, nên không vừa làm bus vừa xem lỗi được. |
| 46 | Hàm chi phí: vì sao chọn ô 2 | Minh | Chi phí cộng bốn phần: đường lái, đường đi bộ, độ khó và số xe đang vào khu. Bãi trống thì ô hai rẻ nhất, ba trăm lẻ một điểm. Đối chứng G lấy ô không, gần cổng nhưng sát cột và phải đi bộ xa. |
| 47 | Quét 1.771 bộ trọng số | Minh | Nhóm em thử cả một nghìn bảy trăm bảy mươi mốt bộ trọng số. Một nghìn ba trăm chín mươi bộ đi ít hơn G. Bộ đang dùng nằm trong nhóm tốt nhất, nhưng đó là kết quả trên một kịch bản. |

### Bước 7. Kiểm thử (trang 48–51)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 48 | Mô phỏng 30 xe: đi ít hơn đối chứng G 3,5% | Minh | Với ba mươi xe, tổng quãng đường giảm ba phẩy năm phần trăm. Với một nghìn kịch bản ngẫu nhiên thì chỉ giảm không phẩy ba, và lúc cao điểm còn dài hơn G không phẩy năm. Em nói thẳng là lợi ích quãng đường nhỏ. Giá trị chính là mỗi xe có một ô được giữ sẵn. |
| 49 | 29 ca kiểm thử và mô phỏng nhiễu | Lâm | Hai mươi chín trên hai mươi chín ca kiểm thử đạt. Với nhiễu hai phần trăm, mô phỏng không báo sai lần nào, trung bình hai giây đổi trạng thái. Còn một điểm yếu: người đi chậm qua ô bị báo lệch nhầm bảy phẩy một phần trăm. |
| 50 | Mạch thật đã chạy gì và bốn phép đo còn lại | Minh | Trên bàn, ba vi điều khiển đã chạy chung bus, khu A chạy đủ, cổng và màn hình chạy. Còn bốn phép đo, mỗi người một phép, đã có cách đo và mức đạt. Kết quả đang ghi là chưa đo. |
| 51 | Gặp sự cố thì hệ thống xử lý thế nào | Hy, Minh | *(lướt)* Bảng này là các sự cố và cách hệ thống tự xử lý. Cột cuối ghi rõ cái nào thử trên mạch thật, cái nào mới thử trong mô phỏng. |

### Bước 8, 9 và kết luận (trang 52–54)

| Trang | Tiêu đề | Người nói | Lời nói |
|---|---|---|---|
| 52 | Từ mô hình tới sản phẩm | Hiệp | *(lướt)* Muốn thành sản phẩm thì phải đổi sang mạch in, RS-485 và cảm biến có vỏ kín. Mức mười lăm đến hai mươi lăm đô một ô là mục tiêu, nhóm chưa kiểm chứng. |
| 53 | Kết quả và hạn chế | Minh | Tóm lại, nhóm em có một hệ ba vi điều khiển biết từng ô, cấp đúng một ô và giữ ô đó, với tám trăm ba mươi chín nghìn đồng. Việc còn lại là khu B, MQTT, gắn sàn và bốn phép đo. |
| 54 | Cảm ơn và hỏi đáp | Cả nhóm | Em cảm ơn thầy cô. Nhóm em sẵn sàng trả lời câu hỏi và chạy thử. |

## 3. Lệnh chạy thử và sửa mã khi bảo vệ

Mở Terminal tại `ParkPilot/sim`:

```bash
make demo                              # chạy trọn bộ 6 bước kiểm chứng tự động
make test                              # 29/29 ca kiểm thử (RS-485, slot_fsm, bus_node, allocator)
./sim                                  # Minh: so sánh ParkPilot vs Đối chứng G (30 xe)
./sim --random 1000                    # Minh: 1.000 kịch bản ngẫu nhiên (thắng 579 / hòa 163 / thua 258)
./sim --peak                           # Minh: kịch bản cao điểm bão hòa (thấy tác dụng của w4)
./sim --w1 700 --w2 100 --w3 100 --w4 100   # Minh: đổi trọng số trực tiếp theo yêu cầu của thầy
./sim --sweep                          # Minh: quét vét cạn 1.771 tổ hợp trọng số
./sim --bus                            # Hy: khung hex RS-485 (10 B) & vét cạn 3.240 lỗi 1–2 bit
./sim --fsm --noise 20                 # Lâm: 5 tình huống & 1.000 lượt nhiễu 2% (lọc 3 vs 5 mẫu)
```

Phần của Hiệp chạy trên mạch thật, mở `pio device monitor -e esp32_master` rồi gõ:

| Lệnh | Việc |
|---|---|
| `1`, `2`, `3` | Thử servo cổng vào, thử servo cổng ra, quay servo từ 0 đến 180 độ |
| `4` | Thử màn hình OLED |
| `5` | Kiểm dây bus (Hy dùng khi hỏi về bus) |
| `6` | Mở cổng bằng tay |
| `7` | Đọc giá trị thô của hai hồng ngoại cổng |
| `i`, `o` | Giả lập xe vào, xe ra |
| `s` | In trạng thái bãi |

## 4. Câu hỏi có thể gặp

| Người trả lời | Câu hỏi | Trả lời |
|---|---|---|
| Minh | Lợi ích chỉ 0,3% thì làm để làm gì? | Quãng đường không phải lợi ích chính. Hệ cho mỗi xe một ô được giữ 60 giây, nên hai xe không cùng nhắm một ô. Số 3,5% là ở một kịch bản, 0,3% là trung bình 1.000 kịch bản, nhóm ghi cả hai. |
| Minh | Trọng số 350/350/150/150 lấy ở đâu? | Quét 1.771 bộ bằng ./sim --sweep. Bộ này nằm trong 262 bộ cùng đạt mức thấp nhất 75,3 cm mỗi xe và giữ lệch tải 2 xe. |
| Minh | Vì sao chưa có phép đo trên mô hình? | Khu B thiếu 3 bóng và sàn chưa gắn. Bốn phép đo đã có cách làm, người đo và mức đạt, chưa đo thì nhóm để trống. |
| Hy | Gọi là RS-485 sao không có MAX485? | Mô hình dùng dây dưới 0,5 m nên chạy UART Open-Drain 3,3 V. Chỉ khung dữ liệu theo kiểu RS-485. MAX485 nuôi 5 V có thể đưa 5 V vào ESP32. Khi kéo cáp dài thì lắp SN65HVD72DR và trở 120 Ω. |
| Hy | Phần nào chép từ kho [5]? | Kế thừa cấu trúc khung, CRC-16 và mốc 15 giây, giấy phép MIT. Nhóm viết thêm hàm mã hoá, chiều trả lời của nút và cách nút báo lại màu đèn. |
| Hy | Hai nút có trả lời cùng lúc không? | Không. Nút chỉ nói khi ESP32 gọi đúng địa chỉ của nút đó. |
| Lâm | Vì sao chờ 2 giây và 5 giây? | 2 giây để bỏ nhiễu ngắn. 5 giây vì xe đang vào ô chỉ che một cảm biến trong vài giây. Đây là số nhóm đặt, sẽ chỉnh sau phép đo 3. |
| Lâm | Mức 3 giây có đạt không? | Đạt theo trung bình trong mô phỏng, 2.005 ms. Có lượt lớn nhất 4.000 ms. Trên mạch thật chưa đo. |
| Lâm | Người đi qua ô có bị báo nhầm không? | Đi nhanh thì không. Đi chậm thì mô phỏng cho 7,1% báo lệch nhầm, nhóm ghi là hạn chế. |
| Hiệp | Vì sao cấp 3,3 V cho hồng ngoại? | Chân PA0 đến PA7 của STM32F103 không chịu 5 V. Module chạy được ở 3,3 V. |
| Hiệp | Nguồn 3 A có đủ không? | Đỉnh tính ra 2,43 A nên dư 1,23 lần. Servo đi nhánh riêng. Dòng thật sẽ đo ở phép đo 4. |
| Hiệp | Sao không dùng siêu âm như hãng? | HC-SR04 rộng 45 mm, ô mô hình rộng 42 mm. Bãi thật thì siêu âm hợp hơn, nhóm để ở hướng phát triển. |

## 5. Những điều phải nói đúng

- Lịch 1–25/12 là kế hoạch. Ngày làm thật ở cột bên cạnh, ví dụ chốt đề tài 11/12.
- Bốn phép đo trên mô hình chưa làm. Số hiện có là số mô phỏng và số đo bus ngày 27/12.
- Bài Zhou và Li `[20]` chưa đọc được toàn văn. 15 trong 16 kho chỉ đọc mã, 1 kho đã biên dịch và chạy.
- Mã viết theo định hướng MISRA-C, chưa chạy công cụ kiểm tuân thủ.
- MQTT đã viết mã, chưa thử với broker.
- Bản firmware bỏ dẫn dừng xe chưa nạp lại lên mạch.
