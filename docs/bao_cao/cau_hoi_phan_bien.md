# Câu hỏi phản biện hội đồng có thể hỏi

Soạn ngày 09/12/2026 từ quyển báo cáo (`word/quyen_bao_cao.docx`, nay là `word/do_an_tot_nghiep (1).docx`). Mỗi câu có gợi ý trả lời, mục trong quyển để mở ra khi cần, và người nên trả lời. Gợi ý chỉ là ý chính, nhóm nói bằng lời của mình; số liệu phải nói đúng như quyển.

Nguyên tắc chung khi trả lời:

- Câu nào hỏi trúng điểm yếu thì **nhận thẳng**, nói vì sao, rồi nói hướng khắc phục. Không nói vòng, không chống chế. Quyển đã tự ghi các hạn chế này ở mục 3.6.2, đó là lợi thế.
- Nói số kèm điều kiện đo ("7,47 ảnh/giây, đo 45 phút chỉ chạy YOLO"), không nói số trơ trọi.
- Mỗi người phải trả lời được phần của người kia ở mức giao diện: dữ liệu đi qua, topic, bản tin, ACK, heartbeat.

Các câu đánh dấu **(★)** là câu nhóm gần như chắc chắn bị hỏi: tập trước.

## 1. Mô hình và dữ liệu (Trung Anh)

**1.1 (★) Tinh chỉnh 5 vòng, 4 vòng đầu thua mô hình gốc. Vậy tinh chỉnh có tác dụng không?**

Nhận thẳng: chưa chứng minh được tinh chỉnh tốt hơn một cách chắc chắn.
- Vòng 1–4 không vượt gốc; vòng 5 chỉ đạt khi đổi luật từ trung bình 3 seed sang 2 seed, quyết định sau khi xem test, nên nhóm ghi PCN2 là "đạt có điều kiện".
- Ở ngưỡng chạy thật conf = 0,25 trên s16, hai mô hình bỏ sót gần như nhau (gốc sót 18, `v5_seed0` sót 21 trên 261 người); `v5_seed0` có ít khung thừa hơn (69 so với 94).

Cái nhóm học được qua 5 vòng:
- Vòng 1 thua vì train gần như mỗi ảnh một người to.
- Trộn COCO sửa được lỗi "quên" (mAP50 trên WiseNET từ 0,014 lên 0,573).
- Chọn seed tốt nhất trên val 220 ảnh dễ chọn trúng seed may mắn (vòng 3), nên phải xét trung bình nhiều seed.

Hướng khắc phục: nhiều phiên test hơn, gán tay hoàn toàn, giữ luật cố định từ đầu.

Xem mục 3.3.2, 3.3.3, Bảng 3.8, 3.9.

**1.2 (★) Đổi luật sau khi xem test có phải là chỉnh số cho đẹp không?**

- Đúng là một dạng chọn theo test. Luật trung bình 3 seed được đặt ra sau vòng 3 chính để ngăn việc này.
- Nhóm không giấu: quyển báo đủ số cả 3 seed, ghi rõ theo luật viết trước thì vòng 5 không đạt (mAP50 thấp hơn gốc 0,055), và ghi kết luận là "có điều kiện".
- Lý do nhóm vẫn đưa `v5_seed0` lên Pi:
  - `v5_seed0` được chốt trước khi chạy test, theo val.
  - Recall trên test của nó cao hơn gốc.
  - Khi chạy thử trên Pi, nó báo đúng người ngồi sau sofa, cúi và đứng xa trong khu cấm.

**1.3 Vì sao seed 2 vòng 5 kém hẳn (P 0,639) dù trên val bình thường?**

Nhóm chưa tìm được nguyên nhân chắc chắn. Seed 2 báo nhầm nhiều trên s16, cảnh có sofa và hai góc camera khác nhau; điều đó cho thấy tinh chỉnh chưa ổn định giữa các seed khi gặp cảnh mới.

