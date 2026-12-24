# Câu hỏi phản biện hội đồng có thể hỏi

Cập nhật ngày 24/12/2026 theo quyển bản nộp (`word/do_an_tot_nghiep_nhom_17_(2).docx`) và slide mới nhất (`slide/slide_bao_ve_v2.pptx`). Mỗi câu có gợi ý trả lời, bảng hoặc hình trong quyển để mở ra khi cần, và người nên trả lời. Gợi ý chỉ là ý chính, nhóm nói bằng lời của mình; số liệu phải nói đúng như quyển.

Nguyên tắc khi trả lời:

- Câu nào hỏi trúng điểm yếu thì **nhận thẳng**, nói vì sao, rồi nói hướng khắc phục. Không nói vòng, không chống chế. Quyển đã tự ghi các hạn chế ở phần Hạn chế và hướng phát triển, đó là lợi thế.
- Nói số kèm điều kiện đo ("7,47 ảnh/giây, đo 45 phút, chỉ chạy YOLO"), không nói số trơ trọi.
- Gọi yêu cầu bằng tên như trong quyển ("yêu cầu tinh chỉnh mô hình", "yêu cầu cảnh báo nhanh và ít báo nhầm"), không dùng mã PCN.
- Mỗi người phải trả lời được phần của người kia ở mức giao diện: dữ liệu đi qua, topic, bản tin, ACK, heartbeat.

Các câu đánh dấu **(★)** là câu nhóm dễ bị hỏi nhất: tập trước.

Số thứ tự các câu của bản 20/12 giữ nguyên, câu mới thêm vào cuối mỗi phần: 1.13–1.20, 2.9–2.16, 3.14–3.23, 4.9–4.15, 5.6 và cả phần 7. Câu 1.2, 1.4, 1.5, 2.2, 3.2, 4.2, 4.4, 4.7, 5.4, 5.5 đã sửa nội dung, nên đọc lại.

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

Quyển chỉ trình bày lần đánh giá cuối vì đó là lần có tập test chụp sau khi đã khóa mô hình. Nếu hội đồng hỏi sâu: lần cuối được thiết kế sau khi đã thấy kết quả các lần trước (chọn phiên train, val gồm các phiên từng dùng để đánh giá), nên thiết kế của lần cuối vẫn chịu ảnh hưởng từ các lần trước; nhóm nhận điểm này. Không nói "nhóm chỉ huấn luyện một lần". Ghi chép đầy đủ các lần thử nằm trong kho mã (`docs/tom_tat_trao_doi.md`, `docs/do_dac/`).

**1.3 (★) Seed 2 được chốt để đưa lên Pi nhưng lại kém nhất trên test (P 0,335). Vì sao?**

- Seed được chốt theo luật viết trước: seed có mAP50-95 trên val cao nhất, chốt trước khi chụp test. Seed 2 cao nhất trên val (0,638) nên được chọn.
- Trên test, seed 2 tìm gần hết người (recall 0,909 ở góc cửa sổ, 0,946 ở góc khác) nhưng vẽ nhiều khung ở chỗ không có người (precision 0,380 và 0,298).
- Seed 0 ngược lại: ở góc khác bỏ sót hơn một nửa số người (recall 0,414).
- Ba lần chỉ khác seed mà kết quả khác xa nhau, nên với dữ liệu ít, mô hình tinh chỉnh còn phụ thuộc nhiều vào khởi tạo ngẫu nhiên. Đó cũng là lý do luật xét trung bình 3 seed chứ không xét seed tốt nhất.
- Nhóm chưa tìm được nguyên nhân chắc chắn vì sao seed 2 vẽ nhiều khung thừa ở cảnh mới.

**1.4 (★) Nhãn tập test vẽ nháp bằng mô hình gốc thì so sánh có công bằng không?**

Không hoàn toàn công bằng, và quyển ghi rõ là hạn chế.
- Người sửa dễ giữ khung có sẵn và sót đúng những người mà gốc cũng sót. Nhãn vì vậy nghiêng về gốc: gốc ít bị tính bỏ sót, còn mô hình tinh chỉnh tìm thêm người mà nhãn sót lại bị tính là báo nhầm.
- Lệch này bất lợi cho mô hình tinh chỉnh. Nhóm chưa đo được mức lệch này là bao nhiêu. Riêng precision của seed 2 chỉ 0,335 và seed 0 bỏ sót hơn nửa số người ở góc khác là các lỗi lớn, khó giải thích chỉ bằng nhãn. Kết luận nhóm đưa ra chỉ là "chưa chứng minh được tốt hơn gốc", nên giữ mô hình gốc.
- Khi sửa nhãn, nhóm đã thêm người bị sót (người ló mép, cúi sau ghế, ngồi sau sofa chỉ ló đầu) và vẽ khít lại khung lệch.
- Hướng phát triển: gán tay hoàn toàn tập test.

**1.5 Tập test còn hạn chế gì khác?**

Nhận thẳng. Quyển ghi tập test chỉ có hai phiên, 440 ảnh, 425 người, nhãn vẽ nháp rồi sửa tay. Các điểm sau quyển không ghi chi tiết, hỏi tới thì nói:
- Mỗi phiên gần như một người mặc một bộ, nên ít người khác nhau.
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

