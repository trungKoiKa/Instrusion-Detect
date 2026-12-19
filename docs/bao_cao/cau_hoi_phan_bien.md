# Câu hỏi phản biện hội đồng có thể hỏi

Soạn lại ngày 20/12/2026 theo quyển bản nộp (`word/do_an_tot_nghiep_nhom_17_(2).docx`). Mỗi câu có gợi ý trả lời, bảng hoặc hình trong quyển để mở ra khi cần, và người nên trả lời. Gợi ý chỉ là ý chính, nhóm nói bằng lời của mình; số liệu phải nói đúng như quyển.

Nguyên tắc khi trả lời:

- Câu nào hỏi trúng điểm yếu thì **nhận thẳng**, nói vì sao, rồi nói hướng khắc phục. Không nói vòng, không chống chế. Quyển đã tự ghi các hạn chế ở phần Hạn chế và hướng phát triển, đó là lợi thế.
- Nói số kèm điều kiện đo ("7,47 ảnh/giây, đo 45 phút, chỉ chạy YOLO"), không nói số trơ trọi.
- Gọi yêu cầu bằng tên như trong quyển ("yêu cầu tinh chỉnh mô hình", "yêu cầu cảnh báo nhanh và ít báo nhầm"), không dùng mã PCN.
- Mỗi người phải trả lời được phần của người kia ở mức giao diện: dữ liệu đi qua, topic, bản tin, ACK, heartbeat.

Các câu đánh dấu **(★)** là câu nhóm gần như chắc chắn bị hỏi: tập trước.

Tên phiên trong quyển đã đánh số lại liền nhau (s01–s13). Bảng đối chiếu với tên trong dữ liệu và các ghi chép khác nằm ở dòng 15/12 của `docs/tom_tat_trao_doi.md`; khi trả lời hội đồng chỉ dùng tên trong quyển.

## 1. Mô hình và dữ liệu (Trung Anh)

**1.1 (★) Tinh chỉnh không vượt mô hình gốc. Vậy phần tinh chỉnh có ý nghĩa gì?**

Nhận thẳng: yêu cầu tinh chỉnh mô hình **chưa đạt**, hệ thống dùng YOLO11n gốc.
- Trên val, cả 3 seed đều hơn gốc ở cả 4 chỉ số (recall trung bình 0,791 so với 0,768), nên cổng val đạt.
- Trên test chụp sau khi khóa mô hình, trung bình 3 seed có recall 0,701 so với 0,791, mAP50 thấp hơn 0,156 (Bảng 3.5, 3.6).

Ý nghĩa của kết quả này:
- Với dữ liệu tự chụp ít (1.757 ảnh, vài người, chủ yếu một phòng), kết quả tốt trên val chưa dự báo đúng kết quả trên test.
- Quy trình đánh giá chặt (luật viết trước, khóa mô hình bằng mã băm, test chạy một lần) là thứ giúp phát hiện điều này. Nếu chỉ nhìn val thì nhóm đã kết luận sai là tinh chỉnh tốt hơn.
- Khi triển khai thật, chỉ nên thay mô hình gốc khi mô hình mới vượt gốc trên nhiều tập test độc lập.

**1.2 (★) Trước cấu hình trong quyển, nhóm có huấn luyện lần nào khác không?**

Trả lời trung thực: có. Trong giai đoạn phát triển, nhóm đã thử tinh chỉnh nhiều lần với các cách chia tập khác; các lần đó chưa vượt mô hình gốc một cách chắc chắn. Nhóm rút ra từ đó:
- Train gần như mỗi ảnh một người to thì mô hình gộp nhiều người vào một khung, nên phải trộn ảnh COCO nhiều người và bỏ các phiên chỉ có một người to giữa khung.
- Chọn seed tốt nhất trên một tập val nhỏ dễ chọn trúng seed may mắn, nên phải xét trung bình 3 seed.
- Tập test phải chụp sau khi mô hình đã khóa, nên lần cuối nhóm ghi mã băm SHA256 trước khi chụp test.

Quyển chỉ trình bày lần đánh giá cuối vì đó là lần có tập test độc lập hoàn toàn. Nếu hội đồng hỏi sâu: lần cuối được thiết kế sau khi đã thấy kết quả các lần trước (chọn phiên train, val gồm các phiên từng dùng để đánh giá), nên không hoàn toàn độc lập ở cấp quy trình; nhóm nhận điểm này. Ghi chép đầy đủ các lần thử nằm trong kho mã (`docs/tom_tat_trao_doi.md`, `docs/do_dac/`).