Hướng thử ghi ở mục 3.6.3:
- train nhiều seed hơn;
- giữ đầu phân loại 80 lớp thay vì đổi sang 1 lớp, vì đổi sang 1 lớp làm khởi tạo lại lớp cuối;
- không khóa xương sống.

**1.4 (★) mAP50-95 của mô hình tinh chỉnh thấp hơn gốc ở cả 5 vòng (vòng 5: 0,544 so với 0,659). Giải thích?**

- mAP50-95 đo độ khít của khung. Khung của mô hình tinh chỉnh kém khít hơn.
- Một phần có thể do nhãn s15, s16 được vẽ nháp bằng chính mô hình gốc, nên khung nhãn theo đúng kiểu khung của gốc.
- Với hệ thống này, khu được xét theo **tâm ngang** khung, nên khung lệch vài điểm ảnh ít ảnh hưởng tới báo động. Không bỏ sót người (recall) quan trọng hơn.

**1.5 (★) Nhãn tập test vẽ nháp bằng mô hình gốc thì so sánh có công bằng không?**

Không hoàn toàn công bằng, và nhóm ghi rõ trong quyển.
- Người sửa dễ giữ khung có sẵn và sót đúng những người mà gốc cũng sót. Vì vậy nhãn nghiêng về gốc: gốc ít bị tính bỏ sót, còn mô hình tinh chỉnh tìm thêm người mà nhãn sót lại bị tính là báo nhầm.
- Lệch này bất lợi cho mô hình tinh chỉnh, nên nếu bỏ được thì kết quả của tinh chỉnh có thể còn tốt hơn, chứ không xấu đi.
- Phiên s10 (test vòng 3) gán tay hoàn toàn.

**1.6 Chia tập theo phiên là gì, vì sao không chia ngẫu nhiên theo ảnh?**

Ảnh trong một phiên chụp liền nhau, gần giống nhau. Chia ngẫu nhiên thì ảnh gần trùng nằm ở cả train và test, điểm test cao giả. Vì vậy cả một phiên chỉ thuộc một tập. Xem mục 2.4.3.

**1.7 Vì sao trộn COCO? COCO có vào tập test không?**

- COCO là dữ liệu mô hình gốc đã học. Trộn lại khi học dữ liệu mới giúp mô hình không quên cách tách từng người.
- Vòng 1 không trộn thì mô hình gộp nhiều người vào một khung.
- Bộ lọc: chỉ ảnh trong nhà có 2–6 người, bỏ ảnh đám đông, chỉ giữ nhãn người.
- COCO chỉ vào train, không bao giờ vào val hay test.

**1.8 Dữ liệu có đủ đa dạng không? Có bao nhiêu người khác nhau?**

Không đa dạng.
- 16 phiên, 3.500 ảnh, chụp trong hai phòng và một hành lang; người trong ảnh là thành viên nhóm và người có giấy đồng ý.
- Mỗi vòng chỉ có một phiên test khoảng 220 ảnh, nên recall dao động khoảng ±0,02.
- Kết quả chỉ nói được về hiện trường thử nghiệm, chưa nói được về người lạ hay nơi khác.

**1.9 Vì sao `freeze=10` (khóa xương sống)?**

- Dữ liệu tự chụp ít. Khóa 10 lớp đầu giữ nguyên phần trích đặc trưng đã học trên COCO, chỉ học lại phần cổ và đầu, nên ít bị học thuộc.
- Vòng 2 so sánh hai cấu hình trên val: không khóa (v2a) mAP50-95 0,809 ± 0,006; khóa (v2b) 0,804 ± 0,008, recall cao hơn (0,930 so với 0,910). Chênh nhỏ hơn một độ lệch chuẩn nên chọn theo recall, tức chọn v2b.

**1.10 Đường cong huấn luyện cho thấy gì? Có overfitting không?**