Dữ liệu tự chụp ít. Khóa 10 lớp đầu giữ nguyên phần xương sống trích đặc trưng đã học trên COCO, chỉ học lại phần cổ và đầu, nên ít bị học thuộc dữ liệu nhỏ. Đây là cách thứ hai, cùng với trộn COCO, để mô hình không quên kiến thức cũ. Có thể thử thêm (quyển chưa ghi): không khóa, giữ đầu phân loại 80 lớp thay vì đổi sang 1 lớp (đổi sang 1 lớp làm khởi tạo lại lớp cuối), thử nhiều seed hơn.

**1.10 P, R trong bảng lấy ở ngưỡng nào? Trên Pi dùng ngưỡng nào?**

P, R trong bảng của Ultralytics lấy ở ngưỡng cho F1 cao nhất; mAP không phụ thuộc ngưỡng. Trên Pi dùng conf = 0,25, giá trị mặc định của Ultralytics, giữ nguyên cho mọi thử nghiệm (Bảng 2.5).

**1.11 Vì sao YOLO11n, không phải YOLOv8n, YOLO26n hay mô hình lớn hơn?**

- Pi 4 chạy YOLO bằng CPU, không có bộ tăng tốc. Bản s có khối lượng tính gấp hơn 3 lần bản n (Bảng 1.5), nên chỉ bản n đạt tốc độ cần.
- YOLO11n chính xác hơn YOLOv8n với ít tham số hơn theo số liệu Ultralytics công bố (Hình 1.9).
- YOLO26n mới hơn, nhưng nhóm đã đo YOLO11n trên Pi; đổi thì phải xuất và đo lại. Có thể thử sau; quyển chưa ghi ở phần hướng phát triển.

**1.12 Vì sao NCNN, vì sao ảnh 320 px?**

- NCNN viết cho CPU ARM của thiết bị di động, Ultralytics xuất trực tiếp được; hướng dẫn của Ultralytics cho Raspberry Pi khuyến nghị NCNN.
- Ảnh 320 px cần khoảng 1/4 khối lượng tính của ảnh 640. Đổi lại, người ở xa chiếm ít điểm ảnh hơn, khó phát hiện hơn.
- Nhóm chưa tự so với ONNX, TFLite hay ảnh 416, 640 trên Pi: nhận là hạn chế. Nhóm chỉ cần đạt ≥ 4 ảnh/giây, NCNN 320 px đạt 7,47.

**1.13 (★) Recall của mô hình gốc chỉ khoảng 0,79, tức bỏ sót khoảng 1/5 số người. Sao dùng để báo động được?**

- 0,791 là recall **tính trên từng ảnh**, của tập test cố ý chọn cảnh khó (ló mép, ngồi sau sofa, cúi). Hệ thống không cần thấy người ở mọi ảnh: chỉ cần từ 50% số ảnh trong 2 s.
- Cả 8 lượt đo độ trễ đều báo động, không lượt nào bỏ sót.
- Nhận giới hạn: các ảnh liên tiếp giống nhau, nên người bị che suốt thời gian đó có thể bị sót ở mọi ảnh, cửa sổ không cứu được. Nhóm chưa đo tỷ lệ bỏ sót theo sự kiện; chạy 6,4 giờ chỉ có 2 sự kiện thật nên chưa đủ để đánh giá.

**1.14 Ultralytics công bố YOLO11n đạt mAP50-95 là 39,5, sao bảng của nhóm ghi 0,615?**

Hai số không so trực tiếp được. 39,5% là trung bình 80 lớp trên tập kiểm định COCO, ảnh 640 px (Bảng 1.5). 0,615 là riêng lớp người, trên ảnh nhóm chụp trong phòng, ảnh 320 px. Vì vậy nhóm chỉ so mô hình gốc với mô hình tinh chỉnh trên cùng một tập.

**1.15 Mô hình gốc trên test (recall 0,791) lại cao hơn trên val (0,768)?**

Val gồm ba phiên khó nhất: nhiều người, ở xa, che nhau. Test phần lớn mỗi ảnh một người. Hai tập khác độ khó nên không so chéo.

Cẩn thận khi nói: số **0,791 xuất hiện hai lần**, là recall của mô hình tinh chỉnh trên **val** và recall của mô hình gốc trên **test**. Luôn nói kèm tên tập.

**1.16 (★) Chỉ 3 seed, dao động lớn, có kết luận được là tinh chỉnh kém hơn gốc không?**

- Kết luận chắc nhất là **chưa chứng minh được tốt hơn**, chứ không phải "chắc chắn kém hơn". Recall chênh 0,090 trong khi độ lệch chuẩn giữa các seed là 0,137; 3 seed là quá ít để kiểm định thống kê.
- Luật viết trước chỉ hỏi có đủ hai điều kiện để thay mô hình gốc không; câu trả lời là không, nên giữ mô hình gốc.
- Dấu ± trong bảng là độ lệch chuẩn mẫu, chia cho n − 1.

**1.17 Slide ghi "do dữ liệu tự chụp còn ít". Nhóm có chứng minh được không?**

Chưa có thí nghiệm riêng, đây là giải thích hợp lý nhất. Căn cứ: chỉ 1.757 ảnh, vài người, chủ yếu một phòng, và kết quả đổi mạnh khi chỉ đổi seed. Muốn chứng minh thì huấn luyện với lượng dữ liệu tăng dần (ví dụ 25%, 50%, 100%) rồi xem kết quả test có tăng và bớt dao động không.

**1.18 Sau khoảng epoch 30 đã quá khớp, sao vẫn chạy đủ 100 epoch?**

