# CHƯƠNG 3: TRIỂN KHAI VÀ ĐÁNH GIÁ HOẠT ĐỘNG HỆ THỐNG

Chương 3 trình bày việc triển khai thiết kế ở chương 2 lên phần cứng thật và các kết quả đo. Trừ mục 3.3 (huấn luyện, đánh giá mô hình tinh chỉnh và chạy thử nó trên Pi) và phép thử chạy khi không có Internet ở mục 3.4, mọi thử nghiệm trên phần cứng trong chương này dùng **mô hình YOLO11n gốc** (chưa tinh chỉnh) với các tham số tạm ở Bảng 2.5. Hệ thống chỉ chuyển sang mô hình tinh chỉnh sau các thử nghiệm đó. Với mỗi kết quả, nhóm ghi rõ điều kiện đo và giới hạn của phép đo.

## 3.1 Mô hình thực nghiệm

### 3.1.1 Bố trí hiện trường

Hệ thống được lắp trong một phòng ở, camera đặt ở góc cửa sổ, nằm ngang, cao khoảng 1,6 m. Khung hình chia 4 khu dọc theo các mốc 160, 320, 480 điểm ảnh; khu 2 và 3 là khu cấm. Trạm cảnh báo ESP32 đặt trên bàn người trực, Raspberry Pi và router WiFi đặt gần camera.

### 3.1.2 Phần cứng và phần mềm

Bảng 3.1: Phần cứng dùng trong thử nghiệm

| Thiết bị | Thông số |
| --- | --- |
| Máy tính nhúng | Raspberry Pi 4 Model B, RAM 4 GB, có tản nhiệt và quạt, nguồn 5 V 3 A, thẻ nhớ 32 GB |
| Camera | Logitech C270, USB, MJPG 640×480 30 fps |
| Trạm cảnh báo | Bo mạch tự thiết kế, module ESP32-WROOM-32, 3 LED, còi, 4 nút |
| Mạng | Router WiFi sẵn có, Pi và ESP32 cùng nối vào mạng WiFi nội bộ |

Bảng 3.2: Phần mềm và phiên bản

| Thành phần | Phiên bản |
| --- | --- |
| Hệ điều hành Pi | Raspberry Pi OS (Debian GNU/Linux 13 "trixie") |
| Ultralytics | 8.4.194 |
| NCNN | 1.0.20261020 |
| PyTorch (CPU) | 2.15.0 |
| OpenCV | 5.0.0.93 khi đo hiệu năng ngày 31/10; 4.14.0.94 từ ngày 23/11 (xem mục 3.2) |
| Broker MQTT | Mosquitto 2.0.21 |
| Thư viện MQTT trên Pi | paho-mqtt 2.1.0 |
| Firmware ESP32 | Arduino framework trên PlatformIO, PubSubClient 2.8, ArduinoJson 7 |
## 3.2 Triển khai trên Raspberry Pi và đo hiệu năng

### 3.2.1 Chương trình chính

Chương trình chính chạy bằng lệnh `python -m safecam.main` từ thư mục `pi/`. Trong giai đoạn phát triển, chương trình được chạy tay trong một phiên `tmux` để không bị dừng khi mất kết nối SSH; các phép đo ở mục 3.2.2, 3.2.3 và 3.5.2 đến 3.5.4 đều làm theo cách này. Từ ngày 27/11/2026, chương trình được cài thành dịch vụ systemd (`deploy/safecam.service`): Pi cắm điện là chương trình tự chạy, chương trình bị dừng đột ngột hoặc bị treo thì tự chạy lại. Cách hoạt động và kết quả thử dịch vụ được trình bày ở mục 3.5.5. Hình 3.1 là một đoạn log của chương trình chính khi chạy dưới dạng dịch vụ ngày 08/12/2026: chương trình báo sẵn sàng, camera bị che quá 5 giây thì chuyển sang mất quan sát (sự kiện O27), người đi vào khu 2 thì báo động (sự kiện I90), và mỗi sự kiện được xác nhận khi bấm nút.

![Hình 3.1: Log của chương trình chính khi che camera rồi đi vào khu 2 (08/12, mô hình v5_seed0)](hinh/h3_log_main.png)

### 3.2.2 Hiệu năng YOLO11n trên Raspberry Pi 4

Nhóm đo hiệu năng bằng công cụ `tools/bench_pi.py`, ghi mỗi giây một dòng vào file CSV gồm: số ảnh xử lý được mỗi giây (FPS), thời gian suy luận của mô hình, phần trăm CPU, RAM đang dùng, nhiệt độ CPU, xung nhịp và cờ hạ xung (`vcgencmd get_throttled`).

Điều kiện đo: ngày 31/10/2026, từ 23:58 tới 00:43 hôm sau (2.522 mẫu, khoảng 45 phút); mô hình YOLO11n gốc định dạng NCNN, ảnh 320 px; phòng khoảng 25 °C; Pi có tản nhiệt và quạt, nguồn 5 V 3 A, đang chạy giao diện desktop.

Bảng 3.3: Hiệu năng YOLO11n NCNN 320 px trên Raspberry Pi 4 (31/10)

| Chỉ số | Nhỏ nhất | Trung bình | Lớn nhất |
| --- | --- | --- | --- |
| FPS | 2,88 (một lần, phút thứ 15) | 7,47 | 7,61 |
| Thời gian suy luận (ms) | 96,3 | 98,5 | 301,7 (cùng lần trên) |
| CPU (%) | 10,0 | 73,6 | 82,2 |
| RAM đang dùng (MB) | 731 | 739 | 771 |
| Nhiệt độ CPU (°C) | 37,0 | 48,7 | 51,1 |
| Xung nhịp CPU (MHz) | 1.800 | 1.800 | 1.800 |

![Hình 3.2: FPS, nhiệt độ và CPU trong 45 phút đo](hinh/h3_2_bench.png)

Bỏ qua 5 giây đầu, 99% số mẫu có FPS từ 7,38 trở lên và thời gian suy luận không quá 101,6 ms. Chỉ 9 trên 2.522 mẫu có FPS dưới 7; thấp nhất là 2,88 ở phút thứ 15, khi một lần suy luận kéo dài 301,7 ms. Nhóm chưa xác định nguyên nhân của lần chậm này, có thể do một tiến trình khác của hệ điều hành chạy cùng lúc. Một giây chậm như vậy chưa làm cửa sổ 2 giây thiếu ảnh: cửa sổ lúc đó vẫn còn khoảng 10 ảnh, trên mức tối thiểu n_min = 8. Xung nhịp giữ nguyên 1.800 MHz và cờ hạ xung luôn bằng `0x0` trong suốt thời gian đo, tức Pi không bị giảm hiệu năng vì nóng. Tốc độ khoảng 7,5 ảnh/giây cao gần gấp đôi mức tối thiểu 4 ảnh/giây mà tham số cửa sổ đòi hỏi (PCN5).

Phép đo này có hai giới hạn. Thứ nhất, chỉ chạy riêng YOLO, chưa chạy đủ các thành phần (luồng camera, tính độ chi tiết ảnh, MQTT, ghi file). Thứ hai, phép đo dùng OpenCV 5.0, trong khi hệ thống chạy thật dùng OpenCV 4.14 (Bảng 3.2). Hai giới hạn này được bù một phần: mục 3.2.3 đo tốc độ của chương trình chính khi chạy đủ thành phần với OpenCV 4.14, và trong 6,4 giờ chạy liên tục (mục 3.5.3) nhiệt độ cao nhất là 48,7 °C, không hạ xung. Các chỉ số CPU, RAM và thời gian suy luận thì chỉ có trong phép đo này. Mô hình tinh chỉnh `v5_seed0` có cùng kiến trúc và chạy nhanh như mô hình gốc (mục 3.3.4).

### 3.2.3 Ảnh hưởng của luồng hình tới tốc độ

Luồng hình (mục 2.3.5) chạy trên cùng Raspberry Pi với YOLO, nên nhóm đo xem nó có làm hệ thống chậm đi không. Ngày 24–25/11/2026, nhóm chạy chương trình chính đầy đủ (camera, YOLO, 4 khu, MQTT) với mô hình gốc ba lần, mỗi lần 320 giây: lần A tắt luồng hình, lần B bật luồng hình nhưng không ai xem, lần C bật và có một laptop xem suốt lần đo. Chương trình in FPS mỗi 30 giây; giá trị đầu tiên, lúc đang mở camera, bị bỏ.

Bảng 3.4: FPS của vòng lặp chính khi bật và tắt luồng hình (24–25/11, mô hình gốc)

| Lần | Luồng hình | Laptop xem | FPS trung bình | FPS nhỏ nhất | Số giá trị | Nhiệt độ cuối (°C) | Hạ xung |
| --- | --- | --- | --- | --- | --- | --- | --- |
| A | Tắt | – | 8,29 | 8,27 | 9 | 36,5 | Không |
| B | Bật | Không | 8,28 | 8,24 | 9 | 32,6 | Không |
| C | Bật | Có | 8,23 | 8,17 | 6 | 38,9 | Không |

Bật luồng hình mà không ai xem thì FPS gần như không đổi (8,29 so với 8,28), đúng với thiết kế chỉ vẽ và nén ảnh khi có người xem. Khi có laptop xem, FPS giảm 0,06, khoảng 0,7%; giá trị nhỏ nhất 8,17 vẫn cao gấp đôi mức 4 ảnh/giây mà cửa sổ T giây cần (PCN5). Cả ba lần đều không hạ xung. Như vậy có thể bật luồng hình khi trình diễn mà không ảnh hưởng tới việc phát hiện.