**1.3 (★) Seed 2 được chốt để đưa lên Pi nhưng lại kém nhất trên test (P 0,335). Vì sao?**

- Seed được chốt theo luật viết trước: seed có mAP50-95 trên val cao nhất, chốt trước khi chụp test. Seed 2 cao nhất trên val (0,638) nên được chọn.
- Trên test, seed 2 tìm gần hết người (recall 0,909 ở góc cửa sổ, 0,946 ở góc khác) nhưng vẽ nhiều khung ở chỗ không có người (precision 0,380 và 0,298).
- Seed 0 ngược lại: ở góc khác bỏ sót hơn một nửa số người (recall 0,414).
- Ba lần chỉ khác seed mà kết quả khác xa nhau, nên với dữ liệu ít, mô hình tinh chỉnh còn phụ thuộc nhiều vào khởi tạo ngẫu nhiên. Đó cũng là lý do luật xét trung bình 3 seed chứ không xét seed tốt nhất.
- Nhóm chưa tìm được nguyên nhân chắc chắn vì sao seed 2 vẽ nhiều khung thừa ở cảnh mới.

**1.4 (★) Nhãn tập test vẽ nháp bằng mô hình gốc thì so sánh có công bằng không?**

Không hoàn toàn công bằng, và quyển ghi rõ là hạn chế.
- Người sửa dễ giữ khung có sẵn và sót đúng những người mà gốc cũng sót. Nhãn vì vậy nghiêng về gốc: gốc ít bị tính bỏ sót, còn mô hình tinh chỉnh tìm thêm người mà nhãn sót lại bị tính là báo nhầm.
- Lệch này bất lợi cho mô hình tinh chỉnh. Nhưng chênh mAP50 là 0,156, lớn hơn nhiều so với mức lệch mà việc vẽ nháp có thể gây ra, nên kết luận "chưa vượt gốc" vẫn đứng.
- Khi sửa nhãn, nhóm đã thêm người bị sót (người ló mép, cúi sau ghế, ngồi sau sofa chỉ ló đầu) và vẽ khít lại khung lệch.
- Hướng phát triển: gán tay hoàn toàn tập test.

**1.5 Tập test còn hạn chế gì khác?**

Nhận thẳng, quyển đã ghi:
- Chỉ hai phiên, 440 ảnh, 425 người; mỗi phiên gần như một người mặc một bộ, nên ít người khác nhau.
- Chỉ phiên s12 có 15 ảnh không người; s13 không có ảnh nền, nên đo báo nhầm khi khung trống còn yếu.
- Cảnh của s13 (góc khác trong phòng có sofa) gần với góc camera của một số phiên train; điều này nếu có thì nghiêng về mô hình tinh chỉnh, nhưng mô hình tinh chỉnh vẫn thua.

**1.6 Val đạt cổng rõ mà test thua rõ. Có phải mô hình quá khớp?**

- Có dấu hiệu quá khớp nhẹ: box loss trên val trung bình ở 10 epoch cuối cao hơn giai đoạn epoch 31–60 khoảng 4–6% (Hình 3.6).
- mAP50-95 trên val cao nhất ở epoch 31, 62 và 46 với seed 0, 1, 2; tới epoch cuối chỉ còn 0,613, 0,615, 0,602, xấp xỉ gốc (Hình 3.7). Ultralytics giữ trọng số của epoch tốt nhất trên val, nên một phần mức hơn trên val đến từ chính việc chọn epoch trên val.
- Loss train giảm thêm một bậc từ epoch 91 vì 10 epoch cuối tắt phép ghép 4 ảnh (mosaic), không phải vì mô hình tốt lên.

**1.7 Chia tập theo phiên là gì, vì sao không chia ngẫu nhiên theo ảnh?**

Ảnh trong một phiên chụp liền nhau, gần giống nhau. Chia ngẫu nhiên thì ảnh gần trùng nằm ở cả train và test, mô hình gần như đã thấy đáp án, điểm test cao giả. Vì vậy cả một phiên chỉ thuộc một tập (Bảng 2.7, 3.4).

**1.8 Vì sao trộn COCO? COCO có vào tập test không?**

- COCO là dữ liệu mô hình gốc đã học. Trộn lại khi học dữ liệu mới giúp mô hình không quên cách tách từng người trong ảnh nhiều người.
- Bộ lọc: ảnh trong nhà có 2–6 người, bỏ ảnh đám đông, chỉ giữ nhãn người; 2.000 ảnh, khoảng một nửa tập train.
- COCO chỉ vào train, không bao giờ vào val hay test.