- `v5_seed0`: các chỉ số trên val tốt nhất ở epoch 47 rồi giảm nhẹ, nên từ khoảng epoch 50 mô hình bắt đầu học thuộc tập train.
- Ultralytics giữ trọng số của epoch tốt nhất trên val (epoch 47), và số trong Bảng 3.9 là của trọng số đó.
- Loss train giảm đột ngột từ epoch 91 vì 10 epoch cuối tắt mosaic, không phải vì mô hình tốt lên.

Xem Hình 3.3.

**1.11 P, R trong bảng lấy ở ngưỡng nào? Trên Pi dùng ngưỡng nào?**

- P, R trong bảng của Ultralytics lấy ở ngưỡng cho F1 cao nhất. Trên Pi dùng conf = 0,25.
- Vì vậy nhóm đếm lại trên s16 ở 0,25 (câu 1.1). Ở ngưỡng này, mức tăng recall không còn thấy rõ.

**1.12 Vì sao YOLO11n, không phải YOLOv8n, YOLO26n hay mô hình lớn hơn?**

- Pi 4 chạy YOLO bằng CPU, không có bộ tăng tốc. YOLO11s có khối lượng tính gấp hơn 3 lần bản n (21,6 so với 6,5 GFLOPs), nên chỉ bản n đạt tốc độ cần.
- YOLO11n đạt mAP50-95 trên COCO là 39,5, cao hơn YOLOv8n với ít tham số hơn (theo Ultralytics).
- YOLO26n mới hơn, nhưng nhóm đã đo YOLO11n trên Pi; đổi lúc đó phải xuất và đo lại. Nhóm ghi YOLO26n vào hướng phát triển.

Xem Bảng 1.5, 2.4.

**1.13 Vì sao NCNN, vì sao ảnh 320 px?**

- NCNN viết cho CPU ARM, dùng NEON, không phụ thuộc thư viện ngoài. Hướng dẫn Ultralytics cho Raspberry Pi khuyến nghị NCNN vì nhanh nhất trong các định dạng đã thử.
- Ảnh 320 px cần khoảng 1/4 khối lượng tính của ảnh 640. Đổi lại, người ở xa chiếm ít điểm ảnh hơn, khó phát hiện hơn; đây là một lý do nhóm tinh chỉnh cho người ở xa.
- Ảnh 416 px ghi vào hướng phát triển.

**1.14 Sao không so sánh với các định dạng khác (ONNX, TFLite) hoặc ảnh 640 trên Pi?**

Nhóm chưa tự đo, chỉ dựa vào khuyến nghị của Ultralytics. Nhận là hạn chế. Nhóm chỉ cần đạt ≥ 4 ảnh/giây, và NCNN 320 px đã đạt 7,47.

## 2. Phát hiện và luật cảnh báo (Trung Anh)

**2.1 (★) Vì sao chia 4 khu dọc mà không vẽ vùng đa giác trên sàn như các hệ thống khác?**

- Camera đặt ngang ở khoảng 1,6 m, chưa nghiêng xuống được. Theo ước tính từ góc nhìn của C270, camera chỉ thấy sàn từ khoảng 5 m trở ra. Con số này là ước tính, nhóm chưa đo.
- Người ở gần bị cắt mất chân, nên cách dùng điểm chân trong đa giác cho kết quả sai.
- Tâm ngang của khung vẫn đúng khi người bị cắt chân hay bị bàn che.

Nhận giới hạn:
- Mỗi dải là một **hướng nhìn**, không phải một ô trên sàn: người ở xa và người ở gần có thể cùng tâm ngang.
- Người đứng sát ranh giới có thể bị xếp sang khu bên cạnh.
- Nếu lắp được camera nhìn chéo xuống sàn thì chuyển sang đa giác mà không phải đổi phần khác.

Xem mục 2.3.3.

**2.2 (★) T = 2 s, K_min = 5, p = 0,5 lấy ở đâu ra? Có tối ưu không?**

Chưa tối ưu, chọn theo kinh nghiệm và ghi rõ trong quyển.