Nhóm giữ cùng số epoch cho cả 3 seed để dễ so sánh. Chạy đủ không làm hỏng kết quả, vì trọng số đem đánh giá là của epoch tốt nhất trên val (31, 62, 46), không phải epoch cuối. Dừng sớm sẽ tiết kiệm thời gian; mỗi seed chỉ khoảng 9 phút nên nhóm không dùng.

**1.19 Nhóm dùng tăng cường dữ liệu gì?**

Bộ mặc định của Ultralytics: đổi độ sáng, màu, lật ngang, phóng to thu nhỏ, ghép 4 ảnh. Chỉ áp lên ảnh train trong lúc huấn luyện. Ghép ảnh và phóng thu tạo ra người nhỏ, người bị cắt mép, hợp với điều kiện khó. Không xoay, không lật dọc vì camera đặt ngang cố định.

**1.20 Ảnh được chụp thế nào? Người bấm phím có làm lệch dữ liệu không?**

- Công cụ chụp dùng đúng mô-đun camera của chương trình chính, nên ảnh có cùng cấu hình như lúc chạy thật. Người chụp bấm đều tay suốt trình tự, tối đa 220 ảnh mỗi phiên.
- Có thể lệch: người chụp vô tình bấm nhiều hơn ở cảnh dễ. Quyển đã ghi điểm này.
- Nếu hỏi kỹ: quyển mô tả chung là bấm phím, nhưng ba phiên train đầu (s01–s03) công cụ tự chụp 2 ảnh mỗi giây; val và test đều bấm phím.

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
- Pi chạy khoảng 7,5 ảnh/giây, nên cửa sổ 2 s chứa khoảng 15 ảnh; K_min = 5 nghĩa là người phải xuất hiện ít nhất khoảng 0,7 s. Lúc chạy bình thường, điều kiện p mới là điều kiện quyết định (câu 2.9).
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

**2.9 (★) Cửa sổ có 15 ảnh, từ 50% là 8 ảnh. Vậy K_min = 5 để làm gì?**

- Lúc chạy bình thường (khoảng 15 ảnh), điều kiện 50% chặt hơn: cần 8 ảnh, khoảng 1 s. Đây là lý do phần lớn độ trễ vào khoảng p × T = 1 s.
- K_min có tác dụng khi cửa sổ có **dưới 10 ảnh**: lúc mới khởi động, vừa bỏ che camera, hoặc Pi chạy chậm. Khi đó 50% chỉ còn vài ảnh; K_min bảo đảm luôn cần ít nhất 5 ảnh.

**2.10 Chỉ 7,47 ảnh/giây mà gọi là thời gian thực?**

Thời gian thực ở đây nghĩa là xử lý kịp để báo động đúng lúc, không phải xử lý đủ 30 ảnh/giây. Người đi bộ ở trong khung nhiều giây, 7,47 ảnh/giây cho khoảng 15 lần quan sát trong 2 s. Hệ thống luôn lấy ảnh mới nhất nên độ trễ không tăng dần.

**2.11 (★) Nhiều người vào cùng lúc thì sao? Người thứ hai vào sau khi đã bấm xác nhận thì sao?**

- Nhiều người cùng lúc: vẫn là một sự kiện, các khu có người được gộp vào danh sách khu. Người trực bấm một lần. Hệ thống không đếm số người.
- Đã xác nhận mà khu cấm **chưa vắng**: người thứ hai vào thì còi **không kêu lại**, chỉ bổ sung khu mới vào sự kiện đang mở; đèn vẫn đỏ sáng. Nhận đây là hạn chế. Người trực đã được báo và phải ra kiểm tra; khi khu vắng đủ 2 s rồi có người vào lại thì mở sự kiện mới, còi kêu (kịch bản K5).
- Hướng cải tiến: theo dõi từng người, hoặc kêu lại nếu sau một thời gian khu vẫn còn người.

**2.12 Con vật, ảnh người trên tường, tivi có người thì có báo nhầm không?**

- Con vật: mô hình chỉ giữ lớp người nên thường không báo, nhưng vẫn có thể nhận nhầm.
- Ảnh in hoặc màn hình có hình người: mô hình có thể nhận là người, và vì hình đứng yên nên cửa sổ không loại được. Khi lắp đặt cần tránh để vật như vậy trong khu cấm.
- Nhóm chưa thử riêng hai trường hợp này.

**2.13 Vì sao không theo dõi từng người (tracking)?**

Yêu cầu chỉ là biết khu cấm có người hay không, cửa sổ theo khu đã đủ và nhẹ cho Pi. Tracking cần khi muốn đếm người, biết hướng đi hoặc phân biệt người cũ với người mới (câu 2.11); có thể làm ở hướng phát triển.

**2.14 (★) Kẻ xâm nhập thường vào ban đêm, hệ thống không chạy khi thiếu sáng thì dùng làm gì?**

- Nhận thẳng: đề tài giới hạn trong điều kiện đủ sáng, camera phổ thông không có hồng ngoại. Hệ thống hợp với nơi bật đèn: kho, phòng máy, văn phòng.
- Muốn dùng ban đêm thì thay camera có hồng ngoại và phải đo lại mô hình trên ảnh hồng ngoại. Phần khu cấm, trạng thái, MQTT và trạm cảnh báo giữ nguyên.
- Phòng tắt hết đèn có thể làm độ chi tiết ảnh giảm dưới ngưỡng và bị báo mất quan sát; nhóm chưa thử trường hợp tối hẳn.