**1.9 Vì sao khóa 10 lớp đầu (freeze=10)?**

Dữ liệu tự chụp ít. Khóa 10 lớp đầu giữ nguyên phần xương sống trích đặc trưng đã học trên COCO, chỉ học lại phần cổ và đầu, nên ít bị học thuộc dữ liệu nhỏ. Đây là cách thứ hai, cùng với trộn COCO, để mô hình không quên kiến thức cũ. Hướng phát triển: thử không khóa, giữ đầu phân loại 80 lớp thay vì đổi sang 1 lớp (đổi sang 1 lớp làm khởi tạo lại lớp cuối), thử nhiều seed hơn.

**1.10 P, R trong bảng lấy ở ngưỡng nào? Trên Pi dùng ngưỡng nào?**

P, R trong bảng của Ultralytics lấy ở ngưỡng cho F1 cao nhất; mAP không phụ thuộc ngưỡng. Trên Pi dùng conf = 0,25, giá trị mặc định của Ultralytics, giữ nguyên cho mọi thử nghiệm (Bảng 2.5).

**1.11 Vì sao YOLO11n, không phải YOLOv8n, YOLO26n hay mô hình lớn hơn?**

- Pi 4 chạy YOLO bằng CPU, không có bộ tăng tốc. Bản s có khối lượng tính gấp hơn 3 lần bản n (Bảng 1.5), nên chỉ bản n đạt tốc độ cần.
- YOLO11n chính xác hơn YOLOv8n với ít tham số hơn theo số liệu Ultralytics công bố (Hình 1.9).
- YOLO26n mới hơn, nhưng nhóm đã đo YOLO11n trên Pi; đổi thì phải xuất và đo lại. Ghi vào hướng phát triển.

**1.12 Vì sao NCNN, vì sao ảnh 320 px?**

- NCNN viết cho CPU ARM của thiết bị di động, Ultralytics xuất trực tiếp được; hướng dẫn của Ultralytics cho Raspberry Pi khuyến nghị NCNN.
- Ảnh 320 px cần khoảng 1/4 khối lượng tính của ảnh 640. Đổi lại, người ở xa chiếm ít điểm ảnh hơn, khó phát hiện hơn.
- Nhóm chưa tự so với ONNX, TFLite hay ảnh 416, 640 trên Pi: nhận là hạn chế. Nhóm chỉ cần đạt ≥ 4 ảnh/giây, NCNN 320 px đạt 7,47.

## 2. Phát hiện và luật cảnh báo (Trung Anh)

**2.1 (★) Vì sao chia 4 khu dọc mà không vẽ vùng đa giác trên sàn?**

- Camera đặt ngang ở khoảng 1,6 m. Ước tính theo góc nhìn, camera chỉ thấy sàn từ khoảng 5 m trở ra; con số này là ước tính, nhóm chưa đo.
- Người ở gần bị cắt mất chân, cạnh dưới của khung chỉ là mép ảnh, nên cách dùng điểm chân trong đa giác cho kết quả sai.
- Tâm ngang của khung vẫn đúng khi người bị cắt chân hay bị bàn che, miễn YOLO còn thấy người.

Nhận giới hạn:
- Mỗi dải là một **hướng nhìn**, không phải một ô trên sàn: người ở xa và người ở gần có thể cùng tâm ngang.
- Người đứng sát ranh giới có thể bị xếp sang khu bên cạnh.
- Nếu lắp được camera nhìn chéo xuống sàn thì chuyển sang đa giác mà không phải đổi phần khác.

Xem Hình 2.4.

**2.2 (★) T = 2 s, K_min = 5, p = 0,5 lấy ở đâu ra? Có tối ưu không?**

Chưa tối ưu, chọn theo kinh nghiệm và quyển ghi rõ.
- Pi chạy khoảng 7,5 ảnh/giây, nên cửa sổ 2 s chứa khoảng 15 ảnh; K_min = 5 nghĩa là người phải xuất hiện khoảng 0,7 s.
- n_min = 8 trong 2 s ứng với tốc độ tối thiểu 4 ảnh/giây, chính là mức trong yêu cầu về hiệu năng.
- Vì sao chưa chọn trên val: ảnh val chụp từng ảnh bằng phím, còn Pi chạy khoảng 7,5 ảnh/giây, nên mô phỏng cửa sổ trên ảnh val không giống lúc chạy thật.
- Bộ tham số này cho 0 báo giả trong 6,4 giờ và độ trễ trung bình 1,31 s. Hướng phát triển: ghi chuỗi ảnh ở đúng tốc độ của Pi tại nơi lắp đặt rồi chọn tham số trên đó.