Cách đặt:
- Pi chạy khoảng 7,5 ảnh/giây, nên cửa sổ 2 s chứa khoảng 15 ảnh.
- K_min = 5 nghĩa là người phải xuất hiện khoảng 0,7 s.
- n_min = 8 trong 2 s ứng với tốc độ tối thiểu 4 ảnh/giây (PCN5).

Vì sao chưa chọn trên val: ảnh val chụp 2 ảnh/giây, còn Pi chạy khoảng 8 ảnh/giây, nên mô phỏng cửa sổ trên ảnh val không giống lúc chạy thật.

Bộ tham số này cho 0 báo giả trong 6,4 giờ và độ trễ trung bình 1,31 s. Hướng phát triển: ghi chuỗi ảnh ở đúng tốc độ của Pi tại nơi lắp đặt rồi chọn tham số trên đó.

Xem mục 2.3.4, 3.5.1.

**2.3 Đánh đổi giữa báo giả và độ trễ là gì?**

Cửa sổ càng dài, ngưỡng càng cao thì càng ít báo giả nhưng càng chậm. Độ trễ do luật cửa sổ khoảng p × T ≈ 1 s, chiếm phần lớn độ trễ đo được; YOLO chỉ mất khoảng 0,1 s mỗi ảnh.

**2.4 Nếu Pi chạy chậm hoặc camera bị che thì sao? Có coi là vắng người không?**

Không bao giờ. Đây là nguyên tắc xuyên suốt:
- Cửa sổ có dưới 8 ảnh cho kết quả "không rõ", và kéo dài thì thành lỗi quan sát.
- Điều kiện báo động được xét trước điều kiện "quá ít ảnh", nên dù Pi chậm, đủ bằng chứng có người thì vẫn báo.
- Che camera không làm một cảnh báo xâm nhập đang mở bị kết thúc. Đã thử bằng kịch bản K1, K2.

**2.5 Phát hiện camera bị che bằng cách nào? Ngưỡng 25 lấy ở đâu?**

- Đo độ chi tiết ảnh: độ lệch chuẩn của ảnh xám thu nhỏ 64×48. Dưới 25 thì coi là bị che; lỗi kéo dài 5 s thì chuyển sang mất quan sát.
- Ngưỡng 25 lấy từ số đo trên laptop: tay che 3–14, người đứng sát 19–51, tắt bớt đèn ≥ 47, phòng bình thường khoảng 74.
- Hạn chế:
  - không phát hiện vật che mỏng hay che một phần;
  - người đứng sát camera có thể bị coi là camera bị che;
  - chưa phát hiện camera bị mờ hay bị xoay.
- Mức 5 s chọn vì lúc mở camera mất khoảng 3,5 s không nhìn được.

**2.6 Người đã ở trong khu cấm từ lúc khởi động thì sao?**

Vẫn báo, kèm nhãn "xâm nhập sau mất quan sát", vì lúc mở sự kiện camera chưa ở trạng thái tốt. Quyển ghi đây là hạn chế (nhãn chưa chính xác) ở mục 3.6.2.

**2.7 Người đi lướt qua mép khu cấm có báo không?**

Không. Chỉ lên trạng thái nghi ngờ vài giây rồi về bình thường. Chạy nền 6,4 giờ ghi 3 lần nghi ngờ bị cửa sổ chặn lại.

## 3. Trạng thái, MQTT, ESP32 (Thăng, Trung Anh bổ sung phần trạng thái trên Pi)

**3.1 (★) Vì sao chọn MQTT, không dùng HTTP?**

- MQTT nhẹ và có sẵn trong giao thức các cơ chế nhóm cần:
  - QoS;
  - retain, để ESP32 kết nối lại là có trạng thái ngay;
  - LWT, để biết thiết bị offline.
- Mô hình publish/subscribe không cần ESP32 hỏi liên tục.
- Có thư viện cho cả Python (paho-mqtt) và ESP32 (PubSubClient).