**2.15 Chuyển sang phòng khác hoặc đổi khu cấm thì làm thế nào?**

Mở luồng hình trên laptop để thấy vạch khu, sửa ba mốc chia và danh sách khu cấm trong file cấu hình, rồi khởi động lại chương trình. Cấu hình sai (mốc không tăng dần, không có khu cấm, khu không tồn tại) thì chương trình dừng ngay, không canh sai trong im lặng.

**2.16 Mở rộng nhiều camera được không?**

- Tên topic đã tách theo thiết bị (cam01, alarm01) nên thêm được mà không đổi topic cũ.
- Một Pi 4 đang dùng gần hết khả năng cho một camera, nên cách đơn giản là mỗi camera một Pi.
- Firmware trạm hiện chỉ đăng ký cam01, nên phải sửa để nhận nhiều camera và chọn cảnh báo ưu tiên. Nhóm chưa làm phần này.

## 3. Trạng thái, MQTT, trạm cảnh báo (Thăng; Trung Anh bổ sung phần trạng thái trên Pi)

**3.1 (★) Vì sao chọn MQTT, không dùng HTTP?**

- MQTT nhẹ và có sẵn trong giao thức các cơ chế nhóm cần: QoS; retain, để trạm cảnh báo kết nối lại là có trạng thái ngay; LWT, để biết thiết bị offline.
- Mô hình publish/subscribe không cần ESP32 hỏi liên tục.
- Có thư viện cho cả Python (paho-mqtt) và ESP32 (PubSubClient).

Xem Bảng 1.4, 2.4.

**3.2 (★) Vì sao broker đặt trên Pi mà không dùng broker công cộng hay cloud?**

Không cần Internet và không đưa dữ liệu ra ngoài. Rút dây WAN của router thì hệ thống vẫn báo động và xác nhận được, trạm cảnh báo không lần nào báo mất tín hiệu từ Pi (Hình 3.12). Router mất điện thì cảnh báo mới không tới được trạm, nhưng trạm tự báo mất tín hiệu từ Pi sau 6 s, nên người trực biết hệ thống đang không canh được.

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

- SW1 và SW4 là nút xác nhận, nằm ở hai đầu hàng nút nên người trực bấm tay nào cũng tới. Giữ SW4 từ 0,6 s trở lên thì chuyển trang màn hình. SW2, SW3 để dự phòng cho chức năng riêng sau này, bấm vào không có tác dụng. Riêng SW3 còn lỗi mạch chưa sửa; hỏi tới thì nói thật.
- Màn hình OLED 1,3 inch (SH1106, I2C) chỉ hiển thị, không ra quyết định: mã sự kiện, khu có người, tình trạng WiFi, broker, heartbeat; trang 2 hiện chi tiết kết nối để tìm lỗi ngay trên bo (Bảng 2.17).

**3.13 Dây đỏ trên bo mạch là gì?** (nếu hội đồng xem ảnh bo)

Đường mạch tới nút SW2 bị đứt sau khi chế tạo, nhóm nối lại bằng dây. Nhóm tìm ra lỗi bằng cách đọc mức các chân nút và đo thông mạch.

**3.14 (★) Trạm cảnh báo mất điện hoặc hỏng thì Pi có biết không?**

- Broker biết: khoảng 15 s sau khi trạm rớt, broker tự gửi bản tin offline (LWT) lên topic status của trạm.
- Nhưng chương trình trên Pi hiện **chưa đọc** topic này, nên chưa có cảnh báo riêng khi trạm hỏng; chỉ thấy khi theo dõi MQTT trên laptop. Nhận là hạn chế. Cách sửa: Pi đăng ký topic status của trạm và hiện lên luồng hình.
- Ở trạm, đèn xanh sáng là dấu hiệu đang hoạt động; trạm mất điện thì không đèn nào sáng.

**3.15 Có người vào khu cấm đúng lúc trạm mất WiFi thì sao?**

- Lúc đó còi không kêu theo kiểu xâm nhập được, nhưng trạm đã báo mất tín hiệu từ Pi: đỏ vàng xen kẽ, bíp ngắn.
- Pi vẫn phát hiện, mở sự kiện và ghi lại. Có mạng lại, trạm nhận ngay bản tin trạng thái có retain và báo động, dù người đã rời đi, vì cảnh báo chỉ tắt khi có người xác nhận.

**3.16 (★) Pi đã có GPIO, sao không nối thẳng đèn còi vào Pi mà cần ESP32?**

- Trạm đặt ở bàn người trực, camera và Pi đặt ở nơi cần canh; nối không dây thì không phải kéo dây.
- Trạm là thiết bị độc lập nên báo được khi chính Pi bị treo hoặc mất điện. Đèn còi nối thẳng vào Pi thì Pi chết là im lặng.

**3.17 Hình 3.12: lệnh gửi ACK giả vẫn báo thành công, vậy broker có chặn thật không?**

Có. Lệnh đó dùng MQTT 3.1.1, phiên bản này không có mã lỗi trong gói trả lời khi gửi, nên phía gửi tưởng là thành công. Broker không chuyển bản tin đi: công cụ theo dõi không nhận được gì. Khi thử bằng MQTT 5, broker trả rõ mã 135 (Not authorized).

**3.18 Nút bấm chống dội thế nào? Vì sao có cả tụ lẫn phần mềm?**