Xem Bảng 2.5.

**2.3 Đánh đổi giữa báo giả và độ trễ là gì?**

Cửa sổ càng dài, ngưỡng càng cao thì càng ít báo giả nhưng càng chậm. Độ trễ do luật cửa sổ khoảng p × T ≈ 1 s, chiếm phần lớn độ trễ đo được; YOLO chỉ khoảng 0,1 s mỗi ảnh.

**2.4 Nếu Pi chạy chậm hoặc camera bị che thì sao? Có coi là vắng người không?**

Không bao giờ. Đây là nguyên tắc xuyên suốt:
- Cửa sổ có dưới 8 ảnh cho kết luận "không rõ"; kéo dài thì thành lỗi quan sát.
- Điều kiện báo động được xét trước điều kiện "quá ít ảnh", nên dù Pi chậm, đủ bằng chứng có người thì vẫn báo.
- Chỉ tin kết luận vắng khi camera đã nhìn tốt liên tục ít nhất T giây; vì vậy che camera không làm một cảnh báo xâm nhập đang mở bị kết thúc (kịch bản K1).

**2.5 Phát hiện camera bị che bằng cách nào? Ngưỡng 25 lấy ở đâu?**

- Độ chi tiết ảnh: độ lệch chuẩn của ảnh xám thu nhỏ 64×48. Dưới 25 thì coi là bị che; lỗi kéo dài 5 s thì chuyển sang mất quan sát.
- Ngưỡng 25 lấy từ số đo trên laptop: tay che 3–14, người đứng sát 19–51, tắt bớt đèn từ 47, phòng bình thường khoảng 74 (Bảng 2.9).
- Mức 5 s chọn vì mỗi lần mở camera mất khoảng 3,5 s không có ảnh dùng được.
- Hạn chế: không phát hiện vật che mỏng hay che một phần; người đứng sát camera có thể bị coi là camera bị che; chưa phát hiện camera bị mờ hay bị xoay.

**2.6 Người đã ở trong khu cấm lúc hệ thống khởi động, hoặc vào khu lúc camera bị che thì sao?**

Vẫn báo, và bản tin sự kiện mang cờ "xâm nhập sau mất quan sát" vì lúc mở sự kiện camera chưa ở trạng thái tốt (kịch bản K2: còi kêu khoảng 2 s sau khi bỏ che). Với người đã ở trong khu lúc khởi động, cờ này chưa chính xác về nghĩa; nhận là hạn chế nhỏ.

**2.7 Người đi lướt qua mép khu cấm có báo không?**

Không. Chỉ lên trạng thái nghi ngờ vài giây rồi về bình thường. Chạy liên tục 6,4 giờ ghi 3 lần nghi ngờ bị cửa sổ chặn lại (Bảng 3.8).

**2.8 Sau khi bật Pi bao lâu thì hệ thống canh gác?**

Khoảng 65–90 giây, phần lớn để nạp thư viện từ thẻ nhớ (Bảng 3.10). Quyển ghi đây là điều người dùng cần biết, ở phần đạo đức nghề nghiệp và hạn chế.

## 3. Trạng thái, MQTT, trạm cảnh báo (Thăng; Trung Anh bổ sung phần trạng thái trên Pi)

**3.1 (★) Vì sao chọn MQTT, không dùng HTTP?**

- MQTT nhẹ và có sẵn trong giao thức các cơ chế nhóm cần: QoS; retain, để trạm cảnh báo kết nối lại là có trạng thái ngay; LWT, để biết thiết bị offline.
- Mô hình publish/subscribe không cần ESP32 hỏi liên tục.
- Có thư viện cho cả Python (paho-mqtt) và ESP32 (PubSubClient).

Xem Bảng 1.4, 2.4.

**3.2 (★) Vì sao broker đặt trên Pi mà không dùng broker công cộng hay cloud?**

Không cần Internet và không đưa dữ liệu ra ngoài. Rút dây WAN của router thì hệ thống vẫn báo động và xác nhận được, trạm cảnh báo không lần nào báo mất tín hiệu từ Pi (Hình 3.12). Hệ thống chỉ ngừng cảnh báo khi router mất điện.