Xem Bảng 2.4, mục 1.3.3.

**3.2 (★) Vì sao broker đặt trên Pi mà không dùng broker công cộng hay cloud?**

Không cần Internet và không đưa dữ liệu ra ngoài. Rút dây WAN của router thì hệ thống vẫn báo động và xác nhận được (PCN6, thử một lần). Hệ thống chỉ ngừng cảnh báo khi router mất điện.

**3.3 Pi giữ trạng thái, ESP32 chỉ làm theo: lợi gì?**

- Chỉ một nơi quyết định, nên không có hai trạng thái lệch nhau.
- Pi gửi sẵn đèn và còi trong bản tin `state`, ESP32 chỉ hiển thị. Đổi cách báo thì chỉ sửa Pi.
- ESP32 khởi động lại không mất gì, vì `state` có retain.

**3.4 (★) ACK đi thế nào? Mất bản tin ACK thì sao?**

- Bấm nút thì ESP32 gửi danh sách mã sự kiện đang chờ lên topic `safecam/alarm01/ack`, và gửi lặp mỗi giây cho tới khi thấy mã đó trong danh sách `acked` của bản tin `state`.
- PubSubClient chỉ gửi được QoS 0, nên nhóm dùng gửi lặp để bù việc mất bản tin.
- Một lần bấm xác nhận tất cả cảnh báo đang hiển thị lúc bấm; cảnh báo phát sinh sau đó vẫn báo tiếp.

**3.5 ESP32 biết Pi chết bằng cách nào? Vì sao không dựa vào `state`?**

- Pi gửi heartbeat `hb` mỗi 2 s. ESP32 mất 3 nhịp liên tiếp thì báo mất tín hiệu Pi: đèn vàng và đỏ xen kẽ, bíp ngắn.
- Không dựa vào `state` vì `state` có retain: broker vẫn giữ bản cũ khi Pi đã chết.
- `hb` do vòng lặp chính gửi, nên YOLO treo thì `hb` cũng ngừng.

**3.6 (★) Mất WiFi giữa chừng thì sao? (kịch bản K3)**

- ESP32 giữ nguyên báo động; bấm nút chỉ tắt còi tại chỗ và ESP32 nhớ mã đã bấm.
- Có mạng lại thì ESP32 gửi ACK, Pi xác nhận.
- Lần thử: từ lúc cắm router tới khi đèn đỏ sáng (đã xác nhận) là 45 s, gồm cả thời gian router khởi động và ESP32 kết nối lại WiFi, broker.

**3.7 Bảo mật thế nào? MQTT không mã hóa thì sao?**

- Broker tắt kết nối ẩn danh, mỗi thiết bị một tài khoản, ACL theo topic: ESP32 không ghi được `state` của Pi (bị từ chối, mã 135), Pi không ghi được ACK.
- Mật khẩu nằm trong file riêng trên từng thiết bị, không lên Git.
- Nhận hạn chế: chưa có TLS, mật khẩu và bản tin đi dạng rõ trong mạng nội bộ; luồng hình không có mật khẩu. Hệ thống dựa vào WiFi nội bộ có mật khẩu riêng.
- Hướng phát triển: TLS cổng 8883, thêm mật khẩu cho luồng hình.

**3.8 Khởi động lại Pi đang báo động thì có mất sự kiện không? (K4)**

- Không mất. Mỗi lần trạng thái đổi, Pi ghi `state.json` theo kiểu nguyên tử: ghi file tạm, `fsync`, rồi `os.replace`.
- Khởi động lại thì khôi phục sự kiện đang cảnh báo hoặc đã xác nhận, và ESP32 báo tiếp. Đã thử cả Ctrl+C và `sudo reboot`.
- Không khôi phục trạng thái nghi ngờ, vì chưa phải là sự kiện.

**3.9 Mất điện đúng lúc đang ghi file thì file có hỏng không? (K7, PCN8)**