- Phần cứng: điện trở kéo lên 10 kΩ và tụ 100 nF, hằng số thời gian 1 ms, lọc nhiễu rất ngắn.
- Phần mềm: trạng thái nút phải ổn định 50 ms mới được tính, vì tiếp điểm cơ khí có thể dội lâu hơn 1 ms nhiều.

**3.19 Vì sao dùng ổn áp tuyến tính AMS1117? Đo được 3,40 V thì có cao quá không?**

- Mạch đơn giản, ít linh kiện, không có nhiễu chuyển mạch. Đổi lại phần điện áp thừa thành nhiệt: 1,7 V × 0,1 A ≈ 0,17 W, làm IC nóng thêm khoảng 26 °C, còn xa giới hạn 125 °C.
- 3,40 V cao hơn danh định khoảng 3% nhưng vẫn trong dải 3,0–3,6 V của ESP32; số đo gồm cả sai số của đồng hồ.

**3.20 Vì sao SW1, SW2 phải có điện trở kéo lên ngoài?**

Hai nút nối GPIO34, GPIO35, là chân chỉ làm đầu vào và không có điện trở kéo lên trong chip. Thiếu điện trở ngoài thì chân bị thả nổi, đọc sai. Bốn nút tích cực mức thấp: không nhấn đọc 1, nhấn đọc 0.

**3.21 Firmware làm nhiều việc cùng lúc bằng cách nào khi không dùng hàm chờ?**

- Mỗi vòng lặp so thời gian đã trôi qua để biết việc nào tới hạn: nháy đèn 0,5 s, gửi lặp ACK 1 s, vẽ màn hình 120 ms. Không việc nào bắt việc khác phải chờ.
- Ngoại lệ quyển đã ghi: khi WiFi còn mà Pi tắt hẳn, hàm kết nối broker của PubSubClient chặn vài giây mỗi lần thử, đèn ngừng nháy chốc lát.

**3.22 Chương trình trên Pi có nhiều luồng, tránh tranh chấp dữ liệu thế nào?**

Chỉ vòng lặp chính được thay đổi trạng thái. Luồng camera chỉ giao ảnh mới nhất; luồng MQTT chỉ bỏ bản tin ACK vào hàng đợi để vòng lặp chính lấy ra; luồng hình chỉ đọc ảnh đã được giao để vẽ.

**3.23 Bản tin trạng thái QoS 1 có thể đến hai lần, có sao không?**

Không. Bản tin mang toàn bộ trạng thái hiện tại, không phải lệnh "đổi trạng thái", nên nhận hai lần vẫn cho cùng kết quả. ACK gửi lặp cũng vậy: xác nhận một sự kiện đã xác nhận không làm thay đổi gì.

## 4. Đánh giá và số liệu (cả hai)

**4.1 (★) Độ trễ trung bình 1,31 s, sao vẫn ghi "chưa kết luận"?**

- Chỉ tiêu là 95% số lần dưới 2 s. Muốn khẳng định điều đó với độ tin cậy 95% cần ít nhất 59 lượt liên tiếp đều dưới 2 s (0,95^59 ≈ 0,05). Nhóm mới có 8 lượt và có 1 lượt 2,30 s.
- Nhóm đo tới lúc đèn đỏ sáng chứ không phải lúc còi kêu. Đèn nháy theo nhịp 0,5 s nên số đo là cận trên của độ trễ tới lúc còi kêu.
- Cách đo: video 30 khung hình/giây (sai số khoảng ±0,07 s); mốc đầu là lúc giữa thân người qua băng dính ở ranh giới khu 1 và 2, mốc sau là lúc đèn đỏ sáng (Bảng 3.7).

**4.2 Lượt 2,30 s vì sao chậm?**

Nhóm chưa xác định chắc nguyên nhân. Hai khả năng:
- Bản tin tới đúng lúc đèn đang ở nửa tắt của nhịp nháy, phải chờ thêm tối đa 0,5 s mới thấy đèn sáng.
- YOLO bỏ sót vài ảnh lúc người đang đi, nên cửa sổ lâu đủ 50% hơn.

**4.3 (★) 0 báo động giả trong 6,4 giờ, có nói được hệ thống không báo giả không?**

- Không. Theo quy tắc "ba chia n", 0 lần trong 6,4 giờ chỉ nói được tỷ lệ thật không quá khoảng 0,47 lần/giờ ở độ tin cậy 95%.
- Yêu cầu chưa đặt ngưỡng chấp nhận cho báo giả, nên đây là số đo mô tả.
- Lần chạy diễn ra một buổi tối, chỉ có 2 sự kiện xâm nhập thật, nên khả năng bỏ sót chưa đánh giá được. Lần chạy này làm trước khi cài dịch vụ.

**4.4 Các phép đo làm với mô hình nào?**

Hiệu năng, độ trễ, chạy liên tục, 7 kịch bản sự cố và thử dịch vụ đều làm với mô hình gốc YOLO11n NCNN 320 px, cũng là cấu hình chính thức của hệ thống.

Ngoại lệ, hỏi tới thì nói đúng: lần đầu thử rút dây WAN và phân quyền broker làm khi Pi đang chạy thử một mô hình tinh chỉnh. Phép thử đó chỉ kiểm tra đường đi của bản tin và quyền tài khoản, không phụ thuộc mô hình. Vì vậy khi nói "các phép đo dùng mô hình gốc" (slide 3.5) nên hiểu là các phép đo có số liệu ở trên.