Trong lần C có người đi vào khu 2 và camera bị che hai lần. Lúc camera bị che, chương trình không chạy YOLO nên FPS tăng lên 8,72–10,58; điều này cho thấy YOLO là khâu chậm nhất của vòng lặp. Ba khoảng 30 giây có che camera được loại khỏi Bảng 3.4, nên lần C chỉ còn 6 giá trị. Việc laptop xem suốt lần C do người đo xác nhận, không có bản ghi kết nối trong lúc đo.

FPS trong Bảng 3.4 là số ảnh vòng lặp chính xử lý được mỗi giây khi chạy đủ thành phần với OpenCV 4.14. Đại lượng này khác với số đo của `bench_pi.py` ở mục 3.2.2, và hai phép đo dùng hai phiên bản OpenCV khác nhau, nên không so trực tiếp hai con số. Giới hạn của phép đo: mỗi trường hợp chỉ đo một lần trong khoảng 5 phút, với một laptop xem, và cảnh trong lần C không đứng yên như hai lần còn lại.

## 3.3 Huấn luyện và đánh giá mô hình

Mục này trình bày dữ liệu, năm vòng tinh chỉnh YOLO11n và kết quả so với mô hình gốc (PCN2). Vòng 1 làm theo thiết kế ở mục 2.4; mỗi vòng sau được thêm vào khi vòng trước không vượt được mô hình gốc trên tập test. Mọi chỉ số precision (P), recall (R), mAP50 và mAP50-95 được tính bằng hàm `model.val` của Ultralytics, chỉ lớp người, ảnh 320 px. P và R lấy ở ngưỡng tin cậy cho F1 cao nhất, không phải ngưỡng conf = 0,25 dùng trên Pi. Kết quả của nhiều seed ghi dạng trung bình ± độ lệch chuẩn.

### 3.3.1 Bộ dữ liệu

Nhóm chụp tổng cộng 16 phiên bằng chính camera C270, được 3.500 ảnh dùng được (Bảng 3.5). Tám phiên đầu (s01–s08) chụp tự động 2 ảnh mỗi giây như mục 2.4.2; mỗi phiên bỏ ảnh đầu bị đen, và 12 ảnh hỏng bị loại khi gán nhãn (mục 2.4.3). Từ phiên s09, nhóm dùng chế độ `--manual` của `tools/capture_frames.py`: người chụp xem hình trực tiếp và bấm phím để chụp, tối đa 220 ảnh mỗi phiên, bấm đều tay suốt trình tự, kể cả lúc người đang đi, cúi hoặc bị che. Cách này giúp mỗi phiên có đủ các cảnh khó, đổi lại người chụp có thể vô tình bấm nhiều hơn ở cảnh dễ.

Bảng 3.5: Các phiên chụp dữ liệu

| Phiên | Ngày chụp | Chỗ chụp | Cách chụp | Số ảnh | Gán nhãn |
| --- | --- | --- | --- | --- | --- |
| s01–s03 | 17/11 | Góc bàn máy tính | Tự động 2 ảnh/giây | 646 | CVAT tự gán, sửa tay |
| s04–s06 | 17/11 | Góc cửa sổ | Tự động 2 ảnh/giây | 656 | CVAT tự gán, sửa tay |
| s07 | 29/11 | Góc cửa sổ | Tự động 2 ảnh/giây | 219 | CVAT tự gán, sửa tay |
| s08 | 29/11 | Phòng khác | Tự động 2 ảnh/giây | 219 | CVAT tự gán, sửa tay |
| s09, s10 | 05/12 | Góc cửa sổ | Bấm phím | 440 | s09 CVAT tự gán, sửa tay; s10 gán tay hoàn toàn |
| s11–s14 | 05/12 | Góc cửa sổ | Bấm phím | 880 | Vẽ nháp bằng YOLO11n, sửa tay |
| s15 | 06/12 | Hành lang khác, ngược sáng | Bấm phím | 220 | Vẽ nháp bằng YOLO11n, sửa tay |
| s16 | 07/12 | Góc cửa sổ, hai góc camera | Bấm phím | 220 | Vẽ nháp bằng YOLO11n, sửa tay |

Từ vòng 2, phiên s04 không được dùng nữa vì người trong ảnh không mặc áo, không phù hợp để đưa vào bộ dữ liệu. Với s11–s16, chức năng tự gán nhãn của CVAT không dùng được, nên nhóm viết một script chạy mô hình YOLO11n gốc (conf = 0,25, ảnh 640 px) để vẽ khung nháp, rồi soát và sửa tay từng ảnh. Với hai phiên test s15 và s16, nhãn nháp do chính mô hình gốc vẽ nên có thể nghiêng về mô hình gốc: người sửa dễ giữ khung có sẵn và bỏ sót đúng những người mà mô hình gốc cũng bỏ sót.

Ngoài dữ liệu tự chụp, nhóm dùng hai nguồn công khai. Từ vòng 2, tập train được trộn thêm ảnh COCO 2017: khoảng 800 ảnh ở vòng 2, 3 và khoảng 3.000 ảnh ở vòng 4, 5, chỉ lấy ảnh cảnh trong nhà có 2–6 người, bỏ ảnh đám đông, chỉ giữ nhãn người. COCO là dữ liệu mà mô hình gốc đã học; trộn lại giúp mô hình không quên cách tách từng người khi học dữ liệu mới, nên COCO chỉ vào train, không dùng làm val hay test. Vòng 2 dùng 477 khung hình của bộ dữ liệu WiseNET (giấy phép CC0, camera trong nhà, 1.146 người) làm tập test.

Hình 3.3 là ví dụ ảnh trong các phiên train cho từng điều kiện khó mà nhóm muốn mô hình nhận tốt hơn; khung xanh lá là nhãn, mặt người đã được làm mờ.

![Hình 3.3: Ví dụ các điều kiện khó trong tập train (phiên s08, s13), khung xanh lá là nhãn](hinh/h3_3_dieu_kien_kho.png)

### 3.3.2 Các vòng tinh chỉnh và luật chọn mô hình

Mọi vòng huấn luyện xuất phát từ trọng số `yolo11n.pt`, ảnh 320 px, một lớp `person`, batch 16, tăng cường dữ liệu mặc định, mỗi cấu hình 3 seed. Vòng 1 không khóa lớp nào, tối đa 100 epoch và dừng sớm nếu 20 epoch liền không tiến bộ. Vòng 2 so sánh hai cấu hình: không khóa (v2a) và khóa 10 lớp đầu, tức phần xương sống (`freeze=10`, v2b); từ vòng 3 dùng cấu hình khóa và train đủ 100 epoch. Vòng 1–3 train trên Google Colab với GPU Tesla T4, vòng 5 trên một máy thuê có GPU RTX 5060 Ti, mỗi seed khoảng 25 phút. Ở vòng 4, seed 0 và 1 train trên Colab; seed 2 train 87 epoch trên Colab, hết lượt dùng nên train tiếp tới epoch 100 trên máy thuê. Bảng 3.6 tóm tắt dữ liệu của từng vòng.

Bảng 3.6: Các vòng tinh chỉnh

| Vòng | Train | Val | Test | Thay đổi chính |
| --- | --- | --- | --- | --- |
| 1 | s01, s02, s04, s06 (864 ảnh) | s03 | s05, s07, s08 (657 ảnh, 774 người) | Theo thiết kế ở mục 2.4 |
| 2 | s01, s02, s03, s05, s06 + 800 ảnh COCO | s07, s08 | WiseNET (477 ảnh, 1.146 người) | Bỏ s04, trộn COCO, thử khóa xương sống |
| 3 | Thêm s07, s08 (tổng 2.322 ảnh) | s09 | s10 (220 ảnh, 518 người) | Chụp thêm hai phiên tại chỗ đặt camera |
| 4 | Thêm s11–s14, COCO tăng lên khoảng 3.000 ảnh | s09, s10 | s15 (220 ảnh, 404 người) | Thêm dữ liệu hiện trường và COCO; chọn theo trung bình 3 seed |
| 5 | Thêm s15 (tổng 5.622 ảnh) | s09, s10 | s16 (220 ảnh, 261 người) | Giữ cấu hình vòng 4 |

Để không chọn mô hình theo cảm tính sau khi thấy số, trước mỗi vòng nhóm viết sẵn luật chọn: mô hình chỉ được chọn trên tập val, còn tập test chỉ chạy một lần ở cuối. Vòng 2 chọn cấu hình có mAP50-95 trung bình trên val cao hơn, chênh ít hơn một độ lệch chuẩn thì chọn theo recall. Vòng 3 chọn seed có mAP50-95 trên val cao nhất. Từ vòng 3, mô hình phải qua một cổng trước khi chạy test: recall trên val không thấp hơn mô hình gốc (vòng 3), hoặc recall trung bình 3 seed cao hơn mô hình gốc (vòng 4, 5). Mô hình tinh chỉnh chỉ được đưa lên Pi khi trên tập test đạt cả hai điều kiện: (1) recall cao hơn mô hình gốc; (2) mAP50 không thấp hơn mô hình gốc quá 0,01. Ở vòng 4, 5 hai điều kiện này tính trên trung bình 3 seed, và seed đưa lên Pi (seed có mAP50-95 trên val cao nhất) được chốt trước khi chạy test.

Cần nói rõ rằng vòng 3, 4 và 5 đều được thiết kế sau khi nhóm đã xem kết quả test của vòng trước. Riêng vòng 5 được làm dù luật viết ngày 05/12 ghi rằng vòng 4 thua thì dừng. Thêm vòng sau khi thấy test thua là một dạng chọn theo tập test: càng thử nhiều vòng, khả năng có một vòng thắng nhờ may mắn càng tăng. Vì vậy chương này báo cáo đủ kết quả của cả năm vòng, kể cả các vòng thua.