**3.3 Pi giữ trạng thái, ESP32 chỉ làm theo: lợi gì?**

- Chỉ một nơi quyết định, nên không có hai phiên bản trạng thái lệch nhau sau khi mất kết nối.
- Pi gửi sẵn đèn và còi trong bản tin trạng thái, ESP32 chỉ hiển thị. Đổi cách báo thì chỉ sửa Pi.
- ESP32 khởi động lại không mất gì, vì bản tin trạng thái có retain.

**3.4 (★) ACK đi thế nào? Mất bản tin ACK thì sao?**

- Bấm nút thì ESP32 chép danh sách mã đang chờ (trường pending) vào bản tin ACK gửi lên `safecam/alarm01/ack`, gửi lặp mỗi giây cho tới khi thấy mã đó trong trường acked của bản tin trạng thái.
- PubSubClient chỉ gửi được QoS 0, nên nhóm dùng gửi lặp để bù việc mất bản tin.
- Một lần bấm xác nhận mọi cảnh báo đang hiển thị lúc bấm; cảnh báo phát sinh sau đó vẫn báo tiếp.
- Pi ghi mọi mã ESP32 gửi về vào acked, kể cả mã cũ, nếu không ESP32 sẽ gửi lặp mãi; acked giữ tối đa 5 mã để bản tin không vượt bộ đệm 512 byte.

**3.5 ESP32 biết Pi chết bằng cách nào? Vì sao không dựa vào bản tin trạng thái?**

- Pi gửi heartbeat mỗi 2 s. ESP32 không nhận heartbeat trong 6 s (3 nhịp) thì báo mất tín hiệu Pi: đèn đỏ và vàng nháy xen kẽ, bíp ngắn, màn hình hiện MAT PI.
- Không dựa vào bản tin trạng thái vì nó có retain: broker vẫn giữ bản cũ khi Pi đã chết.
- Heartbeat do chính vòng lặp xử lý ảnh gửi, nên vòng lặp treo thì heartbeat cũng ngừng.

**3.6 (★) Mất WiFi giữa chừng thì sao? (kịch bản K3)**

- ESP32 giữ nguyên báo động; bấm nút chỉ tắt còi tại chỗ và ESP32 nhớ mã đã bấm.
- Có mạng lại thì ESP32 gửi ACK, Pi xác nhận.
- Lần thử: từ lúc cắm điện router tới khi đèn đỏ sáng (đã xác nhận) là 45 s, gồm cả thời gian router khởi động và ESP32 kết nối lại WiFi, broker.

**3.7 Bảo mật thế nào? MQTT không mã hóa thì sao?**

- Broker tắt kết nối ẩn danh, mỗi thiết bị một tài khoản, phân quyền theo topic: tài khoản ESP32 không ghi được lên topic trạng thái của Pi, tài khoản Pi không ghi được ACK giả (broker trả mã 135, Not authorized) (Bảng 2.11).
- Mật khẩu nằm trong file riêng trên từng thiết bị, không lên Git.
- Nhận hạn chế: chưa có TLS, bản tin đi dạng rõ trong mạng nội bộ; luồng hình không có mật khẩu. Trước khi dùng thật cần WiFi riêng có mật khẩu mạnh, đổi các mật khẩu đã dùng khi thử nghiệm, bật TLS cổng 8883, đặt mật khẩu cho luồng hình.

**3.8 Khởi động lại Pi đang báo động thì có mất sự kiện không? (kịch bản K4)**

- Không mất. Mỗi lần trạng thái đổi, Pi ghi file trạng thái theo kiểu nguyên tử: ghi file tạm, đẩy xuống thẻ nhớ, rồi đổi tên thay file cũ.
- Khởi động lại thì khôi phục sự kiện đang cảnh báo hoặc đã xác nhận, cả trạng thái xâm nhập và trạng thái quan sát; bộ đếm mã sự kiện giữ nguyên nên không trùng mã. Đã thử cả dừng chương trình và khởi động lại Pi.
- Không khôi phục trạng thái nghi ngờ, vì chưa phải là sự kiện.

**3.9 Mất điện đúng lúc đang ghi file thì file có hỏng không? (kịch bản K7)**

Bước đổi tên diễn ra trong một bước, nên file lúc nào cũng là bản cũ nguyên vẹn hoặc bản mới hoàn chỉnh. Đã thử một lần trên phần cứng và kiểm thử tự động ở nhiều thời điểm.