**4.5 Mỗi kịch bản sự cố chỉ thử một lần, có đủ tin cậy không?**

- Chưa có thống kê. Nhóm chọn thử một lần vì thử lặp lại nhiều lần (khởi động lại, rút điện) dễ làm hỏng Pi và thẻ nhớ.
- Bù lại, các nhánh phụ khó tạo trên phần cứng được kiểm bằng giả lập và kiểm thử tự động (86 ca pytest chạy trên laptop không cần phần cứng).
- Quyển chỉ ghi lần thử có nhật ký làm bằng chứng (Bảng 3.9).

**4.6 Vì sao FPS ở các chỗ khác nhau (7,47 và khoảng 8)?**

- 7,47: chỉ chạy YOLO, đo 45 phút, 2.522 mẫu (Bảng 3.3).
- Khoảng 8,2–8,3: chạy đủ chương trình, dùng để so khi bật và tắt luồng hình; bật luồng hình và mở xem chỉ làm tốc độ giảm khoảng 0,7%.
- Hai phép đo làm ở hai thời điểm khác nhau nên không so trực tiếp. Cả hai đều trên mức tối thiểu 4 ảnh/giây.

**4.7 Pi có bị nóng, hạ xung không?**

Có tản nhiệt và quạt. Nhiệt độ trung bình 48,7 °C, cao nhất 51,1 °C, xung giữ 1.800 MHz trong 45 phút đo; lần chậm duy nhất (2,88 ảnh trong một giây) vẫn còn khoảng 10 ảnh trong cửa sổ 2 s, trên mức tối thiểu 8. Chạy liên tục 6,4 giờ cũng không hạ xung, cao nhất 48,7 °C (số này trùng với nhiệt độ trung bình của lần đo 45 phút, là hai phép đo khác nhau).

**4.8 Hệ thống so với camera AI thương mại thì hơn kém gì?**

- Hơn: không cần Internet, ảnh không rời khỏi thiết bị, có trạm báo động riêng với xác nhận, có cảnh báo khi camera bị che hoặc mất hình, chi phí thấp, mọi số liệu đều đo được.
- Kém: một camera, khu theo hướng nhìn, không chạy trong tối, chưa lưu ảnh bằng chứng, chưa có ứng dụng điện thoại, đánh giá ít lần.

**4.9 (★) Chỉ tiêu 2 giây và 4 ảnh/giây lấy từ đâu?**

- 4 ảnh/giây suy ra từ thiết kế: cửa sổ 2 s cần ít nhất 8 ảnh, 8 / 2 = 4.
- 2 giây là mức nhóm tự đặt, không lấy từ tiêu chuẩn nào: đủ nhanh để người trực phản ứng, và đủ dài để có cửa sổ lọc nhận nhầm.

**4.10 Lượt nhanh nhất 0,67 s, sao nhanh hơn mức 1 s của luật cửa sổ?**

Mốc đầu là lúc **giữa thân** người qua băng dính, đọc bằng mắt. Khung của YOLO tính cả tay chân nên tâm khung có thể sang khu 2 trước đó, lúc bắt đầu tính giờ cửa sổ đã có sẵn vài ảnh thấy người. Đây là giải thích hợp lý, nhóm chưa kiểm chứng riêng.

**4.11 Bảng 3.2 ghi hai phiên bản OpenCV, có ảnh hưởng số đo không?**

- Bản 5.0.0.93 dùng khi đo riêng tốc độ mô hình. Sau đó bản này lỗi thư viện trên Pi, nên nhóm chuyển về 4.14.0.94 cho mọi phép đo còn lại.
- Vì khác phiên bản và khác cách đo, nhóm không so trực tiếp 7,47 với các số tốc độ khác. Khi chạy đủ chương trình, tốc độ vẫn khoảng gấp đôi mức cần.

**4.12 Chương trình có lần nào bị treo thật không, ngoài lần cố ý thử?**

Trả lời trung thực: có một lần sau đợt thử dịch vụ. Watchdog tự dừng và chạy lại chương trình sau khoảng 20 giây. Nhóm chưa tìm được nguyên nhân vòng lặp đứng. Trong 6,4 giờ chạy liên tục thì không treo lần nào. Đây là lý do cần watchdog và cần chạy thử dài hơn, 24 giờ dưới dạng dịch vụ.

**4.13 Vì sao mất 14 giây mới chạy lại? Trong lúc đó có ai canh không?**

- Khoảng 5 s chờ trước khi chạy lại và khoảng 9 s nạp thư viện, mô hình. Trường hợp treo cộng thêm tối đa 15 s để watchdog phát hiện, nên thành 28,9 s.
- Trong lúc đó không phát hiện được người, nhưng sau 6 s trạm đã báo mất tín hiệu, nên người trực biết.

**4.14 Mất điện toàn bộ thì sao?**

Cả hệ thống ngừng, chưa có nguồn dự phòng; dùng thật nên thêm bộ lưu điện cho Pi, router và trạm. Có điện lại thì dịch vụ tự chạy, cảnh báo chưa xác nhận được khôi phục từ file trạng thái.

**4.15 Đường cong precision–recall trên slide 3.2 là số đo thật hay hình minh họa?**