Bảng 3.7: Kết quả trên tập val

| Vòng | Tập val | Mô hình | Recall | mAP50-95 |
| --- | --- | --- | --- | --- |
| 1 | s03 | Gốc | – | 0,831 |
| | | Tinh chỉnh (3 seed) | 1,0 | 0,870 ± 0,006 |
| 2 | s07 | Gốc | 0,940 | 0,858 |
| | | `v2b_seed0` | 0,936 | 0,829 |
| | s08 | Gốc | 0,895 | 0,839 |
| | | `v2b_seed0` | 0,914 | 0,796 |
| 3 | s09 | Gốc | 0,734 | 0,574 |
| | | `v3_seed1` (được chọn) | 0,837 | 0,561 |
| | | Trung bình 3 seed | 0,753 ± 0,060 | 0,548 ± 0,012 |
| 4 | s09, s10 | Gốc | 0,756 | 0,606 |
| | | Trung bình 3 seed | 0,768 ± 0,014 | 0,633 ± 0,001 |
| 5 | s09, s10 | Gốc | 0,756 | 0,606 |
| | | Trung bình 3 seed | 0,785 ± 0,024 | 0,639 ± 0,007 |

Ở vòng 1, val s03 quá dễ: mỗi ảnh một người cao khoảng 85% khung hình, mô hình gốc đã đạt mAP50 0,995, nên val không phân biệt được hai mô hình (recall của mô hình gốc trên s03 không được ghi lại). Từ vòng 2, val được thay bằng các phiên khó hơn. Ở vòng 2, trên val s07 và s08 gộp, v2a đạt mAP50-95 0,809 ± 0,006, recall 0,910; v2b đạt 0,804 ± 0,008, recall 0,930; chênh 0,005 nhỏ hơn một độ lệch chuẩn nên nhóm chọn v2b theo recall, lấy seed 0. Ở vòng 3, cổng đạt nhờ seed 1 có recall cao bất thường so với hai seed còn lại (0,720 và 0,703). Ở vòng 4, cổng đạt sát: chênh 0,012, nhỏ hơn mức dao động khoảng ±0,02 của tập val. Ở vòng 5, cả 3 seed đều có recall trên val cao hơn mô hình gốc.

Hình 3.4 vẽ quá trình huấn luyện của `v5_seed0`, mô hình được đưa lên Pi, từ file `results.csv` mà Ultralytics ghi sau mỗi epoch. Hàm mất mát trên tập train giảm đều suốt 100 epoch. Trên tập val, hàm mất mát vị trí khung gần như không giảm thêm sau khoảng 30 epoch đầu, còn hàm mất mát phân loại thấp nhất ở epoch 47 (0,696) rồi tăng nhẹ (0,737 ở epoch 100). Các chỉ số trên val cũng cao nhất ở epoch 47 (recall 0,818, mAP50-95 0,648) rồi giảm nhẹ (mAP50-95 0,627 ở epoch 100). Như vậy từ khoảng epoch 50, mô hình bắt đầu học thuộc tập train thay vì học thêm được điều có ích cho tập val. Vì đặt `patience` = 100 nên quá trình huấn luyện vẫn chạy đủ 100 epoch, nhưng Ultralytics giữ lại trọng số của epoch có chỉ số trên val tốt nhất, tức epoch 47; các số của `v5_seed0` trong Bảng 3.9 là của trọng số này. Hàm mất mát trên train giảm đột ngột từ epoch 91 vì ở 10 epoch cuối Ultralytics tắt phép ghép 4 ảnh (mosaic) nên ảnh train dễ hơn; hàm mất mát trên val không giảm theo, nên đây không phải là dấu hiệu mô hình tốt lên. Với seed 1 và seed 2, epoch có chỉ số trên val tốt nhất lần lượt là 62 và 34.

![Hình 3.4: Hàm mất mát và chỉ số trên tập val theo epoch khi huấn luyện v5_seed0](hinh/h3_4_duong_cong_v5.png)

### 3.3.3 So sánh mô hình gốc và mô hình tinh chỉnh trên tập test

Bảng 3.8 ghi kết quả trên tập test của cả năm vòng; Bảng 3.9 ghi chi tiết từng seed của vòng 5.

Bảng 3.8: Kết quả trên tập test qua năm vòng

| Vòng | Tập test | Mô hình | P | R | mAP50 | mAP50-95 |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | s05, s07, s08 | Gốc | 0,982 | 0,929 | 0,973 | 0,820 |
| | | Tinh chỉnh (3 seed) | 0,900 ± 0,025 | 0,838 ± 0,042 | 0,896 ± 0,016 | 0,623 ± 0,009 |
| 2 | WiseNET | Gốc | 0,720 | 0,587 | 0,619 | 0,236 |
| | | Vòng 1 (`ft_seed2`) | 0,178 | 0,029 | 0,014 | 0,005 |
| | | `v2b_seed0` | 0,757 | 0,514 | 0,573 | 0,205 |
| 3 | s10 | Gốc | 0,850 | 0,780 | 0,845 | 0,632 |
| | | `v2b_seed0` | 0,908 | 0,708 | 0,815 | 0,576 |
| | | `v3_seed1` | 0,882 | 0,653 | 0,787 | 0,547 |
| 4 | s15 | Gốc | 0,980 | 0,896 | 0,962 | 0,821 |
| | | Trung bình 3 seed | 0,968 ± 0,005 | 0,889 ± 0,006 | 0,949 ± 0,009 | 0,770 ± 0,017 |
| 5 | s16 | Gốc | 0,864 | 0,828 | 0,891 | 0,659 |
| | | Trung bình 3 seed | 0,796 ± 0,112 | 0,842 ± 0,030 | 0,836 ± 0,101 | 0,505 ± 0,069 |
| | | Trung bình seed 0, 1 | 0,874 ± 0,020 | 0,862 ± 0,012 | 0,907 ± 0,008 | 0,554 ± 0,010 |

Bảng 3.9: Kết quả vòng 5 theo từng seed

| Mô hình | Val R | Val mAP50-95 | Test P | Test R | Test mAP50 | Test mAP50-95 |
| --- | --- | --- | --- | --- | --- | --- |
| Gốc | 0,756 | 0,606 | 0,864 | 0,828 | 0,891 | 0,659 |
| Seed 0 (`v5_seed0`, đưa lên Pi) | 0,818 | 0,648 | 0,894 | 0,874 | 0,915 | 0,544 |
| Seed 1 | 0,764 | 0,639 | 0,854 | 0,850 | 0,899 | 0,563 |
| Seed 2 | 0,772 | 0,631 | 0,639 | 0,801 | 0,693 | 0,408 |

**Vòng 1.** Ở cảnh bình thường, mô hình tinh chỉnh không kém đi (phiên s05: mAP50-95 0,793 so với 0,784), nhưng recall giảm ở hai phiên khó: s07 từ 0,940 xuống 0,779, s08 từ 0,895 xuống 0,776. Trên ảnh so sánh, mô hình tinh chỉnh gộp nhiều người đứng gần nhau vào một khung, bỏ sót người bị cắt ở mép khung và vẽ khung rộng hơn người. Nguyên nhân hợp lý nhất là tập train gần như mỗi ảnh một người to (839 khung người trên 864 ảnh), nên mô hình học thói quen vẽ một khung to cho cả ảnh.

**Vòng 2.** Trộn COCO sửa được lỗi này: trên WiseNET, mAP50 tăng từ 0,014 của mô hình vòng 1 lên 0,573, nhưng vẫn thấp hơn mô hình gốc (0,619). WiseNET là cảnh khác hẳn dữ liệu tự chụp: camera nhìn từ trên xuống, một nửa số người cao dưới 20% ảnh.

**Vòng 3.** `v3_seed1` thua mô hình gốc cả về recall (0,653 so với 0,780) lẫn mAP50. Chọn seed tốt nhất trên một tập val 220 ảnh đã chọn trúng một seed may mắn: recall của nó giảm từ 0,837 trên val xuống 0,653 trên test. Vì vậy từ vòng 4 nhóm xét trung bình 3 seed.

**Vòng 4.** Recall trung bình 0,889 so với 0,896 của mô hình gốc, chênh nhỏ hơn mức dao động nên coi như ngang nhau; mAP50 thấp hơn gốc 0,013, vượt ngưỡng 0,01, nên không đạt. Phiên s15 lệch luật chụp ở hai điểm, đều bất lợi cho mô hình tinh chỉnh: chụp ở một hành lang khác, ngược sáng, và nhãn được vẽ nháp bằng chính mô hình gốc. Kết quả này cho thấy vòng 4 không vượt mô hình gốc trên s15, nhưng không chứng minh được tinh chỉnh kém hơn tại chỗ đặt camera.

**Vòng 5.** Theo luật viết trước (trung bình 3 seed), vòng 5 không đạt: recall tăng (0,842 so với 0,828) nhưng mAP50 thấp hơn mô hình gốc 0,055. Nguyên nhân là seed 2: bình thường trên val nhưng báo nhầm nhiều trên s16 (P 0,639). Sau khi xem kết quả test, nhóm đổi luật thành trung bình của seed 0 và 1, bỏ seed 2. Theo cách tính này mô hình tinh chỉnh đạt cả hai điều kiện: recall 0,862 so với 0,828 và mAP50 0,907 so với 0,891. Bỏ một seed sau khi xem test chính là việc mà luật trung bình 3 seed được đặt ra để ngăn, nên kết luận ở vòng 5 chỉ là kết luận có điều kiện. Kết quả của seed 2 cũng cho thấy việc tinh chỉnh chưa ổn định giữa các seed khi gặp cảnh mới.

