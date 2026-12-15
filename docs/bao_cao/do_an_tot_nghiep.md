<!-- Xuất tự động từ word/do_an_tot_nghiep_nhom_17_(2).docx bằng tools/docx_to_md.py. Không sửa tay; bản chính là file Word. Hình không chép vào đây, xem chú thích Hình và thư mục hinh/. -->

**HỌC VIỆN CÔNG NGHỆ BƯU CHÍNH VIỄN THÔNG**

**KHOA VIỄN THÔNG 1**

=====o0o=====

**ĐỒ ÁN TỐT NGHIỆP**

**THIẾT KẾ HỆ THỐNG GIÁM SÁT PHÁT HIỆN NGƯỜI XÂM NHẬP VÀ CẢNH BÁO ỨNG DỤNG HỌC SÂU TRÊN NỀN TẢNG RASPBERRY PI VÀ ESP32**

***Giảng viên hướng dẫn*** ***: PGS.TS. Lê Hải Châu***

***Nhóm*** ***: 17***

***Lớp*** ***: [cần bổ sung]***

***Ngành*** ***: [cần bổ sung]***

***Khóa*** ***: [cần bổ sung]***

***Họ tên*** ***Mã sinh viên***

***Hoàng Trung Anh*** ***: B22DCVT017***

***Nguyễn Nhật Thăng*** ***: B22DCVT520***

**Hà Nội, 2026**

**HỌC VIỆN CÔNG NGHỆ BƯU CHÍNH VIỄN THÔNG**

**KHOA VIỄN THÔNG 1**

=====o0o=====

**ĐỒ ÁN TỐT NGHIỆP**

**Đề tài: THIẾT KẾ HỆ THỐNG GIÁM SÁT PHÁT HIỆN NGƯỜI XÂM NHẬP VÀ CẢNH BÁO ỨNG DỤNG HỌC SÂU TRÊN NỀN TẢNG RASPBERRY PI VÀ ESP32**

**Giảng viên hướng dẫn** **: PGS.TS. Lê Hải Châu**

**Nhóm** **: 17**

**Lớp** **: [cần bổ sung]**

**Ngành** **: [cần bổ sung]**

**Khóa** **: [cần bổ sung]**

**Họ tên** **Mã sinh viên**

**Hoàng Trung Anh** **: B22DCVT017**

**Nguyễn Nhật Thăng** **: B22DCVT520**

**Hà Nội, 2026**

# LỜI CẢM ƠN

Trong quá trình thực hiện đồ án tốt nghiệp với đề tài “Thiết kế hệ thống giám sát phát hiện người xâm nhập và cảnh báo ứng dụng học sâu trên nền tảng Raspberry Pi và ESP32”, nhóm đã nhận được nhiều sự hướng dẫn và giúp đỡ.

Trước hết, nhóm xin gửi lời cảm ơn chân thành tới PGS.TS. Lê Hải Châu, người đã trực tiếp hướng dẫn và góp ý cho nhóm trong suốt quá trình thực hiện đồ án.

Nhóm xin cảm ơn các thầy cô giáo trong Khoa và Học viện Công nghệ Bưu chính Viễn thông đã truyền đạt kiến thức trong những năm học vừa qua. Đó là nền tảng để nhóm thiết kế, lập trình và đánh giá hệ thống trong đồ án này.

Do thời gian và kiến thức còn hạn chế, đồ án không tránh khỏi thiếu sót. Nhóm rất mong nhận được góp ý của thầy cô để hoàn thiện hơn.

Nhóm xin chân thành cảm ơn!

*Hà Nội, ngày 16 tháng 12 năm 2026*

**ĐẠI DIỆN NHÓM SINH VIÊN**

*(ký, họ tên)*

*Hoàng Trung Anh*

*Nguyễn Nhật Thăng*

# LỜI CAM ĐOAN

Nhóm xin cam đoan đồ án tốt nghiệp “Thiết kế hệ thống giám sát phát hiện người xâm nhập và cảnh báo ứng dụng học sâu trên nền tảng Raspberry Pi và ESP32” là kết quả làm việc của nhóm dưới sự hướng dẫn của PGS.TS. Lê Hải Châu. Các số liệu và kết quả trong đồ án do nhóm tự đo trên hệ thống thật và được ghi lại trung thực. Những nội dung tham khảo từ tài liệu khác đều được trích dẫn nguồn. Dữ liệu công khai (COCO) và các thư viện mã nguồn mở (Ultralytics, NCNN, Mosquitto) được dùng theo giấy phép của chúng.

Nếu có gì sai, nhóm xin hoàn toàn chịu trách nhiệm.

*Hà Nội, ngày 16 tháng 12 năm 2026*

**ĐẠI DIỆN NHÓM SINH VIÊN**

*(ký, họ tên)*

*Hoàng Trung Anh*

*Nguyễn Nhật Thăng*

# TÓM TẮT ĐỒ ÁN

Đồ án thiết kế và xây dựng một hệ thống giám sát phát hiện người xâm nhập chạy hoàn toàn trong mạng nội bộ, không cần Internet. Raspberry Pi 4 đọc ảnh từ camera USB, phát hiện người bằng mô hình học sâu YOLO11n định dạng NCNN ở ảnh 320 điểm ảnh, xác định người thuộc khu nào trong 4 khu dọc của khung hình, và chỉ báo động khi cửa sổ T giây của một khu cấm có đủ số ảnh thấy người. Pi giữ hai trạng thái độc lập là trạng thái xâm nhập và trạng thái quan sát camera, ghi trạng thái ra file theo cách nguyên tử để khôi phục sau khi khởi động lại, và gửi trạng thái qua broker MQTT chạy ngay trên Pi tới một trạm cảnh báo ESP32 do nhóm tự thiết kế bo mạch. Trạm bật đèn, còi theo trạng thái nhận được và gửi xác nhận khi người trực bấm nút.

Trên phần cứng thật, Pi xử lý trung bình 7,47 ảnh/giây, không bị hạ xung. Độ trễ cảnh báo trung bình 1,31 giây qua 8 lượt đo. Hệ thống chạy liên tục 6,4 giờ không có báo động giả; 8 lần thử trên 7 kịch bản sự cố (che camera, mất mạng, khởi động lại, rút cáp camera, mất điện) đều cho kết quả đúng; hệ thống vẫn cảnh báo khi router mất Internet. Nhóm cũng tinh chỉnh YOLO11n trên dữ liệu tự thu tại hiện trường; trên tập test độc lập chụp sau khi mô hình đã khóa, mô hình tinh chỉnh không vượt mô hình gốc, nên hệ thống dùng mô hình gốc.

**Từ khóa:** phát hiện người xâm nhập, học sâu, YOLO11n, Raspberry Pi, ESP32, MQTT, xử lý tại biên.

# ABSTRACT

This thesis designs and builds an intrusion detection system that runs entirely on a local network without Internet access. A Raspberry Pi 4 reads frames from a USB camera, detects people with the deep learning model YOLO11n in NCNN format at 320-pixel input, assigns each person to one of four vertical zones of the frame, and raises an alarm only when the T-second window of a restricted zone contains enough frames with a person. The Pi keeps two independent states, intrusion and camera observation, writes them to a file atomically so that they survive a restart, and publishes them through an MQTT broker running on the Pi to an ESP32 alarm station on a board designed by the team. The station drives its lights and buzzer from the received state and sends an acknowledgement when the operator presses a button.

On real hardware, the Pi processes 7.47 frames per second on average, without thermal throttling. The mean alarm latency is 1.31 seconds over 8 trials. The system ran for 6.4 hours without a false alarm; all 8 trials over 7 failure scenarios (camera covered, network loss, restart, camera unplugged, power loss) behaved correctly; the system still raises alarms when the router loses Internet access. The team also fine-tuned YOLO11n on data collected on site; on an independent test set captured after the model was frozen, the fine-tuned model did not outperform the original model, so the system uses the original model.

**Keywords:** intrusion detection, deep learning, YOLO11n, Raspberry Pi, ESP32, MQTT, edge computing.

# MỤC LỤC

# DANH MỤC CÁC KÝ HIỆU VÀ CHỮ VIẾT TẮT

**Ký hiệu**

| **Ký hiệu** | **Ý nghĩa** |
| --- | --- |
| *T* | Độ dài cửa sổ thời gian xét xâm nhập (giây) |
| *n* | Số ảnh trong cửa sổ |
| *k* | Số ảnh trong cửa sổ có người trong khu |
| *K_min* | Số ảnh thấy người tối thiểu để báo động |
| *p* | Tỷ lệ ảnh thấy người tối thiểu để báo động |
| *n_min* | Số ảnh tối thiểu trong cửa sổ để được kết luận |
| *conf* | Ngưỡng tin cậy của YOLO |
| *cx* | Tâm ngang của khung người (điểm ảnh) |

**Chữ viết tắt**

| **Viết tắt** | **Tiếng Anh** | **Tiếng Việt** |
| --- | --- | --- |
| ACK | *Acknowledgement* | Xác nhận (người trực bấm nút xác nhận cảnh báo) |
| ACL | *Access Control List* | Danh sách phân quyền |
| ADC | *Analog-to-Digital Converter* | Bộ chuyển đổi tương tự sang số |
| AGPL | *GNU Affero General Public License* | Giấy phép công cộng GNU Affero |
| AI | *Artificial Intelligence* | Trí tuệ nhân tạo |
| AP | *Average Precision* | Độ chính xác trung bình của một lớp |
| ASCII | *American Standard Code for Information Interchange* | Bảng mã ký tự ASCII |
| CNN | *Convolutional Neural Network* | Mạng nơ-ron tích chập |
| CoAP | *Constrained Application Protocol* | Giao thức ứng dụng cho thiết bị hạn chế tài nguyên |
| COCO | *Common Objects in Context* | Bộ dữ liệu ảnh có nhãn của Microsoft cho phát hiện đối tượng |
| CPU | *Central Processing Unit* | Bộ xử lý trung tâm |
| CSV | *Comma-Separated Values* | Định dạng tệp giá trị phân tách bằng dấu phẩy |
| CVAT | *Computer Vision Annotation Tool* | Công cụ mã nguồn mở để gán nhãn ảnh và video |
| DAC | *Digital-to-Analog Converter* | Bộ chuyển đổi số sang tương tự |
| DC | *Direct Current* | Dòng điện một chiều |
| DTR | *Data Terminal Ready* | Tín hiệu đầu cuối sẵn sàng (cổng nối tiếp) |
| ESP-IDF | *Espressif IoT Development Framework* | Bộ công cụ phát triển của Espressif |
| F1 | *F1 score* | Điểm F1, trung bình điều hòa của precision và recall |
| FN | *False Negative* | Âm tính giả: người thật bị bỏ sót |
| FP | *False Positive* | Dương tính giả: khung báo là người nhưng không khớp người thật |
| FPN | *Feature Pyramid Network* | Mạng kim tự tháp đặc trưng |
| FPS | *Frames Per Second* | Số khung hình (ảnh) xử lý mỗi giây |
| GFLOPs | *Giga Floating-point Operations* | Tỷ phép tính dấu phẩy động |
| GND | *Ground* | Đất, mức 0 V |
| GPIO | *General-Purpose Input/Output* | Chân vào/ra đa dụng |
| GPU | *Graphics Processing Unit* | Bộ xử lý đồ họa |
| HDMI | *High-Definition Multimedia Interface* | Giao diện đa phương tiện độ nét cao |
| HOG | *Histogram of Oriented Gradients* | Biểu đồ hướng gradient |
| HTTP | *HyperText Transfer Protocol* | Giao thức truyền siêu văn bản |
| I2C | *Inter-Integrated Circuit* | Giao tiếp nối tiếp hai dây I2C |
| IC | *Integrated Circuit* | Vi mạch tích hợp |
| IoT | *Internet of Things* | Internet vạn vật |
| IoU | *Intersection over Union* | Tỷ lệ giao trên hợp |
| IP | *Internet Protocol* | Giao thức Internet |
| JPEG | *Joint Photographic Experts Group* | Chuẩn nén ảnh có tổn hao |
| JSON | *JavaScript Object Notation* | Định dạng văn bản biểu diễn dữ liệu có cấu trúc |
| LED | *Light-Emitting Diode* | Đi-ốt phát quang |
| LWT | *Last Will and Testament* | Di chúc (bản tin báo thiết bị mất kết nối) |
| mAP | *Mean Average Precision* | Trung bình AP của các lớp |
| MJPEG | *Motion JPEG* | Định dạng video nén từng khung hình thành ảnh JPEG; luồng hình gửi liên tiếp các ảnh JPEG |
| MLP | *Multilayer Perceptron* | Mạng nơ-ron nhiều lớp |
| MQTT | *Message Queuing Telemetry Transport* | Giao thức truyền bản tin nhẹ theo mô hình xuất bản/đăng ký |
| NMS | *Non-Maximum Suppression* | Triệt tiêu không cực đại |
| NPN | *Negative–Positive–Negative* | Loại transistor lưỡng cực NPN |
| NTP | *Network Time Protocol* | Giao thức đồng bộ thời gian mạng |
| OLED | *Organic Light-Emitting Diode* | Đi-ốt phát quang hữu cơ |
| ONNX | *Open Neural Network Exchange* | Định dạng trao đổi mạng nơ-ron mở |
| PAN | *Path Aggregation Network* | Mạng tổng hợp đường đi |
| PIR | *Passive Infrared* | Cảm biến hồng ngoại thụ động |
| PWM | *Pulse-Width Modulation* | Điều chế độ rộng xung |
| QoS | *Quality of Service* | Chất lượng dịch vụ |
| RAM | *Random-Access Memory* | Bộ nhớ truy cập ngẫu nhiên |
| ReLU | *Rectified Linear Unit* | Hàm kích hoạt tuyến tính chỉnh lưu |
| REST | *Representational State Transfer* | Kiểu kiến trúc REST cho dịch vụ web |
| RTS | *Request To Send* | Tín hiệu yêu cầu gửi (cổng nối tiếp) |
| SD | *Secure Digital* | Thẻ nhớ SD |
| SoC | *System on Chip* | Hệ thống trên chip |
| SPI | *Serial Peripheral Interface* | Giao tiếp ngoại vi nối tiếp |
| SPPF | *Spatial Pyramid Pooling – Fast* | Khối gộp kim tự tháp không gian (bản nhanh) |
| SRAM | *Static Random-Access Memory* | Bộ nhớ truy cập ngẫu nhiên tĩnh |
| SSD | *Single Shot MultiBox Detector* | Mô hình phát hiện một giai đoạn SSD |
| SSH | *Secure Shell* | Giao thức đăng nhập từ xa có mã hóa |
| SVM | *Support Vector Machine* | Máy vectơ hỗ trợ |
| TCP | *Transmission Control Protocol* | Giao thức điều khiển truyền vận |
| TLS | *Transport Layer Security* | Bảo mật tầng giao vận |
| TP | *True Positive* | Dương tính thật: khung báo là người và khớp một người thật |
| UART | *Universal Asynchronous Receiver-Transmitter* | Bộ thu phát nối tiếp không đồng bộ |
| UDP | *User Datagram Protocol* | Giao thức gói dữ liệu người dùng |
| USB | *Universal Serial Bus* | Chuẩn kết nối nối tiếp đa năng |
| UVC | *USB Video Class* | Chuẩn thiết bị video qua USB |
| V4L2 | *Video4Linux2* | Giao diện thu hình trên Linux |
| WAN | *Wide Area Network* | Mạng diện rộng (cổng ra Internet của router) |
| YOLO | *You Only Look Once* | Họ mô hình phát hiện đối tượng một giai đoạn YOLO |

# DANH MỤC CÁC BẢNG

Bảng 1.1: So sánh các giải pháp phát hiện người xâm nhập 1

Bảng 1.2: So sánh xử lý trên đám mây và xử lý tại biên cho bài toán của đồ án 1

Bảng 1.3: Ba mức chất lượng dịch vụ của MQTT 1

Bảng 1.4: So sánh MQTT, HTTP và CoAP 1

Bảng 1.5: Các kích cỡ mô hình YOLO11 phát hiện đối tượng (theo số liệu Ultralytics công bố, ảnh 640 điểm ảnh, tập kiểm định COCO) [7] 1

Bảng 1.6: Thông số chính của Raspberry Pi 4 Model B 1

Bảng 1.7: Thông số chính của ESP32 (module ESP-32S, chip ESP32-D0WDQ6) 1

Bảng 1.8: Vai trò của từng thiết bị trong hệ thống 1

Bảng 2.1: Yêu cầu chức năng của hệ thống 1

Bảng 2.2: Yêu cầu phi chức năng và cách kiểm chứng 1

Bảng 2.3: Các mô-đun chương trình trên Raspberry Pi 1

Bảng 2.4: Lựa chọn công nghệ và phương án thay thế 1

Bảng 2.5: Tham số cửa sổ thời gian đang dùng 1

Bảng 2.6: Các nguồn dữ liệu 1

Bảng 2.7: Vai trò của ba tập dữ liệu 1

Bảng 2.8: Chuyển trạng thái xâm nhập 1

Bảng 2.9: Độ chi tiết ảnh đo ở các cảnh khác nhau (đo trên laptop) 1

Bảng 2.10: Bảng ưu tiên đèn và còi 1

Bảng 2.11: Tài khoản và quyền trên broker 1

Bảng 2.12: Danh sách topic MQTT 1

Bảng 2.13: Các trường của bản tin state 1

Bảng 2.14: Phân bố chân ESP32 trên mạch trạm cảnh báo 1

Bảng 2.15: Bảng linh kiện của mạch trạm cảnh báo 1

Bảng 2.16: Các mốc thời gian trong firmware 1

Bảng 2.17: Nội dung màn hình OLED theo từng tình huống 1

Bảng 3.1: Phần cứng dùng trong thử nghiệm 1

Bảng 3.2: Phần mềm và phiên bản 1

Bảng 3.3: Hiệu năng YOLO11n NCNN 320 px trên Raspberry Pi 4 1

Bảng 3.4: Các phiên dữ liệu 1

Bảng 3.5: Kết quả trên tập val 1

Bảng 3.6: Kết quả trên tập test 1

Bảng 3.7: Tổng hợp độ trễ cảnh báo 1

Bảng 3.8: Kết quả chạy liên tục 6,4 giờ 1

Bảng 3.9: Kết quả thử 7 kịch bản sự cố 1

Bảng 3.10: Kết quả thử dịch vụ tự khôi phục 1

Bảng 3.11: Đối chiếu yêu cầu và kết quả 1

# DANH MỤC CÁC HÌNH VẼ

Hình 1.1: Kiến trúc IoT nhiều lớp và vị trí các thiết bị của hệ thống 1

Hình 1.2: Mô hình publish/subscribe của MQTT 1

Hình 1.3: Cấu trúc cơ bản của mạng nơ-ron tích chập 1

Hình 1.4: Phân loại ảnh, phát hiện đối tượng và phân đoạn 1

Hình 1.5: Minh họa IoU giữa hộp dự đoán và hộp nhãn 1

Hình 1.6: So sánh phát hiện hai giai đoạn và một giai đoạn 1

Hình 1.7: Minh họa ô lưới, hộp neo và hộp dự đoán 1

Hình 1.8: Kết quả phát hiện người trước và sau bước NMS 1

Hình 1.9: So sánh độ chính xác và tốc độ của YOLO11 với các mô hình khác [7] 1

Hình 1.10: Module ESP-32S dùng trong trạm cảnh báo 1

Hình 2.1: Sơ đồ khối tổng thể hệ thống 1

Hình 2.2: Ba luồng dữ liệu: phát hiện và cảnh báo, xác nhận, heartbeat 1

Hình 2.3: Luồng đọc camera và vòng lặp chính trao đổi ảnh qua số thứ tự 1

Hình 2.4: Khung hình chia 4 khu dọc, khu 2 và 3 là khu cấm 1

Hình 2.5: Máy trạng thái xâm nhập 1

Hình 2.6: Máy trạng thái quan sát camera 1

Hình 2.7: Broker Mosquitto trên Raspberry Pi và quyền của từng tài khoản 1

Hình 2.8: Khối nguồn 5 V / 3,3 V 1

Hình 2.9: Khối vi điều khiển ESP32 1

Hình 2.10: Khối đèn trạng thái và khối điều khiển còi 1

Hình 2.11: Mạch nút bấm SW1, SW2 và khối màn hình OLED 1

Hình 2.12: Sơ đồ nguyên lý mạch trạm cảnh báo 1

Hình 2.13: Mạch in trạm cảnh báo dạng 3D trên EasyEDA 1

Hình 2.14: Sơ đồ chân module ESP-32S (vẽ lại theo datasheet của Ai-Thinker) 1

Hình 2.15: Sơ đồ chân các linh kiện trên mạch trạm cảnh báo (vẽ lại theo datasheet của từng linh kiện) 1

Hình 2.16: Lưu đồ vòng lặp firmware ESP32 1

Hình 2.17: Một số ví dụ hiển thị trên màn hình OLED 1

Hình 3.1: Sơ đồ thiết lập hệ thống 1

Hình 3.2: Trạm cảnh báo sau khi hàn linh kiện 1

Hình 3.3: FPS, nhiệt độ và CPU trong 45 phút đo 1

Hình 3.4: Box loss trên tập train và tập val khi huấn luyện 1

Hình 3.5: mAP50-95 và recall trên tập val khi huấn luyện 1

Hình 3.6: Log của chương trình chính khi che camera rồi đi vào khu 2 1

Hình 3.7: Các bản tin MQTT trong cùng lần thử với Hình 3.6 1

# LỜI MỞ ĐẦU

Camera giám sát ngày càng phổ biến ở nhà ở, cửa hàng và kho bãi, nhưng phần lớn chỉ làm nhiệm vụ ghi hình. Việc phát hiện có người đi vào nơi không được phép vẫn dựa vào người ngồi xem màn hình, hoặc chỉ được biết khi xem lại đoạn ghi sau khi sự việc đã xảy ra. Các camera thông minh trên thị trường tự động hóa việc này bằng cách gửi hình ảnh lên máy chủ đám mây để phân tích. Đổi lại, hệ thống ngừng cảnh báo khi mất Internet, và hình ảnh bên trong nhà phải đi ra ngoài.

Trong vài năm gần đây, các mô hình phát hiện đối tượng cỡ nhỏ như YOLO đã đủ nhẹ để chạy trên máy tính nhúng giá rẻ như Raspberry Pi. Nhờ đó có thể đặt toàn bộ việc phát hiện ngay cạnh camera và truyền cảnh báo trong mạng nội bộ. Nhóm chọn đề tài này để xây dựng một hệ thống như vậy hoàn chỉnh từ camera tới còi báo động, chạy trên phần cứng thật, và đo xem hệ thống hoạt động tốt tới đâu thay vì chỉ dừng ở mức chạy thử mô hình. Đề tài cũng cho phép nhóm vận dụng cùng lúc các kiến thức về IoT, giao thức MQTT, học sâu và lập trình nhúng.

Mục tiêu của đồ án. Nhóm xây dựng một hệ thống giám sát trong đó camera quan sát khu vực cần bảo vệ. Khi có người đi vào khu cấm, Raspberry Pi phát hiện bằng mô hình YOLO rồi gửi cảnh báo qua giao thức MQTT tới một trạm cảnh báo dùng ESP32 đặt ở bàn người trực. Trạm bật đèn và còi cho tới khi người trực bấm nút xác nhận. Toàn bộ hệ thống chạy trong mạng WiFi nội bộ, không cần Internet. Hệ thống phải đạt các chỉ tiêu đo được sau:

- Độ trễ từ lúc người bước vào khu cấm tới lúc còi kêu dưới 2 giây ở 95% số lần thử.

- Sau khi tinh chỉnh, mô hình phát hiện người tốt hơn ở các điều kiện quan sát khó, trong khi cảnh bình thường không kém đi.

- Đo được số lần báo động giả mỗi giờ khi hệ thống chạy liên tục.

- Xử lý đúng các kịch bản sự cố như che camera, mất mạng, khởi động lại Raspberry Pi, mất điện.

Ý nghĩa khoa học và thực tiễn. Về mặt khoa học, đồ án đánh giá một mô hình học sâu cỡ nhỏ chạy trên thiết bị biên bằng dữ liệu do nhóm tự thu tại hiện trường, thay vì chỉ dựa vào số liệu công bố trên các bộ dữ liệu chuẩn. Dữ liệu được chia tập theo phiên chụp để tránh điểm số cao giả, luật chọn mô hình được viết trước khi huấn luyện, và các kết quả âm, khi mô hình tinh chỉnh không vượt mô hình gốc, vẫn được báo cáo. Cách làm này giúp đánh giá trung thực khả năng của mô hình nhỏ trong điều kiện thực tế. Về mặt thực tiễn, đồ án đưa ra một hệ thống cảnh báo xâm nhập chi phí thấp, chạy hoàn toàn trong mạng nội bộ, không cần Internet, và hình ảnh không rời khỏi thiết bị. Hệ thống có giám sát camera và tự khôi phục sau sự cố, nên có thể áp dụng cho nhà ở, kho hàng hay phòng máy.

Phạm vi nghiên cứu. Đồ án xét một camera USB đặt cố định quan sát một khu vực trong một phòng. Khung hình được chia thành 4 khu dọc, file cấu hình chọn khu nào là khu cấm. Mô hình phát hiện là YOLO định dạng NCNN, chỉ phát hiện lớp người. Hệ thống gồm Raspberry Pi, broker MQTT chạy trên Pi và một trạm cảnh báo dùng ESP32, chạy trong mạng WiFi nội bộ, không cần Internet. Dữ liệu tinh chỉnh do nhóm tự thu tại hiện trường, tập trung vào các điều kiện khó: người ở xa, bị che một phần, góc nhìn lạ, cúi hoặc ngồi. Đồ án không xét điều kiện thiếu sáng và bóng tối, không nhận diện khuôn mặt hay hành động, không dùng máy chủ đám mây hay giao diện web.

**Phương pháp nghiên cứu.** Nhóm kết hợp nghiên cứu lý thuyết với xây dựng và thực nghiệm trên phần cứng thật. Phần lý thuyết tìm hiểu kiến trúc IoT, giao thức MQTT, học sâu và mô hình YOLO qua các tài liệu tham khảo. Phần thực nghiệm gồm: thu và gán nhãn dữ liệu tại hiện trường, chia tập theo phiên chụp, tinh chỉnh mô hình rồi so sánh với mô hình gốc trên tập test bằng precision, recall và mAP; đo tốc độ xử lý trên Raspberry Pi; đo độ trễ cảnh báo bằng video quay cùng lúc người và trạm cảnh báo; cho hệ thống chạy liên tục nhiều giờ để đếm báo động giả; thử các kịch bản sự cố như che camera, mất mạng, khởi động lại và mất điện.

**Bố cục của báo cáo:** Báo cáo gồm ba chương:

- **Chương 1:** Tổng quan về kiến trúc IoT, học máy và nền tảng Raspberry Pi và ESP32. Kiến thức nền về IoT, giao thức MQTT, học sâu, mô hình YOLO và phần cứng sử dụng.

-Chương 2: Xây dựng hệ thống học sâu giám sát phát hiện người xâm nhập và cảnh báo trên nền tảng Raspberry Pi và ESP32. Yêu cầu và thiết kế chi tiết từng khối của hệ thống.

- **Chương 3:** Triển khai và đánh giá hoạt động hệ thống. Triển khai trên phần cứng thật, kết quả đo và đối chiếu với các chỉ tiêu.

# CHƯƠNG 1: TỔNG QUAN VỀ KIẾN TRÚC IoT, HỌC MÁY VÀ NỀN TẢNG RASPBERRY PI VÀ ESP32

Chương này trình bày các kiến thức nền mà hệ thống của nhóm dựa vào. Phần đầu nêu bài toán giám sát phát hiện người xâm nhập và các giải pháp đang được dùng. Tiếp theo là kiến trúc IoT, xử lý tại biên và giao thức MQTT, phục vụ việc truyền cảnh báo. Phần sau trình bày học máy, học sâu, bài toán phát hiện đối tượng và mô hình YOLO, phục vụ việc phát hiện người. Cuối chương giới thiệu ba thiết bị phần cứng chính: Raspberry Pi, ESP32 và camera.

## 1.1 Bài toán giám sát phát hiện người xâm nhập

### 1.1.1 Nhu cầu và hạn chế của camera giám sát truyền thống

Camera giám sát được lắp đặt rộng rãi ở nhà ở, văn phòng, kho bãi và các khu vực cần bảo vệ. Phần lớn hệ thống camera hiện nay vẫn hoạt động theo kiểu ghi hình và hiển thị: camera quay liên tục, hình ảnh được lưu lại hoặc đưa lên màn hình, còn việc phát hiện có người lạ hay không do con người đảm nhận.

Cách làm này có ba hạn chế. Thứ nhất, hệ thống phụ thuộc hoàn toàn vào sự chú ý của người theo dõi. Một người trực phải nhìn nhiều màn hình trong nhiều giờ sẽ mệt mỏi và dễ bỏ sót những sự kiện chỉ kéo dài vài giây. Thứ hai, khi không có người trực, đoạn ghi hình chỉ có giá trị tra cứu sau khi sự việc đã xảy ra, không giúp ngăn chặn kịp thời. Thứ ba, nếu hình ảnh được truyền liên tục lên máy chủ ở xa để xử lý, hệ thống tiêu tốn nhiều băng thông và ngừng cảnh báo khi mất kết nối Internet [1].

Bài toán của đồ án là tự động hóa bước phát hiện: hệ thống tự nhận ra khi có người đi vào một khu cấm trong khung hình, phát cảnh báo bằng đèn và còi tại chỗ người trực, và chờ người trực xác nhận đã biết. Việc xử lý diễn ra ngay tại chỗ, không phụ thuộc vào Internet.

### 1.1.2 Các giải pháp hiện có

Có bốn nhóm giải pháp thường gặp cho bài toán phát hiện người xâm nhập.

Cảm biến hồng ngoại thụ động (PIR). Cảm biến PIR phát hiện sự thay đổi bức xạ hồng ngoại khi có vật thể ấm di chuyển trong vùng quan sát. Cảm biến rẻ, tiêu thụ ít điện năng và dễ lắp đặt. Tuy nhiên PIR không phân biệt được người với vật nuôi hay luồng khí nóng, không cho biết người ở vị trí nào trong vùng quan sát, và không phát hiện được người đứng yên [1].

Camera có người trực. Đây là cách làm truyền thống: hình ảnh được đưa lên màn hình và con người theo dõi. Con người phân biệt đối tượng rất tốt, nhưng chi phí nhân lực cao và chất lượng giám sát giảm theo thời gian trực.

Camera thông minh xử lý trên đám mây. Camera gửi hình ảnh lên máy chủ đám mây, tại đó các mô hình học sâu phát hiện người và gửi thông báo về điện thoại. Giải pháp này cho độ chính xác cao nhờ dùng mô hình lớn, nhưng cần đường truyền Internet ổn định, có độ trễ do truyền dữ liệu đi xa, và đưa hình ảnh trong nhà ra ngoài, gây lo ngại về quyền riêng tư.

Phát hiện bằng học sâu tại biên. Mô hình học sâu chạy ngay trên một thiết bị nhúng đặt cạnh camera. Hình ảnh không rời khỏi thiết bị, cảnh báo được phát qua mạng nội bộ. Khó khăn chính là thiết bị nhúng có năng lực tính toán hạn chế, nên phải dùng mô hình nhỏ và tối ưu cách chạy.

*Bảng 1.1: So sánh các giải pháp phát hiện người xâm nhập*

| **Tiêu chí** | **Cảm biến PIR** | **Camera có người trực** | **Camera AI trên đám mây** | **Học sâu tại biên** |
| --- | --- | --- | --- | --- |
| Phân biệt người với vật khác | Không | Có | Có | Có |
| Biết vị trí người trong vùng quan sát | Không | Có | Có | Có |
| Cần người theo dõi liên tục | Không | Có | Không | Không |
| Phụ thuộc Internet | Không | Không | Có | Không |
| Hình ảnh rời khỏi nơi lắp đặt | Không có hình ảnh | Tùy hệ thống | Có | Không |
| Chi phí thiết bị | Thấp | Trung bình | Trung bình, kèm phí dịch vụ | Trung bình |

Đồ án chọn hướng thứ tư: dùng mô hình YOLO chạy trên Raspberry Pi để phát hiện người, và truyền cảnh báo qua giao thức MQTT trong mạng nội bộ tới một trạm cảnh báo dùng ESP32.

## 1.2 Kiến trúc IoT và xử lý tại biên

### 1.2.1 Kiến trúc IoT nhiều lớp

Internet vạn vật (Internet of Things, IoT) là mạng lưới các thiết bị vật lý có gắn cảm biến, bộ chấp hành và khả năng kết nối, có thể thu thập dữ liệu, trao đổi dữ liệu với nhau và với các hệ thống xử lý để thực hiện một chức năng chung [1]. Một hệ thống IoT thường được mô tả theo các lớp, mỗi lớp đảm nhận một nhóm chức năng (Hình 1.1):

- **Lớp thiết bị (lớp cảm nhận):** gồm cảm biến thu thập dữ liệu từ môi trường và bộ chấp hành tác động trở lại môi trường, như đèn, còi, động cơ.

- **Lớp mạng (lớp truyền thông):** chuyển dữ liệu giữa các thiết bị và tới nơi xử lý, qua các công nghệ như WiFi, Ethernet, Bluetooth, mạng di động, cùng các giao thức ứng dụng như MQTT, HTTP, CoAP.

- **Lớp xử lý và lưu trữ (lớp trung gian):** tiếp nhận, lưu trữ và xử lý dữ liệu, ra quyết định. Lớp này có thể đặt trên máy chủ đám mây, hoặc trên một thiết bị ở gần nguồn dữ liệu.

- **Lớp ứng dụng:** cung cấp dịch vụ tới người dùng, như hiển thị, cảnh báo, điều khiển.

*Hình 1.1: Kiến trúc IoT nhiều lớp và vị trí các thiết bị của hệ thống*

Đối chiếu với hệ thống của đồ án: camera là thiết bị cảm nhận; đèn, còi và nút bấm trên trạm cảnh báo là bộ chấp hành và giao diện với người trực; mạng WiFi nội bộ cùng giao thức MQTT thuộc lớp mạng; Raspberry Pi vừa xử lý hình ảnh, vừa giữ trạng thái và chạy broker MQTT, tức đảm nhận lớp xử lý ngay tại hiện trường.

### 1.2.2 Điện toán đám mây và xử lý tại biên

Trong mô hình điện toán đám mây, dữ liệu từ thiết bị được gửi về trung tâm dữ liệu ở xa để lưu trữ và xử lý. Mô hình này có năng lực tính toán gần như không giới hạn và dễ quản lý tập trung. Đổi lại, mọi dữ liệu phải đi qua Internet, nên độ trễ phụ thuộc vào đường truyền, chi phí băng thông tăng theo lượng dữ liệu, và hệ thống ngừng hoạt động khi mất kết nối [1].

Xử lý tại biên (edge computing) đưa một phần việc xử lý về gần nơi dữ liệu được tạo ra, ngay trên thiết bị hoặc trên một máy tính đặt tại hiện trường. Với dữ liệu hình ảnh, khác biệt này rất rõ. Một camera 640×480 điểm ảnh, 30 khung hình mỗi giây tạo ra lượng dữ liệu lớn; nếu xử lý tại biên, thiết bị chỉ cần gửi đi kết quả, ví dụ một bản tin vài trăm byte cho biết có người ở khu vực x, thay vì gửi cả luồng video.

*Bảng 1.2: So sánh xử lý trên đám mây và xử lý tại biên cho bài toán của đồ án*

| **Tiêu chí** | **Xử lý trên đám mây** | **Xử lý tại biên** |
| --- | --- | --- |
| Dữ liệu truyền đi | Luồng video | Bản tin kết quả, vài trăm byte |
| Độ trễ | Phụ thuộc đường truyền Internet | Chỉ trong mạng nội bộ |
| Khi mất Internet | Ngừng phát hiện | Vẫn hoạt động nếu mạng nội bộ còn |
| Quyền riêng tư | Hình ảnh rời khỏi nơi lắp đặt | Hình ảnh ở lại trên thiết bị |
| Năng lực tính toán | Lớn, dùng được mô hình nặng | Hạn chế, cần mô hình nhỏ |

Đồ án chọn xử lý tại biên trên Raspberry Pi. Hạn chế về năng lực tính toán được giải quyết bằng cách dùng mô hình YOLO bản nhỏ nhất, định dạng chạy NCNN tối ưu cho CPU ARM.

## 1.3 Giao thức MQTT

### 1.3.1 Mô hình publish/subscribe và broker

MQTT (Message Queuing Telemetry Transport) là giao thức truyền bản tin nhẹ, được thiết kế cho các thiết bị có tài nguyên hạn chế và mạng có băng thông thấp hoặc không ổn định, và là một trong những giao thức phổ biến nhất trong các hệ thống IoT [1]. MQTT chạy trên nền TCP/IP; phiên bản 3.1.1 được tổ chức OASIS công bố làm tiêu chuẩn năm 2014 [2] và hiện được hầu hết các thư viện hỗ trợ.

Khác với mô hình hỏi đáp (request/response) của HTTP, MQTT dùng mô hình xuất bản/đăng ký (publish/subscribe). Hệ thống có hai vai trò:

- Client: bất kỳ thiết bị hoặc chương trình nào kết nối tới broker. Một client có thể xuất bản (publish) bản tin, đăng ký (subscribe) nhận bản tin, hoặc làm cả hai.

- Broker: máy chủ trung gian nhận mọi bản tin từ các client xuất bản, rồi chuyển tới đúng những client đã đăng ký nhận.