Số đo thật: mô hình gốc YOLO11n trên tập val, IoU 0,5. Đường này chạy lại trên laptop, cho mAP50 = 0,852, còn Bảng 3.5 ghi 0,848. Lệch 0,004 do khác máy và phiên bản thư viện. Số chính thức là số trong quyển. Đây là tập val, không phải tập test.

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

Theo bảng phân công ở đầu quyển (hội đồng cầm bản này):

| Phần | Người phụ trách |
| --- | --- |
| Kiến trúc hệ thống, luồng dữ liệu, camera, YOLO, khu cấm, điều kiện báo động | Trung Anh |
| Dữ liệu, huấn luyện, độ chính xác, tốc độ và tài nguyên trên Pi | Trung Anh |
| Quản lý trạng thái, đèn còi, ACK, topic và bản tin MQTT, xử lý mất kết nối | Thăng |
| Broker, firmware ESP32, bo mạch, tích hợp, độ trễ, độ ổn định | Thăng |

Khi làm có hai chỗ khác bảng: phần code trạng thái chạy trên Pi và phép đo độ trễ do Trung Anh làm. Hỏi tới thì nói đúng như vậy: bảng ghi người phụ trách chính, hai người làm chung và hỗ trợ nhau. **Cả hai phải trả lời được về máy trạng thái và cách đo độ trễ.**

- Có sẵn: mô hình YOLO11n gốc, thư viện Ultralytics, NCNN, OpenCV, Mosquitto, paho-mqtt, PubSubClient, ArduinoJson, Adafruit SH110X; nhóm dùng nguyên bản, không sửa.
- Nhóm tự làm: toàn bộ chương trình trên Pi (camera, khu, cửa sổ, hai máy trạng thái, lưu trạng thái, MQTT, luồng hình, dịch vụ); firmware ESP32 và bo mạch; dữ liệu, nhãn, huấn luyện; mọi phép đo.

**5.5 Có dùng AI (ChatGPT, Claude) khi làm đồ án không?**

Có thì nói có, hai người trả lời giống nhau. Nêu cụ thể công cụ hỗ trợ việc gì (giải thích kiến thức, gợi ý và soát code, viết nháp và soát văn bản), và nhóm tự làm gì: ra quyết định thiết kế, chụp và sửa nhãn dữ liệu, làm phần cứng, đo và thử trên thiết bị thật. Nói xong nên sẵn sàng giải thích bất kỳ đoạn code hay con số nào, vì đó là cách chứng minh thuyết phục nhất. Trước buổi bảo vệ hai bạn thống nhất câu này.

**5.6 Chi phí hệ thống là bao nhiêu?**

Quyển chỉ nói "chi phí thấp", không có con số. Nhóm nên cộng sẵn giá thật đã mua: Raspberry Pi 4 kèm nguồn, tản nhiệt, thẻ nhớ; camera C270; bo mạch và linh kiện trạm. Không đoán số trước hội đồng. Lợi thế nói được ngay là không có phí thuê đám mây hằng tháng.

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
- **IoT gồm những lớp nào, hệ thống nằm ở đâu?** Lớp thiết bị (camera, đèn, còi, nút), lớp mạng (WiFi, MQTT), lớp xử lý (Raspberry Pi), lớp ứng dụng (cảnh báo cho người trực) (Hình 1.1).
- **Xử lý tại biên khác đám mây thế nào?** Xử lý ngay tại nơi có dữ liệu: không phụ thuộc Internet, ảnh không ra ngoài. Đổi lại năng lực tính ít nên phải dùng mô hình nhỏ (Bảng 1.2).
- **Quá khớp là gì?** Mô hình nhớ cả chi tiết riêng của tập train: sai số trên train giảm nhưng trên dữ liệu mới không giảm hoặc tăng.
- **Vì sao ảnh dùng CNN thay cho mạng nhiều lớp thường?** Mỗi nơ-ron chỉ nhìn một vùng nhỏ và cùng một bộ lọc dùng cho cả ảnh, nên ít tham số hơn nhiều và nhận ra đặc trưng ở mọi vị trí.
- **YOLO gồm những phần nào?** Xương sống trích đặc trưng; cổ kết hợp đặc trưng nhiều độ phân giải; đầu dự đoán khung và lớp. YOLO11 không dùng hộp neo.
- **F1 là gì?** Trung bình điều hòa của precision và recall: 2PR / (P + R). Chỉ cao khi cả hai cùng cao.
- **Vì sao ma trận nhầm lẫn trên slide 3.1 không xét TN?** Trong phát hiện đối tượng, số vùng "không có người" gần như vô hạn nên không đếm được. Precision và recall đều không cần TN.
- **Hàm mất mát của YOLO11 gồm gì?** (ngoài quyển) Ba phần: vị trí khung (box loss), phân loại (cls loss) và phân bố khoảng cách tới các cạnh khung (DFL). Quyển chỉ vẽ box loss.
- **Bên gửi dùng QoS 1, bên nhận đăng ký QoS 0 thì sao?** Mức thực tế là mức nhỏ hơn, tức QoS 0. ACK của nhóm gửi QoS 0 nên phải gửi lặp.
- **Keep-alive khác heartbeat của nhóm thế nào?** Keep-alive là của giao thức, giữa thiết bị và broker, chỉ biết kết nối còn hay mất. Heartbeat do vòng lặp xử lý ảnh gửi, nên phát hiện được cả khi kết nối còn mà chương trình đã treo.
- **MJPEG khác YUYV thế nào?** YUYV không nén, tốn băng thông USB; MJPEG nén từng ảnh nên đạt 30 ảnh/giây ở 640×480 với băng thông thấp hơn.
- **Vì sao đặt camera 50 Hz?** Điện lưới Việt Nam 50 Hz làm đèn nhấp nháy theo nhịp điện; đặt đúng tần số thì ảnh không bị sọc sáng tối.