Trên toàn tập test, mAP50-95 của mô hình tinh chỉnh thấp hơn mô hình gốc ở cả năm vòng; ở vòng 5, `v5_seed0` đạt 0,544 so với 0,659 của mô hình gốc, tức khung vẽ kém khít với người hơn. Một phần chênh lệch có thể do nhãn s15, s16 được vẽ nháp bằng mô hình gốc nên khung nhãn theo kiểu khung của mô hình gốc. Với hệ thống này, khu của người được xét theo tâm ngang của khung (mục 2.3.3), nên khung lệch vài điểm ảnh ít ảnh hưởng tới việc báo động; việc không bỏ sót người (recall) quan trọng hơn.

Khi đọc Bảng 3.8 cần lưu ý thêm ba điểm. Thứ nhất, từ vòng 3 mỗi tập test chỉ có một phiên khoảng 220 ảnh, nên recall dao động khoảng ±0,02; chênh lệch nhỏ hơn mức này không đủ để kết luận. Ở vòng 5, recall trung bình 2 seed tăng 0,034, còn trung bình 3 seed chỉ tăng 0,014. Thứ hai, các phiên test đều lệch so với luật chụp đã đặt: s10 có camera bị xoay nhiều góc và cùng trang phục với s09 (val), nên cổng val gần trùng với test; s15 như đã nêu ở trên; s16 được nhóm cố ý đổi góc camera giữa phiên (ảnh 2–94 và 95–220 là hai góc nhìn), nhãn vẽ nháp bằng mô hình gốc, và áo phông trắng có thể trùng với s15 nay đã ở trong train. Thứ ba, P và R lấy ở ngưỡng cho F1 cao nhất, nên không phản ánh đúng số người bị bỏ sót ở ngưỡng conf = 0,25 trên Pi.

Hình 3.5 so sánh kết quả của mô hình gốc và `v5_seed0` trên cùng ảnh s16, ở ngưỡng conf = 0,25 như khi chạy trên Pi. Khung xanh dương là phát hiện khớp với một nhãn (IoU ≥ 0,5), khung đỏ là phát hiện không khớp nhãn nào. `v5_seed0` nhận được người ở xa trong khung cửa mà mô hình gốc bỏ sót, và không vẽ khung lên chiếc ghế như mô hình gốc khi người cúi sau bàn. Ngược lại, với người ló nửa ở mép khung, khung của `v5_seed0` kéo dài xuống quá phần được gán nhãn nên không khớp; với hai người che nhau, mỗi mô hình có ảnh nhận đủ cả hai người và có ảnh sót một người. Trên cả 220 ảnh s16 ở ngưỡng này, mô hình gốc nhận đúng 243 trong 261 người, sót 18, có 94 khung không khớp nhãn; `v5_seed0` nhận đúng 240, sót 21, có 69 khung không khớp. Khung không khớp gồm cả khung trùng và khung lệch so với nhãn, không chỉ khung đặt lên đồ vật. Như vậy ở ngưỡng dùng trên Pi, hai mô hình bỏ sót gần như nhau và `v5_seed0` có ít khung thừa hơn; mức tăng recall ở Bảng 3.8, đo ở ngưỡng cho F1 cao nhất, không còn thấy rõ ở ngưỡng 0,25.

![Hình 3.5: Kết quả phát hiện của mô hình gốc và v5_seed0 trên cùng ảnh s16 (conf = 0,25); xanh lá là nhãn, xanh dương là phát hiện khớp nhãn, đỏ là phát hiện không khớp](hinh/h3_5_so_sanh_goc_v5.png)

### 3.3.4 Chạy thử mô hình tinh chỉnh trên Raspberry Pi

Mô hình `v5_seed0` được xuất sang NCNN ngay trên Pi (Ultralytics 8.4.194, NCNN 1.0.20261020), đầu ra chỉ có một lớp người. Đo bằng cùng phần mềm, 50 lần suy luận trên ảnh 640×480, mô hình gốc đạt 10,17 ảnh/giây (91,6 ms mỗi ảnh), `v5_seed0` đạt 10,72 ảnh/giây (86,9 ms). Hai mô hình cùng kiến trúc nên nhanh như nhau. Khi chạy trong chương trình chính, tốc độ khoảng 6,8–8,3 ảnh/giây, vẫn trên mức tối thiểu 4 ảnh/giây (PCN5). Các số đo này cao hơn số đo ở mục 3.2.2 vì phần mềm trên Pi đã được cập nhật và cách đo khác, nên không so trực tiếp với Bảng 3.3.

Ngày 08/12/2026, nhóm chạy thử hệ thống với `v5_seed0`. Khi khung hình trống và khi người đi lại ở khu 0, 1, hệ thống không báo động, chỉ lên trạng thái nghi ngờ 2–4 giây rồi về bình thường. Người đi vào khu 2 làm hệ thống báo động (sự kiện I81), bấm nút thì xác nhận được. Người ngồi sau sofa, cúi người và đứng ở xa trong khu cấm đều được báo động (I82, I83, I84; I85 và I86 là các lần thử lại); ngồi ở khu 0, 1 thì không báo. Hai cảnh báo quan sát trong buổi thử, O24 lúc chương trình khởi động lại khi camera đang mở và O25 khi người đứng sát camera, đều được xác nhận đúng. Sau buổi thử, nhóm giữ `v5_seed0` làm mô hình của hệ thống.

Buổi thử này chỉ cho thấy mô hình tinh chỉnh chạy được trong hệ thống: mỗi bước chỉ thử 1–2 lần, chưa có số liệu thống kê. Các phép đo ở mục 3.5 (độ trễ, chạy liên tục, kịch bản sự cố) đều làm với mô hình gốc trước khi có `v5_seed0`, nên chưa có số báo động giả mỗi giờ của mô hình tinh chỉnh.

## 3.4 Triển khai broker và trạm cảnh báo ESP32

Broker Mosquitto được cài trên Pi bằng gói `mosquitto` của hệ điều hành, chép file cấu hình `deploy/mosquitto/safecam.conf` vào `/etc/mosquitto/conf.d/` và file phân quyền `safecam.acl` vào `/etc/mosquitto/`. Ba tài khoản `safecam_pi`, `safecam_esp32`, `safecam_dev` được tạo bằng `mosquitto_passwd`. Các bước cài đặt chi tiết nằm trong `deploy/README.md`.

Khi thử nghiệm, nhóm theo dõi đồng thời ba nguồn log: log của `main.py` trên Pi, cửa sổ `mosquitto_sub` đăng nhập bằng tài khoản `safecam_dev` để xem mọi bản tin, và cổng Serial của ESP32 trên laptop. Hình 3.6 là các bản tin nhận được trong cùng lần thử với Hình 3.1: mỗi khi trạng thái đổi, Pi gửi `state` mới, kèm `event` khi mở sự kiện; bấm nút thì ESP32 gửi `ack`, và Pi gửi lại `state` có mã vừa xác nhận trong `acked`.

![Hình 3.6: Các bản tin MQTT trong cùng lần thử với Hình 3.1, xem bằng mosquitto_sub với tài khoản safecam_dev](hinh/h3_log_mqtt.png)

Hình 3.7 là trạm cảnh báo sau khi hàn linh kiện: module ESP32-WROOM-32, ba đèn đỏ, vàng, xanh lá, còi, bốn nút bấm, jack nguồn DC, nút RESET, FLASH và đầu cắm nạp chương trình. Trong ảnh, đèn xanh lá đang sáng, tức hệ thống ở trạng thái bình thường. Đoạn dây đỏ trên bo nối lại đường mạch từ điện trở kéo lên R8 tới nút SW2 (GPIO35) bị đứt sau khi chế tạo.

![Hình 3.7: Trạm cảnh báo ESP32 sau khi hàn linh kiện](hinh/h3_bo_esp32.jpg)

**Thử phân quyền broker.** Ngày 08/12/2026, nhóm kiểm tra phân quyền bằng chính tài khoản cần kiểm. Kết nối không có tài khoản bị broker từ chối. Tài khoản `safecam_esp32` đăng nhập được nhưng không gửi được bản tin lên `safecam/cam01/state`, topic chỉ Pi được ghi: broker trả mã 135 (Not authorized) và bản tin không tới thiết bị nào. Cùng tài khoản đó gửi lên `safecam/alarm01/test`, thuộc nhánh ESP32 được ghi, thì thành công, chứng tỏ bản tin trước bị chặn do phân quyền chứ không do sai mật khẩu. Thử tương tự với tài khoản `safecam_pi`: gửi ACK giả lên `safecam/alarm01/ack` bị chặn (mã 135), gửi lên `safecam/cam01/test` thì thành công.

Ngày 23/11/2026, nhóm chạy lõi hệ thống đầu cuối trên phần cứng thật với mô hình gốc. Người đi vào khu 2 hoặc 3 làm ESP32 nháy đỏ và còi kêu; bấm nút thì ESP32 gửi ACK một lần, Pi xác nhận, ESP32 ngừng gửi; người rời khu thì đèn về xanh. Nhóm lặp lại chu trình này nhiều lần trước khi thử các kịch bản sự cố. Người chỉ thoáng qua khu cấm thì trạng thái lên nghi ngờ rồi về bình thường, không báo động. Che camera làm ESP32 nháy vàng, bấm nút thì đèn vàng sáng, bỏ che thì về xanh. Dừng `main.py` làm ESP32 chuyển sang đỏ vàng xen kẽ, chạy lại thì về xanh.

**Chạy khi không có Internet.** Ngày 08/12/2026, nhóm rút dây WAN của router; router vẫn bật và phát WiFi, nhưng lệnh `ping` từ Pi tới 8.8.8.8 không còn nhận được phản hồi. Người đi vào khu 3 vẫn làm hệ thống báo động: còi kêu, đèn đỏ nháy; bấm nút thì sự kiện được xác nhận, người rời khu thì sự kiện kết thúc. Trạm ESP32 không lần nào báo mất tín hiệu từ Pi. Phép thử dùng mô hình `v5_seed0`, chương trình chạy dưới dạng dịch vụ.