Mỗi bản tin được gắn với một topic, là một chuỗi phân cấp bằng dấu gạch chéo, ví dụ safecam/cam01/state. Client đăng ký theo topic và có thể dùng ký tự đại diện: dấu cộng thay cho đúng một cấp (safecam/+/state), dấu thăng thay cho mọi cấp phía sau (safecam/#). Nội dung bản tin (payload) là một chuỗi byte tùy ý; MQTT không quy định định dạng, nên ứng dụng thường dùng JSON hoặc văn bản thuần.

*Hình 1.2: Mô hình publish/subscribe của MQTT*

Mô hình này tách rời bên gửi và bên nhận theo ba nghĩa. Bên gửi không cần biết địa chỉ hay số lượng bên nhận. Hai bên không cần chạy cùng lúc nếu broker được cấu hình giữ bản tin. Bên gửi không phải chờ bên nhận xử lý xong. Nhờ vậy, thêm một thiết bị nhận mới, ví dụ một trạm báo động thứ hai hay một máy tính theo dõi, chỉ cần đăng ký đúng topic mà không phải sửa chương trình bên gửi.

Phần mào đầu cố định của một gói tin MQTT chỉ dài 2 byte, nên MQTT phù hợp với vi điều khiển có bộ nhớ nhỏ như ESP32. Broker MQTT có nhiều lựa chọn, trong đó Eclipse Mosquitto là broker mã nguồn mở, gọn nhẹ, chạy được trên Raspberry Pi.

### 1.3.2 Các cơ chế QoS, retain, LWT và keep-alive

MQTT cung cấp một số cơ chế giúp hệ thống hoạt động tin cậy trên mạng không ổn định.

Chất lượng dịch vụ (QoS). Mỗi bản tin được gửi với một trong ba mức QoS ở Bảng 1.3, quy định mức đảm bảo giao bản tin giữa một client và broker [2]:

*Bảng 1.3: Ba mức chất lượng dịch vụ của MQTT*

| **Mức** | **Tên** | **Đảm bảo** | **Cơ chế** |
| --- | --- | --- | --- |
| 0 | At most once | Gửi tối đa một lần, có thể mất | Gửi một gói PUBLISH, không chờ xác nhận |
| 1 | At least once | Đến ít nhất một lần, có thể trùng | Bên gửi lưu bản tin và gửi lại cho tới khi nhận được PUBACK |
| 2 | Exactly once | Đến đúng một lần | Bắt tay bốn bước PUBLISH, PUBREC, PUBREL, PUBCOMP |

Mức QoS càng cao càng tin cậy nhưng càng tốn thêm gói tin và độ trễ. Mức QoS thực tế giữa bên gửi và bên nhận là mức nhỏ hơn trong hai mức: mức bên gửi dùng khi xuất bản và mức bên nhận chọn khi đăng ký. Với bản tin lặp lại đều đặn như tín hiệu duy trì (heartbeat), mất một bản không ảnh hưởng nên QoS 0 là đủ. Với bản tin trạng thái hay sự kiện, QoS 1 đảm bảo bản tin đến nơi; ứng dụng chỉ cần chịu được việc nhận trùng.

Bản tin giữ lại (retain). Khi một bản tin được gửi với cờ retain, broker lưu bản tin cuối cùng của topic đó. Client nào đăng ký topic về sau sẽ nhận ngay bản tin đã lưu, không phải chờ lần xuất bản tiếp theo. Cơ chế này phù hợp với các topic mang trạng thái hiện tại: một thiết bị vừa khởi động hoặc vừa kết nối lại biết ngay trạng thái mới nhất [1].

Di chúc (Last Will and Testament, LWT). Khi kết nối, client có thể đăng ký trước với broker một bản tin di chúc gồm topic, nội dung, QoS và cờ retain. Nếu client mất kết nối đột ngột, không gửi gói DISCONNECT, broker sẽ tự xuất bản bản tin di chúc đó thay cho client. Các thiết bị khác nhờ vậy biết một thiết bị đã rớt mạng. Cách dùng thông dụng là cho mỗi thiết bị một topic trạng thái: thiết bị tự gửi online khi kết nối, và đăng ký di chúc offline cho cùng topic.

Keep-alive. Khi kết nối, client khai báo khoảng thời gian keep-alive tính bằng giây. Nếu trong khoảng đó client không gửi gói tin nào, nó phải gửi gói PINGREQ để báo còn sống. Nếu broker không nhận được gói tin nào từ client trong 1,5 lần khoảng keep-alive, broker coi client đã mất kết nối, đóng kết nối và phát bản tin di chúc [2].

Phiên làm việc và xác thực. Client có thể yêu cầu broker giữ phiên (persistent session) để nhận lại các bản tin QoS 1, QoS 2 bị lỡ trong lúc mất kết nối. Về bảo mật, MQTT cho phép gửi tên đăng nhập và mật khẩu trong gói CONNECT; broker như Mosquitto còn hỗ trợ danh sách phân quyền (ACL) quy định mỗi tài khoản được đọc, ghi những topic nào.

### 1.3.3 So sánh MQTT với HTTP và CoAP

HTTP là giao thức của web, dùng mô hình hỏi đáp trên TCP. Mỗi yêu cầu HTTP mang phần mào đầu dạng văn bản dài hàng trăm byte, và máy chủ không chủ động gửi dữ liệu xuống thiết bị được nếu thiết bị không hỏi trước. Để nhận cảnh báo tức thời qua HTTP, thiết bị phải hỏi liên tục (polling) hoặc giữ kết nối dài, gây tốn tài nguyên [1].

CoAP (Constrained Application Protocol) cũng dùng mô hình hỏi đáp kiểu REST như HTTP, nhưng chạy trên UDP, mào đầu nhị phân chỉ 4 byte, được thiết kế cho thiết bị rất hạn chế. CoAP có cơ chế quan sát (observe) để nhận thông báo khi tài nguyên thay đổi, nhưng không có broker trung gian, nên mỗi bên phải biết địa chỉ của nhau. Bảng 1.4 so sánh ba giao thức theo các tiêu chí liên quan tới đồ án.

*Bảng 1.4: So sánh MQTT, HTTP và CoAP*

| **Tiêu chí** | **MQTT** | **HTTP** | **CoAP** |
| --- | --- | --- | --- |
| Mô hình | Xuất bản/đăng ký qua broker | Hỏi đáp | Hỏi đáp, có cơ chế quan sát |
| Tầng vận chuyển | TCP | TCP | UDP |
| Mào đầu tối thiểu | 2 byte | Hàng trăm byte (văn bản) | 4 byte |
| Đẩy dữ liệu xuống thiết bị | Có, tức thời | Không trực tiếp | Có, qua quan sát |
| Đảm bảo giao bản tin | QoS 0, 1, 2 | Dựa vào TCP | Bản tin có xác nhận (CON) |
| Phát hiện thiết bị rớt mạng | Có (LWT, keep-alive) | Không | Không sẵn có |
| Một gửi, nhiều nhận | Có | Không | Hạn chế (multicast) |

Với bài toán cảnh báo xâm nhập, Raspberry Pi cần đẩy trạng thái xuống trạm cảnh báo ngay khi có thay đổi, trạm cảnh báo cần gửi xác nhận ngược lên, và mỗi bên cần biết khi bên kia mất kết nối. MQTT đáp ứng cả ba yêu cầu bằng các cơ chế sẵn có, và có thư viện cho cả Python trên Raspberry Pi lẫn Arduino trên ESP32. Đó là lý do đồ án chọn MQTT.

## 1.4 Học máy, học sâu và bài toán phát hiện đối tượng

### 1.4.1 Học máy và học sâu

Học máy (machine learning) là lĩnh vực nghiên cứu cách để máy tính tự cải thiện hiệu quả thực hiện một nhiệm vụ nhờ kinh nghiệm, tức nhờ dữ liệu, thay vì được lập trình tường minh từng quy tắc [3]. Thay vì viết tay các luật như “nếu có hình dạng đầu, thân, hai chân thì là người”, người làm học máy cung cấp cho thuật toán nhiều ví dụ có sẵn đáp án, và thuật toán tự tìm ra quy luật [4].

Theo cách học từ dữ liệu, các thuật toán học máy thường được chia thành bốn nhóm:

- **Học có giám sát (supervised learning):** dữ liệu huấn luyện gồm các cặp đầu vào và nhãn đúng. Mô hình học cách ánh xạ từ đầu vào tới nhãn. Bài toán phát hiện người thuộc nhóm này: đầu vào là ảnh, nhãn là vị trí các người trong ảnh.

- **Học không giám sát (unsupervised learning):** dữ liệu không có nhãn, thuật toán tự tìm cấu trúc trong dữ liệu, ví dụ phân cụm.

- **Học bán giám sát (semi-supervised learning):** chỉ một phần dữ liệu có nhãn.

- **Học củng cố (reinforcement learning):** tác tử học cách hành động dựa trên phần thưởng nhận được từ môi trường.

Một mô hình học có giám sát được huấn luyện bằng cách tối thiểu hóa một hàm mất mát, đo mức sai khác giữa dự đoán của mô hình và nhãn đúng, thường bằng các biến thể của thuật toán hạ gradient. Mục tiêu cuối cùng không phải là dự đoán đúng trên dữ liệu đã học, mà là dự đoán đúng trên dữ liệu mới chưa từng thấy, gọi là khả năng tổng quát hóa.

Khi mô hình quá phức tạp so với lượng dữ liệu, nó có thể ghi nhớ cả những chi tiết ngẫu nhiên của tập huấn luyện: sai số trên tập huấn luyện rất nhỏ nhưng sai số trên dữ liệu mới lớn. Hiện tượng này gọi là quá khớp (overfitting). Để phát hiện và hạn chế quá khớp, dữ liệu được chia thành ba phần tách biệt:

- **Tập huấn luyện (train):** dùng để cập nhật tham số của mô hình.

- **Tập kiểm định (validation):** dùng để chọn siêu tham số, chọn thời điểm dừng huấn luyện, chọn mô hình tốt nhất. Vì được dùng để lựa chọn, kết quả trên tập này có xu hướng cao hơn thực tế.

- **Tập kiểm tra (test):** chỉ dùng một lần ở cuối để ước lượng hiệu năng thật của mô hình trên dữ liệu mới.

Các tập phải độc lập với nhau. Nếu hai mẫu gần giống hệt nhau, ví dụ hai khung hình liên tiếp của cùng một đoạn video, nằm ở hai tập khác nhau, kết quả trên tập kiểm tra sẽ cao giả. Đây là cơ sở cho cách chia dữ liệu theo phiên chụp mà nhóm áp dụng.

Một số thuật ngữ huấn luyện được dùng xuyên suốt đồ án: một **epoch** là một lượt mô hình học hết toàn bộ tập train; một **batch** là nhóm ảnh được đưa vào mô hình cùng lúc trong một bước cập nhật tham số (đồ án dùng batch 16); **seed** là giá trị khởi tạo bộ sinh số ngẫu nhiên, quyết định trọng số khởi tạo, thứ tự ảnh và các phép biến đổi ngẫu nhiên khi huấn luyện, nên cùng một cấu hình huấn luyện với seed khác nhau cho ra các mô hình hơi khác nhau. Trong các bảng của báo cáo, train, val và test là tên ngắn của tập huấn luyện, tập kiểm định và tập kiểm tra ở trên.

Học sâu (deep learning) là một nhánh của học máy, dùng mạng nơ-ron nhiều lớp để tự học cách biểu diễn dữ liệu qua nhiều cấp độ trừu tượng. Mỗi nơ-ron nhân tạo tính tổng có trọng số của các đầu vào, cộng thêm hệ số điều chỉnh (bias), rồi đưa qua một hàm kích hoạt phi tuyến như ReLU hoặc sigmoid. Nhiều nơ-ron xếp thành lớp, nhiều lớp nối tiếp nhau tạo thành mạng nơ-ron nhiều lớp (multilayer perceptron, MLP). Mạng được huấn luyện bằng thuật toán lan truyền ngược (backpropagation): tính gradient của hàm mất mát theo từng trọng số, đi ngược từ lớp ra về lớp vào, rồi cập nhật trọng số theo hướng làm giảm mất mát.

Với ảnh, điểm khác biệt quan trọng của học sâu so với học máy truyền thống là không cần thiết kế đặc trưng bằng tay. Các phương pháp cũ như HOG kết hợp SVM yêu cầu chuyên gia chọn trước đặc trưng cần trích (hướng cạnh, biểu đồ gradient). Mạng học sâu tự học đặc trưng từ dữ liệu: các lớp đầu học được cạnh và góc, các lớp giữa học được bộ phận như đầu, tay, các lớp sâu học được cả đối tượng.

### 1.4.2 Mạng nơ-ron tích chập

Nếu dùng mạng MLP thông thường cho ảnh, mỗi nơ-ron của lớp đầu tiên phải nối với tất cả điểm ảnh. Với ảnh màu 640×480, mỗi nơ-ron có gần một triệu trọng số, quá lớn để huấn luyện. Mạng nơ-ron tích chập (convolutional neural network, CNN) giải quyết vấn đề này nhờ ba ý tưởng [3]:

- **Kết nối cục bộ (sparse interactions):** mỗi nơ-ron chỉ nhìn một vùng nhỏ của ảnh, ví dụ 3×3 điểm ảnh, gọi là trường tiếp nhận.

- **Chia sẻ trọng số (parameter sharing):** cùng một bộ lọc nhỏ (kernel) được trượt qua toàn bộ ảnh. Một bộ lọc phát hiện cạnh dọc dùng được ở mọi vị trí, nên số tham số không phụ thuộc kích thước ảnh.

- **Tính đồng biến với phép dịch (equivariance to translation):** khi đối tượng dịch chuyển trong ảnh, đặc trưng tương ứng cũng dịch chuyển theo, nên cùng một bộ lọc nhận ra đặc trưng của người ở mọi vị trí trong khung hình, và vị trí của đặc trưng trên bản đồ đặc trưng cho biết người đang ở đâu.

Phép tích chập hai chiều tính tại mỗi vị trí tổng các tích giữa bộ lọc và vùng ảnh tương ứng. Một lớp tích chập có nhiều bộ lọc, mỗi bộ lọc cho ra một bản đồ đặc trưng (feature map). Sau lớp tích chập thường có hàm kích hoạt phi tuyến và lớp gộp (pooling), ví dụ lấy giá trị lớn nhất trong mỗi ô 2×2. Lớp gộp làm giảm kích thước bản đồ đặc trưng và giúp mạng ít nhạy với những dịch chuyển nhỏ. Trong các mạng hiện đại, việc giảm kích thước thường được thực hiện bằng tích chập với bước nhảy (stride) bằng 2. Hình 1.3 minh họa cấu trúc cơ bản này.

*Hình 1.3: Cấu trúc cơ bản của mạng nơ-ron tích chập*

Xếp chồng nhiều lớp tích chập, kích thước không gian của bản đồ đặc trưng giảm dần trong khi số kênh tăng dần. Lớp càng sâu thì trường tiếp nhận càng rộng và đặc trưng càng mang tính ngữ nghĩa. Phần mạng làm nhiệm vụ trích đặc trưng này gọi là **xương sống** (backbone), và là thành phần chung của hầu hết các mô hình thị giác máy tính hiện nay, kể cả YOLO.

### 1.4.3 Bài toán phát hiện đối tượng và chỉ số đánh giá

Thị giác máy tính có ba bài toán cơ bản với mức độ chi tiết tăng dần (Hình 1.4):

- **Phân loại ảnh (image classification):** trả lời ảnh chứa gì, cho một nhãn cho cả ảnh.

- **Phát hiện đối tượng (object detection):** trả lời có những đối tượng nào và ở đâu. Mỗi đối tượng được khoanh bằng một hộp bao (bounding box) chữ nhật, kèm nhãn lớp và độ tin cậy.

- **Phân đoạn (segmentation):** xác định từng điểm ảnh thuộc đối tượng nào.

*Hình 1.4: Phân loại ảnh, phát hiện đối tượng và phân đoạn*

Hệ thống của đồ án cần biết người đứng ở khu nào trong khung hình, nên phải dùng phát hiện đối tượng. Mỗi kết quả phát hiện gồm tọa độ hộp bao (x1, y1, x2, y2), lớp “người” và độ tin cậy từ 0 đến 1. Chỉ những kết quả có độ tin cậy lớn hơn một ngưỡng tin cậy chọn trước mới được giữ lại.

IoU (Intersection over Union). Để biết một hộp dự đoán có khớp với hộp nhãn đúng hay không, người ta dùng tỷ lệ giữa diện tích phần giao và diện tích phần hợp của hai hộp (Hình 1.5):

*IoU = diện tích (A ∩ B) / diện tích (A ∪ B)* (1.1)

IoU bằng 1 khi hai hộp trùng khít, bằng 0 khi không giao nhau. Một dự đoán được tính là đúng (true positive, TP) khi IoU với một hộp nhãn chưa được ghép vượt một ngưỡng, thường là 0,5, và đúng lớp. Dự đoán không khớp hộp nhãn nào là dự đoán sai (false positive, FP). Hộp nhãn không có dự đoán nào khớp là bỏ sót (false negative, FN).

*Hình 1.5: Minh họa IoU giữa hộp dự đoán và hộp nhãn*

Precision và recall. Từ số TP, FP, FN tính được hai chỉ số precision (1.2) và recall (1.3) [3]:

*Precision = TP / (TP + FP)* (1.2)

Precision cho biết trong các hộp mô hình báo là người, bao nhiêu phần đúng là người. Precision thấp nghĩa là nhiều báo nhầm.

*Recall = TP / (TP + FN)* (1.3)

Recall cho biết trong các người thật có trong ảnh, mô hình tìm ra được bao nhiêu phần. Recall thấp nghĩa là nhiều bỏ sót.

Hai chỉ số này đánh đổi với nhau qua ngưỡng tin cậy. Hạ ngưỡng thì mô hình giữ lại nhiều hộp hơn, recall tăng nhưng precision giảm; nâng ngưỡng thì ngược lại. Khi cần một con số chung, người ta dùng điểm F1, là trung bình điều hòa của hai chỉ số: F1 = 2 × Precision × Recall / (Precision + Recall). Với hệ thống cảnh báo xâm nhập, bỏ sót người nguy hiểm hơn báo nhầm một lần, nên nhóm ưu tiên recall; báo nhầm được hạn chế ở tầng sau bằng cơ chế cửa sổ thời gian. Ngưỡng tin cậy cho F1 cao nhất là ngưỡng cân bằng tốt nhất giữa báo nhầm và bỏ sót.

AP và mAP. Quét ngưỡng tin cậy từ cao xuống thấp sẽ được một đường cong precision–recall. Diện tích dưới đường cong này là độ chính xác trung bình (average precision, AP) của một lớp. Trung bình AP của các lớp là mAP (mean average precision). Hai cách tính thông dụng:

- mAP50: tính với ngưỡng IoU 0,5, tức chỉ cần hộp dự đoán khớp tương đối.

- mAP50-95: trung bình mAP ở 10 ngưỡng IoU từ 0,5 đến 0,95, bước 0,05. Chỉ số này khắt khe hơn, đòi hỏi hộp dự đoán ôm sát đối tượng.

Hệ thống của đồ án chỉ có một lớp “người”, nên mAP cũng chính là AP của lớp người.

Bộ dữ liệu COCO. Microsoft COCO (Common Objects in Context) [5] là bộ dữ liệu chuẩn cho bài toán phát hiện đối tượng, gồm hơn 200.000 ảnh có nhãn với 80 lớp đối tượng thường gặp, trong đó lớp “người” (person) mang số thứ tự 0. Phần lớn các mô hình phát hiện đối tượng hiện nay, kể cả YOLO, được huấn luyện sẵn trên COCO, và độ chính xác mAP50-95 trên tập kiểm định của COCO là thước đo thường dùng để so sánh các mô hình.

### 1.4.4 Học chuyển giao và tinh chỉnh mô hình

Huấn luyện một mạng học sâu từ đầu cần nhiều dữ liệu có nhãn và nhiều thời gian tính toán. Học chuyển giao (transfer learning) tận dụng một mô hình đã học trên một bộ dữ liệu lớn, như COCO, làm điểm xuất phát cho một bài toán mới [3]. Các lớp đầu của mạng đã học được đặc trưng chung như cạnh, góc, kết cấu, dùng lại được cho hầu hết bài toán ảnh; chỉ cần điều chỉnh mạng cho phù hợp với dữ liệu mới.

Tinh chỉnh (fine-tuning) là tiếp tục huấn luyện mô hình đã học sẵn trên bộ dữ liệu của bài toán mới, thường với số vòng huấn luyện ít hơn. Có thể cập nhật toàn bộ trọng số, hoặc khóa (freeze) phần xương sống và chỉ huấn luyện các lớp sau. Khi bộ dữ liệu của bài toán mới nhỏ, tinh chỉnh từ mô hình đã học sẵn là cách làm thường được chọn thay cho huấn luyện từ đầu.

Khi dữ liệu ít, tăng cường dữ liệu (data augmentation) giúp mô hình tổng quát hóa tốt hơn: mỗi lần đưa ảnh vào huấn luyện, ảnh được biến đổi ngẫu nhiên như lật ngang, thay đổi độ sáng, màu sắc, phóng to thu nhỏ, cắt ghép, trong khi nhãn được biến đổi tương ứng. Mô hình vì thế thấy nhiều biến thể hơn số ảnh thật sự có.

Trong đồ án, mô hình YOLO11n đã học trên COCO phát hiện người khá tốt trong điều kiện bình thường, nhưng có thể bỏ sót ở các điều kiện đặc thù của hiện trường như người ở xa, bị đồ vật che một phần, quay lưng ở mép khung, cúi hoặc ngồi. Nhóm dùng tinh chỉnh với dữ liệu chụp tại hiện trường để cải thiện các trường hợp này.

## 1.5 Mô hình YOLO

### 1.5.1 Nguyên lý phát hiện một giai đoạn

Các phương pháp phát hiện đối tượng bằng học sâu chia thành hai nhóm.

Phát hiện hai giai đoạn (two-stage), tiêu biểu là họ R-CNN và Faster R-CNN. Giai đoạn một đề xuất các vùng có khả năng chứa đối tượng; giai đoạn hai phân loại và tinh chỉnh hộp bao cho từng vùng. Cách này cho độ chính xác cao nhưng chậm, vì mỗi ảnh phải xử lý hàng trăm vùng đề xuất.

Phát hiện một giai đoạn (one-stage), tiêu biểu là YOLO và SSD. Mạng nhìn toàn bộ ảnh một lần và dự đoán trực tiếp tất cả hộp bao cùng lớp của chúng trong một lượt lan truyền thuận. Tên YOLO, viết tắt của “You Only Look Once”, nói lên đúng ý tưởng này. Phiên bản YOLO đầu tiên do Joseph Redmon và cộng sự công bố năm 2016 [6]. Ảnh được chia thành lưới S×S ô; ô nào chứa tâm của đối tượng thì ô đó chịu trách nhiệm dự đoán đối tượng, gồm tọa độ hộp bao, độ tin cậy và xác suất các lớp. Vì cả mạng chỉ chạy một lần, YOLO nhanh hơn nhiều so với các phương pháp hai giai đoạn và có thể chạy theo thời gian thực. Hình 1.6 so sánh hai cách tiếp cận.

*Hình 1.6: So sánh phát hiện hai giai đoạn và một giai đoạn*

Các phiên bản YOLO sau này giữ nguyên ý tưởng một giai đoạn nhưng cải tiến dần kiến trúc. Một mô hình YOLO hiện đại gồm ba phần:

- **Xương sống (backbone):** mạng tích chập trích đặc trưng từ ảnh, cho ra bản đồ đặc trưng ở nhiều độ phân giải.

- **Cổ (neck):** kết hợp đặc trưng từ nhiều tầng khác nhau, theo hướng từ trên xuống và từ dưới lên (cấu trúc kiểu FPN, PAN). Đặc trưng độ phân giải cao giữ chi tiết vị trí, đặc trưng độ phân giải thấp mang ngữ nghĩa; kết hợp hai loại giúp phát hiện được cả đối tượng lớn và đối tượng nhỏ.

- **Đầu (head):** dự đoán hộp bao và lớp ở nhiều tỷ lệ. Với ảnh đầu vào 640 điểm ảnh, đầu dự đoán thường làm việc trên ba lưới có bước 8, 16 và 32 điểm ảnh, tương ứng 80×80, 40×40 và 20×20 ô, lần lượt phụ trách đối tượng nhỏ, vừa và lớn.

Các phiên bản đầu dùng **hộp neo** (anchor box), tức một số hình dạng hộp định sẵn mà mạng chỉ dự đoán độ lệch so với chúng (Hình 1.7). Từ YOLOv8, Ultralytics chuyển sang cách **không dùng hộp neo** (anchor-free): mỗi ô dự đoán trực tiếp khoảng cách từ tâm ô tới bốn cạnh của hộp bao. Đầu dự đoán cũng được tách đôi (decoupled head), một nhánh cho vị trí hộp, một nhánh cho lớp, giúp mỗi nhánh học tốt hơn nhiệm vụ của mình.

*Hình 1.7: Minh họa ô lưới, hộp neo và hộp dự đoán*

Triệt tiêu không cực đại (non-maximum suppression, NMS). Vì mỗi đối tượng có thể được nhiều ô dự đoán cùng lúc, đầu ra thô của YOLO chứa nhiều hộp chồng lấn lên một đối tượng. Bước NMS sắp xếp các hộp theo độ tin cậy giảm dần, giữ hộp cao nhất, loại bỏ các hộp còn lại có IoU với nó vượt một ngưỡng, rồi lặp lại với các hộp chưa xét. Kết quả là mỗi đối tượng còn lại một hộp (Hình 1.8).

*Hình 1.8: Kết quả phát hiện người trước và sau bước NMS*

### 1.5.2 YOLO11 và lý do chọn bản n

YOLO11 là thế hệ mô hình do Ultralytics phát hành tháng 9 năm 2024, kế thừa YOLOv8 [7]. Theo tệp cấu hình kiến trúc của Ultralytics, YOLO11 thay khối C2f trong xương sống và cổ bằng khối C3k2 nhẹ hơn, thêm khối C2PSA có cơ chế chú ý không gian (spatial attention) sau khối gộp SPPF, và giữ đầu dự đoán tách đôi không dùng hộp neo. Theo công bố của Ultralytics, các thay đổi này giúp YOLO11 đạt độ chính xác ngang hoặc cao hơn YOLOv8 với số tham số ít hơn.

YOLO11 có năm kích cỡ: n (nano), s (small), m (medium), l (large) và x (extra large). Các bản dùng chung kiến trúc nhưng khác nhau về độ sâu (số khối) và độ rộng (số kênh). Bản càng lớn càng chính xác nhưng càng chậm. Bảng 1.5 ghi độ chính xác và khối lượng tính của năm kích cỡ.

*Bảng 1.5: Các kích cỡ mô hình YOLO11 phát hiện đối tượng (theo số liệu Ultralytics công bố, ảnh 640 điểm ảnh, tập kiểm định COCO) [7]*

| **Mô hình** | **mAP50-95** | **Số tham số (triệu)** | **Khối lượng tính (GFLOPs)** |
| --- | --- | --- | --- |
| YOLO11n | 39,5 | 2,6 | 6,5 |
| YOLO11s | 47,0 | 9,4 | 21,6 |
| YOLO11m | 51,5 | 20,1 | 68,1 |
| YOLO11l | 53,4 | 25,3 | 87,2 |
| YOLO11x | 54,7 | 56,9 | 195,3 |

Hình 1.9 là biểu đồ do Ultralytics công bố, so sánh độ chính xác mAP50-95 trên tập kiểm định COCO và thời gian xử lý một ảnh trên GPU T4 của YOLO11 với các họ mô hình trước đó. Ở cùng thời gian xử lý, YOLO11 cho độ chính xác cao hơn; bản n nằm ở đầu trái của đường cong, là bản nhanh nhất.

*Hình 1.9: So sánh độ chính xác và tốc độ của YOLO11 với các mô hình khác [7]*

Raspberry Pi 4 không có bộ tăng tốc học sâu, mọi phép tính chạy trên CPU. Khối lượng tính của YOLO11s đã gấp hơn ba lần YOLO11n, nên chỉ bản n mới đạt được tốc độ đủ cho hệ thống cảnh báo. Ngoài ra, nhóm giảm kích thước ảnh đầu vào từ 640 xuống 320 điểm ảnh. Khối lượng tính của mạng tích chập tỷ lệ với số điểm ảnh, nên ảnh 320 cần khoảng một phần tư khối lượng tính so với ảnh 640. Đổi lại, đối tượng nhỏ, như người đứng xa, chiếm ít điểm ảnh hơn và khó phát hiện hơn. Đây là một lý do nhóm tinh chỉnh mô hình cho trường hợp người ở xa.

Mô hình YOLO11 được cung cấp qua thư viện Python Ultralytics, gồm sẵn các chức năng huấn luyện, đánh giá, suy luận và xuất mô hình sang nhiều định dạng. Khi chỉ cần phát hiện người, có thể giữ nguyên mô hình 80 lớp của COCO và lọc lấy lớp số 0, hoặc tinh chỉnh thành mô hình một lớp.

### 1.5.3 Triển khai trên thiết bị biên: định dạng NCNN

Mô hình huấn luyện bằng PyTorch được lưu ở định dạng riêng của PyTorch. Chạy trực tiếp định dạng này trên Raspberry Pi được nhưng chậm, vì PyTorch được tối ưu chủ yếu cho máy tính có GPU và CPU x86. Để chạy nhanh trên thiết bị biên, mô hình thường được chuyển sang một định dạng và một bộ chạy (inference engine) chuyên cho phần cứng đích, như ONNX Runtime, TensorFlow Lite, OpenVINO hay NCNN.

NCNN là bộ chạy mạng nơ-ron mã nguồn mở do Tencent phát triển, công bố năm 2017, viết bằng C++ và nhắm tới điện thoại di động, thiết bị nhúng. NCNN có một số đặc điểm phù hợp với Raspberry Pi:

- Không phụ thuộc thư viện bên thứ ba, kích thước nhỏ.

- Tối ưu cho CPU ARM bằng tập lệnh NEON (xử lý song song nhiều dữ liệu trong một lệnh), hỗ trợ chạy đa luồng trên nhiều nhân.

- Quản lý bộ nhớ chặt chẽ, phù hợp với thiết bị RAM hạn chế.

Một mô hình NCNN gồm hai tệp: một tệp mô tả cấu trúc mạng dưới dạng văn bản và một tệp chứa trọng số. Thư viện Ultralytics xuất trực tiếp mô hình sang NCNN với kích thước ảnh đầu vào 320 điểm ảnh, tạo ra một thư mục chứa hai tệp trên. Thư mục này được nạp lại bằng chính thư viện Ultralytics, nên chương trình trên Raspberry Pi gọi suy luận giống hệt như với mô hình PyTorch, chỉ đổi đường dẫn mô hình. Hướng dẫn triển khai trên Raspberry Pi của Ultralytics khuyến nghị NCNN vì cho tốc độ suy luận tốt nhất trong các định dạng được thử trên thiết bị này, nên nhóm chọn NCNN. Tốc độ thực tế trên Raspberry Pi của nhóm được đo để kiểm chứng yêu cầu về hiệu năng trên Raspberry Pi.

## 1.6 Nền tảng phần cứng

### 1.6.1 Raspberry Pi 4

Raspberry Pi 4 là một máy tính một bo mạch nhỏ gọn, có khả năng chạy các hệ điều hành dựa trên Linux và được sử dụng rộng rãi trong học tập, nghiên cứu cũng như phát triển các hệ thống nhúng. Raspberry Pi chạy hệ điều hành Linux đầy đủ, thường là Raspberry Pi OS dựa trên Debian, và lập trình được bằng Python [8]. Nhờ vậy, trên Raspberry Pi dùng được các thư viện như trên máy tính để bàn, gồm OpenCV và PyTorch.

Về phần cứng, Raspberry Pi 4 được trang bị bộ xử lý đa nhân, bộ nhớ RAM, cổng Gigabit Ethernet, kết nối Wi-Fi và nhiều giao diện mở rộng. Phiên bản Raspberry Pi 4 Model B, ra mắt năm 2019, có các thông số chính như Bảng 1.6.

*Bảng 1.6: Thông số chính của Raspberry Pi 4 Model B*

| **Thành phần** | **Thông số** |
| --- | --- |
| Bộ xử lý | Broadcom BCM2711, 4 nhân ARM Cortex-A72 64 bit |
| Xung nhịp | 1,5 GHz trên các bo đời đầu; 1,8 GHz trên các bo đời sau (bo của nhóm chạy 1.800 MHz) |
| RAM | 1, 2, 4 hoặc 8 GB LPDDR4 tùy phiên bản (bo của nhóm có 4 GB) |
| Kết nối mạng | Gigabit Ethernet; WiFi 802.11ac băng tần 2,4 GHz và 5 GHz; Bluetooth 5.0 |
| Cổng USB | 2 cổng USB 3.0, 2 cổng USB 2.0 |
| Hiển thị | 2 cổng micro-HDMI |
| GPIO | Đầu cắm 40 chân |
| Lưu trữ | Khe thẻ microSD |
| Nguồn | 5 V qua cổng USB-C, khuyến nghị bộ nguồn 3 A |

Với đồ án, Raspberry Pi 4 có ba ưu điểm. CPU 4 nhân 64 bit đủ mạnh để chạy mô hình YOLO bản nhỏ ở vài ảnh/giây. Cổng USB 3.0 nhận camera trực tiếp. WiFi tích hợp cho phép kết nối vào mạng nội bộ cùng với trạm cảnh báo mà không cần thêm mô-đun. Nhược điểm chính là CPU nóng lên nhanh khi chạy liên tục với tải cao; khi nhiệt độ vượt ngưỡng, Raspberry Pi tự hạ xung nhịp để bảo vệ chip, làm giảm tốc độ xử lý. Vì vậy hệ thống bắt buộc dùng tản nhiệt và quạt, và nhóm theo dõi cờ hạ xung trong mọi lần đo.

### 1.6.2 ESP32

ESP32 là dòng vi điều khiển hệ thống trên chip (SoC) của hãng Espressif Systems, tích hợp sẵn WiFi và Bluetooth, được dùng phổ biến cho các dự án IoT nhờ giá thành thấp và cộng đồng hỗ trợ lớn [9]. Bảng 1.7 ghi thông số chính theo tài liệu kỹ thuật của Espressif [10] và Hình 1.10 là ảnh của module ESP-32S (hãng Ai-Thinker, chip ESP32-D0WDQ6) mà đồ án dùng.

*Bảng 1.7: Thông số chính của ESP32 (module ESP-32S, chip ESP32-D0WDQ6)*

| **Thành phần** | **Thông số** |
| --- | --- |
| Bộ xử lý | Xtensa LX6 2 nhân 32 bit, xung nhịp tới 240 MHz |
| Bộ nhớ | 520 KB SRAM; module ESP-32S có 4 MB bộ nhớ flash |
| Kết nối không dây | WiFi 802.11 b/g/n băng tần 2,4 GHz; Bluetooth 4.2 và Bluetooth Low Energy |
| Ngoại vi | GPIO, ADC 12 bit, DAC, PWM, UART, SPI, I2C, touch |
| Điện áp hoạt động | 3,3 V |

*Hình 1.10: Module ESP-32S dùng trong trạm cảnh báo*

Firmware của trạm cảnh báo được viết bằng Arduino framework, cách lập trình ESP32 phổ biến bên cạnh bộ công cụ ESP-IDF của Espressif. Nhóm dùng Arduino framework trên nền PlatformIO vì mã ngắn gọn hơn và dùng được sẵn hai thư viện đồ án cần là PubSubClient cho MQTT và ArduinoJson cho định dạng JSON.

Khi thiết kế mạch trạm cảnh báo, nhóm dựa trên một số đặc điểm phần cứng của ESP32. Mức logic của ESP32 là 3,3 V [10] nên LED, nút bấm và màn hình trên bo đều dùng nguồn 3,3 V từ IC ổn áp. Chân GPIO chỉ cấp được dòng nhỏ, đủ cho LED, nên còi 5 V được đóng cắt qua transistor Q1. Hai nút SW1, SW2 nối vào GPIO34 và GPIO35, là các chân chỉ dùng làm đầu vào và không có điện trở kéo lên bên trong, nên có thêm điện trở kéo lên ngoài R7, R8. Chân GPIO0 quyết định chế độ nạp chương trình lúc khởi động nên được kéo lên bằng R3 và nối với nút FLASH.

Trong hệ thống, ESP32 không cần năng lực tính toán lớn. Trạm cảnh báo chỉ nhận trạng thái từ Raspberry Pi qua MQTT, bật đèn và còi tương ứng, đọc nút bấm và gửi xác nhận. ESP32 phù hợp cho vai trò này nhờ có WiFi tích hợp, đủ chân cho 3 đèn, 1 còi, 4 nút, khởi động nhanh và tiêu thụ ít điện năng.

### 1.6.3 Camera USB

Camera USB (webcam) là loại camera phổ thông, nối với máy tính qua cổng USB. Phần lớn camera loại này tuân theo chuẩn USB Video Class (UVC), nên được Linux nhận trực tiếp qua trình điều khiển V4L2 (Video4Linux2) mà không cần cài thêm. Chúng thường hỗ trợ hai định dạng xuất ảnh: YUYV không nén và MJPEG nén theo từng khung hình. Ở cùng độ phân giải, định dạng MJPEG cho số khung hình mỗi giây cao hơn với băng thông USB thấp hơn.

Đồ án dùng một camera USB phổ thông ở chế độ MJPEG, 640×480, 30 khung hình/giây, phơi sáng tự động. Độ phân giải 640×480 là đủ vì ảnh sẽ được thu về 320 điểm ảnh trước khi đưa vào YOLO. Camera có thông số chống nhấp nháy theo tần số điện lưới; ở Việt Nam điện lưới 50 Hz nên thông số này được đặt ở 50 Hz để tránh sọc sáng tối dưới đèn huỳnh quang. Hạn chế của camera phổ thông là góc nhìn hẹp và chất lượng ảnh giảm khi thiếu sáng, nên đồ án giới hạn trong điều kiện có đủ ánh sáng.

### 1.6.4 Vai trò từng thiết bị trong hệ thống

Bảng 1.8 tóm tắt vai trò của từng thiết bị theo các lớp IoT ở Hình 1.1.

*Bảng 1.8: Vai trò của từng thiết bị trong hệ thống*

| **Thiết bị** | **Lớp IoT** | **Vai trò** |
| --- | --- | --- |
| Camera | Thiết bị (cảm nhận) | Thu hình khu vực giám sát, gửi về Raspberry Pi qua USB |
| Raspberry Pi 4 | Xử lý tại biên | Chạy YOLO phát hiện người, xác định khu, giữ trạng thái xâm nhập và trạng thái quan sát, lưu trạng thái, chạy broker MQTT |
| Router WiFi | Mạng | Kết nối Raspberry Pi và ESP32 trong mạng nội bộ, không cần Internet |
| Trạm cảnh báo (ESP32 cùng đèn, còi, nút) | Thiết bị (chấp hành) và ứng dụng | Bật đèn, còi theo trạng thái Raspberry Pi gửi; nhận nút bấm xác nhận của người trực và gửi về Raspberry Pi |

Sự phân chia này đặt toàn bộ phần tính toán nặng và toàn bộ trạng thái trên Raspberry Pi, còn trạm cảnh báo chỉ làm theo. Cách phân chia giúp logic của hệ thống nằm ở một nơi, dễ kiểm thử, và trạm cảnh báo có thể thay thế mà không ảnh hưởng tới phần phát hiện.

## 1.7 Kết luận chương 1

Chương 1 đã trình bày nền tảng lý thuyết và công nghệ của đồ án. Camera giám sát truyền thống phụ thuộc vào người theo dõi, còn giải pháp xử lý trên đám mây phụ thuộc vào Internet và đưa hình ảnh ra ngoài; xử lý học sâu tại biên khắc phục được cả hai, với điều kiện chọn được mô hình đủ nhẹ. Về truyền thông, MQTT với mô hình xuất bản/đăng ký, các mức QoS, bản tin giữ lại, di chúc và keep-alive đáp ứng nhu cầu đẩy cảnh báo tức thời, nhận xác nhận và phát hiện thiết bị mất kết nối. Về phát hiện, mạng nơ-ron tích chập và mô hình một giai đoạn YOLO cho phép phát hiện người theo thời gian thực; YOLO, chạy bằng NCNN, là lựa chọn phù hợp với CPU của Raspberry Pi, và có thể tinh chỉnh bằng học chuyển giao cho điều kiện hiện trường. Raspberry Pi, ESP32 và camera lần lượt đảm nhận vai trò xử lý tại biên, trạm cảnh báo và thiết bị thu hình.

# CHƯƠNG 2: XÂY DỰNG HỆ THỐNG HỌC SÂU GIÁM SÁT PHÁT HIỆN NGƯỜI XÂM NHẬP VÀ CẢNH BÁO TRÊN NỀN TẢNG RASPBERRY PI VÀ ESP32

Chương này đi vào thiết kế cụ thể của hệ thống, dựa trên các kiến thức nền về giao thức MQTT, mô hình YOLO và hai nền tảng phần cứng Raspberry Pi, ESP32. Nhóm bắt đầu từ yêu cầu, sau đó dựng kiến trúc tổng thể, rồi lần lượt mô tả từng khối: thu ảnh và phát hiện người trên Raspberry Pi, dữ liệu và quy trình tinh chỉnh mô hình, quản lý trạng thái sự kiện, giao tiếp MQTT và trạm cảnh báo.

## 2.1 Phân tích yêu cầu

### 2.1.1 Kịch bản sử dụng và tác nhân

Hệ thống phục vụ một tình huống cụ thể: một phòng hoặc một khu vực trong nhà có một phần không gian không cho phép người vào, ví dụ góc để tủ hồ sơ hoặc lối ra cửa sổ. Một camera đặt cố định quan sát cả khu vực. Người trực ngồi ở bàn riêng, có thể không nhìn màn hình camera, nên cần một thiết bị báo động đặt ngay trên bàn: đèn sáng, còi kêu khi có người bước vào khu cấm, và một nút bấm để xác nhận đã biết.

Hệ thống có ba tác nhân:

- Người đi vào khu vực quan sát. Đây là đối tượng mà camera cần phát hiện. Người này có thể đi thẳng, đi chéo, quay lưng, cúi, ngồi sau đồ vật hoặc chỉ lộ một phần cơ thể ở mép khung hình.

- Người trực. Người trực nhận cảnh báo từ trạm cảnh báo và bấm nút xác nhận. Người trực không cần thao tác gì trên máy tính.

- Người vận hành. Người vận hành lắp đặt camera, chọn khu cấm trong file cấu hình, bật hoặc tắt chương trình trên Raspberry Pi. Hệ thống không có chế độ canh gác riêng: chương trình đang chạy nghĩa là đang canh gác, muốn ngừng canh thì dừng chương trình.

Toàn bộ hệ thống chạy trong mạng WiFi nội bộ. Hình ảnh không rời khỏi Raspberry Pi, bản tin cảnh báo chỉ đi qua router tới ESP32, nên hệ thống vẫn hoạt động khi mất Internet.

### 2.1.2 Yêu cầu chức năng

*Bảng 2.1: Yêu cầu chức năng của hệ thống*

| **Yêu cầu** | **Mô tả** |
| --- | --- |
| Phát hiện người ngay trên Raspberry Pi | Đọc hình liên tục từ camera, luôn xử lý ảnh mới nhất, tự mở lại camera khi mất kết nối; phát hiện người trong ảnh bằng YOLO chạy ngay trên Raspberry Pi, không gửi ảnh ra ngoài |
| Báo động xâm nhập theo khu cấm | Chia khung hình thành 4 khu dọc, khu cấm được chọn trong cấu hình; chỉ báo động khi có đủ bằng chứng có người trong khu cấm trong một khoảng thời gian, không báo theo một ảnh đơn lẻ |
| Giám sát camera | Phát hiện khi camera không quan sát được (mất hình, bị che, Raspberry Pi xử lý quá chậm) và phát cảnh báo quan sát riêng |
| Cảnh báo và xác nhận tại trạm cảnh báo | Raspberry Pi gửi trạng thái và sự kiện tới trạm cảnh báo qua MQTT, trạm bật đèn, còi theo bảng ưu tiên; người trực bấm nút để xác nhận, một lần bấm xác nhận mọi cảnh báo đang hiển thị lúc bấm; trạm tự phát hiện mất tín hiệu từ Raspberry Pi và báo cho người trực |

### 2.1.3 Yêu cầu phi chức năng

Các yêu cầu phi chức năng được viết thành chỉ tiêu có thể đo. Cột cuối của Bảng 2.2 cho biết nhóm kiểm chứng từng chỉ tiêu bằng cách nào.

*Bảng 2.2: Yêu cầu phi chức năng và cách kiểm chứng*

| **Yêu cầu** | **Chỉ tiêu** | **Cách kiểm chứng** |
| --- | --- | --- |
| Cảnh báo nhanh và ít báo nhầm | 95% số lần thử có độ trễ từ lúc người bước vào khu cấm tới lúc còi kêu dưới 2 giây; đo được số lần báo động giả mỗi giờ khi chạy liên tục | Quay video 30 khung hình/giây thấy cả vạch khu cấm và đèn của trạm cảnh báo, đọc từng khung để lấy thời điểm; chạy liên tục nhiều giờ, đối chiếu từng sự kiện với người trực |
| Tinh chỉnh mô hình | Sau tinh chỉnh, recall tăng trên các điều kiện quan sát khó, cảnh bình thường không giảm | So mô hình gốc và mô hình tinh chỉnh trên tập test |
| Hiệu năng trên Raspberry Pi | Xử lý tối thiểu 4 ảnh/giây, không bị hạ xung khi chạy lâu | Ghi lại tốc độ xử lý (ảnh/giây), CPU, RAM, nhiệt độ và cờ hạ xung trong suốt thời gian chạy |
| Hoạt động ổn định khi có sự cố | Xử lý đúng 7 kịch bản sự cố; lưu trạng thái mỗi lần thay đổi, khởi động lại thì khôi phục cảnh báo chưa xác nhận, mất điện bất kỳ lúc nào không làm hỏng dữ liệu trạng thái; vẫn cảnh báo khi không có Internet; tự chạy lại khi chương trình bị dừng hoặc bị treo | Thử 7 kịch bản trên phần cứng thật, có log; rút dây WAN của router; dừng và làm treo chương trình chạy dưới dạng dịch vụ; kiểm thử tự động |

Mức 4 ảnh/giây trong yêu cầu về hiệu năng không được chọn tùy ý. Mức này được suy ra từ tham số cửa sổ thời gian: cửa sổ dài 2 giây cần ít nhất 8 ảnh mới được kết luận, tức Pi phải xử lý được ít nhất 8 / 2 = 4 ảnh mỗi giây.

## 2.2 Kiến trúc tổng thể

### 2.2.1 Sơ đồ khối và các thành phần

Hệ thống gồm bốn thiết bị: camera Logitech C270, Raspberry Pi 4, router WiFi và trạm cảnh báo dùng ESP32. Hình 2.1 cho thấy cách chúng nối với nhau.

*Hình 2.1: Sơ đồ khối tổng thể hệ thống*

Camera cắm vào Raspberry Pi qua cổng USB. Mọi xử lý hình ảnh diễn ra trên Pi: đọc camera, chạy YOLO, xét khu cấm, giữ trạng thái và lưu file. Broker MQTT Mosquitto cũng chạy ngay trên Pi. Pi và trạm cảnh báo cùng nối vào một router WiFi; router chỉ làm nhiệm vụ chuyển gói tin trong mạng nội bộ, không cần nối Internet. Laptop chỉ dùng khi phát triển, thử nghiệm và trình diễn: xem bản tin bằng MQTTX, đăng nhập SSH vào Pi và xem luồng hình từ camera.

Chương trình trên Pi được chia thành các mô-đun nhỏ, mỗi mô-đun một việc, để kiểm thử riêng được trên laptop mà không cần camera hay mạng.

*Bảng 2.3: Các mô-đun chương trình trên Raspberry Pi*

| **Mô-đun** | **Nhiệm vụ** |
| --- | --- |
| Đọc camera | Luồng riêng đọc camera, giữ ảnh mới nhất, tự mở lại khi lỗi |
| Phát hiện người | Chạy YOLO11n định dạng NCNN, trả danh sách người kèm tọa độ khung |
| Xác định khu | Xác định người thuộc khu nào, giữ cửa sổ T giây cho từng khu cấm |
| Trạng thái xâm nhập | Máy trạng thái xâm nhập |
| Quan sát camera | Đo độ chi tiết ảnh, máy trạng thái quan sát camera |
| Chọn đầu ra | Chọn đèn, còi theo bảng ưu tiên, tạo nội dung bản tin |
| Lưu trạng thái | Ghi và đọc file trạng thái an toàn khi mất điện |
| Giao tiếp MQTT | Kết nối broker, gửi bản tin trạng thái, sự kiện và heartbeat, nhận bản tin ACK |
| Luồng hình | Phát luồng hình có vẽ khu và khung người để xem trên laptop, bật hoặc tắt trong cấu hình |
| Báo tin cho systemd | Báo cho systemd khi chương trình đã sẵn sàng và gửi tín hiệu watchdog |
| Vòng lặp chính | Nối các mô-đun trên |

Các mô-đun có logic quyết định (xác định khu, trạng thái xâm nhập, quan sát camera, chọn đầu ra, lưu trạng thái, giao tiếp MQTT) và hàm vẽ của mô-đun luồng hình đều có kiểm thử tự động bằng pytest, tổng cộng 86 ca kiểm thử (kể cả 3 ca của mô-đun báo tin cho systemd), chạy trên laptop trong vài giây.

### 2.2.2 Luồng dữ liệu

Hệ thống có ba luồng dữ liệu chính.

*Hình 2.2: Ba luồng dữ liệu: phát hiện và cảnh báo, xác nhận, heartbeat*

Luồng phát hiện và cảnh báo. Luồng đọc camera giữ ảnh mới nhất. Vòng lặp chính lấy ảnh, kiểm tra ảnh có bị che không, đưa ảnh qua YOLO, rồi ghi kết quả có người hay không vào cửa sổ của từng khu cấm. Khi cửa sổ đủ bằng chứng, máy trạng thái xâm nhập mở sự kiện mới. Pi ghi trạng thái ra file trước, sau đó mới gửi bản tin sự kiện và bản tin trạng thái lên broker. Trạm cảnh báo nhận bản tin trạng thái và bật đèn đỏ nháy, còi kêu.

Luồng xác nhận. Người trực bấm nút. Trạm cảnh báo tắt còi ngay tại chỗ, ghi lại các mã sự kiện đang chờ xác nhận và gửi bản tin ACK mỗi giây. Pi nhận bản tin ACK, chuyển sự kiện sang trạng thái Đã xác nhận, ghi file, rồi gửi lại bản tin trạng thái có mã vừa xác nhận trong trường acked. Trạm cảnh báo thấy mã của mình trong trường acked thì ngừng gửi lặp.

Luồng heartbeat. Cứ 2 giây vòng lặp chính gửi một bản tin heartbeat. Trạm cảnh báo không nhận được heartbeat trong 6 giây (tức 3 nhịp) thì coi như mất tín hiệu từ Pi và tự báo cho người trực. Heartbeat được gửi từ chính vòng lặp xử lý ảnh, không phải từ một luồng riêng. Nhờ vậy, nếu vòng lặp bị treo thì heartbeat cũng ngừng, trạm cảnh báo biết ngay.

### 2.2.3 Lựa chọn công nghệ

*Bảng 2.4: Lựa chọn công nghệ và phương án thay thế*

| **Thành phần** | **Lựa chọn** | **Phương án thay thế** | **Lý do chọn** |
| --- | --- | --- | --- |
| Thiết bị xử lý | Raspberry Pi 4 | Jetson Nano, máy tính mini | Nhóm có sẵn, cộng đồng lớn, đủ chạy mô hình nhỏ ở vài ảnh/giây; Jetson mạnh hơn nhưng đắt và khó mua |
| Camera | Logitech C270 (USB) | Raspberry Pi Camera Module, camera IP | Có sẵn, cắm USB dùng ngay, dùng chung được trên laptop khi phát triển và thu dữ liệu |
| Mô hình | YOLO11n | YOLOv8n, YOLO26n | Bản nhỏ nhất của YOLO11, cân bằng tốc độ và độ chính xác khi triển khai trên phần cứng có sẵn |
| Định dạng chạy | NCNN | PyTorch, ONNX Runtime, TFLite | NCNN được viết cho CPU ARM của thiết bị di động; Ultralytics xuất trực tiếp được |
| Kích thước ảnh vào | 320 px | 640 px, 416 px | 320 px đủ nhanh để đạt yêu cầu về hiệu năng; ảnh lớn hơn chính xác hơn với người ở xa nhưng chậm hơn nhiều |
| Giao thức | MQTT | HTTP, CoAP, WebSocket | Nhẹ, có QoS, retain, LWT sẵn trong giao thức, có thư viện cho cả Python và ESP32 |
| Broker | Mosquitto trên Pi | Broker công cộng (HiveMQ, EMQX Cloud) | Không cần Internet, không đưa dữ liệu ra ngoài |
| Trạm cảnh báo | ESP32 | Arduino Uno kèm module WiFi | Có WiFi tích hợp, đủ chân cho 3 đèn, còi và 4 nút |

## 2.3 Thu ảnh và phát hiện người trên Raspberry Pi

### 2.3.1 Luồng đọc camera và cấu hình camera

Camera xuất 30 ảnh mỗi giây, trong khi YOLO trên Pi chỉ xử lý được khoảng 7 ảnh mỗi giây. Nếu chương trình đọc camera và chạy YOLO tuần tự trong cùng một vòng lặp, các ảnh chưa đọc sẽ dồn lại trong bộ đệm của camera. Khi đó YOLO luôn xử lý ảnh cũ, và độ trễ tăng dần lên vài giây. Với hệ thống báo động, đây là lỗi nghiêm trọng vì người đã vào khu cấm mà hệ thống vẫn đang xem cảnh của mấy giây trước.

Nhóm giải quyết bằng một luồng riêng chỉ làm việc đọc camera (mô-đun đọc camera). Luồng này liên tục lấy ảnh nén ra khỏi bộ đệm, đánh số thứ tự cho mỗi ảnh, nhưng chỉ giải nén ảnh khi vòng lặp chính đang chờ ảnh. Cách này đỡ tốn CPU cho những ảnh không dùng tới. Việc lấy ảnh nén và việc giải nén được làm trong cùng một luồng vì OpenCV không đảm bảo an toàn khi hai luồng cùng dùng một đối tượng camera. Vòng lặp chính yêu cầu ảnh có số thứ tự lớn hơn ảnh vừa xử lý; nếu sau 2 giây vẫn không có ảnh mới thì yêu cầu trả về rỗng, và vòng lặp coi lượt đó là không nhìn được. Nhờ số thứ tự, một ảnh không bao giờ bị xử lý hai lần.

*Hình 2.3: Luồng đọc camera và vòng lặp chính trao đổi ảnh qua số thứ tự*

Cấu hình camera được ghi trong file cấu hình camera và áp lại mỗi lần mở camera, vì camera quên cấu hình khi bị rút ra cắm lại:

- Định dạng MJPEG, độ phân giải 640×480, 30 ảnh/giây.

- Tần số điện lưới 50 Hz, để giảm hiện tượng sọc nhấp nháy dưới đèn huỳnh quang. OpenCV không đặt được thông số này nên chương trình gọi một công cụ dòng lệnh của Linux để đặt.

- Phơi sáng để tự động. Đề tài không xét điều kiện thiếu sáng nên nhóm không khóa phơi sáng.

- Mở camera theo đường dẫn cố định gắn với mã nhận dạng của chính chiếc camera, thay vì theo số thứ tự thiết bị video. Số thứ tự thiết bị có thể đổi sau mỗi lần cắm lại, còn đường dẫn theo mã nhận dạng luôn trỏ đúng chiếc camera đó.

Khi việc lấy ảnh thất bại 30 lần liên tiếp, luồng đọc camera đóng camera và mở lại sau 2 giây; nếu không mở được thì thử lại mỗi 2 giây. Chương 3 kiểm tra cơ chế này bằng cách rút cáp camera rồi cắm lại.

Cùng một mô-đun camera được dùng cho cả chương trình chính lẫn công cụ thu dữ liệu, nên ảnh dùng để huấn luyện có đúng cấu hình như ảnh lúc chạy thật.

### 2.3.2 Mô-đun phát hiện YOLO11n NCNN 320 px

Mô-đun phát hiện người nạp mô hình YOLO11n đã xuất sang định dạng NCNN bằng thư viện Ultralytics [7]. Mỗi lần gọi, mô-đun đưa ảnh 640×480 vào hàm dự đoán của Ultralytics với ba thiết lập:

- Kích thước ảnh vào 320: Ultralytics tự thu ảnh về cạnh 320 điểm ảnh trước khi đưa vào mạng.

- Chỉ giữ lớp người (lớp số 0 trong bộ COCO).

- Ngưỡng tin cậy 0,25, bằng giá trị mặc định của Ultralytics khi dự đoán. Nhóm giữ giá trị này cho mọi thử nghiệm.

Kết quả trả về là danh sách người, mỗi người gồm tọa độ khung (x1, y1, x2, y2) trên ảnh gốc và độ tin cậy. Mô-đun tính thêm tâm ngang của khung, cx = (x1 + x2) / 2, để dùng cho việc xác định khu. Lần chạy đầu tiên của mô hình luôn chậm hơn hẳn các lần sau, nên mô-đun chạy thử một lần trên ảnh đen ngay khi nạp, để lần đầu này không rơi vào lúc hệ thống đang canh gác.

### 2.3.3 Vùng quan tâm dạng 4 khu dọc

Cách phổ biến để xét người có ở trong khu cấm hay không là vẽ một đa giác trên mặt sàn và kiểm tra điểm chân của người (cạnh dưới của khung) có nằm trong đa giác không. Cách này chỉ đúng khi camera nhìn thấy sàn ở chỗ người đứng. Trong bố trí của nhóm, camera đặt nằm ngang ở độ cao vừa đủ. Ước tính theo góc nhìn của camera, camera đặt ngang chỉ thấy sàn từ khoảng 5 m trở ra. Người đứng gần camera bị cắt mất phần chân, cạnh dưới của khung lúc đó chỉ là mép ảnh, nên cách dùng điểm chân đôi khi sẽ cho ra kết quả sai.

Vì vậy nhóm chia khung hình thành 4 dải dọc, đánh số khu 0 đến 3 từ trái sang phải. Ba mốc chia nằm ở hoành độ 160, 320 và 480 điểm ảnh trên ảnh rộng 640. Người thuộc khu nào được xét theo tâm ngang cx của khung: chương trình tìm vị trí của cx giữa các mốc bằng tìm kiếm nhị phân. Tâm ngang vẫn đúng khi người bị cắt chân hay bị đồ vật che đi phần dưới, miễn là YOLO còn thấy được người. File cấu hình khu chọn khu nào là khu cấm; cấu hình mặc định là khu 2 và 3 (Hình 2.4).

*Hình 2.4: Khung hình chia 4 khu dọc, khu 2 và 3 là khu cấm*

Chương trình kiểm tra cấu hình ngay khi khởi động và dừng lại nếu cấu hình sai: mốc không tăng dần, danh sách khu cấm rỗng, hoặc có khu cấm không tồn tại. Cấu hình sai mà chương trình vẫn chạy thì sẽ canh gác sai mà không ai biết, nên dừng sớm an toàn hơn.

Cách chia khu dọc có một giới hạn cần nói rõ: mỗi dải dọc ứng với một hướng nhìn từ camera, không phải một ô cố định trên sàn. Một người đứng ở khu 1 nhưng ở rất xa và một người đứng ngay trước camera có thể có cùng tâm ngang. Hệ thống phù hợp khi khu cấm chiếm một phía của căn phòng theo hướng nhìn của camera, như góc cửa sổ trong bố trí thử nghiệm.

### 2.3.4 Điều kiện xác định xâm nhập theo cửa sổ T giây

YOLO có lúc nhận nhầm một vật thành người trong một hai ảnh, và có lúc bỏ sót người trong một hai ảnh. Nếu báo động ngay khi một ảnh thấy người, hệ thống sẽ báo giả nhiều. Vì vậy nhóm chỉ kết luận sau khi xét một khoảng thời gian.

Mỗi khu cấm có một cửa sổ trượt dài T giây. Mỗi ảnh đã qua YOLO thêm vào cửa sổ một mẫu gồm thời điểm và giá trị đó là khu này có người hay không. Mẫu cũ hơn T giây bị bỏ ra. Gọi n là số ảnh trong cửa sổ và k là số ảnh thấy người. Cửa sổ cho một trong bốn kết luận, xét theo thứ tự:

1. Báo động (ALERT) khi k ≥ K_min và k / n ≥ p.

2. Không rõ (UNKNOWN) khi n < n_min: quá ít ảnh để kết luận.

3. Nghi ngờ (SUSPECT) khi k > 0: có thấy người nhưng chưa đủ bằng chứng.

4. Vắng (EMPTY) khi đủ ảnh và không ảnh nào thấy người.

Điều kiện báo động được xét trước điều kiện “quá ít ảnh”. Như vậy, dù Pi đang chạy chậm, nếu đã đủ bằng chứng có người thì vẫn báo. Ngược lại, kết luận “vắng” chỉ được đưa ra khi có đủ ảnh. Đây là nguyên tắc xuyên suốt của hệ thống: khung hình không quan sát được thì không bao giờ được coi là không có người.

*Bảng 2.5: Tham số cửa sổ thời gian đang dùng*

| **Tham số** | **Giá trị** | **Ý nghĩa** |
| --- | --- | --- |
| T | 2 s | Độ dài cửa sổ |
| K_min | 5 | Số ảnh thấy người tối thiểu |
| p | 0,5 | Tỷ lệ ảnh thấy người tối thiểu |
| n_min | 8 | Số ảnh tối thiểu để được kết luận |
| conf | 0,25 | Ngưỡng tin cậy của YOLO |

Các giá trị trong Bảng 2.5 được nhóm đặt dựa trên tốc độ đo được của Pi và giữ nguyên cho mọi thử nghiệm. Để hình dung: với tốc độ khoảng 7,5 ảnh/giây đo được trên Pi, cửa sổ 2 giây chứa khoảng 15 ảnh; K_min = 5 nghĩa là người phải xuất hiện trong ít nhất 5 ảnh, tương đương khoảng 0,7 giây trong cửa sổ. Người chỉ thoáng qua mép khu cấm sẽ ở trạng thái nghi ngờ rồi trở về bình thường mà không gây báo động. Còn n_min = 8 trong cửa sổ 2 giây ứng với tốc độ tối thiểu 4 ảnh/giây, chính là mức tối thiểu trong yêu cầu về hiệu năng.

Mỗi khu cấm có cửa sổ riêng. Nếu dùng chung một cửa sổ cho cả khu 2 và 3, một người đi dọc ranh giới giữa hai khu có thể bị cộng dồn số lần thấy từ cả hai phía. Dù vậy, hệ thống chỉ giữ một sự kiện xâm nhập: khi khu 2 báo động rồi khu 3 cũng báo động, sự kiện đang mở được bổ sung khu 3 vào danh sách khu, không mở sự kiện thứ hai. Cách này giữ máy trạng thái đơn giản, người trực chỉ cần bấm nút một lần.

### 2.3.5 Luồng hình theo dõi trên máy tính

Khi trình diễn và khi lắp đặt, người vận hành cần thấy Raspberry Pi đang nhìn gì: khu cấm nằm ở đâu trên khung hình, YOLO có thấy người hay không, hệ thống đang ở trạng thái nào. Mô-đun luồng hình phát một luồng hình để xem bằng trình duyệt trên laptop nối cùng mạng WiFi, qua cổng 8080 của Pi. Trên mỗi ảnh, mô-đun vẽ thêm một lớp đỏ nhạt phủ các khu cấm, vạch ranh giới và số thứ tự khu, khung người kèm độ tin cậy, và một dòng ở đáy ảnh ghi trạng thái xâm nhập, trạng thái quan sát cùng mã sự kiện đang mở. Khi chuyển hệ thống sang phòng khác, nhóm xem luồng hình để đặt lại các mốc chia khu trong file cấu hình khu.

Luồng hình dùng định dạng MJPEG: máy chủ gửi liên tiếp các ảnh JPEG trong cùng một phản hồi HTTP, trình duyệt nhận được ảnh nào thì hiện ảnh đó. Máy chủ viết bằng thư viện máy chủ HTTP có sẵn trong Python, không phải cài thêm thư viện.

Yêu cầu quan trọng nhất là luồng hình không được làm chậm việc phát hiện. Vì vậy vòng lặp chính chỉ làm một việc: sau khi cập nhật trạng thái, cất ảnh mới nhất cùng danh sách người và dòng trạng thái vào mô-đun luồng hình, rồi báo cho các luồng đang chờ. Việc vẽ và nén JPEG (chất lượng 70) chạy ở luồng riêng của từng trình duyệt đang xem; khi không ai xem thì không có luồng nào vẽ. Ảnh được đưa sang sau khi trạng thái đã cập nhật, nên chữ trên hình khớp với log của chương trình. Khi camera bị che, vòng lặp không chạy YOLO, nên ảnh trên luồng hình không có khung người. Lỗi ở phía luồng hình không làm dừng chương trình chính: cổng 8080 đang bận thì chương trình chạy tiếp mà không có luồng hình, laptop đóng trang thì chỉ lượt xem đó kết thúc. Luồng hình được bật, tắt và chọn cổng trong file cấu hình. Ảnh hưởng của luồng hình tới tốc độ xử lý được đo trong phép kiểm chứng yêu cầu về hiệu năng trên Raspberry Pi.

Luồng hình có hai giới hạn. Thứ nhất, luồng hình không yêu cầu mật khẩu, nên mọi máy trong cùng mạng WiFi đều xem được; vì vậy luồng hình chỉ dùng trong mạng nội bộ khi trình diễn và lắp đặt, và được tắt trong cấu hình khi không cần xem. Thứ hai, dòng trạng thái viết không dấu, vì hàm vẽ chữ của OpenCV chỉ vẽ được ký tự ASCII.

## 2.4 Dữ liệu và quy trình tinh chỉnh mô hình

### 2.4.1 Các điều kiện quan sát khó cần cải thiện

Mô hình YOLO11n gốc học trên bộ dữ liệu COCO, trong đó phần lớn ảnh người là người đứng, nhìn rõ, cỡ trung bình. Tại hiện trường, camera đặt ngang trong một căn phòng có đồ vật, nên thường gặp các tình huống khó cụ thể như sau:

- Người ở xa: người đứng cuối phòng chỉ chiếm một vùng nhỏ của ảnh, nhất là khi ảnh đã thu về 320 px.

- Người bị che một phần: đứng hoặc ngồi sau đồ vật, chỉ thấy một nửa ở bên trên.

- Góc nhìn lạ: đi chéo hoặc quay lưng sát mép khung, chỉ lộ một phần cơ thể.

- Tư thế cúi, ngồi: cúi người hoặc ngồi, dáng người khác hẳn tư thế đứng.

Nhóm không đưa điều kiện thiếu sáng vào phạm vi. Xử lý ảnh tối cần thay đổi cả phần cứng (đèn hồng ngoại, camera không lọc hồng ngoại) và cách đặt phơi sáng.

### 2.4.2 Thu thập dữ liệu theo phiên

Dữ liệu được chụp bằng camera. Nhóm viết một công cụ thu ảnh; công cụ mở camera qua đúng mô-đun đọc camera của chương trình chính, nên ảnh thu được có cùng định dạng, độ phân giải và tần số điện lưới như lúc chạy thật. Mỗi lần chạy công cụ gọi là một phiên; ảnh của mỗi phiên lưu trong một thư mục riêng, tên ảnh mang tên phiên.

Công cụ hiện hình trực tiếp trên màn hình, người chụp bấm phím để lấy ảnh, tối đa 220 ảnh mỗi phiên. Nhóm chụp từng ảnh thay vì quay video rồi tách ảnh vì hai lý do: không cần thêm bước tách ảnh, và tránh được rất nhiều ảnh gần trùng nhau của video 30 ảnh/giây, giảm công gán nhãn. Người chụp thấy cảnh nên bảo đảm được mỗi phiên có đủ các cảnh khó; quy định là bấm đều tay suốt trình tự, kể cả lúc người đang đi, cúi hoặc bị che, không chỉ lúc người đứng yên. Đổi lại, người chụp có thể vô tình bấm nhiều hơn ở cảnh dễ.

Trình tự đặt ra cho mỗi phiên là: vài giây đầu không có người (làm mẫu nền), sau đó đi lại bình thường giữa khung, đứng ở xa, đi chéo hoặc quay lưng sát mép khung, ngồi hoặc đứng sau đồ vật, cúi hoặc ngồi; các phiên sau có thêm cảnh 2–3 người che nhau. Giữa các phiên, nhóm đổi ánh sáng trong phòng (bật, tắt bớt đèn, mở, đóng rèm, không làm tối hẳn) và đổi trang phục. Không phải phiên nào cũng theo đủ trình tự này; các chỗ lệch có ảnh hưởng tới kết quả được ghi lại khi đánh giá mô hình. Dữ liệu dùng trong đồ án gồm 13 phiên, phần lớn ở phòng đặt camera khi chạy thật.

Ngoài ảnh tự chụp, nhóm dùng thêm bộ dữ liệu công khai COCO [5]. Ảnh tự chụp phần lớn có vài người ở trong một căn phòng. Nếu chỉ học dữ liệu này, mô hình dễ quên cách tách từng người trong ảnh nhiều người mà nó đã học từ COCO. Trộn lại một phần ảnh COCO vào tập train (phát lại dữ liệu cũ) giúp mô hình giữ kiến thức đó. Vì COCO là dữ liệu mô hình gốc đã học, COCO chỉ được đưa vào train, không dùng làm val hay test.

*Bảng 2.6: Các nguồn dữ liệu*

| **Nguồn** | **Mô tả** | **Dùng cho** |
| --- | --- | --- |
| Ảnh tự chụp bằng camera của hệ thống | 13 phiên, khoảng 220 ảnh mỗi phiên, chụp tại hiện trường | train, val, test |
| COCO 2017 (đã lọc) | Ảnh cảnh trong nhà có 2–6 người, bỏ ảnh đám đông, chỉ giữ nhãn người | Chỉ train |

### 2.4.3 Gán nhãn và chia tập theo phiên

Nhóm gán nhãn trên CVAT với một nhãn duy nhất là person, xuất ra định dạng YOLO 1.1. Mọi người nhìn thấy trong ảnh đều có khung, kể cả người chỉ lộ một phần, và khung ôm phần nhìn thấy. Quy trình gồm hai bước: mô hình YOLO vẽ khung nháp tự động và nạp vào CVAT, sau đó người gán nhãn soát, sửa tay và kiểm tra lại từng ảnh để không có nhãn nào bị gán nhầm. Bước soát tay là bắt buộc vì khung nháp bỏ sót đúng những ca khó mà đề tài cần: người quay lưng, người ở mép khung, ảnh bị nhòe.

Hai phiên test s12, s13 cũng được vẽ khung nháp tự động, nhưng khung nháp chỉ là điểm xuất phát. Nhóm soát lại từng ảnh một cách chi tiết: bổ sung những người mà khung nháp bỏ sót, nhất là người ở xa, người bị đồ vật che một phần, người chỉ ló ra ở mép khung, người cúi hoặc ngồi sau ghế; vẽ lại cho khít những khung bị lệch; xóa những khung nhận nhầm đồ vật thành người và những khung trùng nhau. So với khung nháp ban đầu, nhóm đã vẽ lại 216 khung, thêm 23 người bị sót và xóa 24 khung sai; nhãn cuối cùng của hai phiên test có 425 người. Riêng phiên s05 thuộc tập val được gán tay hoàn toàn.

Điểm quan trọng nhất của bước này là chia tập theo phiên chứ không chia theo từng ảnh. Hai ảnh liên tiếp trong một phiên chụp cách nhau khoảng một giây hoặc ít hơn, gần như giống hệt nhau. Nếu chia ngẫu nhiên từng ảnh, ảnh gần trùng sẽ rơi vào cả tập train lẫn tập test, mô hình gần như “đã thấy đáp án”, và điểm số trên test sẽ cao giả. Mỗi phiên vì vậy chỉ thuộc một tập, với vai trò như sau.

*Bảng 2.7: Vai trò của ba tập dữ liệu*

| **Tập** | **Dùng để** | **Quy tắc** |
| --- | --- | --- |
| train | Huấn luyện | Phiên tự chụp và ảnh COCO |
| val | Chọn seed, xét cổng trước khi chạy test | Chỉ phiên tự chụp, cùng camera với lúc chạy thật |
| test | Đánh giá cuối cùng | Chụp sau khi mô hình đã khóa; không dùng cho việc điều chỉnh nào; chỉ chạy một lần |

Cách chia cụ thể ở Bảng 3.4. Train gồm s01, s02, s03, s06–s10 cùng 2.000 ảnh COCO; các phiên train được chụp ở nhiều chỗ (góc bàn máy tính, góc cửa sổ, phòng khác, hành lang) để mô hình không học thuộc một căn phòng. Val gồm s04, s05, s11, là các phiên có nhiều người, người ở xa và bị che, chụp tại phòng đặt camera. Test gồm s12 và s13, chụp sau khi mô hình đã khóa, ở hai cảnh khác nhau của phòng đặt camera. Nhóm không đưa vào train các phiên gần như chỉ có một người to giữa khung, vì kiểu ảnh này không giúp mô hình học thêm các điều kiện khó, cũng không dùng các phiên thiếu sáng hoặc người không mặc áo.

Nhóm viết một công cụ gộp ảnh gốc và nhãn xuất từ CVAT thành cấu trúc thư mục ảnh và thư mục nhãn theo cách chia ở trên, tạo file mô tả tập dữ liệu và nén thành một file zip để tải lên máy huấn luyện.

### 2.4.4 Cấu hình huấn luyện và phương pháp đánh giá

Nhóm huấn luyện trên máy có GPU, xuất phát từ trọng số YOLO11n đã học trên COCO (học chuyển giao), với ảnh 320 px và một lớp người. Với lượng dữ liệu nhỏ như của nhóm, nhóm chọn tinh chỉnh từ mô hình đã học sẵn thay vì huấn luyện từ đầu.

Nhóm giữ nguyên các phép tăng cường dữ liệu mặc định của Ultralytics: thay đổi độ sáng, màu, lật ngang, phóng to thu nhỏ, ghép 4 ảnh (mosaic). Các phép này chỉ áp lên ảnh train trong lúc huấn luyện, không sinh thêm file. Phép ghép ảnh và phóng thu tạo ra người nhỏ và người bị cắt mép, hợp với điều kiện người xa và người bị che. Hai phép xoay ảnh và lật dọc mặc định đã tắt, phù hợp với camera đặt ngang cố định.

Ngoài trộn COCO, cách thứ hai để mô hình không quên kiến thức đã học là khóa các lớp đầu, tức phần xương sống trích đặc trưng, và chỉ cập nhật các lớp sau. Ultralytics cho phép khóa một số lớp đầu khi huấn luyện; nhóm dùng cấu hình huấn luyện khóa 10 lớp đầu của YOLO11n. Nhóm dùng cả hai cách: trộn COCO và khóa 10 lớp đầu.

Trước khi huấn luyện, nhóm kiểm tra dữ liệu bằng hàm kiểm tra tập dữ liệu của Ultralytics và xem ảnh mẫu của lô huấn luyện đầu tiên để chắc chắn nhãn khớp với người trong ảnh. Nhóm dùng batch 16, 100 epoch, không dừng sớm.

Kết quả huấn luyện có tính ngẫu nhiên, nên mô hình được huấn luyện 3 lần với 3 seed khác nhau; báo cáo dùng giá trị trung bình và độ lệch chuẩn. Các chỉ số là precision, recall, mAP50 và mAP50-95, tính bằng hàm đánh giá của Ultralytics trên lớp người, ảnh 320 px. Với hệ thống báo động, recall quan trọng nhất vì bỏ sót người nguy hiểm hơn một lần nhận nhầm, và nhận nhầm thoáng qua còn bị cửa sổ T giây chặn lại.

Để không chọn mô hình theo cảm tính sau khi thấy số, nhóm viết luật chọn trước khi huấn luyện. Seed đưa lên Pi được chọn trên tập val. Trước khi chạy test, mô hình phải qua một cổng trên val: recall trung bình 3 seed cao hơn mô hình gốc. Mô hình được khóa, tức ghi lại mã băm của các file trọng số, trước khi chụp tập test, và tập test chạy đúng một lần cho cả mô hình gốc và mô hình tinh chỉnh. Mô hình tinh chỉnh chỉ thay mô hình gốc trên Pi khi trung bình 3 seed trên tập test có recall cao hơn mô hình gốc và mAP50 không thấp hơn mô hình gốc quá 0,01; nếu không, hệ thống dùng mô hình gốc.

## 2.5 Quản lý trạng thái sự kiện

### 2.5.1 Hai trạng thái độc lập: xâm nhập và quan sát camera

Hệ thống phải theo dõi cùng lúc hai câu hỏi khác nhau: “có người trong khu cấm không” và “camera có đang nhìn được không”. Nếu gộp hai câu hỏi vào một máy trạng thái, một sự cố có thể xóa mất sự cố kia. Ví dụ, đang báo động xâm nhập mà camera bị che, một máy trạng thái chung dễ chuyển sang “mất quan sát” và quên mất rằng vẫn còn một cảnh báo xâm nhập chưa xác nhận.

Vì vậy nhóm tách thành hai máy trạng thái độc lập: máy trạng thái xâm nhập và máy trạng thái quan sát. Mỗi máy có bộ đếm mã sự kiện riêng: sự kiện xâm nhập mang mã I1, I2..., sự kiện quan sát mang mã O1, O2... Chỉ vòng lặp chính nhìn thấy cả hai, và nó dùng trạng thái quan sát để quyết định khi nào được tin kết luận “vắng” của các cửa sổ khu.

Raspberry Pi là nơi duy nhất giữ trạng thái. Trạm cảnh báo không tự suy luận gì về xâm nhập hay quan sát, chỉ làm theo đèn và còi mà Pi yêu cầu. Thiết kế này nhằm tránh việc hai thiết bị giữ hai phiên bản trạng thái khác nhau sau khi mất kết nối.

### 2.5.2 Máy trạng thái xâm nhập

Máy trạng thái xâm nhập có bốn trạng thái:

- **Không có (none):** không có sự kiện xâm nhập nào đang mở. Trạm cảnh báo sáng đèn xanh.

- **Nghi ngờ (suspected):** cửa sổ của ít nhất một khu cấm đã thấy người nhưng chưa đủ điều kiện báo động. Trạng thái này chưa làm đổi đèn, còi; nếu mọi khu cấm trở lại vắng người thì máy trạng thái về Không có.

- **Cảnh báo (alarm):** cửa sổ của một khu cấm đã đủ bằng chứng, hệ thống mở một sự kiện mới với mã riêng. Trạm cảnh báo nháy đèn đỏ và còi kêu cho tới khi người trực bấm nút.

- **Đã xác nhận (acked):** người trực đã xác nhận đúng mã sự kiện. Đèn đỏ sáng, còi tắt. Khi mọi khu cấm vắng người, sự kiện kết thúc và máy trạng thái về Không có.

Các bước chuyển giữa bốn trạng thái được biểu diễn như sau:

*Hình 2.5: Máy trạng thái xâm nhập*

*Bảng 2.8: Chuyển trạng thái xâm nhập*

| **Trạng thái hiện tại** | **Điều kiện** | **Trạng thái mới** |
| --- | --- | --- |
| Không có (none) hoặc Nghi ngờ (suspected) | Có khu cấm báo ALERT | Cảnh báo (alarm), mở sự kiện mới |
| Không có | Có khu SUSPECT, không khu nào ALERT | Nghi ngờ |
| Nghi ngờ | Mọi khu cấm EMPTY | Không có |
| Cảnh báo | Người trực xác nhận đúng mã sự kiện | Đã xác nhận (acked) |
| Đã xác nhận | Mọi khu cấm EMPTY | Không có, đóng sự kiện |

Có hai quy tắc đáng chú ý. Thứ nhất, cảnh báo không tự tắt khi người đã rời đi. Chỉ người trực bấm nút mới đưa sự kiện sang “đã xác nhận”. Một người lẻn vào rồi ra nhanh vẫn để lại cảnh báo cho người trực biết. Thứ hai, sự kiện chỉ kết thúc khi mọi khu cấm có kết luận EMPTY, tức camera nhìn đủ ảnh và không thấy ai. Kết luận UNKNOWN (camera bị che, Pi chạy chậm) giữ nguyên sự kiện. Trong lúc sự kiện còn mở, khu nào báo động thêm thì được bổ sung vào danh sách khu của sự kiện.

Sau khi sự kiện kết thúc, nếu người quay lại khu cấm thì máy trạng thái mở một sự kiện mới với mã mới, còi kêu lại dù trước đó đã bấm nút.

### 2.5.3 Máy trạng thái quan sát camera

Máy trạng thái quan sát cần trả lời mỗi vòng lặp một câu hỏi đơn giản: lượt này camera có nhìn được không. Lượt được coi là nhìn được khi thỏa đồng thời hai điều kiện: có ảnh mới và ảnh không bị che; cửa sổ của mọi khu cấm có đủ ảnh (không UNKNOWN). Điều kiện thứ hai bắt luôn trường hợp Pi xử lý quá chậm: khi đó camera vẫn có hình nhưng hệ thống không đủ ảnh để kết luận, nên cũng là lỗi quan sát.

Để phát hiện camera bị che, nhóm dùng một đại lượng đơn giản gọi là độ chi tiết của ảnh: chuyển ảnh sang ảnh xám, thu nhỏ về 64×48 điểm ảnh, rồi tính độ lệch chuẩn của độ sáng. Ảnh bị lòng bàn tay che gần như một màu nên độ lệch chuẩn nhỏ. Ảnh phòng bình thường có cạnh bàn, cửa sổ, đồ vật nên độ lệch chuẩn lớn. Bước thu nhỏ giúp loại bớt nhiễu hạt khi phòng tối, vốn có thể làm độ lệch chuẩn tăng giả. Nhóm đo độ chi tiết trên laptop bằng một công cụ đo riêng cho bốn cảnh và chọn ngưỡng 25.

*Bảng 2.9: Độ chi tiết ảnh đo ở các cảnh khác nhau (đo trên laptop)*

| **Cảnh** | **Độ chi tiết** |
| --- | --- |
| Tay che kín camera | 3 – 14 |
| Người đứng sát camera | 19 – 51 |
| Tắt bớt đèn | từ 47 trở lên |
| Phòng bình thường | Khoảng 74 |

Ảnh có độ chi tiết dưới ngưỡng không được đưa vào cửa sổ khu, giống hệt trường hợp mất hình. Như vậy cửa sổ của các khu cấm không nhận thêm mẫu “không thấy người” từ những ảnh bị che, và không thể đi tới kết luận “vắng”.

Máy trạng thái quan sát có bốn trạng thái (Hình 2.6):

- **Tốt (ok):** camera nhìn được. Gặp một lượt không nhìn được thì chuyển sang Nghi lỗi.

- **Nghi lỗi (suspect):** vừa có lỗi, chờ xem có kéo dài không. Nhìn lại được thì về Tốt. Lỗi kéo dài liên tục 5 giây thì chuyển sang Mất quan sát.

- **Mất quan sát (lost):** mở sự kiện quan sát mới, trạm cảnh báo nháy vàng và còi kêu bíp chậm. Trạng thái này không tự tắt khi camera nhìn lại được; người trực phải bấm nút.

- **Mất quan sát đã xác nhận (lost_acked):** đèn vàng sáng, còi lúc này tắt. Khi camera nhìn lại được thì về Tốt.

*Hình 2.6: Máy trạng thái quan sát camera*

Ngưỡng 5 giây được chọn từ thực tế: mỗi lần mở camera mất khoảng 3,5 giây không có ảnh dùng được. Ngưỡng ngắn hơn sẽ làm hệ thống báo mất quan sát ngay mỗi lần khởi động.

Riêng ngưỡng độ chi tiết chưa đủ để bảo vệ kết luận “vắng”. Trong lúc camera đang bị che dần hoặc vừa được bỏ che, có những ảnh chỉ bị che một nửa: độ chi tiết vẫn trên 25 nên ảnh vẫn vào cửa sổ, trong khi YOLO không thấy người vì người đã bị che khuất. Nếu chỉ dựa vào ngưỡng, cửa sổ có thể kết luận “vắng” và đóng sai một sự kiện đang mở. Vì vậy hệ thống có thêm quy tắc: chỉ tin kết luận “vắng” khi camera đã nhìn tốt liên tục ít nhất T giây. Máy trạng thái quan sát ghi lại thời điểm cuối cùng không nhìn được; nếu chưa qua đủ T giây kể từ thời điểm đó, vòng lặp chính đổi mọi kết luận EMPTY thành UNKNOWN trước khi đưa sang máy trạng thái xâm nhập.

Hai máy trạng thái còn liên hệ với nhau ở một điểm nữa. Khi một sự kiện xâm nhập được mở lúc trạng thái quan sát không phải Tốt, bản tin sự kiện mang cờ after_blind, nghĩa là “xâm nhập sau mất quan sát”. Cờ này cho người trực biết người đó có thể đã vào khu cấm trong lúc camera bị che.

Phương pháp độ chi tiết cũng có giới hạn: vật che mỏng hoặc che một phần có thể không bị phát hiện, và người đứng sát camera có thể làm độ chi tiết xuống dưới ngưỡng.

### 2.5.4 Quy tắc xác nhận và bảng ưu tiên đèn, còi

Quy tắc xác nhận gồm ba điểm:

1. Một lần bấm nút xác nhận mọi cảnh báo đang hiển thị trên trạm cảnh báo lúc bấm. Pi gửi danh sách mã đang chờ xác nhận trong trường pending của bản tin trạng thái; khi bấm nút, trạm cảnh báo chép đúng danh sách đó vào bản tin ACK.

2. Cảnh báo phát sinh sau lúc bấm không có trong danh sách nên vẫn tiếp tục báo. Hai máy trạng thái chỉ chấp nhận ACK khi mã trong ACK trùng mã sự kiện đang mở.

3. Pi ghi mọi mã trạm cảnh báo gửi về vào danh sách acked, kể cả mã cũ đã xác nhận từ trước. Nếu Pi bỏ qua mã cũ, chẳng hạn sau khi khởi động lại, trạm cảnh báo sẽ không bao giờ thấy mã của mình được xác nhận và gửi lặp mãi. Danh sách acked giữ tối đa 5 mã gần nhất để bản tin trạng thái không vượt quá bộ đệm 512 byte của ESP32.

Đèn và còi do Pi tính sẵn theo bảng ưu tiên. Mô-đun chọn đầu ra xét từ dòng ưu tiên cao xuống thấp, gặp dòng nào khớp thì dừng. Riêng dòng ưu tiên 2 do trạm cảnh báo tự xử lý vì khi mất tín hiệu thì Pi không gửi được gì.

*Bảng 2.10: Bảng ưu tiên đèn và còi*

| **Ưu tiên** | **Tình huống** | **Đèn** | **Còi** |
| --- | --- | --- | --- |
| 1 | Đang cảnh báo xâm nhập | Đỏ nháy | Kêu liên tục |
| 2 | Trạm cảnh báo mất tín hiệu từ Pi | Đỏ và vàng nháy xen kẽ | Bíp ngắn |
| 3 | Cảnh báo quan sát chưa xác nhận | Vàng nháy | Bíp chậm |
| 4 | Xâm nhập đã xác nhận, chờ vắng người | Đỏ sáng | Tắt |
| 5 | Mất quan sát, đã xác nhận | Vàng sáng | Tắt |
| 6 | Bình thường | Xanh lá | Tắt |

Cảnh báo xâm nhập đứng trên cả mất tín hiệu: đang báo động mà mất mạng thì trạm cảnh báo vẫn giữ đèn đỏ nháy và còi. Trạng thái nghi ngờ và nghi lỗi không làm đổi đèn, vì đó là trạng thái tạm, thường tự hết sau vài giây.

### 2.5.5 Lưu trạng thái và khôi phục sau khởi động lại

Nếu Pi khởi động lại trong lúc đang có cảnh báo chưa xác nhận, cảnh báo đó không được phép biến mất. Pi lưu trạng thái của cả hai máy vào một file trạng thái duy nhất dạng JSON, gồm hai phần: phần xâm nhập và phần quan sát. Mỗi phần lưu trạng thái, sự kiện đang mở (mã, thời điểm bắt đầu, danh sách khu) và bộ đếm mã sự kiện tiếp theo. Giữ bộ đếm này qua các lần khởi động lại để không bao giờ đặt trùng mã sự kiện.

Ghi file khi đang có thể mất điện cần cẩn thận. Nếu mất điện đúng lúc đang ghi, file có thể chỉ còn một nửa và không đọc được. Mô-đun lưu trạng thái ghi theo kiểu nguyên tử qua bốn bước:

1. Ghi nội dung ra một file tạm.

2. Đẩy dữ liệu của file tạm xuống thẻ nhớ, không để chỉ nằm trong bộ đệm của hệ điều hành.

3. Đổi tên file tạm đè lên file trạng thái cũ. Trên Linux, phép đổi tên này diễn ra trọn vẹn trong một bước: sau đó chỉ có thể là file cũ hoặc file mới, không có trạng thái nửa vời.

4. Đẩy cả thông tin của thư mục xuống thẻ nhớ để việc đổi tên cũng được ghi lại.

Khi đọc, nếu file hỏng (nội dung không hợp lệ), chương trình đổi tên nó sang một tên khác để giữ lại xem sau, rồi bắt đầu với trạng thái mới thay vì dừng lại.

Khi khởi động, Pi khôi phục các trạng thái cần người trực xử lý: xâm nhập ở Cảnh báo hoặc Đã xác nhận, quan sát ở Mất quan sát hoặc Mất quan sát đã xác nhận. Các trạng thái tạm (Nghi ngờ, Nghi lỗi) không được khôi phục; hệ thống xét lại từ đầu. Thời điểm bắt đầu sự kiện được lưu theo giờ hệ thống, không theo đồng hồ đơn điệu (monotonic) của chương trình, vì đồng hồ đơn điệu quay về 0 sau mỗi lần khởi động lại.

Hai chi tiết giúp hạn chế ghi thẻ nhớ và giữ đúng thứ tự:

- Trạng thái quan sát chỉ được ghi khi vào hoặc ra khỏi Mất quan sát và Mất quan sát đã xác nhận. Chuyển qua lại giữa Tốt và Nghi lỗi có thể xảy ra liên tục, ghi mỗi lần sẽ làm mòn thẻ SD mà không có ích gì vì hai trạng thái này không được khôi phục.

- Pi luôn ghi file trước rồi mới gửi bản tin sự kiện. Nếu mất điện ở giữa, trạm cảnh báo chỉ biết sự kiện trễ vài giây, còn Pi không bao giờ quên sự kiện hay đặt trùng mã.

## 2.6 Thiết kế giao tiếp MQTT

### 2.6.1 Broker Mosquitto cục bộ, tài khoản và ACL

Broker Mosquitto cài trực tiếp trên Raspberry Pi, nghe ở cổng 1883 trên mọi giao diện mạng để trạm cảnh báo và laptop kết nối được. Nhóm cấu hình broker với ba điểm chính: tắt kết nối ẩn danh, dùng file mật khẩu tạo bằng công cụ đi kèm Mosquitto, và dùng file phân quyền ACL. Chế độ lưu bền bản tin đã bật sẵn trong cấu hình mặc định của Mosquitto, giúp broker giữ các bản tin retain qua lần khởi động lại. Hình 2.7 tóm tắt cách bố trí broker và quyền của từng tài khoản.

*Hình 2.7: Broker Mosquitto trên Raspberry Pi và quyền của từng tài khoản*

Mỗi thiết bị có một tài khoản riêng và chỉ được đọc, ghi các topic của mình (Bảng 2.11). Nhờ vậy trạm cảnh báo không thể giả bản tin trạng thái của Pi, và Pi không thể giả bản tin xác nhận của người trực.

*Bảng 2.11: Tài khoản và quyền trên broker*

| **Tài khoản** | **Thiết bị** | **Được ghi** | **Được đọc** |
| --- | --- | --- | --- |
| safecam_pi | Raspberry Pi | safecam/cam01/# | safecam/alarm01/# |
| safecam_esp32 | Trạm cảnh báo | safecam/alarm01/# | safecam/cam01/# |
| safecam_dev | Laptop (MQTTX), chỉ dùng khi thử | safecam/# | safecam/# |

Mật khẩu không nằm trong mã nguồn: trên Pi và trên trạm cảnh báo, mật khẩu đặt trong một file riêng. File này bị loại khỏi git, kho mã chỉ có file mẫu.

### 2.6.2 Danh sách topic

Tên topic theo dạng safecam/<thiết bị>/<loại>: cam01 là camera và Pi, alarm01 là trạm cảnh báo. Cách đặt tên này cho phép thêm camera hoặc trạm cảnh báo khác về sau mà không phải đổi các topic cũ. Bảng 2.12 liệt kê các topic của hệ thống.

*Bảng 2.12: Danh sách topic MQTT*

| **Topic** | **Chiều** | **QoS** | **Retain** | **Khi nào gửi** |
| --- | --- | --- | --- | --- |
| safecam/cam01/state | Pi → trạm cảnh báo | 1 | Có | Mỗi khi trạng thái đổi, sau khi nhận ACK, sau khi kết nối lại |
| safecam/cam01/event | Pi → trạm cảnh báo | 1 | Không | Khi mở sự kiện mới |
| safecam/cam01/hb | Pi → trạm cảnh báo | 0 | Không | Mỗi 2 giây |
| safecam/alarm01/ack | Trạm cảnh báo → Pi | 0 | Không | Khi bấm nút, gửi lại mỗi giây tới khi Pi xác nhận |
| safecam/cam01/status, safecam/alarm01/status | Thiết bị → broker | 1 | Có | online khi kết nối; broker tự gửi offline khi thiết bị rớt (LWT) |

Bản tin trạng thái dùng retain để trạm cảnh báo vừa kết nối (hoặc kết nối lại sau khi mất mạng) nhận được ngay trạng thái hiện tại mà không phải chờ lần thay đổi tiếp theo. Bản tin sự kiện không dùng retain vì sự kiện cũ không cần phát lại. Bản tin heartbeat dùng QoS 0 vì mất một nhịp không sao, chỉ cần các nhịp sau tới đều.

### 2.6.3 Cấu trúc bản tin

Mọi bản tin dùng định dạng JSON. Bản tin trạng thái là bản tin quan trọng nhất; các trường của nó được giải thích ở Bảng 2.13. Ví dụ, khi đang cảnh báo xâm nhập I3 ở khu 2 và 3, bản tin trạng thái yêu cầu đèn đỏ nháy và còi kêu, ghi trạng thái xâm nhập là Cảnh báo, trạng thái quan sát là Tốt, danh sách chờ xác nhận gồm I3 và danh sách vừa xác nhận gồm I2.

*Bảng 2.13: Các trường của bản tin state*

| **Trường** | **Ý nghĩa** |
| --- | --- |
| seq | Số thứ tự tăng dần của bản tin |
| light | Đèn cần bật: đỏ nháy, đỏ sáng, vàng nháy, vàng sáng, xanh lá |
| buzzer | Còi: kêu liên tục, bíp chậm, tắt |
| intr | Trạng thái xâm nhập (Không có, Nghi ngờ, Cảnh báo, Đã xác nhận), mã sự kiện, danh sách khu |
| obs | Trạng thái quan sát (Tốt, Nghi lỗi, Mất quan sát, Mất quan sát đã xác nhận) và mã sự kiện |
| pending | Các mã sự kiện đang chờ xác nhận |
| acked | Vài mã vừa được xác nhận |

Trạm cảnh báo dùng ba trường light, buzzer và pending để điều khiển đèn, còi và gửi bản tin ACK. Các trường intr, obs và seq được hiển thị trên màn hình OLED của trạm và phục vụ việc theo dõi, ghi log khi thử nghiệm. Pi tính sẵn đèn và còi để trạm cảnh báo không phải biết bảng ưu tiên; muốn đổi cách báo thì chỉ sửa một chỗ trên Pi.

Các bản tin còn lại ngắn hơn:

- Bản tin sự kiện xâm nhập: mã sự kiện, loại (xâm nhập), danh sách khu và cờ after_blind.

- Bản tin sự kiện quan sát: mã sự kiện, loại (quan sát) và lý do (mất quan sát).

- Bản tin ACK: danh sách mã sự kiện được xác nhận.

- Bản tin heartbeat: chỉ gồm số thứ tự của nhịp.

Mã sự kiện dùng chữ cái đầu để phân biệt loại (I là xâm nhập, O là quan sát) vì hai loại có bộ đếm riêng; nếu chỉ dùng số thì sự kiện xâm nhập số 1 và sự kiện quan sát số 1 sẽ trùng nhau. Phía Pi kiểm tra định dạng của mọi bản tin ACK nhận được; bản tin sai định dạng bị bỏ qua và ghi log, không làm dừng chương trình.

### 2.6.4 Cơ chế ACK gửi lặp, heartbeat và LWT

Thư viện PubSubClient trên ESP32 chỉ gửi được bản tin QoS 0, tức không có xác nhận từ broker. Một bản tin ACK có thể bị mất trên đường đi mà trạm cảnh báo không biết. Nhóm bù lại ở tầng ứng dụng: trạm cảnh báo gửi lại bản tin ACK mỗi giây, cho tới khi thấy mã của mình xuất hiện trong trường acked của bản tin trạng thái từ Pi. Pi nhận cùng một bản tin ACK nhiều lần cũng không sao, vì xác nhận một sự kiện đã xác nhận không làm thay đổi gì. Mỗi lần nhận bản tin ACK, Pi luôn gửi lại bản tin trạng thái, kể cả khi trạng thái không đổi, để trạm cảnh báo có cơ hội thấy trường acked.

Heartbeat được gửi mỗi 2 giây từ vòng lặp chính. Trạm cảnh báo chỉ dùng heartbeat để biết Pi còn sống, không dùng bản tin trạng thái, vì bản tin này có retain: broker có thể gửi lại bản tin trạng thái cũ dù Pi đã dừng từ lâu. Trạm cảnh báo chưa nhận được nhịp heartbeat nào kể từ khi khởi động cũng coi là mất tín hiệu từ Pi.

Cả Pi và trạm cảnh báo đều đăng ký “di chúc” (Last Will and Testament, LWT) khi kết nối: nếu thiết bị rớt mạng đột ngột, broker tự gửi offline lên topic status của thiết bị đó. Thời gian keep-alive đặt là 10 giây, nên broker phát hiện thiết bị mất kết nối sau khoảng 15 giây (1,5 lần keep-alive) [2]. Khi Pi dừng chương trình một cách bình thường, broker không gửi di chúc, nên Pi tự gửi offline trước khi ngắt kết nối.

### 2.6.5 Xử lý mất kết nối và kết nối lại

Phía Pi dùng thư viện paho-mqtt với chế độ kết nối chạy nền. Nếu broker chưa chạy hoặc mạng chưa sẵn sàng, chương trình vẫn chạy bình thường và thư viện tự thử kết nối lại sau 1 đến 10 giây. Mỗi lần kết nối lại, Pi đăng ký lại topic ACK và gửi lại bản tin trạng thái cuối cùng, phòng trường hợp broker đã mất bản retain. Bản tin ACK được nhận trên luồng của thư viện paho, nên Pi chỉ đưa bản tin vào một hàng đợi; vòng lặp chính lấy ra và xử lý. Như vậy chỉ một luồng được phép thay đổi trạng thái, tránh lỗi tranh chấp dữ liệu giữa hai luồng.

Phía trạm cảnh báo bật chế độ tự kết nối lại WiFi và thử kết nối lại broker mỗi 5 giây. Trong lúc mất kết nối, trạm giữ nguyên báo động đang có. Người trực vẫn bấm nút được: còi tắt ngay tại chỗ, các mã đang chờ được ghi nhớ, và khi có mạng lại thì trạm gửi bản tin ACK như bình thường. Khi có sự kiện mới chưa được bấm nút, trạm bỏ trạng thái tắt còi tại chỗ để còi kêu lại.

Trường seq tăng dần theo từng bản tin trạng thái và bắt đầu lại từ 1 mỗi khi Pi khởi động lại. Trong thiết kế, seq dùng để nhận ra bản tin cũ đến trễ, và seq nhỏ đi là dấu hiệu Pi vừa chạy lại. Firmware hiện tại chỉ in seq ra cổng Serial và màn hình OLED để đối chiếu log, chưa dùng nó để lọc bản tin; với một broker duy nhất và một luồng gửi trên Pi, các bản tin trạng thái đến trạm cảnh báo theo đúng thứ tự gửi.

Thiết kế còn một giới hạn: khi WiFi vẫn còn nhưng Pi tắt hẳn, hàm kết nối broker của PubSubClient chặn vài giây ở mỗi lần thử (5 giây một lần), làm đèn ngừng nháy trong chốc lát.

## 2.7 Thiết kế trạm cảnh báo ESP32

### 2.7.1 Thiết kế mạch theo khối

Trạm cảnh báo dùng module ESP-32S (chip ESP32-D0WDQ6) hàn trực tiếp lên bo mạch in do nhóm thiết kế. Mạch gồm sáu khối: nguồn, vi điều khiển, đèn trạng thái, điều khiển còi, nút bấm và màn hình.

Khối nguồn (Hình 2.8) nhận 5 V từ adapter qua jack DC. Đường 5 V cấp thẳng cho còi, còn IC ổn áp tuyến tính U2 (AMS1117-3.3, vỏ SOT-223) hạ xuống 3,3 V cho module ESP32, các LED, nút bấm và màn hình. Nhóm chọn ổn áp tuyến tính thay vì mạch nguồn xung vì mạch đơn giản, ít linh kiện và không gây nhiễu chuyển mạch. Mỗi phía của U2 có một tụ 22 µF giữ điện áp ổn định khi dòng của ESP32 tăng đột ngột lúc phát WiFi, và một tụ 100 nF lọc nhiễu tần số cao. LED1 nối qua điện trở R1 1 kΩ, sáng khi có nguồn 3,3 V, giúp kiểm tra nhanh lúc lắp đặt.

Theo datasheet, AMS1117 cho dòng ra tối đa 1 A và cần chênh lệch điện áp vào ra ít nhất 1,3 V. Với đầu vào 5 V, chênh lệch là 1,7 V, nên U2 vẫn ổn áp khi nguồn vào sụt tới khoảng 4,6 V. Dòng tổng đo được của mạch là 75 mA khi bình thường và 100 mA khi cảnh báo; phần tăng thêm chủ yếu là dòng còi lấy trực tiếp từ đường 5 V, nên dòng qua U2 chỉ khoảng 75–80 mA. Lấy cận trên 0,1 A, công suất tiêu tán trên U2 khoảng 1,7 V × 0,1 A ≈ 0,17 W. Với nhiệt trở 150 °C/W của vỏ SOT-223, nhiệt độ mối nối chỉ tăng khoảng 26 °C, còn xa giới hạn 125 °C. Các đỉnh dòng khoảng 0,5 A khi ESP32 phát WiFi chỉ kéo dài cỡ mili giây nên không làm IC quá nóng.

*Hình 2.8: Khối nguồn 5 V / 3,3 V*

Khối vi điều khiển. Chân EN có điện trở kéo lên R2 10 kΩ và tụ C5 1 µF: lúc vừa cấp nguồn, tụ nạp chậm giữ EN ở mức thấp trong thời gian ngắn, nên chip chỉ bắt đầu chạy khi nguồn đã ổn định. Chân GPIO0 được R3 10 kΩ kéo lên để chip chạy chương trình bình thường; hai nút RESET và FLASH kéo EN và GPIO0 xuống GND. Đầu cắm P1 chỉ có TX0, RX0 và GND, không có DTR, RTS, nên khi nạp người dùng giữ FLASH rồi nhấn RESET; đổi lại bo không cần mạch nạp tự động. Các chân điều khiển ngoại vi được chọn tránh các chân nối với bộ nhớ flash (GPIO6 đến GPIO11) và các chân quyết định chế độ khởi động; phân bố chân cụ thể ở Bảng 2.14.

*Hình 2.9: Khối vi điều khiển ESP32*

Khối đèn trạng thái. Mỗi LED nối theo chuỗi chân GPIO, điện trở 330 Ω, LED, xuống GND, và sáng khi chân ở mức cao. Với điện áp rơi điển hình khoảng 2,0 V của LED 5 mm loại thường, dòng qua mỗi LED là (3,3 − 2,0) / 330 ≈ 4 mA, thấp hơn nhiều so với mức khoảng 20 mA mà một chân GPIO cấp được an toàn nhưng vẫn đủ sáng để nhìn thấy trong phòng.

Khối điều khiển còi (Hình 2.10, bên phải). Còi là loại chủ động 5 V, tự phát tiếng khi được cấp điện, nên firmware chỉ cần bật, tắt chân GPIO23 chứ không phải tạo xung. Còi cần 5 V và dòng lớn hơn khả năng cấp của chân GPIO, nên được nối giữa nguồn 5 V và cực góp của transistor NPN Q1 (S8050); chân GPIO chỉ cấp dòng gốc khoảng (3,3 − 0,7) / 1.000 ≈ 2,6 mA qua R12 1 kΩ. S8050 có hệ số khuếch đại dòng tối thiểu 120 theo datasheet của S8050, nên với dòng còi đo được khoảng 25 mA, dòng gốc cần để Q1 dẫn chỉ khoảng 0,2 mA; dòng gốc 2,6 mA lớn gấp hơn 10 lần, bảo đảm Q1 dẫn bão hòa và tổn hao trên Q1 chỉ vài mW. Điện trở R11 10 kΩ kéo cực gốc xuống GND để còi không kêu khi ESP32 đang khởi động và chân chưa được cấu hình. Diode D1 (1N4148W, dòng thuận tối đa khoảng 150 mA theo datasheet) mắc ngược song song với còi để dập xung điện áp ngược khi transistor tắt, bảo vệ Q1.

*Hình 2.10: Khối đèn trạng thái và khối điều khiển còi*

Khối nút bấm (Hình 2.11, bên trái). Nút nối giữa chân GPIO và GND, tích cực mức thấp: không nhấn đọc 1, nhấn đọc 0. Điện trở kéo lên 10 kΩ và tụ 100 nF tạo mạch lọc RC có hằng số thời gian 10 kΩ × 100 nF = 1 ms để giảm dội phím. Hai chân GPIO34, GPIO35 chỉ là chân vào và không có điện trở kéo lên bên trong chip, nên hai chân này dùng điện trở kéo lên ngoài R7 (GPIO34) và R8 (GPIO35), và firmware khai báo các chân nút là đầu vào thường, không bật điện trở kéo lên bên trong.

Khối màn hình (Hình 2.11, bên phải). Màn hình OLED cắm vào đầu cắm XH 2,54 mm 4 chân có thứ tự GND, 3V3, SCL, SDA, trùng với thứ tự chân của module. SCL và SDA nối với GPIO22 và GPIO21, là hai chân I2C mặc định của ESP32 trong Arduino framework. Bo không đặt điện trở kéo lên cho đường I2C mà dùng điện trở có sẵn trên module OLED.

*Hình 2.11: Mạch nút bấm SW1, SW2 và khối màn hình OLED*

Sơ đồ nguyên lý hoàn chỉnh của bo, ghép từ sáu khối trên, được trình bày ở Hình 2.12.

*Hình 2.12: Sơ đồ nguyên lý mạch trạm cảnh báo*

Sơ đồ nguyên lý và mạch in được vẽ bằng EasyEDA, phần mềm thiết kế mạch của JLCPCB. Nhóm chọn EasyEDA vì thư viện linh kiện liên kết sẵn với kho linh kiện LCSC, phần lớn linh kiện có sẵn ký hiệu, footprint và mô hình 3D, và bản vẽ xuất được ngay file Gerber để đặt gia công. Trước khi đặt mạch, nhóm dùng chế độ xem 3D (Hình 2.13a) để kiểm tra cách bố trí: jack nguồn và đầu cắm nạp nằm ở mép trên, ba đèn và bốn nút đặt cạnh nhau ở nửa bên phải bo để người trực dễ quan sát và thao tác. Bo có hai lớp đồng, kích thước 104 × 52 mm; cả hai lớp được phủ đồng nối GND (Hình 2.13b, c), chừa trống khu vực module ESP-32S và anten ở mép dưới bo để không làm suy giảm sóng WiFi.

*Hình 2.13: Mạch in trạm cảnh báo dạng 3D trên EasyEDA*

### 2.7.2 Bảng linh kiện và phân bố chân

Hình 2.14 là sơ đồ chân của module ESP-32S, vẽ lại theo datasheet của hãng Ai-Thinker. Bảng 2.14 ghi các chân của module nối với từng linh kiện trên bo. Nhóm tránh các chân nối flash (GPIO6–11) và các chân cấu hình khởi động GPIO2, 5, 12, 15.

*Hình 2.14: Sơ đồ chân module ESP-32S (vẽ lại theo datasheet của Ai-Thinker)*

*Bảng 2.14: Phân bố chân ESP32 trên mạch trạm cảnh báo*

| **Khối** | **Linh kiện** | **GPIO** | **Ghi chú** |
| --- | --- | --- | --- |
| Nút | SW1 | 34 | Chỉ vào, kéo lên ngoài R7 10 kΩ, tụ C8 100 nF |
| Nút | SW2 | 35 | Chỉ vào, kéo lên ngoài R8 10 kΩ, tụ C9 100 nF |
| Nút | SW3 | 32 | Kéo lên R9 10 kΩ, tụ C10 100 nF |
| Nút | SW4 | 33 | Kéo lên R10 10 kΩ, tụ C11 100 nF |
| Đèn | LED đỏ | 25 | R4 330 Ω |
| Đèn | LED xanh lá | 26 | R13 330 Ω |
| Đèn | LED vàng | 27 | R14 330 Ω |
| Còi | Còi qua Q1 | 23 | R12 1 kΩ vào cực gốc, R11 10 kΩ kéo xuống |
| Màn hình | OLED I2C | 21 (SDA), 22 (SCL) | Đầu cắm 4 chân |
| Nạp chương trình | Đầu cắm P1 | 1 (TX0), 3 (RX0) | Nối mạch USB–UART |

Theo tên đường mạch trên bo, bốn nút được dự kiến cho bốn việc: xác nhận, tắt còi, chuyển trang màn hình, thử đèn còi. Trong bản hiện tại, firmware dùng hai nút SW1 và SW4 làm nút xác nhận, và việc xác nhận đã bao gồm tắt còi. Hai nút này nằm ở hai đầu hàng nút trên bo (Hình 2.13), nên khi có cảnh báo, người trực bấm bằng tay nào cũng tới, không phải tìm đúng một nút. Riêng SW4 còn dùng để chuyển trang màn hình: bấm nhanh là xác nhận, giữ từ 0,6 giây trở lên là chuyển trang. SW2 và SW3 ở giữa được để dự phòng, chẳng hạn cho chức năng tắt còi riêng hoặc thử đèn còi; vì mỗi nút đã có đường mạch riêng, sau này chỉ cần sửa firmware, không phải làm lại mạch.

*Bảng 2.15: Bảng linh kiện của mạch trạm cảnh báo*

| **Ký hiệu** | **Linh kiện** | **Số lượng** | **Chức năng** |
| --- | --- | --- | --- |
| U1 | Module ESP-32S (Ai-Thinker) | 1 | Vi điều khiển, WiFi |
| U2 | IC ổn áp 1117-3.3 (AMS1117-3.3), vỏ SOT-223 | 1 | Hạ 5 V xuống 3,3 V |
| Q1 | Transistor NPN S8050, vỏ SOT-23 | 1 | Đóng cắt còi |
| D1 | Diode 1N4148W, vỏ SOD-123 | 1 | Dập xung ngược của còi |
| BUZZER2 | Còi chủ động 5 V | 1 | Báo động bằng âm thanh |
| LED_RED, LED_YELLOW, LED_GREEN | LED 5 mm chân cắm đỏ, vàng, xanh lá | 3 | Đèn trạng thái |
| LED1 | LED dán 0603 | 1 | Báo có nguồn |
| R4, R13, R14 | Điện trở 330 Ω | 3 | Hạn dòng LED trạng thái |
| R1, R12 | Điện trở 1 kΩ | 2 | Hạn dòng LED1; hạn dòng gốc Q1 |
| R2, R3 | Điện trở 10 kΩ | 2 | Kéo lên chân EN, GPIO0 |
| R7–R10 | Điện trở 10 kΩ | 4 | Kéo lên các nút SW1–SW4 |
| R11 | Điện trở 10 kΩ | 1 | Kéo cực gốc Q1 xuống GND |
| C1, C4, C7 | Tụ 22 µF | 3 | Lọc nguồn |
| C2, C3, C6 | Tụ 100 nF | 3 | Lọc nguồn |
| C5 | Tụ 1 µF | 1 | Trễ khởi động lại chân EN |
| C8–C11 | Tụ 100 nF | 4 | Chống dội nút SW1–SW4 |
| SW1–SW4 | Nút nhấn 4 chân | 4 | Xác nhận (SW1, SW4); chuyển trang màn hình (giữ SW4); dự phòng (SW2, SW3) |
| RESET, FLASH | Nút nhấn | 2 | Khởi động lại; vào chế độ nạp |
| P1 | Đầu cắm XH 2,54 mm, 4 chân | 1 | Nạp chương trình |
| OLED | Đầu cắm XH 2,54 mm, 4 chân | 1 | Cắm module màn hình OLED |
| OLED1 | Module OLED SH1106 1,3 inch, 128×64, I2C | 1 | Hiển thị trạng thái, mã sự kiện |
| JACKDC | Jack nguồn DC | 1 | Cấp nguồn 5 V |

Hình 2.15 là sơ đồ chân của các linh kiện còn lại trên bo, vẽ lại theo datasheet của từng linh kiện (AMS1117, S8050, 1N4148W). Nhóm dùng hình này cùng với sơ đồ nguyên lý (Hình 2.12) để hàn đúng chiều U2, Q1, D1, còi và đầu cắm màn hình.

*Hình 2.15: Sơ đồ chân các linh kiện trên mạch trạm cảnh báo (vẽ lại theo datasheet của từng linh kiện)*

### 2.7.3 Lưu đồ firmware

Firmware viết bằng Arduino framework trên PlatformIO, dùng các thư viện PubSubClient (MQTT), ArduinoJson (đọc, ghi JSON), Adafruit SH110X và Adafruit GFX (điều khiển màn hình OLED). Nguyên tắc chính là không dùng hàm chờ trong vòng lặp. Mọi việc định thời (nháy đèn, bíp còi, gửi lặp bản tin ACK, chống dội nút) đều dựa trên việc so sánh với thời gian đã trôi qua kể từ khi khởi động, nên nút bấm luôn được đọc kịp thời và đèn nháy đều.

*Hình 2.16: Lưu đồ vòng lặp firmware ESP32*

Mỗi vòng lặp chạy lần lượt chín bước:

1. Theo dõi WiFi: in ra cổng Serial mỗi khi WiFi đổi trạng thái, phục vụ ghi log khi thử.

2. Kết nối broker: nếu có WiFi mà chưa kết nối broker thì thử kết nối, tối đa 5 giây một lần. Khi kết nối được, đăng ký topic trạng thái (QoS 1) và topic heartbeat (QoS 0), gửi online lên topic status.

3. Xử lý MQTT: giữ kết nối và nhận bản tin. Bản tin heartbeat chỉ cập nhật thời điểm nhận nhịp cuối. Bản tin trạng thái được đọc để lấy đèn, còi Pi yêu cầu, danh sách pending, và bỏ khỏi danh sách gửi lặp các mã đã có trong acked.

4. Đọc nút SW1: chống dội 50 ms, chỉ xử lý lúc vừa nhấn xuống. Khi nhấn: tắt còi tại chỗ và chép các mã trong pending vào danh sách chờ gửi bản tin ACK.

5. Gửi xác nhận: nếu danh sách chờ gửi không rỗng và đang kết nối thì gửi bản tin ACK, lặp lại mỗi giây.

6. Chọn đầu ra: chọn đèn, còi thật sự bật. Nếu nghe được Pi (đang kết nối, đã có heartbeat, nhịp cuối cách đây dưới 6 giây) thì làm theo Pi. Nếu mất tín hiệu mà Pi đang yêu cầu đỏ nháy thì giữ đỏ nháy và còi; còn lại thì chuyển sang đỏ vàng xen kẽ, bíp ngắn. Nếu người trực đã bấm nút thì còi tắt, đèn giữ nguyên.

7. Cập nhật đầu ra: bật tắt LED và còi theo kiểu đã chọn.

8. Đọc nút SW4: chống dội 50 ms như SW1. Nếu người trực bấm nhanh, firmware xác nhận như với SW1 nhưng tính lúc nhả nút; nếu giữ từ 0,6 giây trở lên, firmware chuyển trang màn hình và không gửi xác nhận.

9. Cập nhật màn hình: vẽ lại màn hình OLED theo kiểu đèn đã chọn ở bước 6, khoảng 8 lần mỗi giây.

*Bảng 2.16: Các mốc thời gian trong firmware*

| **Thông số** | **Giá trị** |
| --- | --- |
| Đèn nháy | Sáng 0,5 s, tắt 0,5 s |
| Còi bíp chậm (cảnh báo quan sát) | Kêu 200 ms mỗi 2 s |
| Còi bíp ngắn (mất tín hiệu Pi) | Kêu 80 ms mỗi 1 s |
| Mất tín hiệu Pi | Không nhận heartbeat trong 6 s |
| Gửi lặp ACK | Mỗi 1 s |
| Thử kết nối lại broker | Mỗi 5 s |
| Chống dội nút | 50 ms |
| Vẽ lại màn hình OLED | Khoảng 8 lần mỗi giây (120 ms) |
| Bộ đệm bản tin MQTT | 512 byte |

Bộ đệm bản tin của PubSubClient mặc định chỉ 256 byte. Bản tin trạng thái dài hơn mức này sẽ bị bỏ mà không báo lỗi, nên firmware tăng bộ đệm lên 512 byte. Đây cũng là lý do Pi giới hạn trường acked ở 5 mã.

### 2.7.4 Màn hình hiển thị trạng thái

Đèn và còi cho người trực biết đang có cảnh báo hay không, nhưng không cho biết chi tiết: xâm nhập ở khu nào, mã sự kiện nào, hay vì sao trạm cảnh báo mất tín hiệu từ Pi. Trạm cảnh báo dùng một màn hình OLED 1,3 inch, độ phân giải 128×64 điểm ảnh, điều khiển bằng IC SH1106 qua giao tiếp I2C (SDA chân 21, SCL chân 22, địa chỉ 0x3C) để hiển thị các thông tin này. Màn hình cắm vào đầu cắm 4 chân có sẵn trên bo.

Màn hình chỉ hiển thị, không thay đổi cách hệ thống ra quyết định. Nội dung màn hình được chọn the co đúng kiểu đèn đã chọn ở bước chọn đầu ra, nên chữ trên màn hình luôn khớp với đèn, kể cả khi trạm cảnh báo mất tín hiệu từ Pi và tự chuyển sang đỏ vàng xen kẽ. Thông tin hiển thị lấy từ hai nguồn: các trường intr, obs, pending và seq của bản tin trạng thái, và trạng thái do chính trạm cảnh báo theo dõi như kết nối WiFi, kết nối broker, thời điểm nhận nhịp heartbeat cuối và số mã đang chờ gửi bản tin ACK. Việc đọc thêm các trường này không làm bản tin trạng thái dài thêm, nên bộ đệm 512 byte vẫn đủ.

Màn hình có hai trang, số trang đang xem được ghi ở góc trên bên phải. Trang thứ nhất là trang trạng thái và chia thành ba phần. Dòng trên cùng hiển thị tình trạng kết nối dưới dạng W:OK M:OK Pi:OK (WiFi, broker MQTT, tín hiệu từ Pi), giúp người trực phân biệt nhanh lỗi nằm ở mạng hay ở Pi. Phần giữa là tiêu đề chữ cỡ lớn cho biết tình huống; ở ba tình huống cần người trực chú ý, tiêu đề được đảo màu và nhấp nháy cùng nhịp với đèn. Phần dưới gồm tối đa bốn dòng chữ nhỏ ghi chi tiết.

Trang thứ hai hiển thị chi tiết kết nối, gồm tên mạng WiFi, địa chỉ IP, cường độ sóng, địa chỉ broker, mã trạng thái MQTT và thời gian từ nhịp heartbeat cuối. Nhờ trang này, người vận hành tìm được lỗi mạng ngay trên bo mà không cần máy tính. Khi đang ở trang thứ hai, bấm nhanh SW4 sẽ quay về trang thứ nhất. Màn hình cũng tự quay về trang thứ nhất sau 30 giây, hoặc ngay khi có cảnh báo chưa xác nhận, để người trực không bỏ lỡ cảnh báo.

*Hình 2.17: Một số ví dụ hiển thị trên màn hình OLED*

Hình 2.17 trình bày ba ví dụ tiêu biểu: trạng thái bình thường (AN TOAN), cảnh báo xâm nhập (XAM NHAP) và mất hình (MAT HINH).

Nội dung hiển thị của tất cả các tình huống, gồm cả những tình huống không có trong hình, được liệt kê trong Bảng 2.17 và xếp theo thứ tự ưu tiên của Bảng 2.10.

*Bảng 2.17: Nội dung màn hình OLED theo từng tình huống*

| **Ưu tiên** | **Tình huống** | **Tiêu đề** | **Thông tin chi tiết** |
| --- | --- | --- | --- |
| 1 | Đang cảnh báo xâm nhập | XAM NHAP (nháy, đảo màu) | Mã sự kiện, các khu có người, nhắc bấm nút xác nhận; ghi “đã tắt còi tại chỗ” nếu người trực đã bấm nút khi mất mạng |
| 2 | Trạm cảnh báo mất tín hiệu từ Pi | MAT PI (nháy, đảo màu) | Nguyên nhân (mất WiFi, mất kết nối broker hoặc Pi không gửi heartbeat), thời gian từ nhịp heartbeat cuối, số mã đang chờ gửi bản tin ACK |
| 3 | Cảnh báo quan sát chưa xác nhận | MAT HINH (nháy, đảo màu) | Mã sự kiện quan sát, camera bị che hoặc mất ảnh, nhắc bấm nút xác nhận |
| 4 | Xâm nhập đã xác nhận, chờ vắng người | CHO VANG | Mã sự kiện, các khu có người, đang chờ khu cấm vắng |
| 5 | Mất quan sát, đã xác nhận | CAMERA | Mã sự kiện quan sát, đang chờ camera nhìn lại được |
| 6 | Bình thường | AN TOAN | Không có cảnh báo, thời gian từ nhịp heartbeat cuối, số thứ tự của bản tin trạng thái |

Font chữ mặc định của thư viện Adafruit GFX không có dấu tiếng Việt, nên nội dung trên màn hình được viết không dấu. Để không ảnh hưởng tới việc đọc nút và nháy đèn, màn hình không được vẽ lại ở mỗi vòng lặp mà chỉ khoảng 8 lần mỗi giây, cũng theo cách so sánh với thời gian đã trôi qua. Mỗi lần vẽ, toàn bộ khung hình 1 KB được gửi qua I2C ở tốc độ 400 kHz, mất khoảng 25 ms.

Khi ESP32 khởi động, màn hình hiển thị lời chào gồm tên hệ thống và một thanh tiến trình trong 2 giây, sau đó chuyển sang trang trạng thái. Nếu không tìm thấy màn hình trên bus I2C, firmware ghi log ra cổng Serial và bỏ qua phần hiển thị; đèn, còi và nút bấm vẫn hoạt động bình thường. Như vậy màn hình là phần bổ sung thông tin, hỏng màn hình không làm mất chức năng cảnh báo.

## 2.8 Kết luận chương 2

Chương 2 đã trình bày thiết kế của hệ thống từ yêu cầu tới từng khối. Raspberry Pi 4 đọc camera bằng một luồng riêng để luôn xử lý ảnh mới nhất, chạy YOLO11n định dạng NCNN ở ảnh 320 px, xác định người theo 4 khu dọc và chỉ báo động khi cửa sổ 2 giây có đủ bằng chứng. Hai máy trạng thái độc lập theo dõi xâm nhập và khả năng quan sát của camera, với nguyên tắc khung hình không nhìn được thì không bao giờ được coi là vắng người. Trạng thái được ghi nguyên tử ra file để khôi phục sau khi khởi động lại. Pi và trạm cảnh báo trao đổi qua broker Mosquitto cục bộ có tài khoản và phân quyền; trạm cảnh báo chỉ làm theo đèn, còi Pi gửi, tự phát hiện mất tín hiệu qua heartbeat và gửi lặp bản tin xác nhận cho tới khi Pi ghi nhận. Song song, nhóm thiết kế quy trình dữ liệu và tinh chỉnh mô hình cho các điều kiện quan sát khó: chụp dữ liệu theo phiên tại hiện trường, chia tập theo phiên, trộn ảnh COCO vào tập train và viết luật chọn mô hình trước khi huấn luyện.

# CHƯƠNG 3: TRIỂN KHAI VÀ ĐÁNH GIÁ HOẠT ĐỘNG HỆ THỐNG

Một hệ thống cảnh báo chỉ có giá trị khi nó hoạt động đúng trong điều kiện thật: camera có thể bị che hoặc rút cáp, router có thể mất điện, Raspberry Pi có thể khởi động lại giữa lúc đang báo động. Các thuật toán chạy đúng trên máy tính chưa đủ để khẳng định điều đó. Vì vậy chương này lắp đặt toàn bộ hệ thống trên phần cứng thật tại một phòng ở, rồi kiểm chứng bốn yêu cầu chức năng và bốn yêu cầu phi chức năng đặt ra ở Chương 2 bằng phép đo hoặc phép thử cụ thể. Kết quả cho biết hệ thống đã sẵn sàng tới đâu để dùng ở một nơi thật, và những chỉ tiêu nào còn cần đo thêm.

## 3.1 Thiết lập hệ thống

### 3.1.1 Sơ đồ thiết lập

Sơ đồ bố trí hệ thống nhìn từ trên xuống.

*Hình 3.1: Sơ đồ thiết lập hệ thống*

Camera Logitech C270 đặt ở góc cửa sổ, nằm ngang, cao khoảng 1,6 m, quan sát cả phòng. Khung hình 640×480 được chia thành 4 khu dọc theo các mốc 160, 320 và 480 điểm ảnh; khu 2 và 3 là khu cấm. Raspberry Pi 4 đặt cạnh camera, nối với camera qua cáp USB. Pi đọc hình, chạy mô hình phát hiện người, xét người thuộc khu nào, giữ trạng thái của hệ thống và chạy luôn broker MQTT. Router WiFi đặt gần Pi, tạo mạng nội bộ cho Pi và trạm cảnh báo; bản tin chỉ đi qua router, không cần Internet. Trạm cảnh báo ESP32 đặt trên bàn người trực: bật đèn và còi theo trạng thái Pi gửi, gửi xác nhận khi người trực bấm nút. Laptop trong cùng mạng dùng để xem luồng hình có vẽ khu cấm và khung người, đồng thời theo dõi bản tin MQTT khi thử nghiệm.

### 3.1.2 Thiết bị và phần mềm

*Bảng 3.1: Phần cứng dùng trong thử nghiệm*

| **Thiết bị** | **Thông số** |
| --- | --- |
| Máy tính nhúng | Raspberry Pi 4 Model B, RAM 4 GB, có tản nhiệt và quạt, nguồn 5 V 3 A, thẻ nhớ 32 GB |
| Camera | Logitech C270, USB, MJPEG 640×480 30 fps |
| Trạm cảnh báo | Bo mạch tự thiết kế, module ESP-32S, 3 LED, còi, 4 nút |
| Mạng | Router WiFi sẵn có, Pi và ESP32 cùng nối vào mạng WiFi nội bộ |

*Bảng 3.2: Phần mềm và phiên bản*

| **Thành phần** | **Phiên bản** |
| --- | --- |
| Hệ điều hành Pi | Raspberry Pi OS (Debian GNU/Linux 13 “trixie”) |
| Ultralytics | 8.4.194 |
| NCNN | 1.0.20261020 |
| PyTorch (CPU) | 2.15.0 |
| OpenCV | 5.0.0.93 khi đo hiệu năng riêng mô hình; 4.14.0.94 cho các phép đo còn lại |
| Broker MQTT | Mosquitto 2.0.21 |
| Thư viện MQTT trên Pi | paho-mqtt 2.1.0 |
| Firmware ESP32 | Arduino framework trên PlatformIO, PubSubClient 2.8, ArduinoJson 7 |

Trạm cảnh báo sau khi hàn linh kiện, gồm module ESP-32S, ba đèn đỏ, vàng, xanh lá, còi, bốn nút bấm và jack nguồn DC.

*Hình 3.2: Trạm cảnh báo sau khi hàn linh kiện*

Nhóm đo điện áp trên trạm cảnh báo bằng đồng hồ vạn năng ở trạng thái bình thường và khi đang cảnh báo. Đường 3,3 V giữ 3,40 V ở mọi trạng thái, nằm trong dải 3,0–3,6 V của ESP32. Khi còi kêu, điện áp giữa cực góp và cực phát của transistor điều khiển còi chỉ 0,02–0,05 V, tức transistor dẫn bão hòa. Dòng tổng của bo là 75 mA khi bình thường và 100 mA khi cảnh báo.

## 3.2 Hiệu năng trên Raspberry Pi

Phép đo này kiểm chứng yêu cầu về hiệu năng trên Raspberry Pi, đồng thời cho thấy việc phát hiện người được thực hiện ngay trên Pi, không cần gửi ảnh ra ngoài. Nhóm chạy mô hình gốc YOLO11n định dạng NCNN, ảnh 320 px, liên tục khoảng 45 phút (2.522 mẫu, mỗi giây một mẫu) trong phòng khoảng 25 °C, ghi số ảnh xử lý mỗi giây, thời gian suy luận, CPU, RAM, nhiệt độ và cờ hạ xung.

*Bảng 3.3: Hiệu năng YOLO11n NCNN 320 px trên Raspberry Pi 4*

| **Chỉ số** | **Nhỏ nhất** | **Trung bình** | **Lớn nhất** |
| --- | --- | --- | --- |
| FPS | 2,88 (một lần, phút thứ 15) | 7,47 | 7,61 |
| Thời gian suy luận (ms) | 96,3 | 98,5 | 301,7 (cùng lần trên) |
| CPU (%) | 10,0 | 73,6 | 82,2 |
| RAM đang dùng (MB) | 731 | 739 | 771 |
| Nhiệt độ CPU (°C) | 37,0 | 48,7 | 51,1 |
| Xung nhịp CPU (MHz) | 1.800 | 1.800 | 1.800 |

*Hình 3.3: FPS, nhiệt độ và CPU trong 45 phút đo*

Pi xử lý trung bình 7,47 ảnh/giây; bỏ qua 5 giây đầu, 99% số mẫu đạt từ 7,38 ảnh/giây trở lên. Lần chậm duy nhất là một giây chỉ xử lý được 2,88 ảnh (một lần suy luận mất 301,7 ms); cửa sổ 2 giây gồm giây này và một giây bình thường liền kề, nên vẫn có khoảng 2,88 + 7,4 ≈ 10 ảnh, trên mức tối thiểu 8 ảnh. Xung nhịp giữ 1.800 MHz, không lần nào hạ xung, nhiệt độ cao nhất 51,1 °C. Toàn bộ xử lý ảnh diễn ra trên Pi, hình ảnh không gửi ra ngoài.

Nhóm cũng kiểm tra ảnh hưởng của luồng hình xem trên laptop: khi chương trình chính chạy đủ thành phần, bật luồng hình và mở xem trên laptop chỉ làm tốc độ xử lý giảm khoảng 0,7% so với khi tắt luồng hình, và không có lần hạ xung nào. Như vậy có thể bật luồng hình khi trình diễn mà không ảnh hưởng tới việc phát hiện.

## 3.3 Tinh chỉnh mô hình

Phần này kiểm chứng yêu cầu về tinh chỉnh mô hình: sau tinh chỉnh, recall phải tăng ở điều kiện quan sát khó mà cảnh bình thường không giảm.

### 3.3.1 Dữ liệu và cấu hình huấn luyện

Dữ liệu tự chụp gồm 13 phiên bằng camera. Phiên s05 được gán tay hoàn toàn; các phiên còn lại được vẽ khung nháp bằng mô hình gốc rồi soát và sửa tay từng ảnh.

*Bảng 3.4: Các phiên dữ liệu*

| **Phiên** | **Chỗ chụp** | **Số ảnh** | **Tập** |
| --- | --- | --- | --- |
| s01 | Góc bàn máy tính | 219 | train |
| s02 | Góc cửa sổ | 219 | train |
| s03 | Phòng khác | 219 | train |
| s06–s09 | Góc cửa sổ | 880 | train |
| s10 | Hành lang khác, ngược sáng | 220 | train |
| s04, s05 | Góc cửa sổ | 440 | val |
| s11 | Phòng có sofa, vài góc nhìn | 220 | val |
| s12 | Góc cửa sổ (cảnh A) | 220 | test |
| s13 | Góc khác trong phòng có sofa (cảnh B) | 220 | test |

Tập train gồm 1.757 ảnh tự chụp và 2.000 ảnh COCO 2017 [5] cảnh trong nhà có 2–6 người, tổng 3.757 ảnh với 6.384 khung người; COCO chỉ dùng cho train. Tập val gồm ba phiên có nhiều người và nhiều người ở xa, bị che: 660 ảnh, 1.133 người. Tập test gồm hai phiên chụp sau khi mô hình đã được khóa, ở hai cảnh của phòng đặt camera: 440 ảnh, 425 người, trong đó 15 ảnh không có người.

Mô hình xuất phát từ YOLO11n [7] đã học trên COCO, ảnh 320 px, một lớp người, khóa 10 lớp đầu (phần xương sống), batch 16, 100 epoch không dừng sớm, huấn luyện 3 lần với seed 0, 1 và 2 trên một máy có GPU (mỗi seed khoảng 9 phút).

Luật đánh giá được viết trước khi huấn luyện. Trước khi chạy test, mô hình phải qua một cổng trên val: recall trung bình 3 seed cao hơn mô hình gốc. Seed đưa lên Pi là seed có mAP50-95 trên val cao nhất, chốt trước khi chụp test. Mã băm SHA256 của ba file trọng số được ghi lại trước khi chụp hai phiên test; lúc chạy test, nhóm so mã băm để chắc chắn dùng đúng mô hình đã khóa. Tập test chạy đúng một lần cho mô hình gốc và mô hình tinh chỉnh. Yêu cầu này đạt khi trung bình 3 seed trên test có recall cao hơn mô hình gốc và mAP50 không thấp hơn mô hình gốc quá 0,01; nếu không đạt, hệ thống dùng mô hình gốc.

### 3.3.2 Kết quả trên tập val và tập test

Bảng 3.5 là kết quả trên tập val.

*Bảng 3.5: Kết quả trên tập val*

| **Mô hình** | **P** | **R** | **mAP50** | **mAP50-95** |
| --- | --- | --- | --- | --- |
| Mô hình gốc | 0,882 | 0,768 | 0,848 | 0,613 |
| Tinh chỉnh, seed 0 | 0,889 | 0,785 | 0,890 | 0,633 |
| Tinh chỉnh, seed 1 | 0,888 | 0,773 | 0,871 | 0,625 |
| Tinh chỉnh, seed 2 | 0,888 | 0,816 | 0,891 | 0,638 |
| Trung bình 3 seed | 0,888 ± 0,001 | 0,791 ± 0,022 | 0,884 ± 0,011 | 0,632 ± 0,007 |

*Ghi chú: giá trị sau dấu ± là độ lệch chuẩn mẫu (chia cho n − 1) của ba seed.*

Cả ba seed cao hơn mô hình gốc ở cả bốn chỉ số, recall trung bình 0,791 so với 0,768, nên cổng val đạt; seed 2 được chốt để đưa lên Pi nếu yêu cầu về tinh chỉnh mô hình đạt.

Để làm rõ quá trình huấn luyện, Hình 3.4 và Hình 3.5 trình bày các chỉ số được ghi lại sau mỗi epoch. Hình 3.4 là box loss, tức phần hàm mất mát đo độ lệch về vị trí và kích thước giữa khung dự đoán và khung nhãn; giá trị càng nhỏ thì khung dự đoán càng khít với người trong ảnh. Hình 3.5 là mAP50-95 và recall trên tập val. Cả hai hình được hiển thị bằng công cụ TensorBoard, trong đó trục ngang là số epoch, mỗi đường ứng với một seed, và bảng phía dưới mỗi đồ thị ghi giá trị ở epoch 100.

Trên tập train, box loss của ba lần huấn luyện gần như trùng nhau. Giá trị này tăng nhẹ trong vài epoch đầu, sau đó giảm dần xuống khoảng 0,83 ở epoch 90. Sang epoch 91, box loss giảm đột ngột xuống khoảng 0,71 và còn khoảng 0,68 khi kết thúc huấn luyện. Nguyên nhân của bước giảm này là thư viện huấn luyện tắt phép ghép 4 ảnh (mosaic) trong 10 epoch cuối. Khi không còn ghép, người trong ảnh ít bị thu nhỏ và bị cắt hơn nên mô hình dễ dự đoán đúng khung hơn; điều này không có nghĩa là mô hình đột nhiên học tốt hơn.

Trên tập val, box loss dao động mạnh giữa các epoch, vì vậy nhóm so sánh giá trị trung bình của từng giai đoạn thay vì từng epoch riêng lẻ. Từ epoch 31 đến epoch 60, box loss trung bình của seed 0, seed 1 và seed 2 lần lượt là 1,09; 1,11 và 1,09. Trong 10 epoch cuối, các giá trị tương ứng tăng lên 1,14; 1,15 và 1,16, tức tăng khoảng 4% đến 6%. Như vậy, càng về cuối, mô hình càng khớp với ảnh train nhưng lại vẽ khung kém khít hơn trên ảnh val. Đây là dấu hiệu của hiện tượng quá khớp, dù mức tăng không lớn.

*Hình 3.4: Box loss trên tập train và tập val khi huấn luyện*

Hình 3.5 cho thấy mAP50-95 trên tập val cũng không tăng mãi theo số epoch. Chỉ số này đạt mức cao nhất ở epoch 31 với seed 0, epoch 62 với seed 1 và epoch 46 với seed 2. Với mỗi seed, bộ trọng số ở epoch có mAP50-95 cao nhất được giữ lại, và đó chính là các mô hình được đánh giá trong Bảng 3.5. Nếu lấy mô hình ở epoch cuối cùng, mAP50-95 của ba seed chỉ còn 0,613; 0,615 và 0,602, tức xấp xỉ hoặc thấp hơn mức 0,613 của mô hình gốc.

Số epoch mà mô hình tinh chỉnh tốt hơn mô hình gốc cũng không nhiều. Trong 100 epoch, mAP50-95 cao hơn mô hình gốc ở 30 epoch với seed 0, 18 epoch với seed 1 và 20 epoch với seed 2. Recall ở epoch cuối của cả ba seed vẫn cao hơn mô hình gốc, lần lượt là 0,812; 0,781 và 0,789 so với 0,768, nhưng chỉ số này thay đổi nhiều giữa các epoch liền nhau. Do đó, một phần mức chênh lệch so với mô hình gốc trong Bảng 3.5 đến từ việc chọn epoch tốt nhất trên chính tập val. Kết quả trên tập val vì vậy có thể cao hơn khả năng thật của mô hình, và cần được kiểm tra lại trên tập test, là tập ảnh không dùng để huấn luyện hay chọn mô hình.

*Hình 3.5: mAP50-95 và recall trên tập val khi huấn luyện*

Bảng 3.6 là kết quả chạy một lần trên tập test.

*Bảng 3.6: Kết quả trên tập test*

| **Mô hình** | **P** | **R** | **mAP50** | **mAP50-95** |
| --- | --- | --- | --- | --- |
| Mô hình gốc | 0,763 | 0,791 | 0,847 | 0,615 |
| Tinh chỉnh, seed 0 | 0,707 | 0,568 | 0,695 | 0,489 |
| Tinh chỉnh, seed 1 | 0,682 | 0,842 | 0,866 | 0,577 |
| Tinh chỉnh, seed 2 | 0,335 | 0,692 | 0,513 | 0,387 |
| Trung bình 3 seed | 0,575 ± 0,208 | 0,701 ± 0,137 | 0,691 ± 0,177 | 0,484 ± 0,095 |

*Ghi chú: giá trị sau dấu ± là độ lệch chuẩn mẫu (chia cho n − 1) của ba seed.*

Trên tập test, trung bình 3 seed có recall 0,701 so với 0,791 của mô hình gốc và mAP50 thấp hơn 0,156. Vì recall đã thấp hơn mô hình gốc, yêu cầu về tinh chỉnh mô hình chưa đạt ngay ở vế recall tăng ở điều kiện quan sát khó; hệ thống dùng mô hình gốc YOLO11n làm cấu hình chính thức.

Ba seed cho kết quả rất khác nhau. Xét riêng từng cảnh, seed 2 tìm được gần hết người ở cả hai cảnh (recall 0,909 ở cảnh A và 0,946 ở cảnh B) nhưng vẽ nhiều khung ở chỗ không có người, nên precision chỉ còn 0,380 và 0,298. Seed 0 thì ngược lại: ở cảnh B, precision đạt 0,869 nhưng recall chỉ 0,414, tức bỏ sót hơn một nửa số người. Seed 1 là seed duy nhất cân bằng được hai chỉ số, nhưng ở cảnh A precision vẫn thấp hơn mô hình gốc (0,527 so với 0,866). Ba lần huấn luyện có cùng dữ liệu và cùng cấu hình, chỉ khác seed, nên sự khác biệt này cho thấy với lượng dữ liệu tự chụp ít (1.757 ảnh, vài người, một số phòng), mô hình tinh chỉnh còn phụ thuộc nhiều vào khởi tạo ngẫu nhiên, và kết quả tốt trên tập val chưa dự báo đúng kết quả trên tập test.

Phép đánh giá có một số giới hạn. Nhãn hai phiên test được vẽ nháp bằng mô hình gốc rồi sửa tay, nên có thể nghiêng về mô hình gốc; tuy vậy, chênh lệch mAP50 0,156 lớn hơn nhiều so với mức lệch này. Cảnh B gần với góc chụp của một số phiên train. Mỗi phiên test gần như chỉ có một người, nên khả năng tổng quát sang người lạ chưa được đo đầy đủ.

## 3.4 Truyền thông MQTT và trạm cảnh báo

Phần này kiểm chứng yêu cầu cảnh báo và xác nhận tại trạm cảnh báo, đồng thời kiểm tra hệ thống vẫn cảnh báo được khi không có kết nối Internet. Khi thử nghiệm, nhóm theo dõi cùng lúc nhật ký của chương trình chính, công cụ theo dõi bản tin MQTT trên Pi và cổng Serial của ESP32. Hình 3.6 là một đoạn log của chương trình chính: chương trình báo sẵn sàng, camera bị che quá 5 giây thì chuyển sang mất quan sát (sự kiện O27), người đi vào khu 2 thì báo động (sự kiện I90), và mỗi sự kiện được xác nhận khi bấm nút.

*Hình 3.6: Log của chương trình chính khi che camera rồi đi vào khu 2*

Hình 3.7 là các bản tin MQTT trong cùng lần thử với Hình 3.6: mỗi khi trạng thái đổi, Pi gửi trạng thái mới kèm sự kiện; bấm nút thì ESP32 gửi bản tin ACK, và Pi gửi lại trạng thái có mã vừa được xác nhận.

*Hình 3.7: Các bản tin MQTT trong cùng lần thử với Hình 3.6*

**Chạy đầu cuối.** Với mô hình gốc, người đi vào khu 2 hoặc 3 làm trạm cảnh báo nháy đỏ và còi kêu; bấm nút thì sự kiện được xác nhận; người rời khu thì đèn về xanh. Người chỉ thoáng qua khu cấm thì hệ thống lên trạng thái nghi ngờ rồi về bình thường, không báo động. Che camera làm đèn vàng nháy, xác nhận thì vàng sáng, bỏ che thì về xanh. Dừng chương trình chính làm trạm cảnh báo chuyển sang đỏ và vàng xen kẽ, báo mất tín hiệu từ Pi.

**Không có Internet.** Nhóm rút dây WAN của router; Pi không còn ping được ra Internet, nhưng người đi vào khu cấm vẫn làm còi kêu, bấm nút vẫn xác nhận được, và trạm cảnh báo không lần nào báo mất tín hiệu từ Pi. Phép thử này chỉ kiểm tra đường đi của bản tin giữa Pi, broker và ESP32.

**Phân quyền broker.** Kết nối không có tài khoản bị broker từ chối. Tài khoản của ESP32 không ghi được lên topic trạng thái của Pi, và tài khoản của Pi không ghi được bản tin ACK giả lên topic của ESP32: broker trả mã 135 (Not authorized). Cùng hai tài khoản đó ghi lên nhánh topic của chính mình thì thành công, chứng tỏ bản tin bị chặn do phân quyền chứ không do sai mật khẩu.

## 3.5 Đánh giá hoạt động hệ thống

Mọi phép thử trong phần này dùng mô hình gốc và cùng bộ tham số: cửa sổ T = 2 giây, cần ít nhất K_min = 5 ảnh thấy người, tỷ lệ p = 0,5, tối thiểu n_min = 8 ảnh trong cửa sổ, ngưỡng tin cậy 0,25. Bộ tham số được đặt theo tốc độ đo được trên Pi, không chọn lại trên tập val vì ảnh val thưa hơn nhiều so với khoảng 8 ảnh/giây mà Pi xử lý khi chạy thật.

### 3.5.1 Độ trễ cảnh báo

Phép đo này kiểm chứng chỉ tiêu độ trễ của yêu cầu cảnh báo nhanh và ít báo nhầm. Nhóm dán băng dính dọc trên tường đúng ranh giới khu 1 và khu 2, đặt điện thoại sát camera quay video 30 khung hình/giây thấy cả băng dính và đèn đỏ của trạm cảnh báo. Mỗi lượt, một người đi bình thường từ khu 1 sang khu 2. Đọc video từng khung, độ trễ là khoảng thời gian từ lúc giữa thân người qua băng dính tới lúc đèn đỏ sáng, sai số khoảng ±0,07 giây. Kết quả 8 lượt ở Bảng 3.7.

*Bảng 3.7: Tổng hợp độ trễ cảnh báo*

| **Chỉ số** | **Giá trị** |
| --- | --- |
| Trung bình ± độ lệch chuẩn (chia n − 1) | 1,31 ± 0,50 s |
| Trung vị | 1,35 s |
| Nhỏ nhất / lớn nhất | 0,67 s / 2,30 s |
| Số lượt dưới 2 s | 7/8 (87,5%) |
| Bỏ sót (đi vào khu mà không báo động) | 0 |

Độ trễ trung bình 1,31 giây nằm trong khoảng 1,2–1,5 giây ước tính theo từng khâu. Phần lớn thời gian đến từ luật cửa sổ: người phải được thấy trong khoảng p × T ≈ 1 giây, còn mỗi lần suy luận chỉ khoảng 0,1 giây. Vì đèn nháy theo nhịp 0,5 giây, số đo tới lúc đèn sáng là cận trên của độ trễ tới lúc còi kêu. Để khẳng định 95% số lần dưới 2 giây với độ tin cậy 95% cần ít nhất 59 lượt liên tiếp đều dưới 2 giây (0,95^59 ≈ 0,05); phép đo mới có 8 lượt và có một lượt 2,30 giây, nên chỉ tiêu độ trễ chưa kết luận được.

### 3.5.2 Chạy liên tục và báo động giả

Phép thử này kiểm chứng chỉ tiêu báo động giả của yêu cầu cảnh báo nhanh và ít báo nhầm, đồng thời cho thấy luật cửa sổ thời gian loại được những lần mô hình chỉ thấy người trong chốc lát. Nhóm cho hệ thống chạy liên tục từ buổi tối tới sau nửa đêm trong phòng bật đèn, sinh hoạt bình thường; mỗi sự kiện được đối chiếu với người trực (Bảng 3.8).

*Bảng 3.8: Kết quả chạy liên tục 6,4 giờ*

| **Mục** | **Kết quả** |
| --- | --- |
| Thời gian chạy | 6 giờ 24 phút |
| Sự kiện xâm nhập | 2, cả hai có người thật trong khu cấm |
| Báo động giả | 0 |
| Nghi ngờ nhưng không báo động | 3 lần, mỗi lần về bình thường sau khoảng 2 giây |
| Cảnh báo quan sát | 0 |
| Ảnh hỏng từ camera | 1 lần, chương trình chạy tiếp |
| Mất kết nối MQTT | 0 |
| Treo hoặc tự dừng | Không |
| Nhiệt độ CPU cao nhất | 48,7 °C |
| Hạ xung | Không |

Ba lần nghi ngờ cho thấy cửa sổ T giây làm đúng việc: mô hình thấy người trong vài ảnh nhưng chưa đủ bằng chứng nên không báo động. Không có báo động giả nào trong 6,4 giờ không có nghĩa tỷ lệ báo giả bằng 0; theo quy tắc “ba chia n”, với độ tin cậy 95%, tỷ lệ báo giả không quá khoảng 3 / 6,4 ≈ 0,47 lần mỗi giờ.

### 3.5.3 Kịch bản sự cố

Phép thử này kiểm chứng yêu cầu hoạt động ổn định khi có sự cố, đồng thời cho thấy các chức năng tự mở lại camera, giám sát camera, xác nhận bằng nút bấm, lưu và khôi phục trạng thái đều hoạt động đúng trên phần cứng thật. Mỗi kịch bản thử một lần, riêng K4 thử hai lần; chỉ những lần có nhật ký làm bằng chứng mới được ghi nhận (Bảng 3.9).

*Bảng 3.9: Kết quả thử 7 kịch bản sự cố*

| **Kịch bản** | **Kết quả mong đợi** | **Kết quả** |
| --- | --- | --- |
| K1: Đang cảnh báo → che camera → xác nhận → bỏ che | Sự kiện vẫn mở, chỉ kết thúc khi khu cấm vắng đủ T giây | Đạt |
| K2: Che camera, đi vào khu cấm, bỏ che | Cảnh báo ngay, ghi nhãn xâm nhập sau mất quan sát | Đạt; còi kêu khoảng 2 s sau khi bỏ che |
| K3: Đang cảnh báo → tắt router → bấm nút → bật router | Còi tắt tại chỗ, kết nối lại thì xác nhận được đồng bộ | Đạt; đèn đỏ sáng 45 s sau khi cắm điện router |
| K4 (lần 1): Đang cảnh báo → dừng chương trình chính → chạy lại | Sự kiện được khôi phục, trạm cảnh báo báo tiếp | Đạt |
| K4 (lần 2): Đang cảnh báo → khởi động lại Pi | Sự kiện được khôi phục, trạm cảnh báo báo tiếp | Đạt |
| K5: Người vẫn trong khu sau khi sự kiện kết thúc | Mở sự kiện mới | Đạt; còi kêu lại |
| K6: Rút cáp camera rồi cắm lại | Cảnh báo quan sát, camera tự mở lại | Đạt; quan sát tốt trở lại 9,48 s sau khi cắm cáp |
| K7: Mất điện ngay sau khi trạng thái đổi | File trạng thái không bị hỏng | Đạt |

Cả 8 lần thử đều đạt. Ở K1, khi camera bị che, sự kiện xâm nhập không bị đóng dù người đã rời khu, vì hệ thống chỉ tin khu cấm vắng khi camera nhìn tốt liên tục T giây. Ở K2, một lần bấm nút xác nhận cùng lúc cả sự kiện xâm nhập và cảnh báo quan sát. Ở K3, trong lúc mất mạng, trạm cảnh báo vẫn giữ đèn đỏ nháy và nút bấm vẫn tắt được còi tại chỗ; khi router có điện lại, xác nhận được đồng bộ về Pi. Ở K4 và K7, sau khi chương trình chạy lại, khởi động lại Pi hoặc rút điện, file trạng thái vẫn đọc được, cả trạng thái xâm nhập và trạng thái quan sát được khôi phục đúng, mã sự kiện tiếp theo không bị trùng. Các nhánh phụ khó tạo trên phần cứng được kiểm thêm bằng giả lập và kiểm thử tự động.

### 3.5.4 Dịch vụ tự chạy và tự khôi phục

Phép thử này kiểm chứng khả năng tự khôi phục khi chương trình bị dừng hoặc bị treo, một chỉ tiêu thuộc yêu cầu hoạt động ổn định khi có sự cố. Chương trình chính được cài thành dịch vụ của hệ điều hành: tự chạy khi Pi khởi động, tự chạy lại sau 5 giây nếu bị dừng; vòng lặp chính gửi tín hiệu watchdog mỗi 2 giây cùng lúc với heartbeat, quá 15 giây không có tín hiệu thì chương trình bị coi là treo và được chạy lại. Kết quả ở Bảng 3.10.

*Bảng 3.10: Kết quả thử dịch vụ tự khôi phục*

| **Phép thử** | **Kết quả** | **Thời gian khôi phục** |
| --- | --- | --- |
| Chương trình bị dừng đột ngột | Phát hiện sau 0,14 s, chương trình được chạy lại | 14,2 s |
| Chương trình bị treo | Watchdog hết hạn sau 14,7 s, chương trình được dừng và chạy lại | 28,9 s |
| Dừng đột ngột khi đang báo động | Cảnh báo được khôi phục, trạm vẫn đỏ nháy, bấm nút xác nhận đúng | 14,2 s |
| Dừng dịch vụ có chủ đích | Chương trình tắt gọn, không tự chạy lại | Tắt xong sau 2,6 s |
| Khởi động lại Pi | Dịch vụ tự chạy, trạm cảnh báo về xanh khoảng 2 phút sau | Sẵn sàng sau 64,6 s |

Khi Pi đang chạy, chương trình sẵn sàng sau khoảng 9 giây kể từ lúc được chạy lại; ngay sau khi bật Pi, thời gian này là 64,6 đến 89,7 giây, phần lớn để nạp thư viện từ thẻ nhớ.

## 3.6 Đánh giá chung

*Bảng 3.11: Đối chiếu yêu cầu và kết quả*

| **Loại** | **Yêu cầu** | **Kết quả** | **Đánh giá** |
| --- | --- | --- | --- |
| Chức năng | Phát hiện người ngay trên Raspberry Pi | 7,47 ảnh/giây trên Pi, ảnh không gửi ra ngoài; chạy liên tục 6,4 giờ; camera tự mở lại 9,48 s sau khi cắm lại cáp (K6) | Đạt |
| Chức năng | Báo động xâm nhập theo khu cấm | Người vào khu 2, 3 thì báo động; 3 lần nghi ngờ trong 6,4 giờ không gây báo động; người chỉ đi ngang qua không gây báo động | Đạt |
| Chức năng | Giám sát camera | Che camera và rút cáp đều tạo cảnh báo quan sát (K1, K2, K6) | Đạt |
| Chức năng | Cảnh báo và xác nhận tại trạm cảnh báo | Hệ thống chạy đầu cuối (Hình 3.7); một lần bấm xác nhận cả xâm nhập và quan sát (K2); dừng chương trình chính thì trạm chuyển đỏ vàng xen kẽ | Đạt |
| Phi chức năng | Cảnh báo nhanh và ít báo nhầm | Độ trễ trung bình 1,31 s, 7/8 lượt dưới 2 s; 0 báo động giả trong 6,4 giờ (không quá khoảng 0,47 lần/giờ, độ tin cậy 95%) | Độ trễ: chưa kết luận; báo nhầm: số đo mô tả |
| Phi chức năng | Tinh chỉnh mô hình | Đạt cổng val, nhưng trên tập test độc lập trung bình 3 seed có recall 0,701 so với 0,791, mAP50 0,691 so với 0,847 | Chưa đạt |
| Phi chức năng | Hiệu năng trên Raspberry Pi | Trung bình 7,47 ảnh/giây, 99% số mẫu từ 7,38 ảnh/giây trở lên; không hạ xung | Đạt |
| Phi chức năng | Hoạt động ổn định khi có sự cố | 8 lần thử 7 kịch bản (mỗi kịch bản một lần, khởi động lại Pi hai lần) đều đúng, kể cả mất điện; rút dây WAN vẫn báo động và xác nhận được; dịch vụ tự chạy lại sau 14,2 s khi bị dừng, 28,9 s khi bị treo | Đạt (mỗi kịch bản thử một lần) |

Cả bốn yêu cầu chức năng đều đạt trên phần cứng thật. Trong các yêu cầu phi chức năng, yêu cầu về hiệu năng trên Raspberry Pi đạt; yêu cầu hoạt động ổn định khi có sự cố đạt, với lưu ý mỗi kịch bản mới được thử một lần. Với yêu cầu cảnh báo nhanh và ít báo nhầm, yêu cầu chưa đặt ngưỡng cho tỷ lệ báo động giả, nên kết quả không có báo động giả nào trong 6,4 giờ là số đo mô tả; trong thời gian này chỉ có hai sự kiện xâm nhập thật, nên khả năng bỏ sót chưa được đánh giá; chỉ tiêu độ trễ chưa kết luận được do số lượt đo còn ít. Yêu cầu về tinh chỉnh mô hình chưa đạt, nên hệ thống dùng mô hình gốc làm cấu hình chính thức.

## 3.7 Kết luận chương 3

Chương 3 đã lắp đặt hệ thống trên phần cứng thật và kiểm chứng từng yêu cầu. Raspberry Pi 4 chạy YOLO11n NCNN đạt. Hệ thống chạy đầu cuối từ camera tới trạm cảnh báo, vẫn hoạt động khi mất Internet, broker chặn được thiết bị không có tài khoản. Các lần thử các kịch bản sự cố đều đạt, chạy liên tục không có báo động giả, độ trễ cảnh báo trung bình dưới 2 giây, và chương trình tự khôi phục khi bị dừng hoặc bị treo. Mô hình tinh chỉnh đạt cổng val nhưng không vượt mô hình gốc trên tập test độc lập, nên hệ thống dùng mô hình gốc YOLO11n. Đối chiếu với các yêu cầu đã đặt ra, cả bốn yêu cầu chức năng cùng hai yêu cầu phi chức năng về hiệu năng và về hoạt động ổn định khi có sự cố đều đạt; tỷ lệ báo động giả đã được đo, chỉ tiêu độ trễ chưa đủ số liệu để kết luận, còn yêu cầu về tinh chỉnh mô hình chưa đạt.

# KẾT LUẬN

Đồ án đặt ra bài toán phát hiện người đi vào khu vực cấm bằng camera và cảnh báo ngay cho người trực, trong điều kiện toàn bộ hệ thống chạy trong mạng nội bộ, không phụ thuộc Internet và không đưa hình ảnh ra ngoài. Để giải quyết bài toán này, nhóm kết hợp ba mảng kiến thức: phát hiện đối tượng bằng học sâu với mô hình YOLO, truyền thông IoT bằng giao thức MQTT, và thiết kế phần cứng nhúng với Raspberry Pi 4 và ESP32. Kết quả là một hệ thống hoàn chỉnh gồm camera USB, máy tính nhúng Raspberry Pi 4 làm nhiệm vụ phát hiện người và giữ trạng thái, broker MQTT chạy ngay trên Pi, và một trạm cảnh báo ESP32 trên bo mạch do nhóm tự thiết kế, có đèn, còi, nút xác nhận và màn hình hiển thị.

Ở phía phát hiện, Raspberry Pi đọc camera bằng một luồng riêng để luôn xử lý ảnh mới nhất, chạy mô hình YOLO11n định dạng NCNN ở ảnh 320 điểm ảnh và chỉ giữ lớp người. Khung hình được chia thành 4 khu dọc, người thuộc khu nào được xét theo tâm ngang của khung bao, và file cấu hình chọn khu nào là khu cấm. Hệ thống không báo động ngay khi một ảnh thấy người mà chỉ báo khi cửa sổ 2 giây của một khu cấm có đủ số ảnh thấy người và tỷ lệ thấy người đạt ngưỡng. Cách làm này chặn được những lần nhận nhầm thoáng qua mà vẫn giữ độ trễ ngắn. Đo liên tục khoảng 45 phút trên phần cứng thật, Raspberry Pi 4 xử lý trung bình 7,47 ảnh/giây, gần gấp đôi mức tối thiểu 4 ảnh/giây suy ra từ tham số cửa sổ; nhiệt độ cao nhất 51,1 °C và không lần nào bị hạ xung. Toàn bộ việc xử lý ảnh diễn ra trên Pi, hình ảnh không rời khỏi thiết bị.

Ở phía quản lý trạng thái, Pi là nơi duy nhất giữ trạng thái, còn trạm cảnh báo chỉ làm theo. Trạng thái được chia thành hai phần độc lập là xâm nhập và quan sát camera, để một sự cố không xóa mất sự cố kia. Khi camera bị che, mất hình hoặc chương trình xử lý quá chậm, hệ thống báo mất quan sát chứ không bao giờ coi khung hình không nhìn được là không có người, và một sự kiện xâm nhập đang mở không bị đóng chỉ vì camera bị che. Cảnh báo không tự tắt khi người đã rời đi mà phải có người trực bấm xác nhận. Trạng thái được ghi ra file theo cách nguyên tử mỗi khi thay đổi, nên khi Pi khởi động lại, các cảnh báo chưa được xác nhận được khôi phục và tiếp tục báo. Tám lần thử trên bảy kịch bản sự cố, gồm che camera khi đang cảnh báo, che camera rồi đi vào khu cấm, mất mạng, khởi động lại Pi, người vẫn ở trong khu sau khi sự kiện kết thúc, rút cáp camera và mất điện ngay sau khi trạng thái đổi, đều cho kết quả đúng.

Ở phía truyền thông, broker Mosquitto chạy ngay trên Raspberry Pi nên hệ thống vẫn cảnh báo bình thường khi router mất kết nối Internet. Broker bắt buộc đăng nhập, tắt kết nối ẩn danh và phân quyền theo topic, nhờ đó thiết bị không có tài khoản không kết nối được, Pi không thể giả bản tin xác nhận và trạm cảnh báo không thể giả trạng thái của Pi. Trạng thái được gửi với cờ retain để trạm cảnh báo vừa kết nối lại biết ngay trạng thái mới nhất. Vì thư viện MQTT trên ESP32 chỉ gửi được bản tin QoS 0, nhóm bù bằng cơ chế gửi lặp ở tầng ứng dụng: trạm cảnh báo gửi lại bản tin xác nhận mỗi giây cho tới khi thấy Pi đã nhận. Pi gửi tín hiệu duy trì mỗi 2 giây, và khi mất tín hiệu này, trạm cảnh báo tự chuyển sang báo mất tín hiệu từ Pi. Chương trình trên Pi được cài thành dịch vụ có watchdog: khi bị dừng đột ngột, chương trình tự chạy lại sau khoảng 14 giây; khi bị treo, chương trình được khôi phục sau khoảng 29 giây.

Khi chạy liên tục 6,4 giờ, hệ thống không có báo động giả nào; với thời gian quan sát này, tỷ lệ báo động giả không quá khoảng 0,47 lần mỗi giờ ở độ tin cậy 95%. Độ trễ từ lúc người bước qua ranh giới khu cấm tới lúc đèn đỏ của trạm cảnh báo sáng có trung bình 1,31 giây, 7 trên 8 lượt đo dưới 2 giây. Phân tích các khâu cho thấy độ trễ chủ yếu do luật cửa sổ quyết định, tức thời gian chờ để gom đủ bằng chứng, chứ không do tốc độ của mô hình. Vì số lượt đo còn ít, chỉ tiêu 95% số lần cảnh báo dưới 2 giây chưa kết luận được.

Bên cạnh hệ thống, nhóm thử tinh chỉnh YOLO11n để tăng khả năng phát hiện người trong các điều kiện quan sát khó như người ở xa, bị che một phần, cúi hoặc ngồi. Dữ liệu gồm các phiên ảnh tự chụp bằng chính camera của hệ thống, được chia tập theo phiên để ảnh gần giống nhau không rơi vào cả tập train và tập test, cùng 2.000 ảnh COCO giúp mô hình không quên cách tách từng người trong ảnh nhiều người. Luật đánh giá được viết trước khi huấn luyện, mô hình được huấn luyện ba lần với ba seed và được khóa bằng mã băm trước khi chụp tập test. Trên tập val, mô hình tinh chỉnh vượt mô hình gốc ở cả bốn chỉ số, với recall trung bình 0,791 so với 0,768. Tuy nhiên, trên tập test độc lập, recall trung bình chỉ còn 0,701 so với 0,791 của mô hình gốc, mAP50 thấp hơn 0,156, và ba seed cho kết quả rất khác nhau. Vì vậy, yêu cầu về tinh chỉnh mô hình chưa đạt, và hệ thống dùng mô hình gốc YOLO11n làm cấu hình chính thức; mọi phép đo hệ thống trong đồ án đều được thực hiện với mô hình này.

Kết quả tinh chỉnh chưa đạt cũng mang lại một bài học. Với lượng dữ liệu tự chụp nhỏ, ít người và ít bối cảnh, mô hình tinh chỉnh dễ học theo đặc điểm riêng của dữ liệu train, nên kết quả tốt trên tập val chưa đủ để kết luận mô hình tốt hơn. Chỉ khi đánh giá trên một tập test độc lập, được chụp sau khi mô hình đã khóa và chấm theo luật viết trước, nhóm mới thấy được khả năng thật của mô hình. Việc ghi nhận đúng một kết quả chưa đạt, thay vì chọn lại seed hay tập test sau khi đã biết kết quả, giúp kết luận của đồ án đáng tin cậy và chỉ rõ điều kiện cần có trước khi thay mô hình gốc.

Đối chiếu với các mục tiêu ban đầu, đồ án đã hoàn thành phần phát hiện người vào khu cấm ngay trên Raspberry Pi, cảnh báo và xác nhận qua MQTT trong mạng nội bộ, giám sát tình trạng camera, khôi phục sau sự cố và đo hiệu năng trên phần cứng thật. Cả bốn yêu cầu chức năng đều đạt; hai yêu cầu phi chức năng về hiệu năng trên Raspberry Pi và về hoạt động ổn định khi có sự cố đều đạt; tỷ lệ báo động giả đã được đo; chỉ tiêu độ trễ chưa đủ số liệu để kết luận; yêu cầu về tinh chỉnh mô hình chưa đạt. Về mặt thực tiễn, hệ thống là một giải pháp giám sát có chi phí thấp, hoạt động được khi không có Internet và không đưa hình ảnh ra ngoài, phù hợp với những khu vực như kho hàng, phòng máy hay văn phòng nhỏ.

Từ các kết quả trên, nhóm kiến nghị khi triển khai thực tế nên giữ mô hình gốc YOLO11n làm cấu hình chính thức, và chỉ thay bằng mô hình tinh chỉnh khi mô hình mới vượt mô hình gốc trên nhiều phiên test độc lập có nhãn gán tay. Trước khi đưa hệ thống vào sử dụng, cần đặt hệ thống trong mạng WiFi riêng có mật khẩu mạnh, bật mã hóa TLS cho MQTT, đặt mật khẩu cho luồng hình, đo lại độ trễ tới lúc còi kêu với số lượt đủ lớn, và chạy thử liên tục dưới dạng dịch vụ tại đúng vị trí lắp đặt. Người sử dụng cũng cần được thông báo rõ các giới hạn của hệ thống, để hệ thống chỉ đóng vai trò hỗ trợ người trực chứ không thay thế các biện pháp an ninh khác.

# HẠN CHẾ VÀ HƯỚNG PHÁT TRIỂN

Hệ thống còn một số hạn chế. Khu cấm xác định theo hướng nhìn của camera chứ không theo vùng trên sàn. Mô hình tinh chỉnh chưa vượt mô hình gốc và chưa ổn định giữa các seed; dữ liệu tự chụp chỉ có 13 phiên với vài người, tập test gồm hai phiên 440 ảnh, nhãn test vẽ nháp bằng mô hình gốc rồi sửa tay. Tham số cửa sổ chọn theo kinh nghiệm. Giám sát camera chưa phát hiện được vật che mỏng, camera bị mờ hay bị xoay. Mỗi kịch bản sự cố chỉ thử một lần; độ trễ mới đo 8 lượt và chỉ đo tới lúc đèn đỏ sáng; chạy liên tục 6,4 giờ trong một phòng, chỉ có hai sự kiện xâm nhập thật nên khả năng bỏ sót chưa được đánh giá, và tỷ lệ báo động giả chưa có ngưỡng chấp nhận đặt trước; các phép đo này làm trước khi cài dịch vụ. Sau khi bật Pi, hệ thống cần 65–90 giây mới canh gác; chưa lưu ảnh bằng chứng; kết nối MQTT chưa mã hóa, luồng hình chưa có mật khẩu. Hướng phát triển là đo độ trễ ít nhất 59 lượt tới lúc còi kêu, thử mỗi kịch bản sự cố nhiều lần, chạy lại phép đo liên tục dưới dạng dịch vụ trong 24 giờ; chọn tham số cửa sổ trên dữ liệu ghi tại nơi lắp đặt; gán tay lại nhãn tập test, mở rộng dữ liệu với nhiều ngày, nhiều người lạ, và chỉ thay mô hình gốc khi mô hình mới vượt trên nhiều phiên test; bổ sung canh gác theo lịch, lưu ảnh bằng chứng, mã hóa MQTT bằng TLS; nếu lắp được camera nhìn chéo xuống sàn thì chuyển sang vùng đa giác trên sàn.

# TRÁCH NHIỆM ĐẠO ĐỨC NGHỀ NGHIỆP

Hệ thống dùng camera quan sát con người và đưa ra cảnh báo an ninh mà người trực dựa vào để hành động, nên trách nhiệm của nhóm không chỉ là làm cho hệ thống chạy đúng mà còn là xử lý hình ảnh người một cách thận trọng và nói rõ những gì hệ thống chưa làm được. Hình ảnh người là dữ liệu cá nhân theo Luật Bảo vệ dữ liệu cá nhân số 91/2025/QH15 và Nghị định 356/2025/NĐ-CP, vì vậy toàn bộ ảnh dùng để huấn luyện và đánh giá đều do nhóm tự chụp, người xuất hiện trong ảnh là thành viên nhóm và người quen [cần bổ sung: số người, hình thức đồng ý và nơi lưu bản đồng ý], đều đã được giải thích mục đích và đồng ý cho sử dụng ảnh trong đồ án, và quyển báo cáo không đưa ảnh có người vào phần kết quả. Ảnh và nhãn chỉ được lưu trên máy của nhóm và trên tài khoản CVAT riêng, không đưa lên kho mã nguồn hay dịch vụ công khai; dữ liệu trên máy thuê để huấn luyện được xóa ngay sau khi huấn luyện xong, và sau khi đồ án được chấm, nhóm sẽ xóa ảnh gốc cùng nhãn, chỉ giữ lại số liệu tổng hợp và mã nguồn. Khi vận hành, hệ thống không lưu ảnh hay video và không nhận diện khuôn mặt: ảnh chỉ nằm trong bộ nhớ của Raspberry Pi trong lúc xử lý, bản tin gửi tới ESP32 chỉ gồm loại sự kiện, mã sự kiện và khu, còn luồng hình chỉ được phát khi có người mở xem và không được ghi lại. Về giấy phép, ảnh COCO chỉ được dùng để huấn luyện theo điều khoản sử dụng của bộ dữ liệu và không được phân phối lại; thư viện Ultralytics dùng giấy phép AGPL-3.0 [7], nên nếu phân phối hệ thống hoặc cung cấp cho người khác dùng qua mạng thì phải công bố mã nguồn theo cùng giấy phép hoặc mua giấy phép thương mại. Hệ thống vẫn có thể bỏ sót người hoặc báo nhầm, nên nó chỉ hỗ trợ chứ không thay thế người trực và các biện pháp an ninh khác; người dùng cần được biết rõ rằng khu cấm được xác định theo hướng nhìn của camera, hệ thống không dùng được khi thiếu sáng và chưa canh gác trong 65–90 giây đầu sau khi bật Raspberry Pi. Thiết kế đã hạn chế hậu quả của các lỗi này: cảnh báo chỉ tắt khi có người xác nhận, camera không nhìn được thì hệ thống báo mất quan sát thay vì coi là không có người, và trạm cảnh báo tự báo khi mất tín hiệu từ Raspberry Pi. Broker đã yêu cầu tài khoản riêng cho từng thiết bị, tắt kết nối ẩn danh và phân quyền theo topic, nhưng kết nối MQTT chưa được mã hóa và luồng hình chưa có mật khẩu, nên trước khi đưa vào sử dụng thật cần đặt hệ thống trong mạng WiFi riêng có mật khẩu mạnh, đổi các mật khẩu đã dùng khi thử nghiệm, bật TLS cho MQTT và đặt mật khẩu cho luồng hình.

# TÀI LIỆU THAM KHẢO

[1] Vũ Hữu Tiến, Hoàng Thị Thu, *Bài giảng Phát triển ứng dụng Internet of Things*, Học viện Công nghệ Bưu chính Viễn thông, 2022.

[2] Andrew Banks, Rahul Gupta (eds.), *MQTT Version 3.1.1*, OASIS Standard, 29 October 2014.

[3] Ian Goodfellow, Yoshua Bengio, Aaron Courville, *Deep Learning*, MIT Press, 2016.

[4] Vũ Hữu Tiệp, *Machine Learning cơ bản*, 2018.

[5] Tsung-Yi Lin, Michael Maire, Serge Belongie, James Hays, Pietro Perona, Deva Ramanan, Piotr Dollár, C. Lawrence Zitnick, “Microsoft COCO: Common Objects in Context”, *Computer Vision – ECCV 2014*, Lecture Notes in Computer Science, vol. 8693, Springer, pp. 740–755, 2014.

[6] Joseph Redmon, Santosh Divvala, Ross Girshick, Ali Farhadi, “You Only Look Once: Unified, Real-Time Object Detection”, *Proceedings of the IEEE Conference on Computer Vision and Pattern Recognition (CVPR)*, pp. 779–788, 2016.

[7] Glenn Jocher, Jing Qiu, *Ultralytics YOLO11*, version 11.0.0, 2024, https://github.com/ultralytics/ultralytics.

[8] Gareth Halfacree, *The Official Raspberry Pi Beginner's Guide*, 4th ed., Raspberry Pi Press, 2020.

[9] Agus Kurniawan, *Internet of Things Projects with ESP32*, Packt Publishing, 2019.

[10] Espressif Systems, *ESP32 Series Datasheet*, https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf.