## 7. Câu hỏi chung (cả hai)

**7.1 (★) Tóm tắt đồ án trong một phút.**

Camera quan sát phòng, Raspberry Pi 4 chạy YOLO11n để phát hiện người. Khi trong 2 giây có từ một nửa số ảnh thấy người ở khu cấm, Pi gửi cảnh báo qua MQTT tới trạm ESP32 để bật đèn, còi cho tới khi người trực bấm xác nhận. Tất cả chạy trong mạng nội bộ, không cần Internet, ảnh không rời khỏi Pi. Kết quả: 4 yêu cầu chức năng đều đạt; tốc độ 7,47 ảnh/giây; 6,4 giờ không báo động giả; độ trễ trung bình 1,31 giây nhưng cần đo thêm; tinh chỉnh mô hình chưa vượt mô hình gốc.

**7.2 (★) YOLO, MQTT, ESP32 đều có sẵn. Đóng góp của nhóm là gì?**

Không nói nhóm tạo ra thuật toán mới. Đóng góp là một hệ thống hoàn chỉnh và được đo thật:
- Luật báo động theo cửa sổ thời gian, và nguyên tắc camera không nhìn được thì không coi là vắng người.
- Hai trạng thái độc lập, lưu bền, khôi phục được sau mất điện; xác nhận vẫn tới Pi khi mạng chập chờn.
- Bo mạch và firmware trạm cảnh báo tự thiết kế.
- Bộ dữ liệu tự chụp và quy trình đánh giá có luật viết trước, báo cáo cả kết quả không đạt.

**7.3 Khó khăn lớn nhất là gì, giải quyết thế nào?**

Mỗi người nên có một ví dụ thật:
- Trung Anh: lúc đang che dở, ảnh vẫn đủ chi tiết nhưng YOLO không thấy người, làm cảnh báo bị đóng sai. Cách sửa: chỉ tin là vắng khi camera đã nhìn tốt liên tục 2 giây.
- Thăng: bấm nút không gửi được xác nhận, còi kêu mãi. Đọc mức từng chân và đo thông mạch thì thấy đường mạch tới SW2 bị đứt, chân luôn đọc mức thấp nên firmware tưởng nút bị giữ. Nối lại bằng dây thì hết.

**7.4 Nếu làm lại, nhóm sẽ làm gì khác?**

- Thu dữ liệu nhiều người, nhiều phòng, nhiều ngày ngay từ đầu; để riêng tập test và gán nhãn test bằng tay hoàn toàn.
- Đo độ trễ ít nhất 59 lượt, đo tới lúc còi kêu.
- Lắp camera cao, nhìn chéo xuống để xét được vị trí trên sàn.

**7.5 (★) Hệ thống đã dùng thực tế được chưa?**

Chưa nên dùng ngay làm lớp bảo vệ duy nhất. Đây là bản mẫu chạy được từ đầu tới cuối. Trước khi dùng thật cần: TLS và mật khẩu cho luồng hình, đo lại độ trễ và tỷ lệ bỏ sót tại chỗ lắp, chạy thử dài ngày, thêm nguồn dự phòng. Hệ thống hỗ trợ người trực, không thay thế.

**7.6 Hai yêu cầu phi chức năng chưa đạt trọn, sao vẫn nói hoàn thành đồ án?**

Cả 4 yêu cầu chức năng đạt; 2 trong 4 yêu cầu phi chức năng đạt. Độ trễ có trung bình tốt nhưng chưa đủ lượt để kết luận. Tinh chỉnh chưa đạt nhưng không làm hỏng hệ thống, vì mô hình gốc vẫn đáp ứng. Nhóm ghi đúng mức đạt được thay vì nói quá.

**7.7 Đề tài liên quan gì tới ngành Viễn thông?**

Phần truyền thông là khâu nối của cả hệ thống: MQTT trên WiFi nội bộ, QoS, retain, LWT, heartbeat, gửi lặp ở tầng ứng dụng, phân quyền, xử lý mất và nối lại kết nối.

## 8. Chỗ trong quyển dễ bị hỏi lại

Quyển đã nộp nên không sửa, chỉ cần biết trước để trả lời gọn:

- **Bản cam đoan** ghi "ngày 16 tháng 11 năm 2026", trong khi Lời cảm ơn ghi 16 tháng 12: lỗi đánh máy, đúng là tháng 12.
- **Mục 2.7.1, đoạn diode D1:** câu "dòng thuận tối đa khoảng 150 mA theo)" thiếu chữ "datasheet".
- **Mục 3.3.1** ghi các phiên đều được vẽ khung nháp bằng mô hình gốc; thực tế phiên s05 (val) gán tay hoàn toàn. Mục 2.4.2 ghi chung là chụp bằng phím; xem câu 1.20.
- **Slide 3.5** ghi "Cần đo thêm", **Bảng 3.11** ghi "chưa kết luận": cùng một ý.
- **Bảng 2.15** ghi SW2, SW3 là dự phòng, trong khi tên đường mạch trên bo dự kiến cho bốn chức năng: firmware hiện chỉ dùng SW1 và SW4 (câu 3.12).