`os.replace` đổi tên trong một bước, nên file lúc nào cũng là bản cũ nguyên vẹn hoặc bản mới hoàn chỉnh. Đã thử một lần trên phần cứng và kiểm thử tự động nhiều thời điểm.

**3.10 Vì sao còn cần watchdog systemd khi đã có heartbeat?**

- Heartbeat để ESP32 **báo** cho người trực biết. Watchdog để Pi **tự chạy lại** chương trình.
- Số đo:
  - kill -9: chạy lại sau 14,2 s;
  - treo (kill -STOP): watchdog phát hiện sau 14,7 s, chạy lại sau 28,9 s.

Xem mục 3.5.5.

**3.11 Phần cứng trạm ESP32: còi điều khiển thế nào, vì sao cần transistor?**

- Chân GPIO của ESP32 ra 3,3 V và chỉ cấp được dòng nhỏ. Còi chủ động 5 V lấy dòng từ nguồn 5 V qua transistor Q1; ESP32 chỉ điều khiển chân base.
- LED có điện trở hạn dòng, khoảng 4 mA.

Xem mục 2.7.1, 2.7.2.

**3.12 4 nút đều là nút xác nhận, sao không giao chức năng riêng?**

Đề tài chưa cần thêm chức năng. Bo đã làm có 4 nút nên nhóm giữ cả 4 làm nút xác nhận, để người trực bấm nút nào cũng được. Hướng phát triển: giao chức năng riêng, ví dụ bật tắt canh gác.

**3.13 Dây đỏ trên bo mạch là gì?** (nếu hội đồng xem ảnh bo)

Đường mạch tới nút SW2 bị đứt sau khi chế tạo, nhóm nối lại bằng dây. Nhóm tìm ra lỗi bằng cách đọc mức các chân nút và đo thông mạch.

## 4. Đánh giá và số liệu (cả hai)

**4.1 (★) Độ trễ trung bình 1,31 s, sao vẫn ghi "chưa chứng minh được PCN1"?**

- PCN1 yêu cầu 95% số lần dưới 2 s. Với 8 lượt, muốn kết luận như vậy thì cả 8 lượt phải dưới 2 s, nhưng có 1 lượt 2,30 s.
- Nhóm đo tới lúc đèn đỏ sáng chứ không phải lúc còi kêu. Đèn nháy theo đồng hồ của ESP32 nên số đo có thể dài hơn tới khoảng 0,5 s.
- Cách đo: quay video 30 khung hình/giây (sai số ±0,07 s); tA là lúc giữa thân người qua vạch khu cấm, tB là lúc đèn đỏ sáng.

**4.2 Lượt 6 (2,30 s) vì sao chậm?**

Nhóm chưa phân tích riêng từng lượt. Nguyên nhân có thể là người đi chậm qua vạch, hoặc đèn nháy lệch nhịp. Độ trễ chủ yếu do luật cửa sổ nên dao động theo cách đi. Nói thật là chưa biết chắc.

**4.3 (★) 0 báo động giả trong 6,4 giờ, có nói được hệ thống không báo giả không?**

- Không. 0 lần trong 6,4 giờ chỉ nói được tỷ lệ thật không quá khoảng 0,47 lần/giờ, ở độ tin cậy 95%.
- Lần chạy diễn ra một buổi tối, ít người qua lại, với mô hình gốc.
- Chưa chạy nền với `v5_seed0`.

**4.4 (★) Các phép đo dài làm với mô hình gốc, vậy số đo đó có đúng cho hệ thống hiện tại (v5) không?**

- Nhận thẳng: độ trễ, chạy liên tục và 7 kịch bản đều đo với mô hình gốc, khi chương trình còn chạy tay.
- Với `v5_seed0`, nhóm mới chạy thử 1–2 lần mỗi bước. Tốc độ hai mô hình như nhau (cùng kiến trúc), và kịch bản sự cố không phụ thuộc mô hình. Riêng số báo giả mỗi giờ của v5 thì chưa có.
- Việc cần làm tiếp: chạy nền và đo lại độ trễ với v5.