**3.10 Vì sao còn cần watchdog của systemd khi đã có heartbeat?**

- Heartbeat để trạm cảnh báo **báo** cho người trực biết. Watchdog để Pi **tự chạy lại** chương trình.
- Số đo (Bảng 3.10): bị dừng đột ngột thì chạy lại sau 14,2 s; bị treo thì watchdog hết hạn sau 14,7 s, chạy lại sau 28,9 s; dừng khi đang báo động thì cảnh báo được khôi phục.

**3.11 Phần cứng trạm cảnh báo: còi điều khiển thế nào, vì sao cần transistor?**

- Chân GPIO của ESP32 ra 3,3 V và chỉ cấp được dòng nhỏ. Còi chủ động 5 V lấy dòng từ đường 5 V qua transistor NPN S8050; GPIO23 chỉ cấp dòng gốc khoảng 2,6 mA qua điện trở 1 kΩ, gấp hơn 10 lần mức cần để transistor dẫn bão hòa (đo được điện áp cực góp – cực phát 0,02–0,05 V).
- Điện trở 10 kΩ kéo cực gốc xuống để còi không kêu lúc ESP32 khởi động; diode 1N4148W dập xung ngược khi transistor tắt.
- Nguồn: 5 V qua jack DC, AMS1117-3.3 hạ xuống 3,3 V; dòng tổng 75 mA khi bình thường, 100 mA khi cảnh báo; công suất tiêu tán trên IC ổn áp khoảng 0,17 W.

Xem Hình 2.8–2.12, Bảng 2.14, 2.15.

**3.12 Bốn nút dùng thế nào? Màn hình OLED để làm gì?**

- SW1 và SW4 là nút xác nhận, nằm ở hai đầu hàng nút nên người trực bấm tay nào cũng tới. Giữ SW4 từ 0,6 s trở lên thì chuyển trang màn hình. SW2, SW3 để dự phòng cho chức năng riêng sau này.
- Màn hình OLED 1,3 inch (SH1106, I2C) chỉ hiển thị, không ra quyết định: mã sự kiện, khu có người, tình trạng WiFi, broker, heartbeat; trang 2 hiện chi tiết kết nối để tìm lỗi ngay trên bo (Bảng 2.17).

**3.13 Dây đỏ trên bo mạch là gì?** (nếu hội đồng xem ảnh bo)

Đường mạch tới nút SW2 bị đứt sau khi chế tạo, nhóm nối lại bằng dây. Nhóm tìm ra lỗi bằng cách đọc mức các chân nút và đo thông mạch.

## 4. Đánh giá và số liệu (cả hai)

**4.1 (★) Độ trễ trung bình 1,31 s, sao vẫn ghi "chưa kết luận"?**

- Chỉ tiêu là 95% số lần dưới 2 s. Muốn khẳng định điều đó với độ tin cậy 95% cần ít nhất 59 lượt liên tiếp đều dưới 2 s (0,95^59 ≈ 0,05). Nhóm mới có 8 lượt và có 1 lượt 2,30 s.
- Nhóm đo tới lúc đèn đỏ sáng chứ không phải lúc còi kêu. Đèn nháy theo nhịp 0,5 s nên số đo là cận trên của độ trễ tới lúc còi kêu.
- Cách đo: video 30 khung hình/giây (sai số khoảng ±0,07 s); mốc đầu là lúc giữa thân người qua băng dính ở ranh giới khu 1 và 2, mốc sau là lúc đèn đỏ sáng (Bảng 3.7).

**4.2 Lượt 2,30 s vì sao chậm?**

Nhóm chưa phân tích riêng từng lượt. Có thể người đi chậm qua vạch, hoặc đèn nháy lệch nhịp. Độ trễ chủ yếu do luật cửa sổ nên dao động theo cách đi. Nói thật là chưa biết chắc.

**4.3 (★) 0 báo động giả trong 6,4 giờ, có nói được hệ thống không báo giả không?**

- Không. Theo quy tắc "ba chia n", 0 lần trong 6,4 giờ chỉ nói được tỷ lệ thật không quá khoảng 0,47 lần/giờ ở độ tin cậy 95%.
- Yêu cầu chưa đặt ngưỡng chấp nhận cho báo giả, nên đây là số đo mô tả.
- Lần chạy diễn ra một buổi tối, chỉ có 2 sự kiện xâm nhập thật, nên khả năng bỏ sót chưa đánh giá được. Lần chạy này làm trước khi cài dịch vụ.