## 3.5 Đánh giá hoạt động hệ thống

### 3.5.1 Tham số dùng trong thử nghiệm

Mọi thử nghiệm ở mục 3.5 dùng cùng một bộ tham số ở Bảng 2.5: T = 2 s, K_min = 5, p = 0,5, n_min = 8 và conf = 0,25. Các giá trị này được đặt từ tốc độ đo được trên Pi (mục 2.3.4). Ở tốc độ 7,5–8,3 ảnh/giây (mục 3.2), cửa sổ 2 giây chứa khoảng 15–16 ảnh; K_min = 5 đòi người xuất hiện trong ít nhất khoảng 0,6–0,7 giây; n_min = 8 ứng với mức tối thiểu 4 ảnh/giây; conf = 0,25 là giá trị mặc định của Ultralytics.

Nhóm giữ nguyên bộ tham số này, không chọn lại trên tập val như kế hoạch ban đầu. Lý do là ảnh trong tập val được chụp với nhịp 2 ảnh/giây, trong khi Pi xử lý khoảng 8 ảnh/giây. Luật cửa sổ đếm số ảnh trong T giây, nên chuỗi ảnh 2 ảnh/giây chỉ cho khoảng 4 ảnh trong cửa sổ 2 giây, ít hơn n_min, và không mô phỏng đúng các giá trị n, k mà Pi thấy khi chạy thật. Ngưỡng conf ảnh hưởng trực tiếp tới k, nên cũng được giữ cùng bộ.

Với bộ tham số này, hệ thống chạy liên tục 6,4 giờ không có báo động giả, và ba lần YOLO thấy người trong vài ảnh đều chỉ dừng ở trạng thái nghi ngờ (mục 3.5.3); độ trễ cảnh báo trung bình 1,31 giây, 7/8 lượt dưới 2 giây (mục 3.5.2). Như vậy, tại nơi thử nghiệm, bộ tham số tạm vừa chặn được các lần thấy người thoáng qua, vừa giữ độ trễ quanh mức 1,3 giây. Đây chưa phải bộ tham số tốt nhất, mà là bộ được chọn theo kinh nghiệm: tăng T hoặc p làm giảm báo giả nhưng tăng độ trễ (độ trễ xấp xỉ p × T), và ngược lại. Việc chọn tham số trên dữ liệu ghi đúng tốc độ của Pi được đưa vào hướng phát triển (mục 3.6.3).

### 3.5.2 Độ trễ cảnh báo

Phép đo này xác định thời gian từ lúc người bước vào khu cấm tới lúc trạm ESP32 báo động (PCN1). Nó cũng cho biết luật cửa sổ T giây làm hệ thống báo chậm đi bao nhiêu. Luật này chờ đủ bằng chứng rồi mới báo để chống báo giả, nên hệ thống không thể báo ngay khi người vừa bước vào khu. Phép đo này đi cặp với phép chạy liên tục ở mục 3.5.3: chạy liên tục kiểm tra hệ thống không báo nhầm, còn đo độ trễ kiểm tra hệ thống không báo quá chậm.

**Cách làm.** Ngày 24/11/2026, nhóm dán một băng dính dọc trên tường, đúng cột x = 320 điểm ảnh, là ranh giới giữa khu 1 và khu 2 (khu cấm). Vị trí băng dính được kiểm tra trên ảnh chụp từ C270. Một điện thoại đặt cố định sát C270, cùng hướng nhìn, quay video thường 30 khung hình/giây; khung hình thấy cả băng dính, đường đi và đèn đỏ của ESP32. Mỗi lượt, một người đứng ở khu 1 rồi đi bình thường sang khu 2. Khi đèn đỏ sáng, người trực bấm nút xác nhận; người thử rời khu, chờ đèn về xanh thêm 5 giây rồi làm lượt sau. Toàn bộ các lượt nằm trong một video liền. Nhóm đọc video từng khung bằng phần mềm Avidemux để lấy hai thời điểm:

- tA: khung đầu tiên mà đường giữa thân người (giữa hai vai) đã qua băng dính. Nhóm lấy giữa thân thay cho tay chân vì Pi xét khu theo tâm ngang của khung người (mục 2.3.3).
- tB: khung đầu tiên đèn đỏ của ESP32 sáng.

Độ trễ của mỗi lượt là tB − tA. Mỗi thời điểm lệch tối đa một khung hình (1/30 giây), nên sai số mỗi lượt khoảng ±0,07 giây, nhỏ so với mức 2 giây của chỉ tiêu. Log có gắn giờ của `main.py` được dùng để kiểm tra mỗi lượt đều có báo động và xác nhận. Phép đo dùng mô hình gốc và các tham số tạm ở Bảng 2.5: conf = 0,25, T = 2 s, K_min = 5, p = 0,5, n_min = 8, khu cấm 2 và 3.

Bảng 3.10: Độ trễ cảnh báo của 8 lượt đo (24/11, mô hình gốc)

| Lượt | tA (phút:giây) | tB (phút:giây) | Độ trễ (s) |
| --- | --- | --- | --- |
| 1 | 0:15,335 | 0:16,301 | 0,97 |
| 2 | 0:29,003 | 0:30,470 | 1,47 |
| 3 | 0:41,470 | 0:42,969 | 1,50 |
| 4 | 0:52,904 | 0:53,805 | 0,90 |
| 5 | 1:06,873 | 1:07,540 | 0,67 |
| 6 | 1:21,908 | 1:24,208 | 2,30 |
| 7 | 1:33,008 | 1:34,234 | 1,23 |
| 8 | 1:48,909 | 1:50,376 | 1,47 |

Bảng 3.11: Tổng hợp độ trễ cảnh báo

| Chỉ số | Giá trị |
| --- | --- |
| Trung bình ± độ lệch chuẩn | 1,31 ± 0,50 s |
| Trung vị | 1,35 s |
| Nhỏ nhất / lớn nhất | 0,67 s / 2,30 s |
| Số lượt dưới 2 s | 7/8 (87,5%) |
| Bỏ sót (đi vào khu mà không báo động) | 0 |

**So với ước tính theo từng khâu.** Để biết độ trễ nằm chủ yếu ở đâu, nhóm ước tính thời gian của từng khâu trên đường đi từ camera tới ESP32 (Bảng 3.12).

Bảng 3.12: Ước tính độ trễ theo từng khâu

| Khâu | Ước tính | Cơ sở |
| --- | --- | --- |
| Camera chụp, nén MJPG, truyền USB, luồng đọc camera | 0,1–0,2 s | Giả định |
| Chờ ảnh đầu tiên có người và YOLO xử lý ảnh đó | 0,13–0,27 s | 7,47 ảnh/giây đo trên Pi (mục 3.2.2) |
| Luật cửa sổ: đủ 50% số ảnh thấy người trong cửa sổ 2 s | khoảng 1,0 s | ≈ p × T; điều kiện K_min = 5 ảnh chỉ cần khoảng 0,67 s nên điều kiện tỷ lệ p quyết định |
| MQTT trong mạng nội bộ, ESP32 nhận bản tin | 0,01–0,05 s | |
| **Tổng, tới lúc còi kêu** | **1,2–1,5 s** | Còi bật ngay khi ESP32 nhận `state` |
| Đèn đỏ | thêm 0–0,5 s | Đèn nháy theo đồng hồ của ESP32 (sáng 0,5 s, tắt 0,5 s); bản tin tới đúng nửa tắt thì đèn phải chờ |

Độ trễ trung bình đo được 1,31 giây nằm trong khoảng ước tính, nên không khâu nào chậm bất thường. Phần lớn độ trễ đến từ luật cửa sổ: trong cửa sổ 2 giây phải có ít nhất một nửa số ảnh thấy người, tức người phải được thấy liên tục khoảng p × T ≈ 1 giây. Thời gian suy luận của YOLO chỉ khoảng 0,1 giây mỗi ảnh. Vì vậy độ trễ do cấu hình cửa sổ quyết định, không do tốc độ mô hình: giảm T hoặc p thì báo nhanh hơn nhưng dễ báo giả hơn.

Hai lượt lệch xa trung bình:

- **Lượt 6 (2,30 s)**: có thể bản tin tới ESP32 đúng lúc đèn đang ở nửa tắt của nhịp nháy, khi đó còi có thể đã kêu từ khoảng 1,8 giây; hoặc YOLO bỏ sót vài ảnh lúc người đang đi.
- **Lượt 5 (0,67 s)**, nhanh hơn mức khoảng 1 giây của luật cửa sổ: có thể tâm khung người đã sang khu 2 trước khi giữa thân qua băng dính (tay chân vung ra, hoặc người đứng sát vạch), nên cửa sổ đã có sẵn vài ảnh thấy người.

**So với chỉ tiêu PCN1.** Độ trễ trung bình 1,31 giây và 7/8 lượt dưới 2 giây. Chỉ tiêu PCN1 yêu cầu 95% số lần thử dưới 2 giây. Với 8 lượt, muốn kết luận như vậy thì cả 8 lượt đều phải dưới 2 giây, nên kết quả hiện tại **chưa chứng minh được PCN1**. Mặt khác, số đo tính tới lúc đèn đỏ sáng là cận trên của độ trễ tới lúc còi kêu, thời điểm mà PCN1 dùng.

Giới hạn của phép đo:

- Chỉ có 8 lượt, ít hơn mức 10–15 lượt dự kiến, vì chỉ 8 lượt có video quay đủ cả hai thời điểm tA và tB. Các lượt đều do một người thực hiện, trong một buổi, một phòng, đi cùng một hướng từ khu 1 sang khu 2.
- Video không ghi được thời điểm còi kêu nên phải đo tới đèn; nhịp nháy của đèn làm số đo dài thêm tới 0,5 giây.
- tA được chọn bằng mắt theo giữa thân người, có thể lệch với tâm khung người mà YOLO tính.
- Ở môi trường khác (người ở xa hơn, bị che, ánh sáng khác), mô hình bỏ sót nhiều ảnh hơn nên cần thêm thời gian mới đủ 50% số ảnh thấy người, và độ trễ sẽ tăng. Tăng T hoặc p để giảm báo giả cũng làm độ trễ tăng theo (≈ p × T). Khi triển khai ở nơi khác hoặc đổi tham số cửa sổ, cần đo lại tại chỗ.

### 3.5.3 Chạy liên tục và báo động giả

Mục đích của phép thử là đếm số lần báo động giả mỗi giờ khi hệ thống chạy liên tục (PCN3), đồng thời xem chạy lâu có bị treo, mất kết nối, quá nóng hay hạ xung không.

**Cách làm.** Ngày 23/11/2026, nhóm chạy `main.py` với mô hình gốc trong `tmux`, mỗi dòng log được gắn giờ và lưu ra file. Một phiên `tmux` khác ghi nhiệt độ CPU và cờ hạ xung mỗi phút. Phòng bật đèn, sinh hoạt bình thường; người trực ngồi gần ESP32, còi kêu thì xem ai đang ở khu cấm rồi bấm nút. Số sự kiện được đếm bằng bộ đếm `next_id` trong `state.json` lúc bắt đầu và lúc dừng, rồi đối chiếu từng mã với log. Sự kiện có người thật trong khu cấm không tính là báo giả. Giờ trên Pi đã đồng bộ NTP.

Bảng 3.13: Kết quả chạy liên tục 6,4 giờ (23–24/11, mô hình gốc)

| Mục | Kết quả |
| --- | --- |
| Thời gian chạy | 23/11 19:15:15 → 24/11 01:39:50 (6 giờ 24 phút) |
| Bộ đếm `next_id` | Xâm nhập 22 → 24, quan sát 10 → 10 |
| Sự kiện xâm nhập | 2 (I22, I23), cả hai có người thật trong khu 3 |
| Báo động giả | 0 |
| Nghi ngờ nhưng không báo động | 3 lần, mỗi lần trở về bình thường sau khoảng 2 giây |
| Cảnh báo quan sát | 0 (một lần nghi lỗi 1 giây rồi về tốt) |
| Ảnh JPEG hỏng | 1 lần, chương trình chạy tiếp |
| Mất kết nối MQTT | 0 |
| Treo hoặc tự dừng | Không |
| Nhiệt độ CPU cao nhất | 48,7 °C |
| Hạ xung | Không (`throttled=0x0` suốt buổi) |

Sự kiện I22 xảy ra 3 giây sau khi chương trình khởi động, vì lúc đó có người đang ở trong khu 3. Sự kiện I23 xảy ra khi một thành viên nhóm đi vào khu 3. Cả hai được người trực xác nhận trong vòng 10 giây. Ba lần nghi ngờ cho thấy cửa sổ 2 giây đã làm đúng việc của nó: có những lần YOLO thấy người trong vài ảnh nhưng không đủ K_min ảnh, nên không gây báo động.

Kết quả 0 báo động giả trong 6,4 giờ không có nghĩa là tỷ lệ báo giả bằng 0. Theo quy tắc "ba chia n" dùng cho trường hợp không quan sát thấy sự kiện nào, với độ tin cậy 95%, tỷ lệ báo giả thật không quá khoảng 3 / 6,4 ≈ 0,47 lần mỗi giờ. Phép thử cũng chỉ diễn ra một buổi tối, trong một phòng, ít người qua lại, và nguyên nhân từng sự kiện dựa vào lời người trực vì hệ thống chưa lưu ảnh bằng chứng.

### 3.5.4 Kịch bản sự cố

Nhóm thử 7 kịch bản sự cố trên phần cứng thật ngày 23/11/2026 với mô hình gốc. Mỗi kịch bản thử một lần; riêng K7 thử hai lần, lần đầu dừng chương trình bằng Ctrl+C, lần sau khởi động lại cả Pi bằng `sudo reboot`. Nhóm chỉ thử một lần vì các kịch bản như rút điện, khởi động lại lặp nhiều lần có nguy cơ làm hỏng thẻ nhớ của Pi. Bảng kết quả chỉ ghi những lần có log làm bằng chứng, và mã sự kiện ghi trong bảng phải khớp với bộ đếm `next_id` trong `state.json`. Các nhánh phụ không thử được trên phần cứng được kiểm bằng giả lập vòng lặp chính trên laptop hoặc bằng kiểm thử tự động.

Bảng 3.14: Kết quả thử 7 kịch bản sự cố (23/11, mô hình gốc)

| Kịch bản | Mô tả | Kết quả đúng | Kết quả thử | Số đo |
| --- | --- | --- | --- | --- |
| K1 | Đang cảnh báo → che camera → ACK → bỏ che | Sự kiện vẫn mở, chỉ kết thúc khi thấy khu cấm vắng đủ T giây | Đạt (I4, O4): rời khu lúc còn che, chờ 10 s sự kiện không bị đóng | – |
| K4 | Che camera, đi vào khu, bỏ che | Cảnh báo ngay, nhãn xâm nhập sau mất quan sát | Đạt (I8, O6): `after_blind: true`, một lần bấm xác nhận cả I8 và O6 | Bỏ che → còi kêu: khoảng 2 s |
| K5 | Đang cảnh báo → tắt router → bấm nút → bật router | Còi tắt tại chỗ, kết nối lại thì ACK được đồng bộ | Đạt (I19): log Pi nhận một ACK I19 | Cắm router → đèn đỏ sáng: 45 s |
| K7 lần 1 | Đang cảnh báo → dừng chương trình (Ctrl+C) → chạy lại | Sự kiện được khôi phục, ESP32 báo tiếp | Đạt: khôi phục `alarm` I12, sự kiện sau là I13; khôi phục `lost` O7, xác nhận được, che lại ra O8 | – |
| K7 lần 2 | Đang cảnh báo → `sudo reboot` → chạy lại | Như trên | Đạt: khôi phục `alarm` I15, sự kiện sau là I16 | Chạy `main.py` → ESP32 nghe được Pi: 3,5 s |
| K10 | Người vẫn trong khu sau khi sự kiện kết thúc | Mở sự kiện mới | Đạt: I9 → kết thúc → I10, còi kêu lại | – |
| K12 | Rút cáp camera rồi cắm lại | Cảnh báo quan sát, camera tự mở lại | Đạt (O2): Pi tự mở lại camera, tần số điện lưới được đặt lại 50 Hz, vào khu sau đó ra I2 | Cắm cáp → quan sát tốt: 9,48 s |
| K13 | Mất điện ngay sau khi trạng thái đổi | File trạng thái không bị hỏng | Đạt: rút điện ngay sau `alarm` I20; `state.json` đọc được, không có file `.bad`, khôi phục `alarm` I20, `next_id` = 21 | – |

Kết quả: 8/8 lần thử đạt. Một số quan sát rút ra từ các lần thử:

- **K1** xác nhận quy tắc chỉ tin kết luận "vắng" khi camera nhìn tốt liên tục T giây (mục 2.5.3): trong suốt thời gian camera bị che, kể cả khi người đã rời khu, sự kiện không bị đóng.
- **K5** có thời gian khôi phục 45 giây, tính từ lúc cắm điện router, gồm cả thời gian router khởi động và ESP32 kết nối lại WiFi, broker. Trong lúc đó ESP32 vẫn giữ đèn đỏ nháy, và nút bấm vẫn tắt được còi tại chỗ.
- **K7** khôi phục đúng đồng thời cả trạng thái xâm nhập và trạng thái quan sát, và mã sự kiện tiếp theo không bị trùng.
- **K12**: camera tự mở lại sau 9,48 giây kể từ lúc cắm cáp, và tần số điện lưới được đặt lại 50 Hz, đúng như thiết kế ở mục 2.3.1.

Các nhánh phụ đã kiểm bằng giả lập hoặc kiểm thử tự động: K1 khi bỏ che lúc người vẫn còn trong khu (sự kiện phải giữ ở trạng thái đã xác nhận cho tới khi người rời khu); K12 khi cắm lại cáp trước lúc bấm nút; K13 ở các thời điểm đổi trạng thái khác, qua các ca kiểm thử trong `pi/tests/test_persistence.py` như ghi bị ngắt giữa chừng thì file cũ còn nguyên, file hỏng không làm dừng chương trình, khôi phục đúng từng trạng thái.

Giới hạn của phép thử: mỗi kịch bản chỉ thử một lần nên chưa có số liệu thống kê; số đo thời gian ở K4 được ước lượng bằng đồng hồ, độ trễ chính thức đo riêng ở mục 3.5.2. Lần thử K5 chỉ lưu được log Serial của ESP32 tới dòng `Mat WiFi`.

### 3.5.5 Dịch vụ tự chạy và tự khôi phục

Các kịch bản ở mục 3.5.4 cho thấy trạng thái được khôi phục đúng sau khi chương trình chạy lại, nhưng lúc đó người thử phải tự chạy lại chương trình. Để hệ thống tự vận hành, nhóm cài chương trình thành dịch vụ systemd, trình quản lý dịch vụ mặc định của Raspberry Pi OS. Dịch vụ dùng các thiết lập sau:

- **Tự chạy khi khởi động.** Dịch vụ được bật để chạy mỗi lần Pi khởi động, sau khi mạng và broker Mosquitto đã chạy.
- **Báo sẵn sàng.** Dịch vụ có kiểu `Type=notify`: chương trình gửi tín hiệu `READY=1` cho systemd ngay sau khi in dòng `Sẵn sàng`, tức sau khi đã mở camera, nạp mô hình và khôi phục trạng thái. Lần khởi động ngay sau khi bật Pi đo được tới 89,7 giây, sát mức chờ mặc định 90 giây của systemd, nên thời gian chờ khởi động được đặt 180 giây.
- **Tự chạy lại khi bị dừng.** Với `Restart=always`, chương trình dừng vì bất kỳ lý do gì cũng được chạy lại sau 5 giây.
- **Watchdog.** Vòng lặp chính gửi tín hiệu `WATCHDOG=1` ở cùng chỗ gửi heartbeat `hb`, tức mỗi 2 giây. Nếu 15 giây không nhận được tín hiệu này, systemd coi chương trình bị treo, dừng hẳn tiến trình rồi chạy lại. Heartbeat để ESP32 báo cho người trực biết Pi không còn theo dõi, còn watchdog để Pi tự sửa lỗi treo.
- **Tắt gọn.** Lệnh `systemctl stop` gửi tín hiệu SIGTERM; chương trình đổi tín hiệu này thành ngắt như khi bấm Ctrl+C, nên đóng camera và ngắt MQTT đúng cách trước khi thoát.

Ngày 27/11/2026, nhóm thử dịch vụ trên Pi với mô hình gốc. Thời điểm ra tay được in ngay trên dòng lệnh, thời điểm khôi phục lấy từ log của systemd (`journalctl`, giờ có mili giây) ở dòng `Sẵn sàng`. Kết quả ở Bảng 3.15.

Bảng 3.15: Kết quả thử dịch vụ systemd (27/11, mô hình gốc)

| Phép thử | Cách làm | Kết quả | Thời gian khôi phục |
| --- | --- | --- | --- |
| Chương trình bị dừng đột ngột | `kill -9` tiến trình | systemd phát hiện sau 0,14 s, chạy lại chương trình | 14,2 s |
| Chương trình bị treo | `kill -STOP` tiến trình | Sau 14,7 s watchdog hết hạn, systemd dừng tiến trình và chạy lại | 28,9 s |
| Dừng đột ngột khi đang báo động | `kill -9` khi sự kiện I69 chưa xác nhận | Khôi phục `alarm` I69, ESP32 vẫn đỏ nháy; bấm nút xác nhận đúng I69; `next_id` = 70 | 14,2 s |
| Dừng dịch vụ | `systemctl stop` | Chương trình tắt gọn, mã thoát 0, không tự chạy lại | Tắt xong sau 2,6 s |
| Khởi động lại Pi | Khởi động lại, không thao tác gì thêm | Dịch vụ tự chạy; ESP32 về xanh khoảng 2 phút sau khi bấm khởi động lại | `Sẵn sàng` sau 64,6 s kể từ lúc dịch vụ bắt đầu |

Khi Pi đang chạy, thời gian từ lúc dịch vụ bắt đầu tới `Sẵn sàng` khoảng 9 giây (ba lần đo 8,9; 9,0 và 8,9 giây); phần còn lại của 14,2 giây là 5 giây chờ trước khi chạy lại. Ngay sau khi bật Pi, thời gian này tăng lên 64,6 và 89,7 giây, phần lớn là để nạp các thư viện Python từ thẻ nhớ. Trong thời gian khởi động, hệ thống chưa canh gác. Trong buổi thử, watchdog còn tự phát hiện một lần vòng lặp chính bị treo thật, ngay sau một cảnh báo quan sát, và chương trình được chạy lại sau 21 giây; nguyên nhân lần treo này chưa xác định.

Khi thử, nhóm phát hiện có lần Pi không tự vào WiFi sau khi khởi động lại: trình quản lý mạng thử kết nối vài lần không được rồi bỏ cuộc, và ESP32 báo mất tín hiệu từ Pi. Nhóm đặt cho Pi thử kết nối lại không giới hạn và tắt chế độ tiết kiệm điện của WiFi; lần khởi động lại sau đó Pi tự vào WiFi. Thiết lập này nằm trong cấu hình mạng của Pi, không nằm trong mã nguồn.

Giới hạn của phép thử: mỗi phép thử làm một lần; khởi động lại sau khi sửa cấu hình WiFi mới thử một lần; chưa thử rút điện rồi cắm lại; thời điểm ESP32 về xanh ước lượng bằng mắt. Dịch vụ được cài sau các phép đo ở mục 3.5.2 đến 3.5.4, nên độ trễ, chạy liên tục và kịch bản sự cố chưa được đo lại khi chương trình chạy dưới dạng dịch vụ.

## 3.6 Đánh giá chung

Mục này đối chiếu kết quả đo ở các mục 3.2 đến 3.5 với các yêu cầu phi chức năng đặt ra ở Bảng 2.2, sau đó nêu các hạn chế của hệ thống và hướng phát triển.

### 3.6.1 Đối chiếu với các yêu cầu

Bảng 3.16: Đối chiếu yêu cầu và kết quả

| Mã | Chỉ tiêu | Kết quả | Đạt |
| --- | --- | --- | --- |
| PCN1 | Độ trễ, 95% số lần dưới 2 s | Trung bình 1,31 s, 7/8 lượt dưới 2 s | Chưa chứng minh được (8 lượt, đo theo đèn) |
| PCN2 | Recall tăng trên điều kiện khó | Vòng 1–4 không vượt mô hình gốc. Vòng 5, test s16: recall 0,862 so với 0,828, mAP50 0,907 so với 0,891 (trung bình 2 seed); trung bình 3 seed có mAP50 thấp hơn gốc 0,055 | Đạt có điều kiện (đổi luật sau khi xem test) |
| PCN3 | Đo báo động giả mỗi giờ | 0 lần trong 6,4 giờ (≤ khoảng 0,47 lần/giờ, độ tin cậy 95%) | Đã đo |
| PCN4 | 7 kịch bản sự cố | 8/8 lần thử đạt | Đạt |
| PCN5 | ≥ 4 ảnh/giây, không hạ xung | 7,47 ảnh/giây khi chỉ chạy YOLO; thấp nhất 8,17 ảnh/giây khi chạy đủ chương trình; không hạ xung trong 45 phút đo và 6,4 giờ chạy | Đạt |
| PCN6 | Hoạt động khi không có Internet | Rút dây WAN: vẫn báo động, còi kêu, xác nhận được; ESP32 không mất tín hiệu từ Pi | Đạt (thử 1 lần) |
| PCN7 | Tài khoản và phân quyền broker | Không tài khoản: bị từ chối; ESP32 ghi lên topic trạng thái của Pi và Pi ghi lên topic ACK của ESP32: đều bị chặn | Đạt |
| PCN8 | Mất điện không hỏng file trạng thái | K13 đạt, kiểm thử tự động đạt | Đạt |

Các yêu cầu về độ tin cậy khi có sự cố (PCN4, PCN8) và về tài nguyên của Raspberry Pi (PCN5) đã đạt. Với PCN5, tốc độ 7,47 ảnh/giây gần gấp đôi mức tối thiểu 4 ảnh/giây; chương trình chính chạy đủ thành phần đạt 8,2–8,3 ảnh/giây, kể cả khi bật luồng hình; nhiệt độ không vượt 51,1 °C khi có tản nhiệt và quạt. Yêu cầu PCN3 chỉ đòi hỏi đo được số báo động giả mỗi giờ; phép đo cho kết quả 0 lần trong 6,4 giờ, nhưng chỉ đủ kết luận tỷ lệ không quá khoảng 0,47 lần/giờ. Với PCN1, độ trễ trung bình 1,31 giây thấp hơn mức 2 giây, nhưng 8 lượt đo chưa đủ để khẳng định 95% số lần dưới 2 giây, và có một lượt 2,30 giây. Độ trễ này chủ yếu do luật cửa sổ T giây quyết định, nên có thể điều chỉnh qua T và p, đổi lại hệ thống dễ báo giả hơn.

Với PCN2, năm vòng tinh chỉnh cho thấy vượt được mô hình gốc bằng một bộ dữ liệu nhỏ tự thu là không dễ: vòng 1–4 đều không vượt mô hình gốc trên tập test. Vòng 5 đạt khi tính trung bình hai seed: trên phiên s16 chụp tại phòng đặt camera, recall tăng từ 0,828 lên 0,862 và mAP50 từ 0,891 lên 0,907. Theo luật viết trước (trung bình ba seed) thì vòng 5 không đạt, và mAP50-95 giảm từ 0,659 xuống 0,544, tức khung kém khít. Vì vậy nhóm đánh giá PCN2 đạt có điều kiện: mô hình tinh chỉnh tìm thấy nhiều người hơn ở điều kiện khó tại hiện trường, nhưng kết quả dựa trên một phiên test, một cách tính được đổi sau khi xem test, và chưa ổn định giữa các seed. Vế cảnh bình thường không giảm chưa được đo riêng ở vòng 5; khi chạy thử trên Pi, mô hình tinh chỉnh vẫn báo động đúng khi người vào khu cấm và không báo khi người ở khu 0, 1 (mục 3.3.4).

Hai yêu cầu PCN6 và PCN7 cũng đạt (mục 3.4). Hệ thống vẫn báo động và nhận xác nhận khi router mất Internet, vì broker chạy ngay trên Pi và bản tin chỉ đi qua router. Broker chỉ nhận thiết bị có tài khoản; ESP32 không giả được trạng thái do Pi gửi, và Pi cũng không giả được ACK của ESP32. Mỗi phép thử chỉ làm một lần.