**4.5 Mỗi kịch bản sự cố chỉ thử một lần, có đủ tin cậy không?**

- Chưa có thống kê. Nhóm chọn thử một lần vì thử lặp lại nhiều lần (khởi động lại, rút điện) dễ làm hỏng Pi và thẻ nhớ.
- Bù lại, các nhánh phụ được kiểm bằng giả lập và kiểm thử tự động (83 test chạy trên laptop không cần phần cứng).
- Quyển chỉ ghi lần thử có log, mã sự kiện khớp bộ đếm `next_id` trong file trạng thái.

**4.6 Vì sao số FPS ở các mục khác nhau (7,47; 8,29; 10,72; 6,8–8,3)?**

Mỗi số đo một thứ khác nhau:
- 7,47: chỉ chạy YOLO, đo 45 phút (Bảng 3.3).
- 8,23–8,29: chạy đủ chương trình với mô hình gốc, so ba trường hợp luồng hình tắt / bật không xem / có laptop xem (mục 3.2.3).
- 10,17 và 10,72: 50 lần suy luận sau khi cập nhật phần mềm trên Pi; không so trực tiếp với Bảng 3.3.
- 6,8–8,3: chạy dịch vụ với `v5_seed0`.

Tất cả đều trên mức tối thiểu 4 ảnh/giây.

**4.7 Pi có bị nóng, hạ xung không?**

Có tản nhiệt và quạt. Nhiệt độ trung bình 48,7 °C, cao nhất 51,1 °C, xung giữ 1.800 MHz trong 45 phút đo. Chạy nền 6,4 giờ cũng không hạ xung.

**4.8 Hệ thống so với camera AI thương mại thì hơn kém gì?**

- Hơn: không cần Internet, ảnh không rời khỏi thiết bị, có trạm báo động riêng với ACK, có cảnh báo khi camera bị che hoặc mất hình, mọi số liệu đều đo được và công khai.
- Kém: một camera, khu theo hướng nhìn, không chạy trong tối, chưa lưu ảnh bằng chứng, chưa có app điện thoại, đánh giá ít lần.

## 5. Đạo đức, pháp lý, phân công

**5.1 Chụp ảnh người để huấn luyện có hợp pháp không?**

- Người trong ảnh là thành viên nhóm hoặc người có giấy đồng ý, theo Luật Bảo vệ dữ liệu cá nhân 91/2025/QH15 và Nghị định 356/2025/NĐ-CP.
- Ảnh không lên Git công khai. Nhóm gán nhãn trên CVAT, không dùng Roboflow bản miễn phí vì bản này công khai bộ dữ liệu.
- Quyển và slide không có ảnh người.

**5.2 Hệ thống có bị dùng để theo dõi người khác không?**

- Hệ thống chỉ phát hiện "có người" trong khu, không nhận diện danh tính, không lưu ảnh, không ghi lộ trình.
- Khi triển khai thật, nhóm khuyến nghị đặt biển thông báo có camera và không hướng camera vào nơi riêng tư.

**5.3 Giấy phép YOLO (AGPL-3.0) có ảnh hưởng gì?**

- Mã của đồ án công khai trên GitHub, phù hợp với AGPL-3.0 khi dùng cho học tập.
- Nếu thương mại hóa mà không công khai mã thì phải mua giấy phép Enterprise của Ultralytics.

**5.4 (★) Ai làm phần nào? Phần nào có sẵn, phần nào tự làm?**

| Phần | Người làm |
| --- | --- |
| Camera, YOLO NCNN, 4 khu, cửa sổ T giây | Trung Anh |
| Hai trạng thái, lưu trạng thái, giám sát camera | Trung Anh |
| Thu dữ liệu, huấn luyện 5 vòng, đo hiệu năng, độ trễ, chạy liên tục | Trung Anh |
| Broker Mosquitto, ACL | Thăng |
| Firmware ESP32, dịch vụ systemd, watchdog, bo mạch | Thăng |
| Thử 7 kịch bản sự cố, độ ổn định | Thăng |