**4.4 Các phép đo làm với mô hình nào?**

Tất cả với mô hình gốc YOLO11n NCNN 320 px, cũng là cấu hình chính thức của hệ thống. Vì vậy số đo trong chương 3 đúng cho hệ thống đang chạy, không phải đo lại.

**4.5 Mỗi kịch bản sự cố chỉ thử một lần, có đủ tin cậy không?**

- Chưa có thống kê. Nhóm chọn thử một lần vì thử lặp lại nhiều lần (khởi động lại, rút điện) dễ làm hỏng Pi và thẻ nhớ.
- Bù lại, các nhánh phụ khó tạo trên phần cứng được kiểm bằng giả lập và kiểm thử tự động (86 ca pytest chạy trên laptop không cần phần cứng).
- Quyển chỉ ghi lần thử có nhật ký làm bằng chứng (Bảng 3.9).

**4.6 Vì sao FPS ở các chỗ khác nhau (7,47 và khoảng 8)?**

- 7,47: chỉ chạy YOLO, đo 45 phút, 2.522 mẫu (Bảng 3.3).
- Khoảng 8,2–8,3: chạy đủ chương trình, dùng để so khi bật và tắt luồng hình; bật luồng hình và mở xem chỉ làm tốc độ giảm khoảng 0,7%.
- Hai phép đo làm ở hai thời điểm khác nhau nên không so trực tiếp. Cả hai đều trên mức tối thiểu 4 ảnh/giây.

**4.7 Pi có bị nóng, hạ xung không?**

Có tản nhiệt và quạt. Nhiệt độ trung bình 48,7 °C, cao nhất 51,1 °C, xung giữ 1.800 MHz trong 45 phút đo; lần chậm duy nhất (2,88 ảnh trong một giây) vẫn đủ 8 ảnh trong cửa sổ 2 s. Chạy liên tục 6,4 giờ cũng không hạ xung, cao nhất 48,7 °C.

**4.8 Hệ thống so với camera AI thương mại thì hơn kém gì?**

- Hơn: không cần Internet, ảnh không rời khỏi thiết bị, có trạm báo động riêng với xác nhận, có cảnh báo khi camera bị che hoặc mất hình, chi phí thấp, mọi số liệu đều đo được.
- Kém: một camera, khu theo hướng nhìn, không chạy trong tối, chưa lưu ảnh bằng chứng, chưa có ứng dụng điện thoại, đánh giá ít lần.

## 5. Đạo đức, pháp lý, phân công

**5.1 Chụp ảnh người để huấn luyện có hợp pháp không?**

- Người trong ảnh là thành viên nhóm và người quen, đã được giải thích mục đích và đồng ý, theo Luật Bảo vệ dữ liệu cá nhân 91/2025/QH15 và Nghị định 356/2025/NĐ-CP.
- Ảnh và nhãn chỉ lưu trên máy của nhóm và tài khoản CVAT riêng, không lên kho mã hay dịch vụ công khai; dữ liệu trên máy thuê để huấn luyện đã xóa ngay sau khi huấn luyện xong; sau khi đồ án được chấm, nhóm xóa ảnh gốc và nhãn.
- Quyển và slide không có ảnh người trong phần kết quả.

**5.2 Hệ thống có bị dùng để theo dõi người khác không?**

- Hệ thống chỉ phát hiện "có người" trong khu, không nhận diện khuôn mặt, không lưu ảnh hay video; bản tin chỉ gồm loại sự kiện, mã và khu.
- Khi triển khai thật, nhóm khuyến nghị đặt biển thông báo có camera và không hướng camera vào nơi riêng tư.

**5.3 Giấy phép YOLO (AGPL-3.0) và COCO có ảnh hưởng gì?**

- Ultralytics dùng AGPL-3.0: nếu phân phối hệ thống hoặc cho người khác dùng qua mạng thì phải công bố mã nguồn theo cùng giấy phép, hoặc mua giấy phép thương mại.
- Ảnh COCO chỉ dùng để huấn luyện theo điều khoản sử dụng của bộ dữ liệu, không phân phối lại.

**5.4 (★) Ai làm phần nào? Phần nào có sẵn, phần nào tự làm?**

| Phần | Người làm |
| --- | --- |
| Camera, YOLO NCNN, 4 khu, cửa sổ T giây, luồng hình | Trung Anh |
| Hai trạng thái, lưu trạng thái, giám sát camera | Trung Anh |
| Thu dữ liệu, huấn luyện, đo hiệu năng, độ trễ, chạy liên tục | Trung Anh |
| Broker Mosquitto, tài khoản, phân quyền | Thăng |
| Bo mạch, firmware ESP32, màn hình OLED, dịch vụ systemd, watchdog | Thăng |
| Thử 7 kịch bản sự cố, độ ổn định | Thăng |