### 3.6.2 Hạn chế

Các hạn chế của hệ thống:

- **Khu cấm theo hướng nhìn.** Mỗi khu là một dải dọc của khung hình, ứng với một hướng nhìn từ camera chứ không phải một vùng trên sàn (mục 2.3.3). Hệ thống chỉ phù hợp khi khu cấm nằm về một phía của căn phòng theo hướng nhìn của camera. Người đứng sát ranh giới hai khu có thể bị xếp sang khu bên cạnh, vì tay chân vung ra làm lệch tâm khung người.
- **Mô hình và dữ liệu.** Dữ liệu tinh chỉnh gồm 16 phiên, chụp trong hai phòng và một hành lang; mỗi vòng chỉ có một phiên test khoảng 220 ảnh. Mô hình tinh chỉnh đang dùng (`v5_seed0`) chỉ hơn mô hình gốc về recall và mAP50, còn khung vẽ kém khít hơn, và kết quả chưa ổn định giữa các seed. Hệ thống không được thiết kế cho điều kiện thiếu sáng.
- **Tham số cửa sổ.** Các thử nghiệm dùng tham số tạm T = 2 s, K_min = 5, p = 0,5, n_min = 8, conf = 0,25, chọn theo kinh nghiệm và chưa được tối ưu (mục 3.5.1). Bộ tham số này quyết định cả số báo động giả lẫn độ trễ cảnh báo, nên cần chọn lại theo từng nơi lắp đặt.
- **Giám sát camera.** Phương pháp dựa trên độ chi tiết ảnh không phát hiện được vật che mỏng hoặc che một phần, và có thể coi người đứng sát camera là camera bị che. Hệ thống chưa phát hiện được camera bị che ngắn nhưng lặp lại nhiều lần, camera bị mờ hay bị xoay hướng. Người đã ở trong khu cấm từ lúc chương trình khởi động được báo kèm nhãn "xâm nhập sau mất quan sát".
- **Vận hành.** Chương trình đã chạy dưới dạng dịch vụ systemd có watchdog (mục 3.5.5), nhưng mỗi phép thử dịch vụ chỉ làm một lần và chưa thử rút điện. Sau khi bật Pi, chương trình cần 65–90 giây mới sẵn sàng, trong thời gian đó hệ thống chưa canh gác. Một lần vòng lặp chính bị treo đã được watchdog chạy lại nhưng chưa rõ nguyên nhân, và Pi chưa lưu log qua các lần khởi động nên khó tìm lại lỗi cũ. Raspberry Pi 4 không có đồng hồ thời gian thực, nên nếu khởi động lúc router không có Internet thì giờ trong log và bản tin có thể sai cho tới khi đồng bộ được. Hệ thống chưa lưu ảnh bằng chứng khi có cảnh báo, và log của chương trình mới chỉ in ra màn hình, chưa được ghi ra file theo kiểu ghi vòng để giới hạn dung lượng trên thẻ nhớ. Khi Pi tắt hẳn mà WiFi vẫn còn, đèn của trạm ESP32 ngừng nháy vài giây mỗi lần thử kết nối lại broker (mục 2.6.5).
- **Bảo mật.** Broker yêu cầu tài khoản và phân quyền theo topic, nhưng kết nối MQTT chưa mã hóa bằng TLS, nên mật khẩu và bản tin đi dưới dạng rõ trong mạng nội bộ. Luồng hình xem trên laptop cũng không yêu cầu mật khẩu. Hệ thống dựa vào việc mạng WiFi nội bộ được bảo vệ bằng mật khẩu riêng.

Các hạn chế của phép đánh giá:

- Mỗi kịch bản sự cố chỉ thử một lần (K7 hai lần), chưa có số liệu thống kê.
- Chạy liên tục 6,4 giờ trong một buổi tối, ít người qua lại.
- Độ trễ đo 8 lượt, một người, một hướng đi, đo tới lúc đèn sáng thay cho lúc còi kêu.
- Các chỉ số CPU, RAM và thời gian suy luận chỉ đo khi chạy riêng YOLO, với OpenCV 5.0; khi chạy đủ thành phần mới đo FPS của vòng lặp chính, mỗi trường hợp một lần trong khoảng 5 phút.
- Đánh giá mô hình: vòng 3, 4, 5 được thiết kế sau khi đã xem kết quả test của vòng trước; vòng 5 chỉ đạt PCN2 sau khi đổi luật từ trung bình 3 seed sang 2 seed, quyết định sau khi xem test. Các phiên test đều lệch luật chụp đã đặt, và nhãn của s15, s16 được vẽ nháp bằng mô hình gốc.
- Độ trễ, chạy liên tục và kịch bản sự cố đều đo với mô hình gốc, khi chương trình còn chạy tay, trước khi cài dịch vụ systemd. Mô hình tinh chỉnh mới được chạy thử 1–2 lần mỗi bước, chưa có số báo động giả mỗi giờ.

### 3.6.3 Hướng phát triển

- **Hoàn thiện đánh giá.** Thử thêm các kịch bản sự cố chưa làm: K2 (đã xác nhận, người còn trong khu, che camera vài phút rồi bỏ che), K3 (che camera ngắn lặp lại trong lúc người đi vào), K6 (mất kết nối, bấm nút, trong lúc đó có sự kiện mới), K8 (khởi động lại Pi rồi che camera ngay), K9 (khởi động lại khi không có Internet), K11 (vòng lặp YOLO treo trong khi MQTT vẫn chạy). Chạy liên tục 24 giờ ở nhiều thời điểm trong ngày; đo độ trễ nhiều lượt hơn, nhiều hướng đi, đo tới lúc còi kêu. Ghi chuỗi ảnh hoặc kết quả YOLO của từng ảnh ở đúng tốc độ của Pi tại nơi lắp đặt, rồi chọn T, K_min, p và conf trên dữ liệu đó làm tập val, không chọn trên tập test.
- **Mô hình.** Chạy liên tục nhiều giờ, đo lại độ trễ và các kịch bản sự cố với mô hình tinh chỉnh. Đánh giá trên nhiều phiên test hơn, nhiều ngày, nhiều người lạ, với nhãn gán tay hoàn toàn và luật chọn giữ cố định từ đầu. Tìm nguyên nhân kết quả dao động giữa các seed (train nhiều seed hơn, giữ nguyên đầu phân loại 80 lớp thay vì đổi sang 1 lớp, không khóa xương sống) và cải thiện độ khít của khung. Thử ảnh đầu vào 416 điểm ảnh cho người ở xa và các thế hệ YOLO mới hơn như YOLO26n.
- **Chức năng.** Chế độ bật, tắt canh gác theo lịch, cần thêm mô-đun đồng hồ thời gian thực DS3231; phát hiện camera bị mờ hoặc bị xoay hướng; lưu ảnh bằng chứng và tự xóa sau một số ngày; ghi log ra file theo kiểu ghi vòng; gửi thông báo qua Telegram khi có Internet; giao cho ba nút còn lại của trạm ESP32 các chức năng riêng.
- **Vận hành và bảo mật.** Thử rút điện cắm lại Pi nhiều lần khi chạy dịch vụ, tìm nguyên nhân lần vòng lặp chính bị treo, lưu log qua các lần khởi động và rút ngắn thời gian khởi động; mã hóa kết nối MQTT bằng TLS và thêm mật khẩu cho luồng hình; nếu lắp được camera nhìn chéo xuống sàn thì chuyển từ 4 khu dọc sang vùng đa giác trên sàn xét theo điểm chân của người, mà không phải đổi các phần khác của hệ thống.

## 3.7 Kết luận chương 3

Chương 3 đã triển khai thiết kế ở chương 2 lên phần cứng thật và đo các chỉ tiêu đặt ra. Raspberry Pi 4 chạy YOLO11n NCNN ở ảnh 320 điểm ảnh đạt trung bình 7,47 ảnh/giây khi chỉ chạy mô hình và khoảng 8,2 ảnh/giây khi chạy đủ chương trình, không bị hạ xung. Hệ thống chạy đầu cuối từ camera tới trạm cảnh báo ESP32: cả 8 lần thử 7 kịch bản sự cố đều đúng, chạy liên tục 6,4 giờ không có báo động giả, độ trễ cảnh báo trung bình 1,31 giây; chương trình chạy dưới dạng dịch vụ tự khởi động cùng Pi và tự chạy lại khi bị dừng hoặc bị treo; hệ thống vẫn cảnh báo khi router mất Internet, và broker chặn được kết nối không có tài khoản cũng như việc Pi và ESP32 ghi lên topic của nhau. Năm vòng tinh chỉnh YOLO11n cho thấy vượt mô hình gốc bằng một bộ dữ liệu nhỏ tự thu là không dễ: mô hình vòng 5 tăng recall ở điều kiện khó tại phòng đặt camera, nhưng chỉ đạt khi đổi cách tính sau khi đã xem kết quả test, và khung vẽ kém khít hơn mô hình gốc.

Đối chiếu với Bảng 2.2, các yêu cầu PCN3 đến PCN8 đã đạt (PCN3 chỉ yêu cầu đo được số báo động giả), PCN2 đạt có điều kiện, còn PCN1 chưa chứng minh được vì số lượt đo ít. Phần lớn phép thử chỉ làm một lần, và các phép đo dài (độ trễ, chạy liên tục, kịch bản sự cố) làm với mô hình gốc trước khi hệ thống chuyển sang mô hình tinh chỉnh; các giới hạn này đã nêu ở mục 3.6.2. Phần Kết luận tiếp theo tổng kết những gì đồ án đã làm được so với đề cương và hướng phát triển của hệ thống.