- Có sẵn: mô hình YOLO11n gốc, thư viện Ultralytics, NCNN, OpenCV, Mosquitto, paho-mqtt, PubSubClient, ArduinoJson; nhóm dùng nguyên bản, không sửa.
- Nhóm tự làm:
  - toàn bộ chương trình trên Pi (camera, khu, cửa sổ, hai máy trạng thái, lưu trạng thái, MQTT, luồng hình, dịch vụ);
  - firmware ESP32 và bo mạch;
  - dữ liệu, nhãn, các vòng huấn luyện;
  - mọi phép đo.

**5.5 Có dùng AI (ChatGPT, Claude) khi làm đồ án không?**

Nhóm trả lời trung thực theo cách đã làm và theo quy định của khoa.

## 6. Câu hỏi kiến thức nền có thể bị hỏi

- **mAP50 và mAP50-95 khác nhau thế nào?** mAP50 tính một phát hiện là đúng khi IoU với nhãn ≥ 0,5. mAP50-95 lấy trung bình mAP ở các ngưỡng IoU từ 0,5 tới 0,95, bước 0,05, nên nhạy với độ khít của khung.
- **Precision, recall?** Precision là tỷ lệ khung đúng trong các khung mô hình vẽ. Recall là tỷ lệ người thật được phát hiện. Với báo động, recall quan trọng hơn vì bỏ sót nguy hiểm hơn; báo giả thì đã có luật cửa sổ chặn bớt.
- **IoU?** Diện tích giao chia diện tích hợp của khung dự đoán và khung nhãn.
- **YOLO "một giai đoạn" nghĩa là gì?** Một lần chạy mạng cho ra cả vị trí khung và lớp, không có bước đề xuất vùng riêng như Faster R-CNN, nên nhanh hơn.
- **Học chuyển giao, tinh chỉnh?** Lấy trọng số đã học trên dữ liệu lớn (COCO) rồi học tiếp trên dữ liệu nhỏ của mình. Học từ đầu cần nhiều dữ liệu hơn rất nhiều.
- **QoS 0, 1, 2?**
  - QoS 0: gửi tối đa một lần.
  - QoS 1: ít nhất một lần, có thể trùng.
  - QoS 2: đúng một lần, chậm nhất.
  - Nhóm dùng QoS 1 cho `state`, `event`; QoS 0 cho `hb` và ACK (ACK gửi lặp để bù).
- **Retain, LWT?**
  - Retain: broker giữ bản tin cuối của topic, gửi ngay cho thiết bị mới đăng ký.
  - LWT (Last Will and Testament): broker tự gửi bản tin "offline" khi thiết bị mất kết nối không báo trước.
- **Vì sao cần luồng đọc camera riêng?** Camera ra 30 ảnh/giây nhưng YOLO chỉ xử lý khoảng 8. Đọc tuần tự thì ảnh cũ dồn lại, độ trễ tăng dần. Luồng riêng chỉ giữ ảnh mới nhất.

## 7. Chỗ cần sửa trước buổi bảo vệ (hội đồng có thể bắt lỗi)

- **MSSV của Thăng** còn thiếu ở bìa, trang lót và slide tiêu đề.
- **Mã module ESP32:** sơ đồ nguyên lý ghi ESP32-WROOM-32D-N16 (16 MB flash), còn quyển ghi ESP32-WROOM-32 và Bảng 1.7 ghi 4 MB. Thăng xem nhãn trên module để chốt một tên và sửa cho khớp.
- **Giờ chạy nền** (thời điểm bắt đầu, kết thúc) không có trong quyển vì nhóm đã bỏ ngày giờ ở chương 3. Nếu hội đồng hỏi, trả lời theo `docs/do_dac/chay_nen.md`.