- Có sẵn: mô hình YOLO11n gốc, thư viện Ultralytics, NCNN, OpenCV, Mosquitto, paho-mqtt, PubSubClient, ArduinoJson, Adafruit SH110X; nhóm dùng nguyên bản, không sửa.
- Nhóm tự làm: toàn bộ chương trình trên Pi (camera, khu, cửa sổ, hai máy trạng thái, lưu trạng thái, MQTT, luồng hình, dịch vụ); firmware ESP32 và bo mạch; dữ liệu, nhãn, huấn luyện; mọi phép đo.

**5.5 Có dùng AI (ChatGPT, Claude) khi làm đồ án không?**

Nhóm trả lời trung thực theo cách đã làm và theo quy định của khoa.

## 6. Câu hỏi kiến thức nền có thể bị hỏi

- **mAP50 và mAP50-95 khác nhau thế nào?** mAP50 tính một phát hiện là đúng khi IoU với nhãn ≥ 0,5. mAP50-95 lấy trung bình mAP ở các ngưỡng IoU từ 0,5 tới 0,95, bước 0,05, nên nhạy với độ khít của khung.
- **Precision, recall?** Precision là tỷ lệ khung đúng trong các khung mô hình vẽ. Recall là tỷ lệ người thật được phát hiện. Với báo động, recall quan trọng hơn vì bỏ sót nguy hiểm hơn; nhận nhầm thoáng qua đã có luật cửa sổ chặn bớt.
- **IoU?** Diện tích giao chia diện tích hợp của khung dự đoán và khung nhãn (Hình 1.5).
- **NMS?** Bỏ các khung trùng nhau quanh cùng một người, chỉ giữ khung có độ tin cậy cao nhất (Hình 1.8).
- **YOLO "một giai đoạn" nghĩa là gì?** Một lần chạy mạng cho ra cả vị trí khung và lớp, không có bước đề xuất vùng riêng như Faster R-CNN, nên nhanh hơn (Hình 1.6).
- **Học chuyển giao, tinh chỉnh?** Lấy trọng số đã học trên dữ liệu lớn (COCO) rồi học tiếp trên dữ liệu nhỏ của mình. Học từ đầu cần nhiều dữ liệu hơn rất nhiều.
- **Epoch, batch, seed?** Epoch là một lượt đi qua toàn bộ tập train; batch là số ảnh mỗi lần cập nhật trọng số (16); seed là số khởi tạo cho các phép ngẫu nhiên, đổi seed thì thứ tự ảnh, tăng cường dữ liệu và khởi tạo đều khác.
- **QoS 0, 1, 2?** QoS 0 gửi tối đa một lần; QoS 1 ít nhất một lần, có thể trùng; QoS 2 đúng một lần, chậm nhất. Nhóm dùng QoS 1 cho bản tin trạng thái và sự kiện; QoS 0 cho heartbeat và ACK (ACK gửi lặp để bù).
- **Retain, LWT?** Retain: broker giữ bản tin cuối của topic, gửi ngay cho thiết bị mới đăng ký. LWT (Last Will and Testament): broker tự gửi bản tin "offline" khi thiết bị mất kết nối không báo trước.
- **Vì sao cần luồng đọc camera riêng?** Camera ra 30 ảnh/giây nhưng YOLO chỉ xử lý khoảng 7,5. Đọc tuần tự thì ảnh cũ dồn lại, độ trễ tăng dần. Luồng riêng chỉ giữ ảnh mới nhất, đánh số thứ tự để không xử lý một ảnh hai lần (Hình 2.3).

## 7. Chỗ nên sửa trong file Word trước khi in (hội đồng có thể bắt lỗi)

Soát từ bản Word ngày 20/12:

- **Bản cam đoan:** dòng ngày ghi "ngày 16 tháng 11 năm 2026"; có lẽ phải là tháng 12.
- **Mục 2.7.1, đoạn diode D1:** câu "dòng thuận tối đa khoảng 150 mA theo)" bị thiếu chữ sau "theo" (bản trước là "theo datasheet").
- Sửa xong bấm Ctrl+A rồi F9 để cập nhật mục lục, danh mục hình, bảng và số trang.
