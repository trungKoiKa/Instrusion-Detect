<!-- Xuất tự động từ word/do_an_tot_nghiep (1).docx bằng tools/docx_to_md.py. Không sửa tay; bản chính là file Word. Hình không chép vào đây, xem chú thích Hình và thư mục hinh/. -->

**HỌC VIỆN CÔNG NGHỆ BƯU CHÍNH VIỄN THÔNG**

**KHOA VIỄN THÔNG 1**

=====o0o=====

**ĐỒ ÁN TỐT NGHIỆP**

**THIẾT KẾ HỆ THỐNG GIÁM SÁT PHÁT HIỆN NGƯỜI XÂM NHẬP VÀ CẢNH BÁO ỨNG DỤNG HỌC SÂU TRÊN NỀN TẢNG RASPBERRY PI VÀ ESP32**

***Giảng viên hướng dẫn*** ***: PGS.TS. Lê Hải Châu***

***Nhóm*** ***: 17***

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

*Hà Nội, ngày … tháng 12 năm 2026*

**ĐẠI DIỆN NHÓM SINH VIÊN**

*(ký, họ tên)*

*Hoàng Trung Anh*

*Nguyễn Nhật Thăng*

# LỜI CAM ĐOAN

Nhóm xin cam đoan đồ án tốt nghiệp “Thiết kế hệ thống giám sát phát hiện người xâm nhập và cảnh báo ứng dụng học sâu trên nền tảng Raspberry Pi và ESP32” là kết quả làm việc của nhóm dưới sự hướng dẫn của PGS.TS. Lê Hải Châu. Các số liệu và kết quả trong đồ án do nhóm tự đo trên hệ thống thật và được ghi lại trung thực. Những nội dung tham khảo từ tài liệu khác đều được trích dẫn nguồn. Dữ liệu công khai (COCO, WiseNET) và các thư viện mã nguồn mở (Ultralytics, NCNN, Mosquitto) được dùng theo giấy phép của chúng.

Nếu có gì sai, nhóm xin hoàn toàn chịu trách nhiệm.

*Hà Nội, ngày … tháng 12 năm 2026*

**ĐẠI DIỆN NHÓM SINH VIÊN**

*(ký, họ tên)*

*Hoàng Trung Anh*

*Nguyễn Nhật Thăng*

# TÓM TẮT ĐỒ ÁN

Đồ án thiết kế và xây dựng một hệ thống giám sát phát hiện người xâm nhập chạy hoàn toàn trong mạng nội bộ, không cần Internet. Raspberry Pi 4 đọc ảnh từ camera USB, phát hiện người bằng mô hình học sâu YOLO11n định dạng NCNN ở ảnh 320 điểm ảnh, xác định người thuộc khu nào trong 4 khu dọc của khung hình, và chỉ báo động khi cửa sổ T giây của một khu cấm có đủ số ảnh thấy người. Pi giữ hai trạng thái độc lập là trạng thái xâm nhập và trạng thái quan sát camera, ghi trạng thái ra file theo cách nguyên tử để khôi phục sau khi khởi động lại, và gửi trạng thái qua broker MQTT chạy ngay trên Pi tới một trạm cảnh báo ESP32 do nhóm tự thiết kế bo mạch. Trạm bật đèn, còi theo trạng thái nhận được và gửi xác nhận khi người trực bấm nút.

Trên phần cứng thật, Pi xử lý trung bình 7,47 ảnh/giây khi chỉ chạy mô hình và khoảng 8,2 ảnh/giây khi chạy đủ chương trình, không bị hạ xung. Độ trễ cảnh báo trung bình 1,31 giây qua 8 lượt đo. Hệ thống chạy liên tục 6,4 giờ không có báo động giả; 8 lần thử trên 7 kịch bản sự cố (che camera, mất mạng, khởi động lại, rút cáp camera, mất điện) đều cho kết quả đúng; hệ thống vẫn cảnh báo khi router mất Internet. Nhóm cũng tinh chỉnh YOLO11n qua năm vòng trên dữ liệu tự thu tại hiện trường; theo luật chọn viết trước, mô hình tinh chỉnh chưa vượt mô hình gốc, nên hệ thống dùng mô hình gốc.

**Từ khóa:** phát hiện người xâm nhập, học sâu, YOLO11n, Raspberry Pi, ESP32, MQTT, xử lý tại biên.

# ABSTRACT

This thesis designs and builds an intrusion detection system that runs entirely on a local network without Internet access. A Raspberry Pi 4 reads frames from a USB camera, detects people with the deep learning model YOLO11n in NCNN format at 320-pixel input, assigns each person to one of four vertical zones of the frame, and raises an alarm only when the T-second window of a restricted zone contains enough frames with a person. The Pi keeps two independent states, intrusion and camera observation, writes them to a file atomically so that they survive a restart, and publishes them through an MQTT broker running on the Pi to an ESP32 alarm station on a board designed by the team. The station drives its lights and buzzer from the received state and sends an acknowledgement when the operator presses a button.

On real hardware, the Pi processes 7.47 frames per second on average when running the model alone and about 8.2 frames per second with the full program, without thermal throttling. The mean alarm latency is 1.31 seconds over 8 trials. The system ran for 6.4 hours without a false alarm; all 8 trials over 7 failure scenarios (camera covered, network loss, restart, camera unplugged, power loss) behaved correctly; the system still raises alarms when the router loses Internet access. The team also fine-tuned YOLO11n in five rounds on data collected on site; under the selection rule written in advance, the fine-tuned model did not outperform the original model, so the system uses the original model.

**Keywords:** intrusion detection, deep learning, YOLO11n, Raspberry Pi, ESP32, MQTT, edge computing.

# MỤC LỤC

# DANH MỤC CÁC KÝ HIỆU VÀ CHỮ VIẾT TẮT

**Ký hiệu**

| **Ký hiệu** | **Ý nghĩa** |
| --- | --- |
| T | Độ dài cửa sổ thời gian xét xâm nhập (giây) |
| n | Số ảnh trong cửa sổ |
| k | Số ảnh trong cửa sổ có người trong khu |
| K_min | Số ảnh thấy người tối thiểu để báo động |
| p | Tỷ lệ ảnh thấy người tối thiểu để báo động |
| n_min | Số ảnh tối thiểu trong cửa sổ để được kết luận |
| conf | Ngưỡng tin cậy của YOLO |
| cx | Tâm ngang của khung người (điểm ảnh) |
| tA, tB | Thời điểm người qua vạch khu cấm và thời điểm đèn đỏ sáng khi đo độ trễ |

**Chữ viết tắt**

| **Viết tắt** | **Tiếng Anh** | **Tiếng Việt** |
| --- | --- | --- |
| ACK | Acknowledgement | Xác nhận (người trực bấm nút xác nhận cảnh báo) |
| ACL | Access Control List | Danh sách phân quyền |
| ADC | Analog-to-Digital Converter | Bộ chuyển đổi tương tự sang số |
| AGPL | GNU Affero General Public License | Giấy phép công cộng GNU Affero |
| AI | Artificial Intelligence | Trí tuệ nhân tạo |
| AP | Average Precision | Độ chính xác trung bình của một lớp |
| ASCII | American Standard Code for Information Interchange | Bảng mã ký tự ASCII |
| CN | – | Yêu cầu chức năng (mã yêu cầu trong Bảng 2.1) |
| CNN | Convolutional Neural Network | Mạng nơ-ron tích chập |
| CoAP | Constrained Application Protocol | Giao thức ứng dụng cho thiết bị hạn chế tài nguyên |
| COCO | Common Objects in Context | Bộ dữ liệu ảnh có nhãn của Microsoft cho phát hiện đối tượng |
| CPU | Central Processing Unit | Bộ xử lý trung tâm |
| CSV | Comma-Separated Values | Định dạng tệp giá trị phân tách bằng dấu phẩy |
| CVAT | Computer Vision Annotation Tool | Công cụ mã nguồn mở để gán nhãn ảnh và video |
| DAC | Digital-to-Analog Converter | Bộ chuyển đổi số sang tương tự |
| DC | Direct Current | Dòng điện một chiều |
| DTR | Data Terminal Ready | Tín hiệu đầu cuối sẵn sàng (cổng nối tiếp) |
| ESP-IDF | Espressif IoT Development Framework | Bộ công cụ phát triển của Espressif |
| F1 | F1 score | Điểm F1, trung bình điều hòa của precision và recall |
| FN | False Negative | Âm tính giả: người thật bị bỏ sót |
| FP | False Positive | Dương tính giả: khung báo là người nhưng không khớp người thật |
| FPN | Feature Pyramid Network | Mạng kim tự tháp đặc trưng |
| FPS | Frames Per Second | Số khung hình (ảnh) xử lý mỗi giây |
| GFLOPs | Giga Floating-point Operations | Tỷ phép tính dấu phẩy động |
| GND | Ground | Đất, mức 0 V |
| GPIO | General-Purpose Input/Output | Chân vào/ra đa dụng |
| GPU | Graphics Processing Unit | Bộ xử lý đồ họa |
| HDMI | High-Definition Multimedia Interface | Giao diện đa phương tiện độ nét cao |
| HOG | Histogram of Oriented Gradients | Biểu đồ hướng gradient |
| HTTP | HyperText Transfer Protocol | Giao thức truyền siêu văn bản |
| I2C | Inter-Integrated Circuit | Giao tiếp nối tiếp hai dây I2C |
| IC | Integrated Circuit | Vi mạch tích hợp |
| IoT | Internet of Things | Internet vạn vật |
| IoU | Intersection over Union | Tỷ lệ giao trên hợp |
| IP | Internet Protocol | Giao thức Internet |
| JPEG | Joint Photographic Experts Group | Chuẩn nén ảnh có tổn hao |
| JSON | JavaScript Object Notation | Định dạng văn bản biểu diễn dữ liệu có cấu trúc |
| LED | Light-Emitting Diode | Đi-ốt phát quang |
| LWT | Last Will and Testament | Di chúc (bản tin báo thiết bị mất kết nối) |
| mAP | Mean Average Precision | Trung bình AP của các lớp |
| MJPEG | Motion JPEG | Định dạng video nén từng khung hình thành ảnh JPEG (còn viết là MJPG); luồng hình gửi liên tiếp các ảnh JPEG |
| MLP | Multilayer Perceptron | Mạng nơ-ron nhiều lớp |
| MQTT | Message Queuing Telemetry Transport | Giao thức truyền bản tin nhẹ theo mô hình xuất bản/đăng ký |
| NMS | Non-Maximum Suppression | Triệt tiêu không cực đại |
| NPN | Negative–Positive–Negative | Loại transistor lưỡng cực NPN |
| NTP | Network Time Protocol | Giao thức đồng bộ thời gian mạng |
| OLED | Organic Light-Emitting Diode | Đi-ốt phát quang hữu cơ |
| ONNX | Open Neural Network Exchange | Định dạng trao đổi mạng nơ-ron mở |
| PAN | Path Aggregation Network | Mạng tổng hợp đường đi |
| PCN | – | Yêu cầu phi chức năng (mã yêu cầu trong Bảng 2.2) |
| PIR | Passive Infrared | Cảm biến hồng ngoại thụ động |
| PWM | Pulse-Width Modulation | Điều chế độ rộng xung |
| QoS | Quality of Service | Chất lượng dịch vụ |
| RAM | Random-Access Memory | Bộ nhớ truy cập ngẫu nhiên |
| ReLU | Rectified Linear Unit | Hàm kích hoạt tuyến tính chỉnh lưu |
| REST | Representational State Transfer | Kiểu kiến trúc REST cho dịch vụ web |
| RTS | Request To Send | Tín hiệu yêu cầu gửi (cổng nối tiếp) |
| SD | Secure Digital | Thẻ nhớ SD |
| SoC | System on Chip | Hệ thống trên chip |
| SPI | Serial Peripheral Interface | Giao tiếp ngoại vi nối tiếp |
| SPPF | Spatial Pyramid Pooling – Fast | Khối gộp kim tự tháp không gian (bản nhanh) |
| SRAM | Static Random-Access Memory | Bộ nhớ truy cập ngẫu nhiên tĩnh |
| SSD | Single Shot MultiBox Detector | Mô hình phát hiện một giai đoạn SSD |
| SSH | Secure Shell | Giao thức đăng nhập từ xa có mã hóa |
| SVM | Support Vector Machine | Máy vectơ hỗ trợ |
| TCP | Transmission Control Protocol | Giao thức điều khiển truyền vận |
| TLS | Transport Layer Security | Bảo mật tầng giao vận |
| TP | True Positive | Dương tính thật: khung báo là người và khớp một người thật |
| UART | Universal Asynchronous Receiver-Transmitter | Bộ thu phát nối tiếp không đồng bộ |
| UDP | User Datagram Protocol | Giao thức gói dữ liệu người dùng |
| USB | Universal Serial Bus | Chuẩn kết nối nối tiếp đa năng |
| UVC | USB Video Class | Chuẩn thiết bị video qua USB |
| V4L2 | Video4Linux2 | Giao diện thu hình trên Linux |
| WAN | Wide Area Network | Mạng diện rộng (cổng ra Internet của router) |
| YOLO | You Only Look Once | Họ mô hình phát hiện đối tượng một giai đoạn YOLO |

# DANH MỤC CÁC BẢNG

Bảng 1.1: So sánh các giải pháp phát hiện người xâm nhập

Bảng 1.2: So sánh xử lý trên đám mây và xử lý tại biên cho bài toán của đồ án

Bảng 1.3: Ba mức chất lượng dịch vụ của MQTT

Bảng 1.4: So sánh MQTT, HTTP và CoAP

Bảng 1.5: Các kích cỡ mô hình YOLO11 phát hiện đối tượng (theo số liệu Ultralytics công bố, ảnh 640 điểm ảnh, tập kiểm định COCO)

Bảng 1.6: Thông số chính của Raspberry Pi 4 Model B

Bảng 1.7: Thông số chính của ESP32 (module ESP-32S, chip ESP32-D0WDQ6)

Bảng 1.8: Vai trò của từng thiết bị trong hệ thống

Bảng 2.1: Yêu cầu chức năng của hệ thống

Bảng 2.2: Yêu cầu phi chức năng và cách kiểm chứng

Bảng 2.3: Các mô-đun chương trình trên Raspberry Pi

Bảng 2.4: Lựa chọn công nghệ và phương án thay thế

Bảng 2.5: Tham số cửa sổ thời gian đang dùng

Bảng 2.6: Các nguồn dữ liệu

Bảng 2.7: Vai trò của ba tập dữ liệu

Bảng 2.8: Chuyển trạng thái xâm nhập

Bảng 2.9: Độ chi tiết ảnh đo ở các cảnh khác nhau (đo trên laptop)

Bảng 2.10: Bảng ưu tiên đèn và còi

Bảng 2.11: Tài khoản và quyền trên broker

Bảng 2.12: Danh sách topic MQTT

Bảng 2.13: Các trường của bản tin state

Bảng 2.14: Phân bố chân ESP32 trên bo cảnh báo

Bảng 2.15: Bảng linh kiện của bo cảnh báo

Bảng 2.16: Các mốc thời gian trong firmware

Bảng 2.17: Nội dung màn hình OLED theo từng tình huống

Bảng 3.1: Phần cứng dùng trong thử nghiệm

Bảng 3.2: Phần mềm và phiên bản

Bảng 3.3: Hiệu năng YOLO11n NCNN 320 px trên Raspberry Pi 4

Bảng 3.4: FPS của vòng lặp chính khi bật và tắt luồng hình

Bảng 3.5: Các phiên chụp dữ liệu

Bảng 3.6: Các vòng tinh chỉnh

Bảng 3.7: Kết quả trên tập val

Bảng 3.8: Kết quả trên tập test qua năm vòng

Bảng 3.9: Kết quả vòng 5 theo từng seed

Bảng 3.10: Độ trễ cảnh báo của 8 lượt đo

Bảng 3.11: Tổng hợp độ trễ cảnh báo

Bảng 3.12: Ước tính độ trễ theo từng khâu

Bảng 3.13: Kết quả chạy liên tục 6,4 giờ

Bảng 3.14: Kết quả thử 7 kịch bản sự cố

Bảng 3.15: Kết quả thử dịch vụ systemd

Bảng 3.16: Đối chiếu yêu cầu và kết quả

# DANH MỤC CÁC HÌNH VẼ

Hình 1.1: Kiến trúc IoT nhiều lớp và vị trí các thiết bị của hệ thống

Hình 1.2: Mô hình publish/subscribe của MQTT

Hình 1.3: Cấu trúc cơ bản của mạng nơ-ron tích chập

Hình 1.4: Phân loại ảnh, phát hiện đối tượng và phân đoạn

Hình 1.5: Minh họa IoU giữa hộp dự đoán và hộp nhãn

Hình 1.6: So sánh phát hiện hai giai đoạn và một giai đoạn

Hình 1.7: Module ESP-32S dùng trong trạm cảnh báo

Hình 2.1: Sơ đồ khối tổng thể hệ thống

Hình 2.2: Ba luồng dữ liệu: phát hiện và cảnh báo, xác nhận, heartbeat

Hình 2.3: Luồng đọc camera và vòng lặp chính trao đổi ảnh qua số thứ tự

Hình 2.4: Khung hình chia 4 khu dọc, khu 2 và 3 là khu cấm

Hình 2.5: Máy trạng thái xâm nhập

Hình 2.6: Máy trạng thái quan sát camera

Hình 2.7: Khối nguồn 5 V / 3,3 V

Hình 2.8: Khối vi điều khiển ESP32

Hình 2.9: Khối đèn trạng thái và khối điều khiển còi

Hình 2.10: Mạch nút bấm SW1, SW2 và khối màn hình OLED

Hình 2.11: Sơ đồ nguyên lý bo cảnh báo ESP32

Hình 2.12: Mạch in trạm cảnh báo dạng 3D trên EasyEDA

Hình 2.13: Sơ đồ chân module ESP-32S (vẽ lại theo datasheet của Ai-Thinker)

Hình 2.14: Sơ đồ chân các linh kiện trên bo cảnh báo (vẽ lại theo datasheet của từng linh kiện)

Hình 2.15: Lưu đồ vòng lặp firmware ESP32

Hình 2.16: Một số ví dụ hiển thị trên màn hình OLED

Hình 3.1: Log của chương trình chính khi che camera rồi đi vào khu 2 (mô hình v5_seed0)

Hình 3.2: FPS, nhiệt độ và CPU trong 45 phút đo

Hình 3.3: Hàm mất mát và chỉ số trên tập val theo epoch khi huấn luyện v5

Hình 3.4: Các bản tin MQTT trong cùng lần thử với Hình 3.1, xem bằng mosquitto_sub với tài khoản safecam_dev

Hình 3.5: Trạm cảnh báo ESP32 sau khi hàn linh kiện

# LỜI MỞ ĐẦU

**Lý do chọn đề tài và tình hình nghiên cứu.** Camera giám sát ngày càng phổ biến ở nhà ở, cửa hàng và kho bãi, nhưng phần lớn chỉ làm nhiệm vụ ghi hình. Việc phát hiện có người đi vào nơi không được phép vẫn dựa vào người ngồi xem màn hình, hoặc chỉ được biết khi xem lại đoạn ghi sau khi sự việc đã xảy ra. Các camera thông minh trên thị trường tự động hóa việc này bằng cách gửi hình ảnh lên máy chủ đám mây để phân tích. Đổi lại, hệ thống ngừng cảnh báo khi mất Internet, và hình ảnh bên trong nhà phải đi ra ngoài.

Trong vài năm gần đây, các mô hình phát hiện đối tượng cỡ nhỏ như YOLO đã đủ nhẹ để chạy trên máy tính nhúng giá rẻ như Raspberry Pi. Nhờ đó có thể đặt toàn bộ việc phát hiện ngay cạnh camera và truyền cảnh báo trong mạng nội bộ. Nhóm chọn đề tài này để xây dựng một hệ thống như vậy hoàn chỉnh từ camera tới còi báo động, chạy trên phần cứng thật, và đo xem hệ thống hoạt động tốt tới đâu thay vì chỉ dừng ở mức chạy thử mô hình. Đề tài cũng cho phép nhóm vận dụng cùng lúc các kiến thức về IoT, giao thức MQTT, học sâu và lập trình nhúng.

**Mục tiêu của đồ án.** Nhóm xây dựng một hệ thống giám sát trong đó camera quan sát khu vực cần bảo vệ. Khi có người đi vào khu cấm, Raspberry Pi phát hiện bằng mô hình YOLO rồi gửi cảnh báo qua giao thức MQTT tới một trạm báo động dùng ESP32 đặt ở bàn người trực. Trạm bật đèn và còi cho tới khi người trực bấm nút xác nhận. Toàn bộ hệ thống chạy trong mạng WiFi nội bộ, không cần Internet. Hệ thống phải đạt các chỉ tiêu đo được sau:

- Độ trễ từ lúc người bước vào khu cấm tới lúc còi kêu dưới 2 giây ở 95% số lần thử.

- Sau khi tinh chỉnh, mô hình phát hiện người tốt hơn ở các điều kiện quan sát khó, trong khi cảnh bình thường không kém đi.

- Đo được số lần báo động giả mỗi giờ khi hệ thống chạy liên tục.

- Xử lý đúng các kịch bản sự cố như che camera, mất mạng, khởi động lại Raspberry Pi, mất điện.

Danh sách đầy đủ các yêu cầu và cách kiểm chứng từng yêu cầu được trình bày ở mục 2.1.

**Phạm vi nghiên cứu.** Đồ án xét một camera USB đặt cố định quan sát một khu vực trong nhà. Khung hình được chia thành 4 khu dọc, file cấu hình chọn khu nào là khu cấm. Mô hình phát hiện là YOLO11n định dạng NCNN, ảnh đầu vào 320 điểm ảnh, chỉ phát hiện lớp người. Hệ thống gồm Raspberry Pi 4, broker MQTT chạy trên Pi và một trạm cảnh báo ESP32, chạy trong mạng WiFi nội bộ, không cần Internet. Dữ liệu tinh chỉnh do nhóm tự thu tại hiện trường, tập trung vào các điều kiện khó: người ở xa, bị che một phần, góc nhìn lạ, cúi hoặc ngồi. Đồ án không xét điều kiện thiếu sáng và bóng tối, không nhận diện khuôn mặt hay hành động, không dùng máy chủ đám mây hay giao diện web.

**Phương pháp nghiên cứu.** Nhóm kết hợp nghiên cứu lý thuyết với xây dựng và thực nghiệm trên phần cứng thật. Phần lý thuyết tìm hiểu kiến trúc IoT, giao thức MQTT, học sâu và mô hình YOLO qua các tài liệu tham khảo. Phần thực nghiệm gồm: thu và gán nhãn dữ liệu tại hiện trường, chia tập theo phiên chụp, tinh chỉnh mô hình rồi so sánh với mô hình gốc trên tập test bằng precision, recall và mAP; đo tốc độ xử lý trên Raspberry Pi; đo độ trễ cảnh báo bằng video quay cùng lúc người và trạm cảnh báo; cho hệ thống chạy liên tục nhiều giờ để đếm báo động giả; thử các kịch bản sự cố như che camera, mất mạng, khởi động lại và mất điện.

**Bố cục của báo cáo:** Báo cáo gồm ba chương:

- **Chương 1:** Tổng quan về kiến trúc IoT, học máy và nền tảng Raspberry Pi và ESP32. Kiến thức nền về IoT, giao thức MQTT, học sâu, mô hình YOLO và phần cứng sử dụng.

- **Chương 2:** Thiết kế hệ thống giám sát phát hiện người xâm nhập và cảnh báo ứng dụng học sâu trên nền tảng Raspberry Pi và ESP32. Yêu cầu và thiết kế chi tiết từng khối của hệ thống.

- **Chương 3:** Triển khai và đánh giá hoạt động hệ thống. Triển khai trên phần cứng thật, kết quả đo và đối chiếu với các chỉ tiêu.

# CHƯƠNG 1: TỔNG QUAN VỀ KIẾN TRÚC IoT, HỌC MÁY VÀ NỀN TẢNG RASPBERRY PI VÀ ESP32

Chương này trình bày các kiến thức nền mà hệ thống của nhóm dựa vào. Phần đầu nêu bài toán giám sát phát hiện người xâm nhập và các giải pháp đang được dùng. Tiếp theo là kiến trúc IoT, xử lý tại biên và giao thức MQTT, phục vụ việc truyền cảnh báo. Phần sau trình bày học máy, học sâu, bài toán phát hiện đối tượng và mô hình YOLO, phục vụ việc phát hiện người. Cuối chương giới thiệu ba thiết bị phần cứng chính: Raspberry Pi, ESP32 và camera.

## 1.1 Bài toán giám sát phát hiện người xâm nhập

### 1.1.1 Nhu cầu và hạn chế của camera giám sát truyền thống

Camera giám sát được lắp đặt rộng rãi ở nhà ở, văn phòng, kho bãi và các khu vực cần bảo vệ. Phần lớn hệ thống camera hiện nay vẫn hoạt động theo kiểu ghi hình và hiển thị: camera quay liên tục, hình ảnh được lưu lại hoặc đưa lên màn hình, còn việc phát hiện có người lạ hay không do con người đảm nhận.

Cách làm này có ba hạn chế. Thứ nhất, hệ thống phụ thuộc hoàn toàn vào sự chú ý của người theo dõi. Một người trực phải nhìn nhiều màn hình trong nhiều giờ sẽ mệt mỏi và dễ bỏ sót những sự kiện chỉ kéo dài vài giây. Thứ hai, khi không có người trực, đoạn ghi hình chỉ có giá trị tra cứu sau khi sự việc đã xảy ra, không giúp ngăn chặn kịp thời. Thứ ba, nếu hình ảnh được truyền liên tục lên máy chủ ở xa để xử lý, hệ thống tiêu tốn nhiều băng thông và ngừng cảnh báo khi mất kết nối Internet [1].

Bài toán của đồ án là tự động hóa bước phát hiện: hệ thống tự nhận ra khi có người đi vào một vùng cấm trong khung hình, phát cảnh báo bằng đèn và còi tại chỗ người trực, và chờ người trực xác nhận đã biết. Việc xử lý diễn ra ngay tại chỗ, không phụ thuộc vào Internet.

### 1.1.2 Các giải pháp hiện có

Có bốn nhóm giải pháp thường gặp cho bài toán phát hiện người xâm nhập.

Cảm biến hồng ngoại thụ động (PIR). Cảm biến PIR phát hiện sự thay đổi bức xạ hồng ngoại khi có vật thể ấm di chuyển trong vùng quan sát. Cảm biến rẻ, tiêu thụ ít điện năng và dễ lắp đặt. Tuy nhiên PIR không phân biệt được người với vật nuôi hay luồng khí nóng, không cho biết người ở vị trí nào trong vùng quan sát, và không phát hiện được người đứng yên [1].

Camera có người trực. Đây là cách làm truyền thống đã nêu ở mục 1.1.1. Con người phân biệt đối tượng rất tốt, nhưng chi phí nhân lực cao và chất lượng giám sát giảm theo thời gian trực.

Camera thông minh xử lý trên đám mây. Camera gửi hình ảnh lên máy chủ đám mây, tại đó các mô hình học sâu phát hiện người và gửi thông báo về điện thoại. Giải pháp này cho độ chính xác cao nhờ dùng mô hình lớn, nhưng cần đường truyền Internet ổn định, có độ trễ do truyền dữ liệu đi xa, và đưa hình ảnh trong nhà ra ngoài, gây lo ngại về quyền riêng tư [1].

Phát hiện bằng học sâu tại biên. Mô hình học sâu chạy ngay trên một thiết bị nhúng đặt cạnh camera. Hình ảnh không rời khỏi thiết bị, cảnh báo được phát qua mạng nội bộ. Khó khăn chính là thiết bị nhúng có năng lực tính toán hạn chế, nên phải dùng mô hình nhỏ và tối ưu cách chạy [1].

*Bảng 1.1: So sánh các giải pháp phát hiện người xâm nhập*

| **Tiêu chí** | **Cảm biến PIR** | **Camera có người trực** | **Camera AI trên đám mây** | **Học sâu tại biên** |
| --- | --- | --- | --- | --- |
| Phân biệt người với vật khác | Không | Có | Có | Có |
| Biết vị trí người trong vùng quan sát | Không | Có | Có | Có |
| Cần người theo dõi liên tục | Không | Có | Không | Không |
| Phụ thuộc Internet | Không | Không | Có | Không |
| Hình ảnh rời khỏi nơi lắp đặt | Không có hình ảnh | Tùy hệ thống | Có | Không |
| Chi phí thiết bị | Thấp | Trung bình | Trung bình, kèm phí dịch vụ | Trung bình |

*Nguồn: nhóm tổng hợp*

Đồ án chọn hướng thứ tư: dùng mô hình YOLO chạy trên Raspberry Pi để phát hiện người, và truyền cảnh báo qua giao thức MQTT trong mạng nội bộ tới một trạm báo động dùng ESP32.

## 1.2 Kiến trúc IoT và xử lý tại biên

### 1.2.1 Kiến trúc IoT nhiều lớp

Internet vạn vật (Internet of Things, IoT) là mạng lưới các thiết bị vật lý có gắn cảm biến, bộ chấp hành và khả năng kết nối, có thể thu thập dữ liệu, trao đổi dữ liệu với nhau và với các hệ thống xử lý để thực hiện một chức năng chung [1]. Một hệ thống IoT thường được mô tả theo các lớp, mỗi lớp đảm nhận một nhóm chức năng (Hình 1.1):

- **Lớp thiết bị (lớp cảm nhận):** gồm cảm biến thu thập dữ liệu từ môi trường và bộ chấp hành tác động trở lại môi trường, như đèn, còi, động cơ.

- **Lớp mạng (lớp truyền thông):** chuyển dữ liệu giữa các thiết bị và tới nơi xử lý, qua các công nghệ như WiFi, Ethernet, Bluetooth, mạng di động, cùng các giao thức ứng dụng như MQTT, HTTP, CoAP.

- **Lớp xử lý và lưu trữ (lớp trung gian):** tiếp nhận, lưu trữ và xử lý dữ liệu, ra quyết định. Lớp này có thể đặt trên máy chủ đám mây, hoặc trên một thiết bị ở gần nguồn dữ liệu.

- **Lớp ứng dụng:** cung cấp dịch vụ tới người dùng, như hiển thị, cảnh báo, điều khiển.

*Hình 1.1: Kiến trúc IoT nhiều lớp và vị trí các thiết bị của hệ thống*

*Nguồn: nhóm vẽ theo [1]*

Đối chiếu với hệ thống của đồ án: camera USB là thiết bị cảm nhận; đèn, còi và nút bấm trên trạm ESP32 là bộ chấp hành và giao diện với người trực; mạng WiFi nội bộ cùng giao thức MQTT thuộc lớp mạng; Raspberry Pi vừa xử lý hình ảnh, vừa giữ trạng thái và chạy broker MQTT, tức đảm nhận lớp xử lý ngay tại hiện trường [1].

### 1.2.2 Điện toán đám mây và xử lý tại biên

Trong mô hình điện toán đám mây, dữ liệu từ thiết bị được gửi về trung tâm dữ liệu ở xa để lưu trữ và xử lý. Mô hình này có năng lực tính toán gần như không giới hạn và dễ quản lý tập trung. Đổi lại, mọi dữ liệu phải đi qua Internet, nên độ trễ phụ thuộc vào đường truyền, chi phí băng thông tăng theo lượng dữ liệu, và hệ thống ngừng hoạt động khi mất kết nối [1].

Xử lý tại biên (edge computing) đưa một phần việc xử lý về gần nơi dữ liệu được tạo ra, ngay trên thiết bị hoặc trên một máy tính đặt tại hiện trường [1]. Với dữ liệu hình ảnh, khác biệt này rất rõ. Một camera 640×480 điểm ảnh, 30 khung hình mỗi giây tạo ra lượng dữ liệu lớn; nếu xử lý tại biên, thiết bị chỉ cần gửi đi kết quả, ví dụ một bản tin vài trăm byte cho biết “có người ở khu 2”, thay vì gửi cả luồng video. Bảng 1.2 so sánh hai cách xử lý này với bài toán của đồ án [1].

*Bảng 1.2: So sánh xử lý trên đám mây và xử lý tại biên cho bài toán của đồ án*

| **Tiêu chí** | **Xử lý trên đám mây** | **Xử lý tại biên** |
| --- | --- | --- |
| Dữ liệu truyền đi | Luồng video | Bản tin kết quả, vài trăm byte |
| Độ trễ | Phụ thuộc đường truyền Internet | Chỉ trong mạng nội bộ |
| Khi mất Internet | Ngừng phát hiện | Vẫn hoạt động nếu mạng nội bộ còn |
| Quyền riêng tư | Hình ảnh rời khỏi nơi lắp đặt | Hình ảnh ở lại trên thiết bị |
| Năng lực tính toán | Lớn, dùng được mô hình nặng | Hạn chế, cần mô hình nhỏ |

*Nguồn: nhóm tổng hợp theo [1]*

Đồ án chọn xử lý tại biên trên Raspberry Pi. Hạn chế về năng lực tính toán được giải quyết bằng cách dùng mô hình YOLO bản nhỏ nhất, ảnh đầu vào 320 điểm ảnh và định dạng chạy NCNN tối ưu cho CPU ARM, sẽ trình bày ở mục 1.5.

## 1.3 Giao thức MQTT

### 1.3.1 Mô hình publish/subscribe và broker

MQTT (Message Queuing Telemetry Transport) là giao thức truyền bản tin nhẹ, được thiết kế cho các thiết bị có tài nguyên hạn chế và mạng có băng thông thấp hoặc không ổn định, và là một trong những giao thức phổ biến nhất trong các hệ thống IoT [1]. MQTT chạy trên nền TCP/IP; phiên bản 3.1.1 được tổ chức OASIS công bố làm tiêu chuẩn năm 2014 và hiện được hầu hết các thư viện hỗ trợ.

Khác với mô hình hỏi đáp (request/response) của HTTP, MQTT dùng mô hình xuất bản/đăng ký (publish/subscribe). Hệ thống có hai vai trò:

- Client: bất kỳ thiết bị hoặc chương trình nào kết nối tới broker. Một client có thể xuất bản (publish) bản tin, đăng ký (subscribe) nhận bản tin, hoặc làm cả hai.

- Broker: máy chủ trung gian nhận mọi bản tin từ các client xuất bản, rồi chuyển tới đúng những client đã đăng ký nhận [1].

Mỗi bản tin được gắn với một topic, là một chuỗi phân cấp bằng dấu gạch chéo, ví dụ `safecam/cam01/state`. Client đăng ký theo topic và có thể dùng ký tự đại diện: `+` thay cho đúng một cấp (`safecam/+/state`), `#` thay cho mọi cấp phía sau (`safecam/#`). Nội dung bản tin (payload) là một chuỗi byte tùy ý; MQTT không quy định định dạng, nên ứng dụng thường dùng JSON hoặc văn bản thuần. Hình 1.2 minh họa cách các client trao đổi bản tin qua broker.

*Hình 1.2: Mô hình publish/subscribe của MQTT*

*Nguồn: nhóm vẽ theo [1]*

Mô hình này tách rời bên gửi và bên nhận theo ba nghĩa. Bên gửi không cần biết địa chỉ hay số lượng bên nhận. Hai bên không cần chạy cùng lúc nếu broker được cấu hình giữ bản tin. Bên gửi không phải chờ bên nhận xử lý xong. Nhờ vậy, thêm một thiết bị nhận mới, ví dụ một trạm báo động thứ hai hay một máy tính theo dõi, chỉ cần đăng ký đúng topic mà không phải sửa chương trình bên gửi [1].

Phần mào đầu cố định của một gói tin MQTT chỉ dài 2 byte, nên MQTT phù hợp với vi điều khiển có bộ nhớ nhỏ như ESP32. Broker MQTT có nhiều lựa chọn, trong đó Eclipse Mosquitto là broker mã nguồn mở, gọn nhẹ, chạy được trên Raspberry Pi [1].

### 1.3.2 Các cơ chế QoS, retain, LWT và keep-alive

MQTT cung cấp một số cơ chế giúp hệ thống hoạt động tin cậy trên mạng không ổn định.

Chất lượng dịch vụ (QoS). Mỗi bản tin được gửi với một trong ba mức QoS ở Bảng 1.3, quy định mức đảm bảo giao bản tin giữa một client và broker:

*Bảng 1.3: Ba mức chất lượng dịch vụ của MQTT*

| **Mức** | **Tên** | **Đảm bảo** | **Cơ chế** |
| --- | --- | --- | --- |
| 0 | At most once | Gửi tối đa một lần, có thể mất | Gửi một gói PUBLISH, không chờ xác nhận |
| 1 | At least once | Đến ít nhất một lần, có thể trùng | Bên gửi lưu bản tin và gửi lại cho tới khi nhận được PUBACK |
| 2 | Exactly once | Đến đúng một lần | Bắt tay bốn bước PUBLISH, PUBREC, PUBREL, PUBCOMP |

*Nguồn: nhóm tổng hợp theo [1]*

Mức QoS càng cao càng tin cậy nhưng càng tốn thêm gói tin và độ trễ. Mức QoS thực tế giữa bên gửi và bên nhận là mức nhỏ hơn trong hai mức: mức bên gửi dùng khi xuất bản và mức bên nhận chọn khi đăng ký. Với bản tin lặp lại đều đặn như tín hiệu “còn sống”, mất một bản không ảnh hưởng nên QoS 0 là đủ. Với bản tin trạng thái hay sự kiện, QoS 1 đảm bảo bản tin đến nơi; ứng dụng chỉ cần chịu được việc nhận trùng.

Bản tin giữ lại (retain). Khi một bản tin được gửi với cờ retain, broker lưu bản tin cuối cùng của topic đó. Client nào đăng ký topic về sau sẽ nhận ngay bản tin đã lưu, không phải chờ lần xuất bản tiếp theo. Cơ chế này phù hợp với các topic mang trạng thái hiện tại: một thiết bị vừa khởi động hoặc vừa kết nối lại biết ngay trạng thái mới nhất [1].

Di chúc (Last Will and Testament, LWT). Khi kết nối, client có thể đăng ký trước với broker một bản tin di chúc gồm topic, nội dung, QoS và cờ retain. Nếu client mất kết nối đột ngột, không gửi gói DISCONNECT, broker sẽ tự xuất bản bản tin di chúc đó thay cho client. Các thiết bị khác nhờ vậy biết một thiết bị đã rớt mạng. Cách dùng thông dụng là cho mỗi thiết bị một topic trạng thái: thiết bị tự gửi `online` khi kết nối, và đăng ký di chúc `offline` cho cùng topic [1].

Keep-alive. Khi kết nối, client khai báo khoảng thời gian keep-alive tính bằng giây. Nếu trong khoảng đó client không gửi gói tin nào, nó phải gửi gói PINGREQ để báo còn sống. Nếu broker không nhận được gói tin nào từ client trong 1,5 lần khoảng keep-alive, broker coi client đã mất kết nối, đóng kết nối và phát bản tin di chúc [1].

Phiên làm việc và xác thực. Client có thể yêu cầu broker giữ phiên (persistent session) để nhận lại các bản tin QoS 1, QoS 2 bị lỡ trong lúc mất kết nối. Về bảo mật, MQTT cho phép gửi tên đăng nhập và mật khẩu trong gói CONNECT; broker như Mosquitto còn hỗ trợ danh sách phân quyền (ACL) quy định mỗi tài khoản được đọc, ghi những topic nào [1].

### 1.3.3 So sánh MQTT với HTTP và CoAP

HTTP là giao thức của web, dùng mô hình hỏi đáp trên TCP. Mỗi yêu cầu HTTP mang phần mào đầu dạng văn bản dài hàng trăm byte, và máy chủ không chủ động gửi dữ liệu xuống thiết bị được nếu thiết bị không hỏi trước. Để nhận cảnh báo tức thời qua HTTP, thiết bị phải hỏi liên tục (polling) hoặc giữ kết nối dài, gây tốn tài nguyên [1].

CoAP (Constrained Application Protocol) cũng dùng mô hình hỏi đáp kiểu REST như HTTP, nhưng chạy trên UDP, mào đầu nhị phân chỉ 4 byte, được thiết kế cho thiết bị rất hạn chế. CoAP có cơ chế quan sát (observe) để nhận thông báo khi tài nguyên thay đổi, nhưng không có broker trung gian, nên mỗi bên phải biết địa chỉ của nhau. Bảng 1.4 so sánh ba giao thức theo các tiêu chí liên quan tới đồ án [1].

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

*Nguồn: nhóm tổng hợp*

Với bài toán cảnh báo xâm nhập, Raspberry Pi cần đẩy trạng thái xuống trạm báo động ngay khi có thay đổi, trạm báo động cần gửi xác nhận ngược lên, và mỗi bên cần biết khi bên kia mất kết nối. MQTT đáp ứng cả ba yêu cầu bằng các cơ chế sẵn có, và có thư viện cho cả Python trên Raspberry Pi lẫn Arduino trên ESP32. Đó là lý do đồ án chọn MQTT.

## 1.4 Học máy, học sâu và bài toán phát hiện đối tượng

### 1.4.1 Học máy và học sâu

Học máy (machine learning) là lĩnh vực nghiên cứu cách để máy tính tự cải thiện hiệu quả thực hiện một nhiệm vụ nhờ kinh nghiệm, tức nhờ dữ liệu, thay vì được lập trình tường minh từng quy tắc [5]. Thay vì viết tay các luật như “nếu có hình dạng đầu, thân, hai chân thì là người”, người làm học máy cung cấp cho thuật toán nhiều ví dụ có sẵn đáp án, và thuật toán tự tìm ra quy luật [3].

Theo cách học từ dữ liệu, các thuật toán học máy thường được chia thành bốn nhóm [3]:

- **Học có giám sát (supervised learning):** dữ liệu huấn luyện gồm các cặp đầu vào và nhãn đúng. Mô hình học cách ánh xạ từ đầu vào tới nhãn. Bài toán phát hiện người thuộc nhóm này: đầu vào là ảnh, nhãn là vị trí các người trong ảnh.

- **Học không giám sát (unsupervised learning):** dữ liệu không có nhãn, thuật toán tự tìm cấu trúc trong dữ liệu, ví dụ phân cụm.

- **Học bán giám sát (semi-supervised learning):** chỉ một phần dữ liệu có nhãn.

- **Học củng cố (reinforcement learning):** tác tử học cách hành động dựa trên phần thưởng nhận được từ môi trường.

Một mô hình học có giám sát được huấn luyện bằng cách tối thiểu hóa một hàm mất mát, đo mức sai khác giữa dự đoán của mô hình và nhãn đúng, thường bằng các biến thể của thuật toán hạ gradient. Mục tiêu cuối cùng không phải là dự đoán đúng trên dữ liệu đã học, mà là dự đoán đúng trên dữ liệu mới chưa từng thấy, gọi là khả năng tổng quát hóa [3].

Khi mô hình quá phức tạp so với lượng dữ liệu, nó có thể ghi nhớ cả những chi tiết ngẫu nhiên của tập huấn luyện: sai số trên tập huấn luyện rất nhỏ nhưng sai số trên dữ liệu mới lớn. Hiện tượng này gọi là quá khớp (overfitting) [3], [5]. Để phát hiện và hạn chế quá khớp, dữ liệu được chia thành ba phần tách biệt [5]:

- **Tập huấn luyện (train):** dùng để cập nhật tham số của mô hình.

- **Tập kiểm định (validation):** dùng để chọn siêu tham số, chọn thời điểm dừng huấn luyện, chọn mô hình tốt nhất. Vì được dùng để lựa chọn, kết quả trên tập này có xu hướng cao hơn thực tế.

- **Tập kiểm tra (test):** chỉ dùng một lần ở cuối để ước lượng hiệu năng thật của mô hình trên dữ liệu mới.

Các tập phải độc lập với nhau. Nếu hai mẫu gần giống hệt nhau, ví dụ hai khung hình liên tiếp của cùng một đoạn video, nằm ở hai tập khác nhau, kết quả trên tập kiểm tra sẽ cao giả. Đây là cơ sở cho cách chia dữ liệu theo phiên chụp mà nhóm áp dụng ở chương 2 [3].

Một số thuật ngữ huấn luyện được dùng xuyên suốt đồ án: một **epoch** là một lượt mô hình học hết toàn bộ tập train; một **batch** là nhóm ảnh được đưa vào mô hình cùng lúc trong một bước cập nhật tham số (đồ án dùng batch 16); **seed** là giá trị khởi tạo bộ sinh số ngẫu nhiên, quyết định trọng số khởi tạo, thứ tự ảnh và các phép biến đổi ngẫu nhiên khi huấn luyện, nên cùng một cấu hình huấn luyện với seed khác nhau cho ra các mô hình hơi khác nhau. Trong các bảng ở chương 2 và 3, train, val và test là tên ngắn của tập huấn luyện, tập kiểm định và tập kiểm tra ở trên [3].

Học sâu (deep learning) là một nhánh của học máy, dùng mạng nơ-ron nhiều lớp để tự học cách biểu diễn dữ liệu qua nhiều cấp độ trừu tượng [5]. Mỗi nơ-ron nhân tạo tính tổng có trọng số của các đầu vào, cộng thêm hệ số điều chỉnh (bias), rồi đưa qua một hàm kích hoạt phi tuyến như ReLU hoặc sigmoid. Nhiều nơ-ron xếp thành lớp, nhiều lớp nối tiếp nhau tạo thành mạng nơ-ron nhiều lớp (multilayer perceptron, MLP). Mạng được huấn luyện bằng thuật toán lan truyền ngược (backpropagation): tính gradient của hàm mất mát theo từng trọng số, đi ngược từ lớp ra về lớp vào, rồi cập nhật trọng số theo hướng làm giảm mất mát [3].

Với ảnh, điểm khác biệt quan trọng của học sâu so với học máy truyền thống là không cần thiết kế đặc trưng bằng tay. Các phương pháp cũ như HOG kết hợp SVM yêu cầu chuyên gia chọn trước đặc trưng cần trích (hướng cạnh, biểu đồ gradient). Mạng học sâu tự học đặc trưng từ dữ liệu: các lớp đầu học được cạnh và góc, các lớp giữa học được bộ phận như đầu, tay, các lớp sâu học được cả đối tượng [5].

### 1.4.2 Mạng nơ-ron tích chập

Nếu dùng mạng MLP thông thường cho ảnh, mỗi nơ-ron của lớp đầu tiên phải nối với tất cả điểm ảnh. Với ảnh màu 640×480, mỗi nơ-ron có gần một triệu trọng số, quá lớn để huấn luyện. Mạng nơ-ron tích chập (convolutional neural network, CNN) giải quyết vấn đề này nhờ ba ý tưởng [5]:

- **Kết nối cục bộ (sparse interactions):** mỗi nơ-ron chỉ nhìn một vùng nhỏ của ảnh, ví dụ 3×3 điểm ảnh, gọi là trường tiếp nhận [5].

- **Chia sẻ trọng số (parameter sharing):** cùng một bộ lọc nhỏ (kernel) được trượt qua toàn bộ ảnh. Một bộ lọc phát hiện cạnh dọc dùng được ở mọi vị trí, nên số tham số không phụ thuộc kích thước ảnh [5].

- **Tính đồng biến với phép dịch (equivariance to translation):** khi đối tượng dịch chuyển trong ảnh, đặc trưng tương ứng cũng dịch chuyển theo, nên cùng một bộ lọc nhận ra đặc trưng của người ở mọi vị trí trong khung hình, và vị trí của đặc trưng trên bản đồ đặc trưng cho biết người đang ở đâu [5].

Phép tích chập hai chiều tính tại mỗi vị trí tổng các tích giữa bộ lọc và vùng ảnh tương ứng. Một lớp tích chập có nhiều bộ lọc, mỗi bộ lọc cho ra một bản đồ đặc trưng (feature map). Sau lớp tích chập thường có hàm kích hoạt phi tuyến và lớp gộp (pooling), ví dụ lấy giá trị lớn nhất trong mỗi ô 2×2. Lớp gộp làm giảm kích thước bản đồ đặc trưng và giúp mạng ít nhạy với những dịch chuyển nhỏ [5]. Trong các mạng hiện đại, việc giảm kích thước thường được thực hiện bằng tích chập với bước nhảy (stride) bằng 2. Hình 1.3 minh họa cấu trúc cơ bản này.

*Hình 1.3: Cấu trúc cơ bản của mạng nơ-ron tích chập*

*Nguồn: nhóm vẽ theo [5]*

Xếp chồng nhiều lớp tích chập, kích thước không gian của bản đồ đặc trưng giảm dần trong khi số kênh tăng dần. Lớp càng sâu thì trường tiếp nhận càng rộng và đặc trưng càng mang tính ngữ nghĩa. Phần mạng làm nhiệm vụ trích đặc trưng này gọi là **xương sống** (backbone), và là thành phần chung của hầu hết các mô hình thị giác máy tính hiện nay, kể cả YOLO [5].

### 1.4.3 Bài toán phát hiện đối tượng và chỉ số đánh giá

Thị giác máy tính có ba bài toán cơ bản với mức độ chi tiết tăng dần (Hình 1.4):

- **Phân loại ảnh (image classification):** trả lời ảnh chứa gì, cho một nhãn cho cả ảnh.

- **Phát hiện đối tượng (object detection):** trả lời có những đối tượng nào và ở đâu. Mỗi đối tượng được khoanh bằng một hộp bao (bounding box) chữ nhật, kèm nhãn lớp và độ tin cậy.

- **Phân đoạn (segmentation):** xác định từng điểm ảnh thuộc đối tượng nào.

*Hình 1.4: Phân loại ảnh, phát hiện đối tượng và phân đoạn*

*Nguồn: nhóm thực hiện*

Hệ thống của đồ án cần biết người đứng ở khu nào trong khung hình, nên phải dùng phát hiện đối tượng. Mỗi kết quả phát hiện gồm tọa độ hộp bao (x1, y1, x2, y2), lớp “người” và độ tin cậy từ 0 đến 1. Chỉ những kết quả có độ tin cậy lớn hơn một ngưỡng (`conf`) mới được giữ lại.

IoU (Intersection over Union). Để biết một hộp dự đoán có khớp với hộp nhãn đúng hay không, người ta dùng tỷ lệ giữa diện tích phần giao và diện tích phần hợp của hai hộp (Hình 1.5):

IoU = diện tích (A ∩ B) / diện tích (A ∪ B) (1.1)

IoU bằng 1 khi hai hộp trùng khít, bằng 0 khi không giao nhau. Một dự đoán được tính là đúng (true positive, TP) khi IoU với một hộp nhãn chưa được ghép vượt một ngưỡng, thường là 0,5, và đúng lớp. Dự đoán không khớp hộp nhãn nào là dự đoán sai (false positive, FP). Hộp nhãn không có dự đoán nào khớp là bỏ sót (false negative, FN).

*Hình 1.5: Minh họa IoU giữa hộp dự đoán và hộp nhãn*

*Nguồn: nhóm thực hiện*

Precision và recall. Từ số TP, FP, FN tính được hai chỉ số precision (1.2) và recall (1.3) [5]:

Precision = TP / (TP + FP) (1.2)

Precision cho biết trong các hộp mô hình báo là người, bao nhiêu phần đúng là người. Precision thấp nghĩa là nhiều báo nhầm.

Recall = TP / (TP + FN) (1.3)

Recall cho biết trong các người thật có trong ảnh, mô hình tìm ra được bao nhiêu phần. Recall thấp nghĩa là nhiều bỏ sót.

Hai chỉ số này đánh đổi với nhau qua ngưỡng tin cậy. Hạ ngưỡng thì mô hình giữ lại nhiều hộp hơn, recall tăng nhưng precision giảm; nâng ngưỡng thì ngược lại. Với hệ thống cảnh báo xâm nhập, bỏ sót người nguy hiểm hơn báo nhầm một lần, nên recall được ưu tiên; báo nhầm được hạn chế ở tầng sau bằng cơ chế cửa sổ thời gian trình bày ở chương 2. Khi cần một con số chung, người ta dùng điểm F1, là trung bình điều hòa của hai chỉ số: F1 = 2 × Precision × Recall / (Precision + Recall). Ngưỡng tin cậy cho F1 cao nhất là ngưỡng cân bằng tốt nhất giữa báo nhầm và bỏ sót [5].

AP và mAP. Quét ngưỡng tin cậy từ cao xuống thấp sẽ được một đường cong precision–recall. Diện tích dưới đường cong này là độ chính xác trung bình (average precision, AP) của một lớp. Trung bình AP của các lớp là mAP (mean average precision). Hai cách tính thông dụng:

- mAP50: tính với ngưỡng IoU 0,5, tức chỉ cần hộp dự đoán khớp tương đối.

- mAP50-95: trung bình mAP ở 10 ngưỡng IoU từ 0,5 đến 0,95, bước 0,05. Chỉ số này khắt khe hơn, đòi hỏi hộp dự đoán ôm sát đối tượng.

Hệ thống của đồ án chỉ có một lớp “người”, nên mAP cũng chính là AP của lớp người.

Bộ dữ liệu COCO. Microsoft COCO (Common Objects in Context) là bộ dữ liệu chuẩn cho bài toán phát hiện đối tượng, gồm hơn 200.000 ảnh có nhãn với 80 lớp đối tượng thường gặp, trong đó lớp “người” (person) mang số thứ tự 0. Phần lớn các mô hình phát hiện đối tượng hiện nay, kể cả YOLO, được huấn luyện sẵn trên COCO, và độ chính xác mAP50-95 trên tập kiểm định của COCO là thước đo thường dùng để so sánh các mô hình.

### 1.4.4 Học chuyển giao và tinh chỉnh mô hình

Huấn luyện một mạng học sâu từ đầu cần hàng trăm nghìn ảnh có nhãn và nhiều ngày tính toán. Học chuyển giao (transfer learning) tận dụng một mô hình đã học trên một bộ dữ liệu lớn, như COCO, làm điểm xuất phát cho một bài toán mới [5]. Các lớp đầu của mạng đã học được đặc trưng chung như cạnh, góc, kết cấu, dùng lại được cho hầu hết bài toán ảnh; chỉ cần điều chỉnh mạng cho phù hợp với dữ liệu mới [5].

Tinh chỉnh (fine-tuning) là tiếp tục huấn luyện mô hình đã học sẵn trên bộ dữ liệu của bài toán mới, thường với số vòng huấn luyện ít hơn. Có thể cập nhật toàn bộ trọng số, hoặc khóa (freeze) phần xương sống và chỉ huấn luyện các lớp sau. Với bộ dữ liệu nhỏ vài trăm đến vài nghìn ảnh, tinh chỉnh cho kết quả tốt hơn nhiều so với huấn luyện từ đầu, và ít bị quá khớp hơn [5].

Khi dữ liệu ít, tăng cường dữ liệu (data augmentation) giúp mô hình tổng quát hóa tốt hơn: mỗi lần đưa ảnh vào huấn luyện, ảnh được biến đổi ngẫu nhiên như lật ngang, thay đổi độ sáng, màu sắc, phóng to thu nhỏ, cắt ghép, trong khi nhãn được biến đổi tương ứng [5]. Mô hình vì thế thấy nhiều biến thể hơn số ảnh thật sự có.

Trong đồ án, mô hình YOLO11n đã học trên COCO phát hiện người khá tốt trong điều kiện bình thường, nhưng có thể bỏ sót ở các điều kiện đặc thù của hiện trường như người ở xa, bị đồ vật che một phần, quay lưng ở mép khung, cúi hoặc ngồi. Nhóm dùng tinh chỉnh với dữ liệu chụp tại hiện trường để cải thiện các trường hợp này (mục 2.4).

## 1.5 Mô hình YOLO

### 1.5.1 Nguyên lý phát hiện một giai đoạn

Các phương pháp phát hiện đối tượng bằng học sâu chia thành hai nhóm.

Phát hiện hai giai đoạn (two-stage), tiêu biểu là họ R-CNN và Faster R-CNN. Giai đoạn một đề xuất các vùng có khả năng chứa đối tượng; giai đoạn hai phân loại và tinh chỉnh hộp bao cho từng vùng. Cách này cho độ chính xác cao nhưng chậm, vì mỗi ảnh phải xử lý hàng trăm vùng đề xuất.

Phát hiện một giai đoạn (one-stage), tiêu biểu là YOLO và SSD. Mạng nhìn toàn bộ ảnh một lần và dự đoán trực tiếp tất cả hộp bao cùng lớp của chúng trong một lượt lan truyền thuận. Tên YOLO, viết tắt của “You Only Look Once”, nói lên đúng ý tưởng này. Phiên bản YOLO đầu tiên do Joseph Redmon và cộng sự công bố năm 2016. Ảnh được chia thành lưới S×S ô; ô nào chứa tâm của đối tượng thì ô đó chịu trách nhiệm dự đoán đối tượng, gồm tọa độ hộp bao, độ tin cậy và xác suất các lớp. Vì cả mạng chỉ chạy một lần, YOLO nhanh hơn nhiều so với các phương pháp hai giai đoạn và có thể chạy theo thời gian thực. Hình 1.6 so sánh hai cách tiếp cận.

*Hình 1.6: So sánh phát hiện hai giai đoạn và một giai đoạn*

*Nguồn: nhóm thực hiện*

Các phiên bản YOLO sau này giữ nguyên ý tưởng một giai đoạn nhưng cải tiến dần kiến trúc. Một mô hình YOLO hiện đại gồm ba phần:

- **Xương sống (backbone):** mạng tích chập trích đặc trưng từ ảnh, cho ra bản đồ đặc trưng ở nhiều độ phân giải.

- **Cổ (neck):** kết hợp đặc trưng từ nhiều tầng khác nhau, theo hướng từ trên xuống và từ dưới lên (cấu trúc kiểu FPN, PAN). Đặc trưng độ phân giải cao giữ chi tiết vị trí, đặc trưng độ phân giải thấp mang ngữ nghĩa; kết hợp hai loại giúp phát hiện được cả đối tượng lớn và đối tượng nhỏ.

- **Đầu (head):** dự đoán hộp bao và lớp ở nhiều tỷ lệ. Với ảnh đầu vào 640 điểm ảnh, đầu dự đoán thường làm việc trên ba lưới có bước 8, 16 và 32 điểm ảnh, tương ứng 80×80, 40×40 và 20×20 ô, lần lượt phụ trách đối tượng nhỏ, vừa và lớn.

Các phiên bản đầu dùng **hộp neo** (anchor box), tức một số hình dạng hộp định sẵn mà mạng chỉ dự đoán độ lệch so với chúng. Từ YOLOv8, Ultralytics chuyển sang cách **không dùng hộp neo** (anchor-free): mỗi ô dự đoán trực tiếp khoảng cách từ tâm ô tới bốn cạnh của hộp bao. Đầu dự đoán cũng được tách đôi (decoupled head), một nhánh cho vị trí hộp, một nhánh cho lớp, giúp mỗi nhánh học tốt hơn nhiệm vụ của mình.

Triệt tiêu không cực đại (non-maximum suppression, NMS). Vì mỗi đối tượng có thể được nhiều ô dự đoán cùng lúc, đầu ra thô của YOLO chứa nhiều hộp chồng lấn lên một đối tượng. Bước NMS sắp xếp các hộp theo độ tin cậy giảm dần, giữ hộp cao nhất, loại bỏ các hộp còn lại có IoU với nó vượt một ngưỡng, rồi lặp lại với các hộp chưa xét. Kết quả là mỗi đối tượng còn lại một hộp.

### 1.5.2 YOLO11 và lý do chọn bản n

YOLO11 là thế hệ mô hình do Ultralytics phát hành tháng 9 năm 2024, kế thừa YOLOv8. Theo tệp cấu hình kiến trúc của Ultralytics, YOLO11 thay khối C2f trong xương sống và cổ bằng khối C3k2 nhẹ hơn, thêm khối C2PSA có cơ chế chú ý không gian (spatial attention) sau khối gộp SPPF, và giữ đầu dự đoán tách đôi không dùng hộp neo. Theo công bố của Ultralytics, các thay đổi này giúp YOLO11 đạt độ chính xác ngang hoặc cao hơn YOLOv8 với số tham số ít hơn.

YOLO11 có năm kích cỡ: n (nano), s (small), m (medium), l (large) và x (extra large). Các bản dùng chung kiến trúc nhưng khác nhau về độ sâu (số khối) và độ rộng (số kênh). Bản càng lớn càng chính xác nhưng càng chậm. Bảng 1.5 ghi độ chính xác và khối lượng tính của năm kích cỡ.

*Bảng 1.5: Các kích cỡ mô hình YOLO11 phát hiện đối tượng (theo số liệu Ultralytics công bố, ảnh 640 điểm ảnh, tập kiểm định COCO)*

| **Mô hình** | **mAP50-95** | **Số tham số (triệu)** | **Khối lượng tính (GFLOPs)** |
| --- | --- | --- | --- |
| YOLO11n | 39,5 | 2,6 | 6,5 |
| YOLO11s | 47,0 | 9,4 | 21,6 |
| YOLO11m | 51,5 | 20,1 | 68,1 |
| YOLO11l | 53,4 | 25,3 | 87,2 |
| YOLO11x | 54,7 | 56,9 | 195,3 |

Raspberry Pi 4 không có bộ tăng tốc học sâu, mọi phép tính chạy trên CPU. Khối lượng tính của YOLO11s đã gấp hơn ba lần YOLO11n, nên chỉ bản n mới đạt được tốc độ đủ cho hệ thống cảnh báo. Ngoài ra, nhóm giảm kích thước ảnh đầu vào từ 640 xuống 320 điểm ảnh. Khối lượng tính của mạng tích chập tỷ lệ với số điểm ảnh, nên ảnh 320 cần khoảng một phần tư khối lượng tính so với ảnh 640. Đổi lại, đối tượng nhỏ, như người đứng xa, chiếm ít điểm ảnh hơn và khó phát hiện hơn. Đây là một lý do nhóm tinh chỉnh mô hình cho trường hợp người ở xa.

Mô hình YOLO11 được cung cấp qua thư viện Python `ultralytics`, gồm sẵn các chức năng huấn luyện, đánh giá, suy luận và xuất mô hình sang nhiều định dạng. Khi chỉ cần phát hiện người, có thể giữ nguyên mô hình 80 lớp của COCO và lọc lấy lớp số 0, hoặc tinh chỉnh thành mô hình một lớp.

### 1.5.3 Triển khai trên thiết bị biên: định dạng NCNN

Mô hình huấn luyện bằng PyTorch được lưu ở định dạng `.pt`. Chạy trực tiếp định dạng này trên Raspberry Pi được nhưng chậm, vì PyTorch được tối ưu chủ yếu cho máy tính có GPU và CPU x86. Để chạy nhanh trên thiết bị biên, mô hình thường được chuyển sang một định dạng và một bộ chạy (inference engine) chuyên cho phần cứng đích, như ONNX Runtime, TensorFlow Lite, OpenVINO hay NCNN.

NCNN là bộ chạy mạng nơ-ron mã nguồn mở do Tencent phát triển, công bố năm 2017, viết bằng C++ và nhắm tới điện thoại di động, thiết bị nhúng. NCNN có một số đặc điểm phù hợp với Raspberry Pi:

- Không phụ thuộc thư viện bên thứ ba, kích thước nhỏ.

- Tối ưu cho CPU ARM bằng tập lệnh NEON (xử lý song song nhiều dữ liệu trong một lệnh), hỗ trợ chạy đa luồng trên nhiều nhân.

- Quản lý bộ nhớ chặt chẽ, phù hợp với thiết bị RAM hạn chế.

Một mô hình NCNN gồm hai tệp: tệp `.param` mô tả cấu trúc mạng dưới dạng văn bản, và tệp `.bin` chứa trọng số. Thư viện Ultralytics xuất trực tiếp sang NCNN bằng lệnh `model.export(format="ncnn", imgsz=320)`, tạo ra thư mục `yolo11n_ncnn_model` chứa hai tệp trên. Thư mục này được nạp lại bằng chính lớp `YOLO` của Ultralytics, nên chương trình trên Raspberry Pi gọi suy luận giống hệt như với mô hình PyTorch, chỉ đổi đường dẫn mô hình. Hướng dẫn triển khai trên Raspberry Pi của Ultralytics khuyến nghị NCNN vì cho tốc độ suy luận tốt nhất trong các định dạng được thử trên thiết bị này, nên nhóm chọn NCNN. Số đo thực tế trên Raspberry Pi của nhóm trình bày ở mục 3.2.

## 1.6 Nền tảng phần cứng

### 1.6.1 Raspberry Pi 4

Raspberry Pi 4 là một máy tính một bo mạch nhỏ gọn, có khả năng chạy các hệ điều hành dựa trên Linux và được sử dụng rộng rãi trong học tập, nghiên cứu cũng như phát triển các hệ thống nhúng. Raspberry Pi chạy hệ điều hành Linux đầy đủ, thường là Raspberry Pi OS dựa trên Debian, nên dùng được các ngôn ngữ và thư viện như trên máy tính để bàn, gồm Python, OpenCV và PyTorch [2].

Về phần cứng, Raspberry Pi 4 được trang bị bộ xử lý đa nhân, bộ nhớ RAM, cổng Gigabit Ethernet, kết nối Wi-Fi và nhiều giao diện mở rộng. Phiên bản Raspberry Pi 4 Model B, ra mắt năm 2019, có các thông số chính như Bảng 1.6 [2].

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

*Nguồn: [2]*

Với đồ án, Raspberry Pi 4 có ba ưu điểm. CPU 4 nhân 64 bit đủ mạnh để chạy mô hình YOLO bản nhỏ ở vài khung hình mỗi giây. Cổng USB 3.0 nhận camera USB trực tiếp. WiFi tích hợp cho phép kết nối vào mạng nội bộ cùng với ESP32 mà không cần thêm mô-đun. Nhược điểm chính là CPU nóng lên nhanh khi chạy liên tục với tải cao; khi nhiệt độ vượt ngưỡng, Raspberry Pi tự hạ xung nhịp để bảo vệ chip, làm giảm tốc độ xử lý. Vì vậy hệ thống bắt buộc dùng tản nhiệt và quạt, và nhóm theo dõi cờ hạ xung trong mọi lần đo [2].

### 1.6.2 ESP32

ESP32 là dòng vi điều khiển hệ thống trên chip (SoC) của hãng Espressif Systems, tích hợp sẵn WiFi và Bluetooth, được dùng phổ biến cho các dự án IoT nhờ giá thành thấp và cộng đồng hỗ trợ lớn [4]. Bảng 1.7 ghi thông số chính và Hình 1.7 là ảnh của module ESP-32S (hãng Ai-Thinker, chip ESP32-D0WDQ6) mà đồ án dùng.

*Bảng 1.7: Thông số chính của ESP32 (module ESP-32S, chip ESP32-D0WDQ6)*

| **Thành phần** | **Thông số** |
| --- | --- |
| Bộ xử lý | Xtensa LX6 2 nhân 32 bit, xung nhịp tới 240 MHz |
| Bộ nhớ | 520 KB SRAM; module ESP-32S có 4 MB bộ nhớ flash |
| Kết nối không dây | WiFi 802.11 b/g/n băng tần 2,4 GHz; Bluetooth 4.2 và Bluetooth Low Energy |
| Ngoại vi | GPIO, ADC 12 bit, DAC, PWM, UART, SPI, I2C, touch |
| Điện áp hoạt động | 3,3 V |

*Nguồn: [4]*

*Hình 1.7: Module ESP-32S dùng trong trạm cảnh báo*

*Nguồn: nhóm thực hiện*

Firmware của trạm cảnh báo được viết bằng Arduino framework trên nền PlatformIO thay vì bộ công cụ ESP-IDF của Espressif [4]. Nhóm chọn Arduino framework vì mã ngắn gọn hơn và dùng được sẵn hai thư viện đồ án cần là PubSubClient cho MQTT và ArduinoJson cho định dạng JSON.

Khi thiết kế bo cảnh báo, nhóm dựa trên một số đặc điểm phần cứng của ESP32. Mức logic của ESP32 là 3,3 V nên LED, nút bấm và màn hình trên bo đều dùng nguồn 3,3 V từ IC ổn áp. Chân GPIO chỉ cấp được dòng nhỏ, đủ cho LED, nên còi 5 V được đóng cắt qua transistor Q1. Hai nút SW1, SW2 nối vào GPIO34 và GPIO35, là các chân chỉ dùng làm đầu vào và không có điện trở kéo lên bên trong, nên có thêm điện trở kéo lên ngoài R7, R8. Chân GPIO0 quyết định chế độ nạp chương trình lúc khởi động nên được kéo lên bằng R3 và nối với nút FLASH (mục 2.7) [4].

Trong hệ thống, ESP32 không cần năng lực tính toán lớn. Nó chỉ nhận trạng thái từ Raspberry Pi qua MQTT, bật đèn và còi tương ứng, đọc nút bấm và gửi xác nhận. ESP32 phù hợp cho vai trò này nhờ có WiFi tích hợp, đủ chân cho 3 đèn, 1 còi, 4 nút, khởi động nhanh và tiêu thụ ít điện năng [4].

### 1.6.3 Camera USB

Camera USB (webcam) là loại camera phổ thông, nối với máy tính qua cổng USB. Phần lớn webcam tuân theo chuẩn USB Video Class (UVC), nên được Linux nhận trực tiếp qua trình điều khiển V4L2 (Video4Linux2) mà không cần cài thêm. Webcam thường hỗ trợ hai định dạng xuất ảnh: YUYV không nén và MJPG nén theo từng khung hình. Ở cùng độ phân giải, định dạng MJPG cho số khung hình mỗi giây cao hơn với băng thông USB thấp hơn.

Đồ án dùng một webcam USB phổ thông ở chế độ MJPG, 640×480, 30 khung hình/giây, phơi sáng tự động. Độ phân giải 640×480 là đủ vì ảnh sẽ được thu về 320 điểm ảnh trước khi đưa vào YOLO. Camera có thông số chống nhấp nháy theo tần số điện lưới; ở Việt Nam điện lưới 50 Hz nên thông số này được đặt ở 50 Hz để tránh sọc sáng tối dưới đèn huỳnh quang. Hạn chế của webcam phổ thông là góc nhìn hẹp và chất lượng ảnh giảm khi thiếu sáng, nên đồ án giới hạn trong điều kiện có đủ ánh sáng.

### 1.6.4 Vai trò từng thiết bị trong hệ thống

Bảng 1.8 tóm tắt vai trò của từng thiết bị theo các lớp IoT ở mục 1.2.1.

*Bảng 1.8: Vai trò của từng thiết bị trong hệ thống*

| **Thiết bị** | **Lớp IoT** | **Vai trò** |
| --- | --- | --- |
| Camera USB | Thiết bị (cảm nhận) | Thu hình khu vực giám sát, gửi về Raspberry Pi qua USB |
| Raspberry Pi 4 | Xử lý tại biên | Chạy YOLO phát hiện người, xác định khu, giữ trạng thái xâm nhập và trạng thái quan sát, lưu trạng thái, chạy broker MQTT |
| Router WiFi | Mạng | Kết nối Raspberry Pi và ESP32 trong mạng nội bộ, không cần Internet |
| ESP32 cùng đèn, còi, nút | Thiết bị (chấp hành) và ứng dụng | Bật đèn, còi theo trạng thái Raspberry Pi gửi; nhận nút bấm xác nhận của người trực và gửi về Raspberry Pi |

*Nguồn: nhóm thực hiện*

Sự phân chia này đặt toàn bộ phần tính toán nặng và toàn bộ trạng thái trên Raspberry Pi, còn ESP32 chỉ làm theo. Cách phân chia giúp logic của hệ thống nằm ở một nơi, dễ kiểm thử, và trạm báo động có thể thay thế mà không ảnh hưởng tới phần phát hiện.

## 1.7 Kết luận chương 1

Chương 1 đã trình bày nền tảng lý thuyết và công nghệ của đồ án. Camera giám sát truyền thống phụ thuộc vào người theo dõi, còn giải pháp xử lý trên đám mây phụ thuộc vào Internet và đưa hình ảnh ra ngoài; xử lý học sâu tại biên khắc phục được cả hai, với điều kiện chọn được mô hình đủ nhẹ. Về truyền thông, MQTT với mô hình xuất bản/đăng ký, các mức QoS, bản tin giữ lại, di chúc và keep-alive đáp ứng nhu cầu đẩy cảnh báo tức thời, nhận xác nhận và phát hiện thiết bị mất kết nối. Về phát hiện, mạng nơ-ron tích chập và mô hình một giai đoạn YOLO cho phép phát hiện người theo thời gian thực; YOLO11n ở ảnh 320 điểm ảnh, chạy bằng NCNN, là lựa chọn phù hợp với CPU của Raspberry Pi 4, và có thể tinh chỉnh bằng học chuyển giao cho điều kiện hiện trường. Raspberry Pi 4, ESP32 và camera USB lần lượt đảm nhận vai trò xử lý tại biên, trạm báo động và thiết bị thu hình.

# CHƯƠNG 2: THIẾT KẾ HỆ THỐNG GIÁM SÁT PHÁT HIỆN NGƯỜI XÂM NHẬP VÀ CẢNH BÁO ỨNG DỤNG HỌC SÂU TRÊN NỀN TẢNG RASPBERRY PI VÀ ESP32

Chương 1 đã trình bày các kiến thức nền: giao thức MQTT, mô hình YOLO và hai nền tảng phần cứng Raspberry Pi, ESP32. Chương này đi vào thiết kế cụ thể của hệ thống. Nhóm bắt đầu từ yêu cầu, sau đó dựng kiến trúc tổng thể, rồi lần lượt mô tả từng khối: thu ảnh và phát hiện người trên Raspberry Pi, dữ liệu và quy trình tinh chỉnh mô hình, quản lý trạng thái sự kiện, giao tiếp MQTT và trạm cảnh báo ESP32.

## 2.1 Phân tích yêu cầu

### 2.1.1 Kịch bản sử dụng và tác nhân

Hệ thống phục vụ một tình huống cụ thể: một phòng hoặc một khu vực trong nhà có một phần không gian không cho phép người vào, ví dụ góc để tủ hồ sơ hoặc lối ra cửa sổ. Một camera đặt cố định quan sát cả khu vực. Người trực ngồi ở bàn riêng, có thể không nhìn màn hình camera, nên cần một thiết bị báo động đặt ngay trên bàn: đèn sáng, còi kêu khi có người bước vào khu cấm, và một nút bấm để xác nhận đã biết.

Hệ thống có ba tác nhân:

- Người đi vào khu vực quan sát. Đây là đối tượng mà camera cần phát hiện. Người này có thể đi thẳng, đi chéo, quay lưng, cúi, ngồi sau đồ vật hoặc chỉ lộ một phần cơ thể ở mép khung hình.

- Người trực. Người trực nhận cảnh báo từ trạm ESP32 và bấm nút xác nhận (ACK). Người trực không cần thao tác gì trên máy tính.

- Người vận hành. Người vận hành lắp đặt camera, chọn khu cấm trong file cấu hình, bật hoặc tắt chương trình trên Raspberry Pi. Hệ thống không có chế độ canh gác riêng: chương trình đang chạy nghĩa là đang canh gác, muốn ngừng canh thì dừng chương trình.

Toàn bộ hệ thống chạy trong mạng WiFi nội bộ. Hình ảnh không rời khỏi Raspberry Pi, bản tin cảnh báo chỉ đi qua router tới ESP32, nên hệ thống vẫn hoạt động khi mất Internet.

### 2.1.2 Yêu cầu chức năng

Bảng 2.1 liệt kê các yêu cầu chức năng, đánh số CN1 đến CN9.

*Bảng 2.1: Yêu cầu chức năng của hệ thống*

| **Mã** | **Yêu cầu** |
| --- | --- |
| CN1 | Đọc hình liên tục từ camera USB, luôn xử lý ảnh mới nhất, tự mở lại camera khi mất kết nối |
| CN2 | Phát hiện người trong ảnh bằng YOLO chạy ngay trên Raspberry Pi, không gửi ảnh ra ngoài |
| CN3 | Chia khung hình thành 4 khu dọc, cho phép chọn khu cấm trong file cấu hình |
| CN4 | Chỉ báo động khi có đủ bằng chứng có người trong khu cấm trong một khoảng thời gian, không báo theo một ảnh đơn lẻ |
| CN5 | Phát hiện khi camera không quan sát được: mất hình, bị che, Raspberry Pi xử lý quá chậm. Khi đó phát cảnh báo quan sát riêng |
| CN6 | Gửi trạng thái và sự kiện tới trạm ESP32 qua MQTT; ESP32 bật đèn, còi theo bảng ưu tiên |
| CN7 | Người trực bấm nút trên ESP32 để xác nhận; một lần bấm xác nhận mọi cảnh báo đang hiển thị lúc bấm |
| CN8 | Lưu trạng thái ra file mỗi lần thay đổi; khởi động lại thì khôi phục cảnh báo chưa xác nhận |
| CN9 | ESP32 tự phát hiện mất tín hiệu từ Raspberry Pi và báo cho người trực |

*Nguồn: nhóm thực hiện*

### 2.1.3 Yêu cầu phi chức năng

Các yêu cầu phi chức năng được viết thành chỉ tiêu có thể đo. Cột cuối của Bảng 2.2 cho biết nhóm kiểm chứng từng chỉ tiêu bằng cách nào; kết quả đo nằm ở chương 3.

*Bảng 2.2: Yêu cầu phi chức năng và cách kiểm chứng*

| **Mã** | **Chỉ tiêu** | **Cách kiểm chứng** |
| --- | --- | --- |
| PCN1 | Độ trễ từ lúc người bước vào khu cấm tới lúc còi kêu: 95% số lần thử dưới 2 giây | Quay video 30 khung hình/giây thấy cả vạch khu cấm và đèn ESP32, đọc từng khung để lấy thời điểm (mục 3.5.2) |
| PCN2 | Sau tinh chỉnh, recall tăng trên các điều kiện quan sát khó, cảnh bình thường không giảm | So mô hình gốc và mô hình tinh chỉnh trên tập test (mục 3.3) |
| PCN3 | Đo được số lần báo động giả mỗi giờ khi chạy liên tục | Chạy nền nhiều giờ, đối chiếu từng sự kiện với người trực (mục 3.5.3) |
| PCN4 | Xử lý đúng 7 kịch bản sự cố K1 đến K7 | Thử trên phần cứng thật, có log (mục 3.5.4) |
| PCN5 | Raspberry Pi xử lý tối thiểu 4 ảnh/giây, không bị hạ xung khi chạy lâu | Ghi FPS, CPU, RAM, nhiệt độ, cờ hạ xung ra file CSV (mục 3.2) |
| PCN6 | Hoạt động khi không có Internet | Rút dây WAN của router, kiểm tra bản tin MQTT vẫn chạy (mục 3.4) |
| PCN7 | Chỉ thiết bị có tài khoản mới gửi, nhận được bản tin; ESP32 không giả được trạng thái của Pi, Pi không giả được ACK | Thử kết nối không mật khẩu và gửi sai topic với từng tài khoản (mục 3.4) |
| PCN8 | Mất điện bất kỳ lúc nào không làm hỏng file trạng thái | Kịch bản K7 và kiểm thử tự động |

*Nguồn: nhóm thực hiện*

Con số 4 ảnh/giây ở PCN5 không phải chọn tùy ý. Nó suy ra từ tham số cửa sổ thời gian ở mục 2.3.4: cửa sổ dài 2 giây cần ít nhất 8 ảnh mới được kết luận, tức Pi phải xử lý được ít nhất 8 / 2 = 4 ảnh mỗi giây.

## 2.2 Kiến trúc tổng thể

### 2.2.1 Sơ đồ khối và các thành phần

Hệ thống gồm bốn thiết bị: webcam Logitech C270, Raspberry Pi 4, router WiFi và trạm cảnh báo ESP32. Hình 2.1 cho thấy cách chúng nối với nhau.

*Hình 2.1: Sơ đồ khối tổng thể hệ thống*

*Nguồn: nhóm thực hiện*

Camera cắm vào Raspberry Pi qua cổng USB. Mọi xử lý hình ảnh diễn ra trên Pi: đọc camera, chạy YOLO, xét khu cấm, giữ trạng thái và lưu file. Broker MQTT Mosquitto cũng chạy ngay trên Pi. Pi và ESP32 cùng nối vào một router WiFi; router chỉ làm nhiệm vụ chuyển gói tin trong mạng nội bộ, không cần nối Internet. Laptop chỉ dùng khi phát triển, thử nghiệm và trình diễn: xem bản tin bằng MQTTX, đăng nhập SSH vào Pi và xem luồng hình từ camera (mục 2.3.5).

Chương trình trên Pi được chia thành các mô-đun nhỏ, mỗi mô-đun một việc, để kiểm thử riêng được trên laptop mà không cần camera hay mạng. Bảng 2.3 liệt kê các mô-đun trong thư mục `pi/safecam/`.

*Bảng 2.3: Các mô-đun chương trình trên Raspberry Pi*

| **Mô-đun** | **Nhiệm vụ** |
| --- | --- |
| `camera.py` | Luồng riêng đọc camera, giữ ảnh mới nhất, tự mở lại khi lỗi |
| `detector.py` | Chạy YOLO11n định dạng NCNN, trả danh sách người kèm tọa độ khung |
| `zones.py` | Xác định người thuộc khu nào, giữ cửa sổ T giây cho từng khu cấm |
| `intrusion.py` | Máy trạng thái xâm nhập |
| `observation.py` | Đo độ chi tiết ảnh, máy trạng thái quan sát camera |
| `outputs.py` | Chọn đèn, còi theo bảng ưu tiên, tạo nội dung bản tin |
| `persistence.py` | Ghi và đọc file trạng thái an toàn khi mất điện |
| `mqtt_client.py` | Kết nối broker, gửi `state`, `event`, `hb`, nhận ACK |
| `stream.py` | Phát luồng hình có vẽ khu và khung người để xem trên laptop, bật hoặc tắt trong cấu hình |
| `sdnotify.py` | Báo cho systemd khi chương trình đã sẵn sàng và gửi tín hiệu watchdog (mục 3.5.5) |
| `main.py` | Vòng lặp chính nối các mô-đun trên |

*Nguồn: nhóm thực hiện*

Các mô-đun có logic quyết định (`zones`, `intrusion`, `observation`, `outputs`, `persistence`, `mqtt_client`) và hàm vẽ của `stream` đều có kiểm thử tự động bằng pytest trong `pi/tests/`, tổng cộng 86 ca kiểm thử (kể cả 3 ca của mô-đun báo tin cho systemd), chạy trên laptop trong vài giây.

### 2.2.2 Luồng dữ liệu

Hệ thống có ba luồng dữ liệu chính, minh họa trong Hình 2.2.

*Hình 2.2: Ba luồng dữ liệu: phát hiện và cảnh báo, xác nhận, heartbeat*

*Nguồn: nhóm thực hiện*

Luồng phát hiện và cảnh báo. Luồng đọc camera giữ ảnh mới nhất. Vòng lặp chính lấy ảnh, kiểm tra ảnh có bị che không, đưa ảnh qua YOLO, rồi ghi kết quả “có người hay không” vào cửa sổ của từng khu cấm. Khi cửa sổ đủ bằng chứng, máy trạng thái xâm nhập mở sự kiện mới. Pi ghi trạng thái ra file trước, sau đó mới gửi bản tin `event` và `state` lên broker. ESP32 nhận `state` và bật đèn đỏ nháy, còi kêu.

Luồng xác nhận. Người trực bấm nút. ESP32 tắt còi ngay tại chỗ, ghi lại các mã sự kiện đang chờ xác nhận và gửi bản tin `ack` mỗi giây. Pi nhận ACK, chuyển sự kiện sang trạng thái đã xác nhận, ghi file, rồi gửi lại `state` có mã vừa xác nhận trong trường `acked`. ESP32 thấy mã của mình trong `acked` thì ngừng gửi lặp.

Luồng heartbeat. Cứ 2 giây vòng lặp chính gửi một bản tin `hb`. ESP32 không nhận được `hb` trong 6 giây (tức 3 nhịp) thì coi như mất tín hiệu từ Pi và tự báo cho người trực. Bản tin `hb` được gửi từ chính vòng lặp xử lý ảnh, không phải từ một luồng riêng. Nhờ vậy, nếu vòng lặp bị treo thì `hb` cũng ngừng, ESP32 biết ngay.

### 2.2.3 Lựa chọn công nghệ

Bảng 2.4 tóm tắt các lựa chọn chính, kèm phương án thay thế mà nhóm đã cân nhắc.

*Bảng 2.4: Lựa chọn công nghệ và phương án thay thế*

| **Thành phần** | **Lựa chọn** | **Phương án thay thế** | **Lý do chọn** |
| --- | --- | --- | --- |
| Thiết bị xử lý | Raspberry Pi 4 | Jetson Nano, máy tính mini | Nhóm có sẵn, cộng đồng lớn, đủ chạy mô hình nhỏ ở vài ảnh/giây; Jetson mạnh hơn nhưng đắt và khó mua |
| Camera | Logitech C270 (USB) | Raspberry Pi Camera Module, camera IP | Có sẵn, cắm USB dùng ngay, dùng chung được trên laptop khi phát triển và thu dữ liệu |
| Mô hình | YOLO11n | YOLOv8n, YOLO26n | Bản nhỏ nhất của YOLO11, cân bằng tốc độ và độ chính xác khi triển khai trên phần cứng có sẵn |
| Định dạng chạy | NCNN | PyTorch, ONNX Runtime, TFLite | NCNN được viết cho CPU ARM của thiết bị di động; Ultralytics xuất trực tiếp được |
| Kích thước ảnh vào | 320 px | 640 px, 416 px | 320 px đủ nhanh để đạt yêu cầu PCN5; ảnh lớn hơn chính xác hơn với người ở xa nhưng chậm hơn nhiều |
| Giao thức | MQTT | HTTP, CoAP, WebSocket | Nhẹ, có QoS, retain, LWT sẵn trong giao thức, có thư viện cho cả Python và ESP32 |
| Broker | Mosquitto trên Pi | Broker công cộng (HiveMQ, EMQX Cloud) | Không cần Internet, không đưa dữ liệu ra ngoài |
| Trạm cảnh báo | ESP32 | Arduino Uno kèm module WiFi | Có WiFi tích hợp, đủ chân cho 3 đèn, còi và 4 nút |

*Nguồn: nhóm thực hiện*

## 2.3 Thu ảnh và phát hiện người trên Raspberry Pi

### 2.3.1 Luồng đọc camera và cấu hình camera

Camera C270 xuất 30 ảnh mỗi giây, trong khi YOLO trên Pi chỉ xử lý được khoảng 7 ảnh mỗi giây. Nếu chương trình đọc camera và chạy YOLO tuần tự trong cùng một vòng lặp, các ảnh chưa đọc sẽ dồn lại trong bộ đệm của camera. Khi đó YOLO luôn xử lý ảnh cũ, và độ trễ tăng dần lên vài giây. Với hệ thống báo động, đây là lỗi nghiêm trọng vì người đã vào khu cấm mà hệ thống vẫn đang xem cảnh của mấy giây trước.

Nhóm giải quyết bằng một luồng riêng chỉ làm việc đọc camera (`camera.py`). Luồng này gọi `grab()` liên tục để lấy ảnh nén ra khỏi bộ đệm, đánh số thứ tự cho mỗi ảnh, nhưng chỉ gọi `retrieve()` để giải nén khi vòng lặp chính đang chờ ảnh. Cách này đỡ tốn CPU cho những ảnh không dùng tới. Hai lệnh `grab()` và `retrieve()` được gọi trong cùng một luồng vì OpenCV không đảm bảo an toàn khi hai luồng cùng dùng một đối tượng camera. Vòng lặp chính gọi `get_latest(last_seq)` để lấy ảnh có số thứ tự lớn hơn ảnh vừa xử lý; nếu sau 2 giây vẫn không có ảnh mới thì hàm trả về rỗng, và vòng lặp coi lượt đó là “không nhìn được”. Nhờ số thứ tự, một ảnh không bao giờ bị xử lý hai lần. Hình 2.3 minh họa cách hai luồng trao đổi ảnh.

*Hình 2.3: Luồng đọc camera và vòng lặp chính trao đổi ảnh qua số thứ tự*

*Nguồn: nhóm thực hiện*

Cấu hình camera được ghi trong `config/camera.yaml` và áp lại mỗi lần mở camera, vì C270 quên cấu hình khi bị rút ra cắm lại:

- Định dạng MJPG, độ phân giải 640×480, 30 ảnh/giây.

- Tần số điện lưới 50 Hz, để giảm hiện tượng sọc nhấp nháy dưới đèn huỳnh quang. OpenCV không đặt được thông số này nên chương trình gọi lệnh `v4l2-ctl` của Linux.

- Phơi sáng để tự động. Đề tài không xét điều kiện thiếu sáng nên nhóm không khóa phơi sáng.

- Mở camera theo đường dẫn cố định `/dev/v4l/by-id/...-video-index0` thay vì `/dev/video0`. Số thứ tự `video0`, `video1` có thể đổi sau mỗi lần cắm lại, còn đường dẫn `by-id` gắn với chính chiếc camera đó.

Khi `grab()` thất bại 30 lần liên tiếp, luồng đọc camera đóng camera và mở lại sau 2 giây; nếu không mở được thì thử lại mỗi 2 giây. Kịch bản K6 ở chương 3 kiểm tra chính cơ chế này.

Cùng một mô-đun camera được dùng cho cả chương trình chính lẫn công cụ thu dữ liệu, nên ảnh dùng để huấn luyện có đúng cấu hình như ảnh lúc chạy thật.

### 2.3.2 Mô-đun phát hiện YOLO11n NCNN 320 px

Mô-đun `detector.py` nạp mô hình YOLO11n đã xuất sang định dạng NCNN bằng thư viện Ultralytics. Mỗi lần gọi, mô-đun đưa ảnh 640×480 vào hàm `predict` với các tham số:

- `imgsz=320`: Ultralytics tự thu ảnh về cạnh 320 điểm ảnh trước khi đưa vào mạng.

- `classes=[0]`: chỉ giữ lớp người (lớp số 0 trong bộ COCO).

- `conf=0.25`: ngưỡng tin cậy, bằng giá trị mặc định của Ultralytics khi dự đoán. Nhóm giữ giá trị này cho mọi thử nghiệm (mục 3.5.1).

Kết quả trả về là danh sách người, mỗi người gồm tọa độ khung `(x1, y1, x2, y2)` trên ảnh gốc và độ tin cậy. Mô-đun tính thêm tâm ngang của khung `cx = (x1 + x2) / 2` để dùng cho việc xác định khu. Lần chạy đầu tiên của mô hình luôn chậm hơn hẳn các lần sau, nên mô-đun chạy thử một lần trên ảnh đen ngay khi nạp, để lần đầu này không rơi vào lúc hệ thống đang canh gác.

### 2.3.3 Vùng quan tâm dạng 4 khu dọc

Cách phổ biến để xét người có ở trong vùng cấm hay không là vẽ một đa giác trên mặt sàn và kiểm tra điểm chân của người (cạnh dưới của khung) có nằm trong đa giác không. Cách này chỉ đúng khi camera nhìn thấy sàn ở chỗ người đứng. Trong bố trí của nhóm, camera đặt nằm ngang ở độ cao khoảng 1,6 m và chưa có giá để nghiêng xuống. Ước tính theo góc nhìn của C270 (khoảng 55° theo đường chéo), camera đặt ngang chỉ thấy sàn từ khoảng 5 m trở ra. Người đứng gần camera bị cắt mất phần chân, cạnh dưới của khung lúc đó chỉ là mép ảnh, nên cách dùng điểm chân đôi khi sẽ cho ra kết quả sai.

Vì vậy nhóm chia khung hình thành 4 dải dọc, đánh số khu 0 đến 3 từ trái sang phải. Ba mốc chia nằm ở hoành độ 160, 320 và 480 điểm ảnh trên ảnh rộng 640. Người thuộc khu nào được xét theo tâm ngang `cx` của khung: tìm vị trí của `cx` giữa các mốc bằng tìm kiếm nhị phân (`bisect_right`). Tâm ngang vẫn đúng khi người bị cắt chân hay bị đồ vật che đi phần dưới, miễn là YOLO còn thấy được người. File `config/zones.yaml` chọn khu nào là khu cấm; cấu hình mặc định là khu 2 và 3 (Hình 2.4).

*Hình 2.4: Khung hình chia 4 khu dọc, khu 2 và 3 là khu cấm*

*Nguồn: nhóm thực hiện*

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
| T (`window_s`) | 2 s | Độ dài cửa sổ |
| K_min (`k_min`) | 5 | Số ảnh thấy người tối thiểu |
| p | 0,5 | Tỷ lệ ảnh thấy người tối thiểu |
| n_min | 8 | Số ảnh tối thiểu để được kết luận |
| conf | 0,25 | Ngưỡng tin cậy của YOLO |

*Nguồn: nhóm thực hiện*

Các giá trị trong Bảng 2.5 được nhóm đặt dựa trên tốc độ đo được của Pi và dùng cho mọi thử nghiệm ở chương 3; lý do giữ nguyên các giá trị này được trình bày ở mục 3.5.1. Để hình dung: với tốc độ khoảng 7,5 ảnh/giây đo được trên Pi, cửa sổ 2 giây chứa khoảng 15 ảnh; K_min = 5 nghĩa là người phải xuất hiện trong ít nhất 5 ảnh, tương đương khoảng 0,7 giây trong cửa sổ. Người chỉ thoáng qua mép khu cấm sẽ ở trạng thái nghi ngờ rồi trở về bình thường mà không gây báo động. Còn n_min = 8 trong cửa sổ 2 giây ứng với tốc độ tối thiểu 4 ảnh/giây, chính là mức yêu cầu ở PCN5.

Mỗi khu cấm có cửa sổ riêng. Nếu dùng chung một cửa sổ cho cả khu 2 và 3, một người đi dọc ranh giới giữa hai khu có thể bị cộng dồn số lần thấy từ cả hai phía. Dù vậy, hệ thống chỉ giữ một sự kiện xâm nhập: khi khu 2 báo động rồi khu 3 cũng báo động, sự kiện đang mở được bổ sung khu 3 vào danh sách khu, không mở sự kiện thứ hai. Cách này giữ máy trạng thái đơn giản, người trực chỉ cần bấm nút một lần.

### 2.3.5 Luồng hình theo dõi trên máy tính

Khi trình diễn và khi lắp đặt, người vận hành cần thấy Raspberry Pi đang nhìn gì: khu cấm nằm ở đâu trên khung hình, YOLO có thấy người hay không, hệ thống đang ở trạng thái nào. Mô-đun `stream.py` phát một luồng hình để xem bằng trình duyệt trên laptop nối cùng mạng WiFi, tại địa chỉ `http://<IP của Pi>:8080`. Trên mỗi ảnh, mô-đun vẽ thêm một lớp đỏ nhạt phủ các khu cấm, vạch ranh giới và số thứ tự khu, khung người kèm độ tin cậy, và một dòng ở đáy ảnh ghi trạng thái xâm nhập, trạng thái quan sát cùng mã sự kiện đang mở. Khi chuyển hệ thống sang phòng khác, nhóm xem luồng hình để đặt lại các mốc chia khu trong `config/zones.yaml`.

Luồng hình dùng định dạng MJPEG: máy chủ gửi liên tiếp các ảnh JPEG trong cùng một phản hồi HTTP (kiểu nội dung `multipart/x-mixed-replace`), trình duyệt nhận được ảnh nào thì hiện ảnh đó. Máy chủ viết bằng mô-đun `http.server` có sẵn trong Python, không phải cài thêm thư viện.

Yêu cầu quan trọng nhất là luồng hình không được làm chậm việc phát hiện. Vì vậy vòng lặp chính chỉ làm một việc: sau khi cập nhật trạng thái, gọi `publish()` để cất ảnh mới nhất cùng danh sách người và dòng trạng thái, rồi báo cho các luồng đang chờ. Việc vẽ và nén JPEG (chất lượng 70) chạy ở luồng riêng của từng trình duyệt đang xem; khi không ai xem thì không có luồng nào vẽ. Ảnh được đưa sang sau khi trạng thái đã cập nhật, nên chữ trên hình khớp với log của chương trình. Khi camera bị che, vòng lặp không chạy YOLO, nên ảnh trên luồng hình không có khung người. Lỗi ở phía luồng hình không làm dừng chương trình chính: cổng 8080 đang bận thì chương trình chạy tiếp mà không có luồng hình, laptop đóng trang thì chỉ lượt xem đó kết thúc. Luồng hình được bật, tắt và chọn cổng trong `config/stream.yaml`. Ảnh hưởng của luồng hình tới tốc độ được đo ở mục 3.2.3.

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

Dữ liệu được chụp bằng camera. Nhóm viết công cụ `capture_frames.py`; công cụ mở camera qua đúng mô-đun `camera.py` của chương trình chính, nên ảnh thu được có cùng định dạng, độ phân giải và tần số điện lưới như lúc chạy thật. Mỗi lần chạy công cụ gọi là một phiên; ảnh của mỗi phiên lưu trong một thư mục riêng, tên ảnh mang tên phiên.

Công cụ hiện hình trực tiếp trên màn hình, người chụp bấm phím để lấy ảnh, tối đa 220 ảnh mỗi phiên. Nhóm chụp từng ảnh thay vì quay video rồi tách ảnh vì hai lý do: không cần thêm bước tách ảnh, và tránh được rất nhiều ảnh gần trùng nhau của video 30 ảnh/giây, giảm công gán nhãn. Người chụp thấy cảnh nên bảo đảm được mỗi phiên có đủ các cảnh khó; quy định là bấm đều tay suốt trình tự, kể cả lúc người đang đi, cúi hoặc bị che, không chỉ lúc người đứng yên. Đổi lại, người chụp có thể vô tình bấm nhiều hơn ở cảnh dễ.

Trình tự đặt ra cho mỗi phiên là: vài giây đầu không có người (làm mẫu nền), sau đó đi lại bình thường giữa khung, đứng ở xa, đi chéo hoặc quay lưng sát mép khung, ngồi hoặc đứng sau đồ vật, cúi hoặc ngồi; các phiên sau có thêm cảnh 2–3 người che nhau. Giữa các phiên, nhóm đổi ánh sáng trong phòng (bật, tắt bớt đèn, mở, đóng rèm, không làm tối hẳn) và đổi trang phục. Không phải phiên nào cũng theo đủ trình tự này; các chỗ lệch có ảnh hưởng tới kết quả được nêu ở mục 3.3.3. Nhóm chụp tổng cộng 16 phiên (s01–s16), phần lớn ở góc cửa sổ là chỗ đặt camera khi chạy thật; danh sách phiên ở Bảng 3.5.

Ngoài ảnh tự chụp, nhóm dùng hai nguồn dữ liệu công khai (Bảng 2.6). Ảnh tự chụp phần lớn có vài người ở trong một căn phòng. Nếu chỉ học dữ liệu này, mô hình dễ quên cách tách từng người trong ảnh nhiều người mà nó đã học từ COCO. Trộn lại một phần ảnh COCO vào tập train (phát lại dữ liệu cũ) giúp mô hình giữ kiến thức đó. Vì COCO là dữ liệu mô hình gốc đã học, COCO chỉ được đưa vào train, không dùng làm val hay test.

*Bảng 2.6: Các nguồn dữ liệu*

| **Nguồn** | **Mô tả** | **Dùng cho** |
| --- | --- | --- |
| Ảnh tự chụp bằng C270 | 16 phiên s01–s16, khoảng 220 ảnh mỗi phiên, chụp tại hiện trường | train, val, test |
| COCO 2017 (đã lọc) | Ảnh cảnh trong nhà có 2–6 người, bỏ ảnh đám đông, chỉ giữ nhãn người | Chỉ train (từ vòng 2) |
| WiseNET | Khung hình từ camera giám sát trong nhà, giấy phép CC0 | Chỉ test, ở vòng 2 |

*Nguồn: nhóm thực hiện*

### 2.4.3 Gán nhãn và chia tập theo phiên

Nhóm gán nhãn trên CVAT với một nhãn duy nhất là person, xuất ra định dạng YOLO 1.1. Mọi người nhìn thấy trong ảnh đều có khung, kể cả người chỉ lộ một phần, và khung ôm phần nhìn thấy. Quy trình gồm hai bước: mô hình YOLO vẽ khung nháp tự động và nạp vào CVAT, sau đó người gán nhãn soát, sửa tay và kiểm tra lại từng ảnh để không có nhãn nào bị gán nhầm. Bước soát tay là bắt buộc vì khung nháp bỏ sót đúng những ca khó mà đề tài cần: người quay lưng, người ở mép khung, ảnh bị nhòe.

Khung nháp do mô hình gốc vẽ có một nhược điểm khi dùng cho tập test: người sửa dễ giữ khung có sẵn và bỏ sót đúng những người mà mô hình gốc cũng bỏ sót, nên nhãn nghiêng về mô hình gốc. Cách khắc phục đúng là gán tay hoàn toàn các phiên test, hoặc vẽ nháp bằng một mô hình khác với các mô hình được so sánh. Nhóm chỉ làm được như vậy với phiên s10 (gán tay hoàn toàn). Các phiên test khác (s05, s07, s08, s15, s16) vẫn được vẽ nháp bằng mô hình YOLO rồi sửa tay từng ảnh, nên nhãn của chúng có thể nghiêng về mô hình gốc. Đây là một giới hạn của phép đánh giá mô hình, được nêu lại ở mục 3.3.3 và 3.6.2.

Điểm quan trọng nhất của bước này là chia tập theo phiên chứ không chia theo từng ảnh. Hai ảnh liên tiếp trong một phiên chụp cách nhau khoảng một giây hoặc ít hơn, gần như giống hệt nhau. Nếu chia ngẫu nhiên từng ảnh, ảnh gần trùng sẽ rơi vào cả tập train lẫn tập test, mô hình gần như “đã thấy đáp án”, và điểm số trên test sẽ cao giả. Mỗi phiên vì vậy chỉ thuộc một tập, với vai trò như Bảng 2.7.

*Bảng 2.7: Vai trò của ba tập dữ liệu*

| **Tập** | **Dùng để** | **Quy tắc** |
| --- | --- | --- |
| train | Huấn luyện | Phiên tự chụp và ảnh COCO |
| val | Chọn cấu hình, chọn seed, xét điều kiện trước khi chạy test | Chỉ phiên tự chụp, cùng camera với lúc chạy thật |
| test | Đánh giá cuối cùng | Chọn và khóa trước khi huấn luyện; chưa mô hình nào chạy trên tập này; chỉ chạy một lần |

*Nguồn: nhóm thực hiện*

Vòng tinh chỉnh đầu tiên chia tám phiên đầu như sau: train gồm s01, s02, s04, s06 (864 ảnh, có 25 ảnh nền); val là s03; test gồm s05, s07, s08. Tập train có cả hai vị trí camera; tập test có một phiên chụp ngày khác (s07) và một phiên ở phòng khác (s08) để kiểm tra mô hình có học thuộc riêng một buổi chụp, một căn phòng hay không. Nhóm kiểm tra thêm bằng mã băm ảnh (dHash) và không thấy ảnh trùng giữa các tập. Tuy vậy, s05 có cùng phông nền với s04 và s06, nên kết quả trên s05 có thể cao hơn thực tế. Ở các vòng sau, một phiên đã dùng làm test chỉ còn được đưa vào train hoặc val, và tập test mới luôn là phiên chụp sau; cách chia của từng vòng ở Bảng 3.6.

Công cụ `tools/build_dataset.py` gộp ảnh gốc và nhãn xuất từ CVAT thành cấu trúc thư mục `images/` và `labels/` theo cách chia của từng vòng, tạo file `data.yaml` và nén thành một file zip để tải lên máy huấn luyện.

### 2.4.4 Cấu hình huấn luyện và phương pháp đánh giá

Nhóm huấn luyện trên máy có GPU, xuất phát từ trọng số `yolo11n.pt` đã học trên COCO (học chuyển giao), với ảnh 320 px và một lớp `person`. Với lượng dữ liệu nhỏ như của nhóm, tinh chỉnh từ mô hình đã học sẵn cho kết quả tốt hơn nhiều so với huấn luyện từ đầu.

Nhóm giữ nguyên các phép tăng cường dữ liệu mặc định của Ultralytics: thay đổi độ sáng, màu, lật ngang, phóng to thu nhỏ, ghép 4 ảnh (mosaic). Các phép này chỉ áp lên ảnh train trong lúc huấn luyện, không sinh thêm file. Phép ghép ảnh và phóng thu tạo ra người nhỏ và người bị cắt mép, hợp với điều kiện người xa và người bị che. Hai phép xoay ảnh (`degrees`) và lật dọc (`flipud`) mặc định đã tắt, phù hợp với camera đặt ngang cố định.

Ngoài trộn COCO, cách thứ hai để mô hình không quên kiến thức đã học là khóa các lớp đầu, tức phần xương sống trích đặc trưng, và chỉ cập nhật các lớp sau. Ultralytics làm việc này bằng tham số `freeze=10`, khóa 10 lớp đầu của YOLO11n. Nhóm thử cả hai cách, không khóa và khóa, rồi chọn trên tập val.

Trước khi huấn luyện, nhóm kiểm tra dữ liệu bằng hàm `check_det_dataset` của Ultralytics và xem ảnh `train_batch0.jpg` để chắc chắn nhãn khớp với người trong ảnh. Các vòng dùng batch 16, tối đa 100 epoch; điều kiện dừng sớm của từng vòng ghi ở mục 3.3.2.

Kết quả huấn luyện có tính ngẫu nhiên, nên mỗi cấu hình được huấn luyện 3 lần với 3 seed khác nhau; báo cáo dùng giá trị trung bình và độ lệch chuẩn. Các chỉ số là precision, recall, mAP50 và mAP50-95, tính bằng hàm `model.val` của Ultralytics trên lớp người, ảnh 320 px. Với hệ thống báo động, recall quan trọng nhất vì bỏ sót người nguy hiểm hơn một lần nhận nhầm, và nhận nhầm thoáng qua còn bị cửa sổ T giây chặn lại (mục 2.3.4).

Để không chọn mô hình theo cảm tính sau khi thấy số, nhóm viết luật chọn trước khi huấn luyện. Mô hình chỉ được chọn trên tập val. Từ vòng 3, trước khi chạy test, mô hình còn phải qua một cổng trên val: recall không thấp hơn mô hình gốc. Tập test chạy đúng một lần cho cả mô hình gốc và mô hình tinh chỉnh. Mô hình tinh chỉnh chỉ thay mô hình gốc trên Pi khi trên tập test recall cao hơn mô hình gốc và mAP50 không thấp hơn mô hình gốc quá 0,01. Mô hình được chọn sau đó xuất sang NCNN và chạy thử trên Pi. Luật cụ thể của từng vòng, và lần luật bị đổi sau khi xem kết quả test, được trình bày ở mục 3.3.2.

## 2.5 Quản lý trạng thái sự kiện

### 2.5.1 Hai trạng thái độc lập: xâm nhập và quan sát camera

Hệ thống phải theo dõi cùng lúc hai câu hỏi khác nhau: “có người trong khu cấm không” và “camera có đang nhìn được không”. Nếu gộp hai câu hỏi vào một máy trạng thái, một sự cố có thể xóa mất sự cố kia. Ví dụ, đang báo động xâm nhập mà camera bị che, một máy trạng thái chung dễ chuyển sang “mất quan sát” và quên mất rằng vẫn còn một cảnh báo xâm nhập chưa xác nhận.

Vì vậy nhóm tách thành hai máy trạng thái độc lập: máy trạng thái xâm nhập (`intrusion.py`) và máy trạng thái quan sát (`observation.py`). Mỗi máy có bộ đếm mã sự kiện riêng: sự kiện xâm nhập mang mã `I1`, `I2`..., sự kiện quan sát mang mã `O1`, `O2`... Chỉ vòng lặp chính `main.py` nhìn thấy cả hai, và nó dùng trạng thái quan sát để quyết định khi nào được tin kết luận “vắng” của các cửa sổ khu.

Raspberry Pi là nơi duy nhất giữ trạng thái. ESP32 không tự suy luận gì về xâm nhập hay quan sát, chỉ làm theo đèn và còi mà Pi yêu cầu. Thiết kế này nhằm tránh việc hai thiết bị giữ hai phiên bản trạng thái khác nhau sau khi mất kết nối.

### 2.5.2 Máy trạng thái xâm nhập

Máy trạng thái xâm nhập có bốn trạng thái, như Hình 2.5 và Bảng 2.8.

*Hình 2.5: Máy trạng thái xâm nhập*

*Nguồn: nhóm thực hiện*

*Bảng 2.8: Chuyển trạng thái xâm nhập*

| **Trạng thái hiện tại** | **Điều kiện** | **Trạng thái mới** |
| --- | --- | --- |
| Không có (`none`) hoặc Nghi ngờ (`suspected`) | Có khu cấm báo ALERT | Cảnh báo (`alarm`), mở sự kiện mới |
| Không có | Có khu SUSPECT, không khu nào ALERT | Nghi ngờ |
| Nghi ngờ | Mọi khu cấm EMPTY | Không có |
| Cảnh báo | Người trực ACK đúng mã sự kiện | Đã xác nhận (`acked`) |
| Đã xác nhận | Mọi khu cấm EMPTY | Không có, đóng sự kiện |

*Nguồn: nhóm thực hiện*

Có hai quy tắc đáng chú ý. Thứ nhất, cảnh báo không tự tắt khi người đã rời đi. Chỉ người trực bấm nút mới đưa sự kiện sang “đã xác nhận”. Một người lẻn vào rồi ra nhanh vẫn để lại cảnh báo cho người trực biết. Thứ hai, sự kiện chỉ kết thúc khi mọi khu cấm có kết luận EMPTY, tức camera nhìn đủ ảnh và không thấy ai. Kết luận UNKNOWN (camera bị che, Pi chạy chậm) giữ nguyên sự kiện. Trong lúc sự kiện còn mở, khu nào báo động thêm thì được bổ sung vào danh sách khu của sự kiện.

Sau khi sự kiện kết thúc, nếu người quay lại khu cấm thì máy trạng thái mở một sự kiện mới với mã mới, còi kêu lại dù trước đó đã bấm nút. Đây là kịch bản K5 ở chương 3.

### 2.5.3 Máy trạng thái quan sát camera

Máy trạng thái quan sát cần trả lời mỗi vòng lặp một câu hỏi đơn giản: lượt này camera có nhìn được không. Lượt được coi là nhìn được (`good`) khi thỏa đồng thời hai điều kiện: có ảnh mới và ảnh không bị che; cửa sổ của mọi khu cấm có đủ ảnh (không UNKNOWN). Điều kiện thứ hai bắt luôn trường hợp Pi xử lý quá chậm: khi đó camera vẫn có hình nhưng hệ thống không đủ ảnh để kết luận, nên cũng là lỗi quan sát.

Để phát hiện camera bị che, nhóm dùng một đại lượng đơn giản gọi là độ chi tiết của ảnh: chuyển ảnh sang ảnh xám, thu nhỏ về 64×48 điểm ảnh, rồi tính độ lệch chuẩn của độ sáng. Ảnh bị lòng bàn tay che gần như một màu nên độ lệch chuẩn nhỏ. Ảnh phòng bình thường có cạnh bàn, cửa sổ, đồ vật nên độ lệch chuẩn lớn. Bước thu nhỏ giúp loại bớt nhiễu hạt khi phòng tối, vốn có thể làm độ lệch chuẩn tăng giả. Nhóm đo độ chi tiết trên laptop bằng công cụ `tools/measure_detail.py` cho bốn cảnh (Bảng 2.9) và chọn ngưỡng 25.

*Bảng 2.9: Độ chi tiết ảnh đo ở các cảnh khác nhau (đo trên laptop)*

| **Cảnh** | **Độ chi tiết** |
| --- | --- |
| Tay che kín camera | 3 – 14 |
| Người đứng sát camera | 19 – 51 |
| Tắt bớt đèn | từ 47 trở lên |
| Phòng bình thường | khoảng 74 |

*Nguồn: nhóm thực hiện*

Ảnh có độ chi tiết dưới ngưỡng không được đưa vào cửa sổ khu, giống hệt trường hợp mất hình. Như vậy cửa sổ của các khu cấm không nhận thêm mẫu “không thấy người” từ những ảnh bị che, và không thể đi tới kết luận “vắng”.

*Hình 2.6: Máy trạng thái quan sát camera*

*Nguồn: nhóm thực hiện*

Máy trạng thái quan sát có bốn trạng thái (Hình 2.6):

- **Tốt (**`ok`**)**: camera nhìn được. Gặp một lượt không nhìn được thì chuyển sang nghi lỗi.

- **Nghi lỗi (**`suspect`**)**: vừa có lỗi, chờ xem có kéo dài không. Nhìn lại được thì về tốt. Lỗi kéo dài liên tục 5 giây (`lost_after_s`) thì chuyển sang mất quan sát.

- **Mất quan sát (**`lost`**)**: mở sự kiện quan sát mới, ESP32 nháy vàng và còi kêu bíp chậm. Trạng thái này không tự tắt khi camera nhìn lại được; người trực phải bấm nút.

- **Mất quan sát, đã xác nhận (**`lost_acked`**)**: đèn vàng sáng, còi lúc này tắt. Khi camera nhìn lại được thì về tốt.

Ngưỡng 5 giây được chọn từ thực tế: mỗi lần mở camera mất khoảng 3,5 giây không có ảnh dùng được. Ngưỡng ngắn hơn sẽ làm hệ thống báo mất quan sát ngay mỗi lần khởi động.

Riêng ngưỡng độ chi tiết chưa đủ để bảo vệ kết luận “vắng”. Trong lúc camera đang bị che dần hoặc vừa được bỏ che, có những ảnh chỉ bị che một nửa: độ chi tiết vẫn trên 25 nên ảnh vẫn vào cửa sổ, trong khi YOLO không thấy người vì người đã bị che khuất. Nếu chỉ dựa vào ngưỡng, cửa sổ có thể kết luận “vắng” và đóng sai một sự kiện đang mở. Vì vậy hệ thống có thêm quy tắc: chỉ tin kết luận “vắng” khi camera đã nhìn tốt liên tục ít nhất T giây. Máy trạng thái quan sát ghi lại thời điểm cuối cùng không nhìn được; nếu chưa qua đủ T giây kể từ thời điểm đó, vòng lặp chính đổi mọi kết luận EMPTY thành UNKNOWN trước khi đưa sang máy trạng thái xâm nhập.

Hai máy trạng thái còn liên hệ với nhau ở một điểm nữa. Khi một sự kiện xâm nhập được mở lúc trạng thái quan sát không phải “tốt”, bản tin `event` mang cờ `after_blind: true`, nghĩa là “xâm nhập sau mất quan sát”. Cờ này cho người trực biết người đó có thể đã vào khu cấm trong lúc camera bị che (kịch bản K2).

Phương pháp độ chi tiết cũng có giới hạn: vật che mỏng hoặc che một phần có thể không bị phát hiện, và người đứng sát camera có thể làm độ chi tiết xuống dưới ngưỡng.

### 2.5.4 Quy tắc xác nhận và bảng ưu tiên đèn, còi

Quy tắc xác nhận gồm ba điểm:

1. Một lần bấm nút xác nhận mọi cảnh báo đang hiển thị trên ESP32 lúc bấm. Pi gửi danh sách mã đang chờ xác nhận trong trường `pending` của bản tin `state`; khi bấm nút, ESP32 chép đúng danh sách đó vào bản tin ACK.

2. Cảnh báo phát sinh sau lúc bấm không có trong danh sách nên vẫn tiếp tục báo. Hai máy trạng thái chỉ chấp nhận ACK khi mã trong ACK trùng mã sự kiện đang mở.

3. Pi ghi mọi mã ESP32 gửi về vào danh sách `acked`, kể cả mã cũ đã xác nhận từ trước. Nếu Pi bỏ qua mã cũ, chẳng hạn sau khi khởi động lại, ESP32 sẽ không bao giờ thấy mã của mình được xác nhận và gửi lặp mãi. Danh sách `acked` giữ tối đa 5 mã gần nhất để bản tin `state` không vượt quá bộ đệm 512 byte của ESP32.

Đèn và còi do Pi tính sẵn theo bảng ưu tiên (Bảng 2.10). Hàm `pick_light_buzzer` trong `outputs.py` xét từ dòng ưu tiên cao xuống thấp, gặp dòng nào khớp thì dừng. Riêng dòng ưu tiên 2 do ESP32 tự xử lý vì khi mất tín hiệu thì Pi không gửi được gì.

*Bảng 2.10: Bảng ưu tiên đèn và còi*

| **Ưu tiên** | **Tình huống** | **Đèn** | **Còi** |
| --- | --- | --- | --- |
| 1 | Đang cảnh báo xâm nhập | Đỏ nháy | Kêu liên tục |
| 2 | ESP32 mất tín hiệu từ Pi | Đỏ và vàng nháy xen kẽ | Bíp ngắn |
| 3 | Cảnh báo quan sát chưa xác nhận | Vàng nháy | Bíp chậm |
| 4 | Xâm nhập đã xác nhận, chờ vắng người | Đỏ sáng | Tắt |
| 5 | Mất quan sát, đã xác nhận | Vàng sáng | Tắt |
| 6 | Bình thường | Xanh lá | Tắt |

*Nguồn: nhóm thực hiện*

Cảnh báo xâm nhập đứng trên cả mất tín hiệu: đang báo động mà mất mạng thì ESP32 vẫn giữ đèn đỏ nháy và còi. Trạng thái nghi ngờ và nghi lỗi không làm đổi đèn, vì đó là trạng thái tạm, thường tự hết sau vài giây.

### 2.5.5 Lưu trạng thái và khôi phục sau khởi động lại

Nếu Pi khởi động lại trong lúc đang có cảnh báo chưa xác nhận, cảnh báo đó không được phép biến mất. Pi lưu trạng thái của cả hai máy vào một file JSON duy nhất `data/state.json`, gồm hai phần `intr` và `obs`. Mỗi phần lưu trạng thái, sự kiện đang mở (mã, thời điểm bắt đầu, danh sách khu) và bộ đếm `next_id`. Giữ `next_id` qua các lần khởi động lại để không bao giờ đặt trùng mã sự kiện.

Ghi file khi đang có thể mất điện cần cẩn thận. Nếu mất điện đúng lúc đang ghi, file có thể chỉ còn một nửa và không đọc được. Hàm `save_state` ghi theo kiểu nguyên tử qua bốn bước:

1. Ghi nội dung ra một file tạm `state.json.tmp`.

2. Gọi `fsync` để ép dữ liệu thật sự xuống thẻ nhớ, không chỉ nằm trong bộ đệm của hệ điều hành.

3. Đổi tên file tạm thành `state.json` bằng `os.replace`. Trên Linux, phép đổi tên này diễn ra trọn vẹn trong một bước: sau đó chỉ có thể là file cũ hoặc file mới, không có trạng thái nửa vời.

4. Gọi `fsync` trên thư mục để ghi luôn việc đổi tên xuống thẻ nhớ.

Khi đọc, nếu file hỏng (không phải JSON hợp lệ), chương trình đổi tên nó thành `state.json.bad` để giữ lại xem sau, rồi bắt đầu với trạng thái mới thay vì dừng lại.

Khi khởi động, Pi khôi phục các trạng thái cần người trực xử lý: xâm nhập ở `alarm` hoặc `acked`, quan sát ở `lost` hoặc `lost_acked`. Các trạng thái tạm (nghi ngờ, nghi lỗi) không được khôi phục; hệ thống xét lại từ đầu. Thời điểm bắt đầu sự kiện được lưu theo đồng hồ hệ thống `time.time()`, không theo `time.monotonic()`, vì đồng hồ monotonic quay về 0 sau mỗi lần khởi động lại.

Hai chi tiết giúp hạn chế ghi thẻ nhớ và giữ đúng thứ tự:

- Trạng thái quan sát chỉ được ghi khi vào hoặc ra khỏi `lost`, `lost_acked`. Chuyển qua lại giữa `ok` và `suspect` có thể xảy ra liên tục, ghi mỗi lần sẽ làm mòn thẻ SD mà không có ích gì vì hai trạng thái này không được khôi phục.

- Pi luôn ghi file trước rồi mới gửi bản tin `event`. Nếu mất điện ở giữa, ESP32 chỉ biết sự kiện trễ vài giây, còn Pi không bao giờ quên sự kiện hay đặt trùng mã.

## 2.6 Thiết kế giao tiếp MQTT

### 2.6.1 Broker Mosquitto cục bộ, tài khoản và ACL

Broker Mosquitto cài trực tiếp trên Raspberry Pi, nghe ở cổng 1883 trên mọi giao diện mạng để ESP32 và laptop kết nối được. Nhóm đặt cấu hình trong file `deploy/mosquitto/safecam.conf` với ba điểm chính: tắt kết nối ẩn danh (`allow_anonymous false`), dùng file mật khẩu tạo bằng `mosquitto_passwd`, và dùng file phân quyền ACL. Chế độ `persistence` đã bật sẵn trong cấu hình mặc định của Mosquitto, giúp broker giữ các bản tin retain qua lần khởi động lại.

Mỗi thiết bị có một tài khoản riêng và chỉ được đọc, ghi các topic của mình (Bảng 2.11). Nhờ vậy ESP32 không thể giả bản tin trạng thái của Pi, và Pi không thể giả ACK của người trực.

*Bảng 2.11: Tài khoản và quyền trên broker*

| **Tài khoản** | **Thiết bị** | **Được ghi** | **Được đọc** |
| --- | --- | --- | --- |
| `safecam_pi` | Raspberry Pi | `safecam/cam01/#` | `safecam/alarm01/#` |
| `safecam_esp32` | ESP32 | `safecam/alarm01/#` | `safecam/cam01/#` |
| `safecam_dev` | Laptop (MQTTX), chỉ dùng khi thử | `safecam/#` | `safecam/#` |

*Nguồn: nhóm thực hiện*

Mật khẩu không nằm trong mã nguồn: trên Pi, mật khẩu đặt trong file `.env` (đọc bằng thư viện `python-dotenv`); trên ESP32, mật khẩu đặt trong file `secrets.h`. Cả hai file đều bị loại khỏi git, kho mã chỉ có file mẫu.

### 2.6.2 Danh sách topic

Tên topic theo dạng `safecam/<thiết bị>/<loại>`: `cam01` là camera và Pi, `alarm01` là trạm cảnh báo. Cách đặt tên này cho phép thêm camera hoặc trạm cảnh báo khác về sau mà không phải đổi các topic cũ. Bảng 2.12 liệt kê các topic của hệ thống.

*Bảng 2.12: Danh sách topic MQTT*

| **Topic** | **Chiều** | **QoS** | **Retain** | **Khi nào gửi** |
| --- | --- | --- | --- | --- |
| `safecam/cam01/state` | Pi → ESP32 | 1 | Có | Mỗi khi trạng thái đổi, sau khi nhận ACK, sau khi kết nối lại |
| `safecam/cam01/event` | Pi → ESP32 | 1 | Không | Khi mở sự kiện mới |
| `safecam/cam01/hb` | Pi → ESP32 | 0 | Không | Mỗi 2 giây |
| `safecam/alarm01/ack` | ESP32 → Pi | 0 | Không | Khi bấm nút, gửi lại mỗi giây tới khi Pi xác nhận |
| `safecam/cam01/status`, `safecam/alarm01/status` | Thiết bị → broker | 1 | Có | `online` khi kết nối; broker tự gửi `offline` khi thiết bị rớt (LWT) |

*Nguồn: nhóm thực hiện*

Bản tin `state` dùng retain để ESP32 vừa kết nối (hoặc kết nối lại sau khi mất mạng) nhận được ngay trạng thái hiện tại mà không phải chờ lần thay đổi tiếp theo. Bản tin `event` không dùng retain vì sự kiện cũ không cần phát lại. Bản tin `hb` dùng QoS 0 vì mất một nhịp không sao, chỉ cần các nhịp sau tới đều.

### 2.6.3 Cấu trúc bản tin

Mọi bản tin dùng định dạng JSON. Bản tin `state` là bản tin quan trọng nhất, các trường của nó được giải thích ở Bảng 2.13:

`{"seq":120,"light":"red_blink","buzzer":"on",`

`"intr":{"st":"alarm","id":"I3","zones":[2,3]},`

`"obs":{"st":"ok","id":null},`

`"pending":["I3"],"acked":["I2"]}`

*Bảng 2.13: Các trường của bản tin state*

| **Trường** | **Ý nghĩa** |
| --- | --- |
| `seq` | Số thứ tự tăng dần của bản tin |
| `light` | Đèn cần bật: `red_blink`, `red`, `yellow_blink`, `yellow`, `green` |
| `buzzer` | Còi: `on` (kêu liên tục), `slow` (bíp chậm), `off` |
| `intr` | Trạng thái xâm nhập (`none`, `suspected`, `alarm`, `acked`), mã sự kiện, danh sách khu |
| `obs` | Trạng thái quan sát (`ok`, `suspect`, `lost`, `lost_acked`) và mã sự kiện |
| `pending` | Các mã sự kiện đang chờ xác nhận |
| `acked` | Vài mã vừa được xác nhận |

*Nguồn: nhóm thực hiện*

ESP32 dùng ba trường `light`, `buzzer` và `pending` để điều khiển đèn, còi và gửi ACK. Các trường intr, obs và seq được hiển thị trên màn hình OLED của trạm (mục 2.7.4) và phục vụ việc theo dõi, ghi log khi thử nghiệm. Pi tính sẵn đèn và còi để ESP32 không phải biết bảng ưu tiên; muốn đổi cách báo thì chỉ sửa một chỗ trên Pi.

Các bản tin còn lại ngắn hơn:

- `event` xâm nhập:  `{"id":"I3","type":"intrusion","zones":[2],"after_blind":false}`

- `event` quan sát: `{"id":"O1","type":"observation","reason":"lost"}`

- `ack`: `{"ids":["I3","O1"]}`

- `hb`: `{"seq":4521}`

Mã sự kiện dùng chữ cái đầu để phân biệt loại (`I` xâm nhập, `O` quan sát) vì hai loại có bộ đếm riêng; nếu chỉ dùng số thì sự kiện xâm nhập số 1 và sự kiện quan sát số 1 sẽ trùng nhau. Phía Pi kiểm tra định dạng của mọi ACK nhận được; ACK sai định dạng bị bỏ qua và ghi log, không làm dừng chương trình.

### 2.6.4 Cơ chế ACK gửi lặp, heartbeat và LWT

Thư viện PubSubClient trên ESP32 chỉ gửi được bản tin QoS 0, tức không có xác nhận từ broker. Một bản tin ACK có thể bị mất trên đường đi mà ESP32 không biết. Nhóm bù lại ở tầng ứng dụng: ESP32 gửi lại ACK mỗi giây, cho tới khi thấy mã của mình xuất hiện trong trường `acked` của bản tin `state` từ Pi. Pi nhận cùng một ACK nhiều lần cũng không sao, vì xác nhận một sự kiện đã xác nhận không làm thay đổi gì. Mỗi lần nhận ACK, Pi luôn gửi lại `state`, kể cả khi trạng thái không đổi, để ESP32 có cơ hội thấy trường `acked`.

Heartbeat được gửi mỗi 2 giây từ vòng lặp chính. ESP32 chỉ dùng `hb` để biết Pi còn sống, không dùng `state`, vì `state` có retain: broker có thể gửi lại bản `state` cũ dù Pi đã dừng từ lâu. ESP32 chưa nhận được nhịp `hb` nào kể từ khi khởi động cũng coi là mất tín hiệu từ Pi.

Cả Pi và ESP32 đều đăng ký “di chúc” (Last Will and Testament, LWT) khi kết nối: nếu thiết bị rớt mạng đột ngột, broker tự gửi `offline` lên topic `status` của thiết bị đó. Thời gian keep-alive đặt là 10 giây, nên broker phát hiện thiết bị mất kết nối sau khoảng 15 giây (1,5 lần keep-alive). Khi Pi dừng chương trình một cách bình thường, broker không gửi di chúc, nên Pi tự gửi `offline` trước khi ngắt kết nối.

### 2.6.5 Xử lý mất kết nối và kết nối lại

Phía Pi dùng thư viện paho-mqtt với chế độ kết nối nền (`connect_async` và `loop_start`). Nếu broker chưa chạy hoặc mạng chưa sẵn sàng, chương trình vẫn chạy bình thường và thư viện tự thử kết nối lại sau 1 đến 10 giây. Mỗi lần kết nối lại, Pi đăng ký lại topic ACK và gửi lại bản `state` cuối cùng, phòng trường hợp broker đã mất bản retain. Bản tin ACK được nhận trên luồng của thư viện paho, nên Pi chỉ đưa ACK vào một hàng đợi (`queue.Queue`); vòng lặp chính lấy ra và xử lý. Như vậy chỉ một luồng được phép thay đổi trạng thái, tránh lỗi tranh chấp dữ liệu giữa hai luồng.

Phía ESP32 bật chế độ tự kết nối lại WiFi và thử kết nối lại broker mỗi 5 giây. Trong lúc mất kết nối, ESP32 giữ nguyên báo động đang có. Người trực vẫn bấm nút được: còi tắt ngay tại chỗ, các mã đang chờ được ghi nhớ, và khi có mạng lại thì ESP32 gửi ACK như bình thường (kịch bản K3). Khi có sự kiện mới chưa được bấm nút, ESP32 bỏ trạng thái tắt còi tại chỗ để còi kêu lại.

Trường `seq` tăng dần theo từng bản tin `state` và bắt đầu lại từ 1 mỗi khi Pi khởi động lại. Trong thiết kế, `seq` dùng để nhận ra bản tin cũ đến trễ, và `seq` nhỏ đi là dấu hiệu Pi vừa chạy lại. Firmware hiện tại chỉ in `seq` ra cổng Serial và màn hình OLED để đối chiếu log, chưa dùng nó để lọc bản tin; với một broker duy nhất và một luồng gửi trên Pi, các bản tin `state` đến ESP32 theo đúng thứ tự gửi.

Thiết kế còn một giới hạn: khi WiFi vẫn còn nhưng Pi tắt hẳn, hàm `mqtt.connect()` của PubSubClient chặn vài giây ở mỗi lần thử (5 giây một lần), làm đèn ngừng nháy trong chốc lát.

## 2.7 Thiết kế trạm cảnh báo ESP32

### 2.7.1 Thiết kế mạch theo khối

Trạm cảnh báo dùng module ESP-32S (chip ESP32-D0WDQ6) hàn trực tiếp lên bo mạch in do nhóm thiết kế. Mạch gồm sáu khối: nguồn, vi điều khiển, đèn trạng thái, điều khiển còi, nút bấm và màn hình.

Khối nguồn (Hình 2.7) nhận 5 V từ adapter qua jack DC. Đường 5 V cấp thẳng cho còi, còn IC ổn áp tuyến tính U2 (vỏ SOT-223) hạ xuống 3,3 V cho module ESP32, các LED, nút bấm và màn hình. Nhóm chọn ổn áp tuyến tính thay vì mạch nguồn xung vì mạch đơn giản, ít linh kiện và không gây nhiễu chuyển mạch. U2 là IC 1117-3.3 (họ AMS1117), dòng ra tối đa 1 A, điện áp rơi tối thiểu tối đa 1,3 V theo datasheet của AMS1117; chênh lệch vào ra 1,7 V nên U2 vẫn ổn áp khi nguồn vào sụt tới khoảng 4,6 V. Dòng tổng đo được của bo là 75 mA khi bình thường và 100 mA khi cảnh báo (mục 3.4); phần tăng thêm chủ yếu là dòng còi lấy trực tiếp từ đường 5 V, nên dòng qua U2 chỉ khoảng 75–80 mA. Lấy cận trên 0,1 A, tổn hao trên U2 khoảng 1,8 × 0,1 ≈ 0,18 W; với nhiệt trở vỏ SOT-223 là 150 °C/W theo datasheet, nhiệt độ mối nối chỉ tăng khoảng 27 °C, xa giới hạn 125 °C. Các đỉnh dòng khoảng 0,5 A khi ESP32 phát WiFi chỉ kéo dài cỡ mili giây nên không làm IC quá nhiệt. Mỗi phía của U2 có tụ 22 µF giữ điện áp ổn định khi dòng của ESP32 tăng đột ngột lúc phát WiFi, và tụ 100 nF lọc nhiễu tần số cao. LED1 nối qua R1 1 kΩ sáng khi có nguồn 3,3 V, giúp kiểm tra nhanh lúc lắp đặt.

*Hình* 2.7: Khối *nguồn* 5 V / 3,3 V

*Nguồn: nhóm thực hiện*

Khối vi điều khiển (Hình 2.8). Chân EN có điện trở kéo lên R2 10 kΩ và tụ C5 1 µF: lúc vừa cấp nguồn, tụ nạp chậm giữ EN ở mức thấp trong thời gian ngắn, nên chip chỉ bắt đầu chạy khi nguồn đã ổn định. Chân GPIO0 được R3 10 kΩ kéo lên để chip chạy chương trình bình thường; hai nút RESET và FLASH kéo EN và GPIO0 xuống GND. Đầu cắm P1 chỉ có TX0, RX0 và GND, không có DTR, RTS, nên khi nạp người dùng giữ FLASH rồi nhấn RESET; đổi lại bo không cần mạch nạp tự động. Các chân điều khiển ngoại vi được chọn tránh các chân nối với bộ nhớ flash (GPIO6 đến GPIO11) và các chân quyết định chế độ khởi động; phân bố chân cụ thể ở Bảng 2.14.

*Hình 2.8: Khối vi điều khiển ESP32*

*Nguồn: nhóm thực hiện*

Khối đèn trạng thái (Hình 2.9, bên trái). Mỗi LED nối theo chuỗi chân GPIO, điện trở 330 Ω, LED, xuống GND, và sáng khi chân ở mức cao. Với điện áp rơi điển hình khoảng 2,0 V của LED 5 mm loại thường, dòng qua mỗi LED là (3,3 − 2,0) / 330 ≈ 4 mA, thấp hơn nhiều so với mức khoảng 20 mA mà một chân GPIO cấp được an toàn nhưng vẫn đủ sáng để nhìn thấy trong phòng.

Khối điều khiển còi (Hình 2.9, bên phải). Còi là loại chủ động 5 V, tự phát tiếng khi được cấp điện, nên firmware chỉ cần bật, tắt chân GPIO23 chứ không phải tạo xung. Còi cần 5 V và dòng lớn hơn khả năng cấp của chân GPIO, nên được nối giữa nguồn 5 V và cực góp của transistor NPN Q1 (S8050); chân GPIO chỉ cấp dòng gốc khoảng (3,3 − 0,7) / 1.000 ≈ 2,6 mA qua R12 1 kΩ. S8050 có hệ số khuếch đại dòng tối thiểu 120 theo datasheet của S8050, nên với dòng còi đo được khoảng 25 mA (mục 3.4), dòng gốc cần để Q1 dẫn chỉ khoảng 0,2 mA; dòng gốc 2,6 mA lớn gấp hơn 10 lần, bảo đảm Q1 dẫn bão hòa và tổn hao trên Q1 chỉ vài mW. Điện trở R11 10 kΩ kéo cực gốc xuống GND để còi không kêu khi ESP32 đang khởi động và chân chưa được cấu hình. Diode D1 (1N4148W, dòng thuận tối đa khoảng 150 mA theo datasheet) mắc ngược song song với còi để dập xung điện áp ngược khi transistor tắt, bảo vệ Q1.

*Hình 2.9: Khối đèn trạng thái và khối điều khiển còi*

*Nguồn: nhóm thực hiện*

Khối nút bấm (Hình 2.10, bên trái). Nút nối giữa chân GPIO và GND, tích cực mức thấp: không nhấn đọc 1, nhấn đọc 0. Điện trở kéo lên 10 kΩ và tụ 100 nF tạo mạch lọc RC có hằng số thời gian 10 kΩ × 100 nF = 1 ms để giảm dội phím. Hai chân GPIO34, GPIO35 chỉ là chân vào và không có điện trở kéo lên bên trong chip, nên hai chân này dùng điện trở kéo lên ngoài R7 (GPIO34) và R8 (GPIO35), và firmware khai báo các chân nút là INPUT chứ không phải INPUT_PULLUP.

Khối màn hình (Hình 2.10, bên phải). Màn hình OLED cắm vào đầu cắm XH 2,54 mm 4 chân có thứ tự GND, 3V3, SCL, SDA, trùng với thứ tự chân của module. SCL và SDA nối với GPIO22 và GPIO21, là hai chân I2C mặc định của ESP32 trong Arduino framework. Bo không đặt điện trở kéo lên cho đường I2C mà dùng điện trở có sẵn trên module OLED.

*Hình 2.10: Mạch nút bấm SW1, SW2 và khối màn hình OLED*

*Nguồn: nhóm thực hiện*

Sơ đồ nguyên lý hoàn chỉnh của bo, ghép từ sáu khối trên, được trình bày ở Hình 2.11.

*Hình 2.11: Sơ đồ nguyên lý bo cảnh báo ESP32*

*Nguồn: nhóm thực hiện*

Sơ đồ nguyên lý và mạch in được vẽ bằng EasyEDA, phần mềm thiết kế mạch của JLCPCB. Nhóm chọn EasyEDA vì thư viện linh kiện liên kết sẵn với kho linh kiện LCSC, phần lớn linh kiện có sẵn ký hiệu, footprint và mô hình 3D, và bản vẽ xuất được ngay file Gerber để đặt gia công. Trước khi đặt mạch, nhóm dùng chế độ xem 3D (Hình 2.12) để kiểm tra cách bố trí: jack nguồn và đầu cắm nạp nằm ở mép trên, ba đèn và bốn nút đặt cạnh nhau ở nửa bên phải bo để người trực dễ quan sát và thao tác.

*Hình 2.12: Mạch in trạm cảnh báo dạng 3D trên EasyEDA*

*Nguồn: nhóm thực hiện*

### 2.7.2 Bảng linh kiện và phân bố chân

Hình 2.13 là sơ đồ chân của module ESP-32S, vẽ lại theo datasheet của hãng Ai-Thinker. Bảng 2.14 ghi các chân của module nối với từng linh kiện trên bo.

*Hình 2.13: Sơ đồ chân module ESP-32S (vẽ lại theo datasheet của Ai-Thinker)*

*Bảng 2.14: Phân bố chân ESP32 trên bo cảnh báo*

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

*Nguồn: nhóm thực hiện*

Theo tên đường mạch trên bo, bốn nút được dự kiến cho bốn việc: xác nhận, tắt còi, chuyển trang màn hình, thử đèn còi. Trong bản hiện tại, firmware dùng hai nút SW1 và SW4 làm nút xác nhận, và việc xác nhận đã bao gồm tắt còi. Hai nút này nằm ở hai đầu hàng nút trên bo (Hình 2.12), nên khi có cảnh báo, người trực bấm bằng tay nào cũng tới, không phải tìm đúng một nút. SW2 và SW3 ở giữa được để dự phòng cho các chức năng tắt còi riêng và chuyển trang màn hình; vì mỗi nút đã có đường mạch riêng, sau này chỉ cần sửa firmware, không phải làm lại mạch.

Bảng 2.15 liệt kê linh kiện trên bo.

*Bảng 2.15: Bảng linh kiện của bo cảnh báo*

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
| SW1–SW4 | Nút nhấn 4 chân | 4 | Xác nhận (SW1, SW4); dự phòng (SW2, SW3) |
| RESET, FLASH | Nút nhấn | 2 | Khởi động lại; vào chế độ nạp |
| P1 | Đầu cắm XH 2,54 mm, 4 chân | 1 | Nạp chương trình |
| OLED | Đầu cắm XH 2,54 mm, 4 chân | 1 | Cắm module màn hình OLED |
| OLED1 | Module OLED SSD1306 0,96 inch, 128×64, I2C | 1 | Hiển thị trạng thái, mã sự kiện |
| JACKDC | Jack nguồn DC | 1 | Cấp nguồn 5 V |

*Nguồn: nhóm thực hiện*

Hình 2.14 là sơ đồ chân của các linh kiện còn lại trên bo, vẽ lại theo datasheet của từng linh kiện (AMS1117, S8050, 1N4148W). Nhóm dùng hình này cùng với sơ đồ nguyên lý (Hình 2.11) để hàn đúng chiều U2, Q1, D1, còi và đầu cắm màn hình.

*Hình 2.14: Sơ đồ chân các linh kiện trên bo cảnh báo (vẽ lại theo datasheet của từng linh kiện)*

### 2.7.3 Lưu đồ firmware

Firmware viết bằng Arduino framework trên PlatformIO, dùng các thư viện PubSubClient (MQTT), ArduinoJson (đọc, ghi JSON), Adafruit SSD1306 và Adafruit GFX (điều khiển màn hình OLED). Nguyên tắc chính là không dùng hàm chờ `delay` trong vòng lặp. Mọi việc định thời (nháy đèn, bíp còi, gửi lặp ACK, chống dội nút) đều so sánh với `millis()`, nên nút bấm luôn được đọc kịp thời và đèn nháy đều. Hình 2.15 là lưu đồ của vòng lặp chính.

*Hình 2.15: Lưu đồ vòng lặp firmware ESP32*

*Nguồn: nhóm thực hiện*

Mỗi vòng `loop()` gọi lần lượt tám hàm:

1. `reportWifi`: in ra cổng Serial mỗi khi WiFi đổi trạng thái, phục vụ ghi log khi thử.

2. `connectMqtt`: nếu có WiFi mà chưa kết nối broker thì thử kết nối, tối đa 5 giây một lần. Khi kết nối được, đăng ký topic `state` (QoS 1) và `hb` (QoS 0), gửi `online` lên topic `status`.

3. `mqtt.loop`: giữ kết nối và nhận bản tin. Bản tin `hb` chỉ cập nhật thời điểm nhận nhịp cuối. Bản tin `state` được đọc để lấy đèn, còi Pi yêu cầu, danh sách `pending`, và bỏ khỏi danh sách gửi lặp các mã đã có trong `acked`.

4. `handleButtons`: đọc hai nút xác nhận SW1, SW4, chống dội 50 ms, chỉ xử lý lúc vừa nhấn xuống. Khi nhấn: tắt còi tại chỗ và chép các mã trong `pending` vào danh sách chờ gửi ACK.

5. `sendAcks`: nếu danh sách chờ gửi không rỗng và đang kết nối thì gửi ACK, lặp lại mỗi giây.

6. `decideOutputs`: chọn đèn, còi thật sự bật. Nếu nghe được Pi (đang kết nối, đã có `hb`, nhịp cuối cách đây dưới 6 giây) thì làm theo Pi. Nếu mất tín hiệu mà Pi đang yêu cầu đỏ nháy thì giữ đỏ nháy và còi; còn lại thì chuyển sang đỏ vàng xen kẽ, bíp ngắn. Nếu người trực đã bấm nút thì còi tắt, đèn giữ nguyên.

7. `updateOutputs`: bật tắt LED và còi theo kiểu đã chọn.

8. `updateDisplay`: vẽ lại màn hình OLED theo kiểu đèn đã chọn ở bước 6, tối đa 2 lần mỗi giây (mục 2.7.4).

Bảng 2.16 tổng hợp các mốc thời gian dùng trong firmware.

*Bảng 2.16: Các mốc thời gian trong firmware*

| **Thông số** | **Giá trị** |
| --- | --- |
| Đèn nháy | Sáng 0,5 s, tắt 0,5 s |
| Còi bíp chậm (cảnh báo quan sát) | Kêu 200 ms mỗi 2 s |
| Còi bíp ngắn (mất tín hiệu Pi) | Kêu 80 ms mỗi 1 s |
| Mất tín hiệu Pi | Không nhận `hb` trong 6 s |
| Gửi lặp ACK | Mỗi 1 s |
| Thử kết nối lại broker | Mỗi 5 s |
| Chống dội nút | 50 ms |
| Vẽ lại màn hình OLED | Tối đa 2 lần mỗi giây (500 ms) |
| Bộ đệm bản tin MQTT | 512 byte |

*Nguồn: nhóm thực hiện*

Bộ đệm bản tin của PubSubClient mặc định chỉ 256 byte. Bản tin `state` dài hơn mức này sẽ bị bỏ mà không báo lỗi, nên firmware tăng bộ đệm lên 512 byte. Đây cũng là lý do Pi giới hạn trường `acked` ở 5 mã.

### 2.7.4 Màn hình hiển thị trạng thái

Đèn và còi cho người trực biết đang có cảnh báo hay không, nhưng không cho biết chi tiết: xâm nhập ở khu nào, mã sự kiện nào, hay vì sao ESP32 mất tín hiệu từ Pi. Trạm cảnh báo dùng một màn hình OLED 0,96 inch, độ phân giải 128×64 điểm ảnh, điều khiển bằng IC SSD1306 qua giao tiếp I2C (SDA chân 21, SCL chân 22, địa chỉ 0x3C) để hiển thị các thông tin này. Màn hình cắm vào đầu cắm 4 chân có sẵn trên bo (Bảng 2.14).

Màn hình chỉ hiển thị, không thay đổi cách hệ thống ra quyết định. Nội dung màn hình được chọn theo đúng kiểu đèn mà hàm `decideOutputs` đã chọn, nên chữ trên màn hình luôn khớp với đèn, kể cả khi ESP32 mất tín hiệu từ Pi và tự chuyển sang đỏ vàng xen kẽ. Thông tin hiển thị lấy từ hai nguồn: các trường `intr`, `obs`, `pending` và `seq` của bản tin `state` (Bảng 2.13), và trạng thái do chính ESP32 theo dõi như kết nối WiFi, kết nối broker, thời điểm nhận nhịp `hb` cuối và số mã đang chờ gửi ACK. Việc đọc thêm các trường này không làm bản tin `state` dài thêm, nên bộ đệm 512 byte vẫn đủ.

Màn hình chia thành ba phần. Dòng trên cùng luôn hiển thị tình trạng kết nối dưới dạng `W:OK M:OK Pi:OK` (WiFi, broker MQTT, tín hiệu từ Pi), giúp người trực phân biệt nhanh lỗi nằm ở mạng hay ở Pi. Phần giữa là tiêu đề chữ cỡ lớn cho biết tình huống; ở ba tình huống cần người trực chú ý, tiêu đề được đảo màu và nhấp nháy cùng nhịp với đèn. Phần dưới gồm tối đa bốn dòng chữ nhỏ ghi chi tiết. Bảng 2.17 liệt kê nội dung theo từng tình huống, xếp theo thứ tự ưu tiên của Bảng 2.10. Hình 2.16 trình bày một số ví dụ tiêu biểu: trạng thái bình thường (AN TOAN), cảnh báo xâm nhập (XAM NHAP) và mất hình (MAT HINH); nội dung của các tình huống còn lại được liệt kê trong Bảng 2.17.

*Hình 2.16: Một số ví dụ hiển thị trên màn hình OLED*

*Nguồn: nhóm thực hiện*

*Bảng 2.17: Nội dung màn hình OLED theo từng tình huống*

| **Ưu tiên** | **Tình huống** | **Tiêu đề** | **Thông tin chi tiết** |
| --- | --- | --- | --- |
| 1 | Đang cảnh báo xâm nhập | XAM NHAP! (nháy, đảo màu) | Mã sự kiện, các khu có người, nhắc bấm nút xác nhận; ghi “đã tắt còi tại chỗ” nếu người trực đã bấm nút khi mất mạng |
| 2 | ESP32 mất tín hiệu từ Pi | MAT TIN HIEU (nháy, đảo màu) | Nguyên nhân (mất WiFi, mất kết nối broker hoặc Pi không gửi hb), thời gian từ nhịp hb cuối, số mã đang chờ gửi ACK |
| 3 | Cảnh báo quan sát chưa xác nhận | MAT HINH (nháy, đảo màu) | Mã sự kiện quan sát, camera bị che hoặc mất ảnh, nhắc bấm nút xác nhận |
| 4 | Xâm nhập đã xác nhận, chờ vắng người | DA XAC NHAN | Mã sự kiện, các khu có người, đang chờ khu cấm vắng |
| 5 | Mất quan sát, đã xác nhận | CAMERA LOI | Mã sự kiện quan sát, đang chờ camera nhìn lại được |
| 6 | Bình thường | AN TOAN | Không có cảnh báo, thời gian từ nhịp hb cuối, số thứ tự seq của bản tin state |

*Nguồn: nhóm thực hiện*

Font chữ mặc định của thư viện Adafruit GFX không có dấu tiếng Việt, nên nội dung trên màn hình được viết không dấu. Để không ảnh hưởng tới việc đọc nút và nháy đèn, màn hình không được vẽ lại ở mỗi vòng `loop()` mà tối đa 2 lần mỗi giây, cũng theo cách so sánh với `millis()`. Mỗi lần vẽ, toàn bộ khung hình 1 KB được gửi qua I2C ở tốc độ 400 kHz, mất khoảng 25 ms.

Khi ESP32 khởi động, màn hình hiển thị dòng “Dang khoi dong...” cho tới khi vòng lặp chính bắt đầu chạy. Nếu không tìm thấy màn hình trên bus I2C, firmware ghi log ra cổng Serial và bỏ qua phần hiển thị; đèn, còi và nút bấm vẫn hoạt động bình thường. Như vậy màn hình là phần bổ sung thông tin, hỏng màn hình không làm mất chức năng cảnh báo.

## 2.8 Kết luận chương 2

Chương 2 đã trình bày thiết kế của hệ thống từ yêu cầu tới từng khối. Raspberry Pi 4 đọc camera bằng một luồng riêng để luôn xử lý ảnh mới nhất, chạy YOLO11n định dạng NCNN ở ảnh 320 px, xác định người theo 4 khu dọc và chỉ báo động khi cửa sổ 2 giây có đủ bằng chứng. Hai máy trạng thái độc lập theo dõi xâm nhập và khả năng quan sát của camera, với nguyên tắc khung hình không nhìn được thì không bao giờ được coi là vắng người. Trạng thái được ghi nguyên tử ra file để khôi phục sau khi khởi động lại. Pi và trạm cảnh báo ESP32 trao đổi qua broker Mosquitto cục bộ có tài khoản và phân quyền; ESP32 chỉ làm theo đèn, còi Pi gửi, tự phát hiện mất tín hiệu qua heartbeat và gửi lặp ACK cho tới khi Pi xác nhận. Song song, nhóm thiết kế quy trình dữ liệu và tinh chỉnh mô hình cho các điều kiện quan sát khó: chụp dữ liệu theo phiên tại hiện trường, chia tập theo phiên, trộn ảnh COCO vào tập train và viết luật chọn mô hình trước khi huấn luyện.

# CHƯƠNG 3: TRIỂN KHAI VÀ ĐÁNH GIÁ HOẠT ĐỘNG HỆ THỐNG

Chương 3 trình bày việc triển khai thiết kế ở chương 2 lên phần cứng thật và các kết quả đo: hiệu năng trên Raspberry Pi, kết quả tinh chỉnh mô hình, độ trễ cảnh báo, báo động giả khi chạy liên tục, các kịch bản sự cố và dịch vụ tự khôi phục. Mỗi kết quả được ghi kèm điều kiện đo và giới hạn.

## 3.1 Mô hình thực nghiệm

### 3.1.1 Bố trí hiện trường

Hệ thống được lắp trong một phòng ở, camera đặt ở góc cửa sổ, nằm ngang, cao khoảng 1,6 m. Khung hình chia 4 khu dọc theo các mốc 160, 320, 480 điểm ảnh; khu 2 và 3 là khu cấm. Trạm cảnh báo ESP32 đặt trên bàn người trực, Raspberry Pi và router WiFi đặt gần camera.

### 3.1.2 Phần cứng và phần mềm

Bảng 3.1 và Bảng 3.2 liệt kê phần cứng và phần mềm dùng trong các thử nghiệm.

*Bảng 3.1: Phần cứng dùng trong thử nghiệm*

| **Thiết bị** | **Thông số** |
| --- | --- |
| Máy tính nhúng | Raspberry Pi 4 Model B, RAM 4 GB, có tản nhiệt và quạt, nguồn 5 V 3 A, thẻ nhớ 32 GB |
| Camera | Logitech C270, USB, MJPG 640×480 30 fps |
| Trạm cảnh báo | Bo mạch tự thiết kế, module ESP-32S, 3 LED, còi, 4 nút |
| Mạng | Router WiFi sẵn có, Pi và ESP32 cùng nối vào mạng WiFi nội bộ |

*Nguồn: nhóm thực hiện*

*Bảng 3.2: Phần mềm và phiên bản*

| **Thành phần** | **Phiên bản** |
| --- | --- |
| Hệ điều hành Pi | Raspberry Pi OS (Debian GNU/Linux 13 “trixie”) |
| Ultralytics | 8.4.194 |
| NCNN | 1.0.20261020 |
| PyTorch (CPU) | 2.15.0 |
| OpenCV | 5.0.0.93 khi đo ở mục 3.2.2; 4.14.0.94 từ mục 3.2.3 trở đi |
| Broker MQTT | Mosquitto 2.0.21 |
| Thư viện MQTT trên Pi | paho-mqtt 2.1.0 |
| Firmware ESP32 | Arduino framework trên PlatformIO, PubSubClient 2.8, ArduinoJson 7 |

*Nguồn: nhóm thực hiện*

## 3.2 Triển khai trên Raspberry Pi và đo hiệu năng

### 3.2.1 Chương trình chính

Chương trình chính (lệnh python -m safecam.main trong thư mục pi/) được cài thành dịch vụ systemd (deploy/safecam.service): Pi cắm điện là chương trình tự chạy, chương trình bị dừng đột ngột hoặc bị treo thì tự chạy lại; cách hoạt động và kết quả thử dịch vụ ở mục 3.5.5. Hình 3.1 là một đoạn log của chương trình chính: chương trình báo sẵn sàng, camera bị che quá 5 giây thì chuyển sang mất quan sát (sự kiện O27), người đi vào khu 2 thì báo động (sự kiện I90), và mỗi sự kiện được xác nhận khi bấm nút.

*Hình 3.1: Log của chương trình chính khi che camera rồi đi vào khu 2 (mô hình v5_seed0)*

*Nguồn: nhóm thực hiện*

### 3.2.2 Hiệu năng YOLO11n trên Raspberry Pi 4

Nhóm đo hiệu năng bằng công cụ `tools/bench_pi.py`, ghi mỗi giây một dòng vào file CSV gồm: số ảnh xử lý được mỗi giây (FPS), thời gian suy luận của mô hình, phần trăm CPU, RAM đang dùng, nhiệt độ CPU, xung nhịp và cờ hạ xung (`vcgencmd get_throttled`).

Phép đo kéo dài khoảng 45 phút (2.522 mẫu), dùng mô hình YOLO11n gốc định dạng NCNN, ảnh 320 px; phòng khoảng 25 °C; Pi có tản nhiệt và quạt, nguồn 5 V 3 A, đang chạy giao diện desktop. Bảng 3.3 tổng hợp kết quả, Hình 3.2 vẽ FPS, nhiệt độ và CPU theo thời gian.

*Bảng 3.3: Hiệu năng YOLO11n NCNN 320 px trên Raspberry Pi 4*

| **Chỉ số** | **Nhỏ nhất** | **Trung bình** | **Lớn nhất** |
| --- | --- | --- | --- |
| FPS | 2,88 (một lần, phút thứ 15) | 7,47 | 7,61 |
| Thời gian suy luận (ms) | 96,3 | 98,5 | 301,7 (cùng lần trên) |
| CPU (%) | 10,0 | 73,6 | 82,2 |
| RAM đang dùng (MB) | 731 | 739 | 771 |
| Nhiệt độ CPU (°C) | 37,0 | 48,7 | 51,1 |
| Xung nhịp CPU (MHz) | 1.800 | 1.800 | 1.800 |

*Nguồn: nhóm thực hiện*

*Hình 3.2: FPS, nhiệt độ và CPU trong 45 phút đo*

*Nguồn: nhóm thực hiện*

Bỏ qua 5 giây đầu, 99% số mẫu có FPS từ 7,38 trở lên và thời gian suy luận không quá 101,6 ms. Chỉ 9 trên 2.522 mẫu có FPS dưới 7; thấp nhất là 2,88 ở phút thứ 15, khi một lần suy luận kéo dài 301,7 ms. Nhóm chưa xác định nguyên nhân của lần chậm này, có thể do một tiến trình khác của hệ điều hành chạy cùng lúc. Một giây chậm như vậy chưa làm cửa sổ 2 giây thiếu ảnh: cửa sổ lúc đó vẫn còn khoảng 10 ảnh, trên mức tối thiểu n_min = 8. Xung nhịp giữ nguyên 1.800 MHz và cờ hạ xung luôn bằng `0x0` trong suốt thời gian đo, tức Pi không bị giảm hiệu năng vì nóng. Tốc độ khoảng 7,5 ảnh/giây cao gần gấp đôi mức tối thiểu 4 ảnh/giây mà tham số cửa sổ đòi hỏi (PCN5).

Phép đo này có hai giới hạn. Thứ nhất, chỉ chạy riêng YOLO, chưa chạy đủ các thành phần (luồng camera, tính độ chi tiết ảnh, MQTT, ghi file). Giới hạn này được bù một phần: mục 3.2.3 đo tốc độ của chương trình chính khi chạy đủ thành phần với OpenCV, và trong 6,4 giờ chạy liên tục (mục 3.5.3) nhiệt độ cao nhất là 48,7 °C, không hạ xung. Các chỉ số CPU, RAM và thời gian suy luận thì chỉ có trong phép đo này. Mô hình tinh chỉnh `v5_seed0` có cùng kiến trúc và chạy nhanh như mô hình gốc (mục 3.3.4).

### 3.2.3 Ảnh hưởng của luồng hình tới tốc độ

Luồng hình (mục 2.3.5) chạy trên cùng Raspberry Pi với YOLO, nên nhóm đo xem nó có làm hệ thống chậm đi không. Nhóm chạy chương trình chính đầy đủ (camera, YOLO, 4 khu, MQTT) với mô hình gốc ba lần, mỗi lần 320 giây: lần A tắt luồng hình, lần B bật luồng hình nhưng không ai xem, lần C bật và có một laptop xem suốt lần đo. Chương trình in FPS mỗi 30 giây; giá trị đầu tiên, lúc đang mở camera, bị bỏ.

*Bảng 3.4: FPS của vòng lặp chính khi bật và tắt luồng hình*

| **Lần** | **Luồng hình** | **Laptop xem** | **FPS trung bình** | **FPS nhỏ nhất** | **Số giá trị** | **Nhiệt độ cuối (°C)** | **Hạ xung** |
| --- | --- | --- | --- | --- | --- | --- | --- |
| A | Tắt | – | 8,29 | 8,27 | 9 | 36,5 | Không |
| B | Bật | Không | 8,28 | 8,24 | 9 | 32,6 | Không |
| C | Bật | Có | 8,23 | 8,17 | 6 | 38,9 | Không |

*Nguồn: nhóm thực hiện*

Bật luồng hình mà không ai xem thì FPS gần như không đổi (8,29 so với 8,28), đúng với thiết kế chỉ vẽ và nén ảnh khi có người xem. Khi có laptop xem, FPS giảm 0,06, khoảng 0,7%; giá trị nhỏ nhất 8,17 vẫn cao gấp đôi mức 4 ảnh/giây mà cửa sổ T giây cần (PCN5). Cả ba lần đều không hạ xung. Như vậy có thể bật luồng hình khi trình diễn mà không ảnh hưởng tới việc phát hiện.

Trong lần C có người đi vào khu 2 và camera bị che hai lần. Lúc camera bị che, chương trình không chạy YOLO nên FPS tăng lên 8,72–10,58; điều này cho thấy YOLO là khâu chậm nhất của vòng lặp. Ba khoảng 30 giây có che camera được loại khỏi Bảng 3.4, nên lần C chỉ còn 6 giá trị. Việc laptop xem suốt lần C do người đo xác nhận, không có bản ghi kết nối trong lúc đo.

FPS trong Bảng 3.4 là số ảnh vòng lặp chính xử lý được mỗi giây khi chạy đủ thành phần với OpenCV 4.14. Đại lượng này khác với số đo của `bench_pi.py` ở mục 3.2.2, và hai phép đo dùng hai phiên bản OpenCV khác nhau, nên không so trực tiếp hai con số. Giới hạn của phép đo: mỗi trường hợp chỉ đo một lần trong khoảng 5 phút, với một laptop xem, và cảnh trong lần C không đứng yên như hai lần còn lại.

## 3.3 Huấn luyện và đánh giá mô hình

Mục này trình bày dữ liệu, năm vòng tinh chỉnh YOLO11n và kết quả so với mô hình gốc (PCN2). Vòng 1 làm theo thiết kế ở mục 2.4; mỗi vòng sau được thêm vào khi vòng trước không vượt được mô hình gốc trên tập test. Mọi chỉ số precision (P), recall (R), mAP50 và mAP50-95 được tính bằng hàm `model.val` của Ultralytics, chỉ lớp người, ảnh 320 px. P và R lấy ở ngưỡng tin cậy cho F1 cao nhất, không phải ngưỡng conf = 0,25 dùng trên Pi. Kết quả của nhiều seed ghi dạng trung bình ± độ lệch chuẩn, độ lệch chuẩn là độ lệch chuẩn mẫu, chia cho số seed trừ 1 (n − 1), cùng cách tính với độ trễ ở mục 3.5.2.

### 3.3.1 Bộ dữ liệu

Nhóm chụp tổng cộng 16 phiên bằng chính camera C270 theo cách ở mục 2.4.2, được 3.500 ảnh dùng được sau khi loại 20 ảnh: ảnh đầu tiên của mỗi phiên s01–s08, chụp lúc camera vừa mở, và 12 ảnh hỏng do camera bị cầm lên xoay hoặc ảnh bị nhòe (Bảng 3.5).

*Bảng 3.5: Các phiên chụp dữ liệu*

| **Phiên** | **Chỗ chụp** | **Số ảnh** | **Gán nhãn** |
| --- | --- | --- | --- |
| s01–s03 | Góc bàn máy tính | 646 | Vẽ nháp gán nhãn tự động, sửa tay |
| s04–s06 | Góc cửa sổ | 656 | Vẽ nháp gán nhãn tự động, sửa tay |
| s07 | Góc cửa sổ | 219 | Vẽ nháp gán nhãn tự động, sửa tay |
| s08 | Phòng khác | 219 | Vẽ nháp gán nhãn tự động, sửa tay |
| s09, s10 | Góc cửa sổ | 440 | s09: vẽ nháp tự động, sửa tay; s10: gán tay hoàn toàn |
| s11–s14 | Góc cửa sổ | 880 | Vẽ nháp gán nhãn tự động, sửa tay |
| s15 | Hành lang khác | 220 | Vẽ nháp gán nhãn tự động, sửa tay |
| s16 | Góc cửa sổ | 220 | Vẽ nháp gán nhãn tự động, sửa tay |

*Nguồn: nhóm thực hiện*

Trừ phiên s10 được gán tay hoàn toàn, các phiên đều được vẽ khung nháp tự động trước, rồi được soát lại và sửa tay từng ảnh sao cho nhãn không bị sai lệch.

Ngoài dữ liệu tự chụp, nhóm dùng hai nguồn công khai. Từ vòng 2, tập train được trộn thêm ảnh COCO 2017: khoảng 800 ảnh ở vòng 2, 3 và khoảng 3.000 ảnh ở vòng 4, 5, chỉ lấy ảnh cảnh trong nhà có 2–6 người, bỏ ảnh đám đông, chỉ giữ nhãn người. COCO là dữ liệu mà mô hình gốc đã học; trộn lại giúp mô hình không quên cách tách từng người khi học dữ liệu mới, nên COCO chỉ vào train, không dùng làm val hay test. Vòng 2 dùng 477 khung hình của bộ dữ liệu WiseNET (giấy phép CC0, camera trong nhà, 1.146 người) làm tập test.

### 3.3.2 Các vòng tinh chỉnh và luật chọn mô hình

Mọi vòng huấn luyện xuất phát từ trọng số `yolo11n.pt`, ảnh 320 px, một lớp `person`, batch 16, tăng cường dữ liệu mặc định, mỗi cấu hình 3 seed. Vòng 1 không khóa lớp nào, tối đa 100 epoch. Vòng 2 so sánh hai cấu hình: không khóa (v2a) và khóa 10 lớp đầu, tức phần xương sống (`freeze=10`, v2b); từ vòng 3 dùng cấu hình khóa và train đủ 100 epoch. Các vòng đều huấn luyện trên máy có GPU. Bảng 3.6 tóm tắt dữ liệu của từng vòng.

*Bảng 3.6: Các vòng tinh chỉnh*

| **Vòng** | **Train** | **Val** | **Test** | **Thay đổi chính** |
| --- | --- | --- | --- | --- |
| 1 | s01, s02, s04, s06 (864 ảnh) | s03 | s05, s07, s08 (657 ảnh, 774 người) | Theo thiết kế ở mục 2.4 |
| 2 | s01, s02, s03, s05, s06 + 800 ảnh COCO | s07, s08 | WiseNET (477 ảnh, 1.146 người) | Trộn tập COCO, thử khóa xương sống |
| 3 | Thêm s07, s08 (tổng 2.322 ảnh) | s09 | s10 (220 ảnh, 518 người) | Chụp thêm hai phiên tại chỗ đặt camera |
| 4 | Thêm s11–s14, COCO tăng lên khoảng 3.000 ảnh | s09, s10 | s15 (220 ảnh, 404 người) | Thêm dữ liệu hiện trường và COCO; chọn theo trung bình 3 seed |
| 5 | Thêm s15 (tổng 5.622 ảnh) | s09, s10 | s16 (220 ảnh, 261 người) | Giữ cấu hình vòng 4 |

*Nguồn: nhóm thực hiện*

Để không chọn mô hình theo cảm tính sau khi thấy số, trước mỗi vòng nhóm viết sẵn luật chọn: mô hình chỉ được chọn trên tập val, còn tập test chỉ chạy một lần ở cuối. Vòng 2 chọn cấu hình có mAP50-95 trung bình trên val cao hơn, chênh ít hơn một độ lệch chuẩn thì chọn theo recall. Từ vòng 3, mô hình phải qua một cổng trước khi chạy test: recall trên val không thấp hơn mô hình gốc (vòng 3), hoặc recall trung bình 3 seed cao hơn mô hình gốc (vòng 4, 5). Mô hình tinh chỉnh chỉ được đưa lên Pi khi trên tập test đạt cả hai điều kiện: (1) recall cao hơn mô hình gốc; (2) mAP50 không thấp hơn mô hình gốc quá 0,01. Ở vòng 4, 5 hai điều kiện này tính trên trung bình 3 seed, và seed đưa lên Pi (seed có mAP50-95 trên val cao nhất) được chốt trước khi chạy test.

Các vòng được chạy sau đều được thiết kế sau khi nhóm đã xem kết quả test của vòng trước và nhận thấy các chỉ số hiện chưa vượt được mô hình gốc ban đầu. Thêm vòng sau khi thấy test thua là một dạng chọn theo tập test: càng thử nhiều vòng, khả năng có một vòng thắng nhờ may mắn càng tăng. Vì vậy chương này báo cáo đủ kết quả của cả năm vòng, kể cả các vòng thua. Bảng 3.7 ghi kết quả trên tập val của từng vòng.

*Bảng 3.7: Kết quả trên tập val*

| **Vòng** | **Tập val** | **Mô hình** | **Recall** | **mAP50-95** |
| --- | --- | --- | --- | --- |
| 1 | s03 | Gốc | 0,980 | 0,831 |
|  |  | Tinh chỉnh (3 seed) | 1,0 | 0,870 ± 0,007 |
| 2 | s07 | Gốc | 0,940 | 0,858 |
|  |  | `v2b_seed0` | 0,936 | 0,829 |
|  | s08 | Gốc | 0,895 | 0,839 |
|  |  | `v2b_seed0` | 0,914 | 0,796 |
| 3 | s09 | Gốc | 0,734 | 0,574 |
|  |  | `v3_seed1` | 0,837 | 0,561 |
|  |  | Trung bình 3 seed | 0,753 ± 0,073 | 0,548 ± 0,014 |
| 4 | s09, s10 | Gốc | 0,756 | 0,606 |
|  |  | Trung bình 3 seed | 0,768 ± 0,017 | 0,633 ± 0,001 |
| 5 | s09, s10 | Gốc | 0,756 | 0,606 |
|  |  | Trung bình 3 seed | 0,785 ± 0,029 | 0,639 ± 0,009 |

*Nguồn: nhóm thực hiện*

Ở vòng 1, val s03 quá dễ: mỗi ảnh một người cao khoảng 85% khung hình, mô hình gốc đã đạt mAP50 0,995, nên val không phân biệt được hai mô hình: mô hình gốc đạt recall 0,980 (số này được đo bổ sung khi hoàn thiện quyển, cùng cách chạy model.val), cả 3 seed tinh chỉnh đạt recall 1,0. Từ vòng 2, val được thay bằng các phiên khó hơn. Ở vòng 2, trên val s07 và s08 gộp, v2a đạt mAP50-95 0,809 ± 0,007, recall 0,910; v2b đạt 0,804 ± 0,010, recall 0,930; chênh 0,005 nhỏ hơn một độ lệch chuẩn nên nhóm chọn v2b theo recall, lấy seed 0. Ở vòng 3, cổng đạt nhờ seed 1 có recall cao bất thường so với hai seed còn lại (0,720 và 0,703). Ở vòng 4, cổng đạt sát: chênh 0,012, nhỏ hơn mức dao động khoảng ±0,02 của tập val. Ở vòng 5, cả 3 seed đều có recall trên val cao hơn mô hình gốc.

Hình 3.3 vẽ quá trình huấn luyện của `v5`, mô hình đã được chạy thử trên Pi, từ file `results.csv` mà Ultralytics ghi sau mỗi epoch. Hàm mất mát trên tập train giảm đều suốt 100 epoch. Trên tập val, hàm mất mát vị trí khung gần như không giảm thêm sau khoảng 30 epoch đầu, còn hàm mất mát phân loại thấp nhất ở epoch 47 (0,696) rồi tăng nhẹ (0,737 ở epoch 100). Các chỉ số trên val cũng cao nhất ở epoch 47 (recall 0,818, mAP50-95 0,648) rồi giảm nhẹ (mAP50-95 0,627 ở epoch 100). Như vậy từ khoảng epoch 50, mô hình bắt đầu học thuộc tập train thay vì học thêm được điều có ích cho tập val. Vì đặt `patience` = 100 nên quá trình huấn luyện vẫn chạy đủ 100 epoch, nhưng Ultralytics giữ lại trọng số của epoch có chỉ số trên val tốt nhất, tức epoch 47; các số của `v5` trong Bảng 3.9 là của trọng số này. Hàm mất mát trên train giảm đột ngột từ epoch 91 vì ở 10 epoch cuối Ultralytics tắt phép ghép 4 ảnh (mosaic) nên ảnh train dễ hơn; hàm mất mát trên val không giảm theo, nên đây không phải là dấu hiệu mô hình tốt lên. Với seed 1 và seed 2, epoch có chỉ số trên val tốt nhất lần lượt là 62 và 34.

*Hình 3.3: Hàm mất mát và chỉ số trên tập val theo epoch khi huấn luyện v5*

*Nguồn: nhóm thực hiện*

### 3.3.3 So sánh mô hình gốc và mô hình tinh chỉnh trên tập test

Bảng 3.8 ghi kết quả trên tập test của cả năm vòng; Bảng 3.9 ghi chi tiết từng seed của vòng 5.

*Bảng 3.8: Kết quả trên tập test qua năm vòng*

| **Vòng** | **Tập test** | **Mô hình** | **P** | **R** | **mAP50** | **mAP50-95** |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | s05, s07, s08 | Gốc | 0,982 | 0,929 | 0,973 | 0,820 |
|  |  | Tinh chỉnh (3 seed) | 0,900 ± 0,031 | 0,838 ± 0,051 | 0,896 ± 0,019 | 0,623 ± 0,011 |
| 2 | WiseNET | Gốc | 0,720 | 0,587 | 0,619 | 0,236 |
|  |  | Vòng 1 (`ft_seed2`) | 0,178 | 0,029 | 0,014 | 0,005 |
|  |  | `v2b_seed0` | 0,757 | 0,514 | 0,573 | 0,205 |
| 3 | s10 | Gốc | 0,850 | 0,780 | 0,845 | 0,632 |
|  |  | `v2b_seed0` | 0,908 | 0,708 | 0,815 | 0,576 |
|  |  | `v3_seed1` | 0,882 | 0,653 | 0,787 | 0,547 |
| 4 | s15 | Gốc | 0,980 | 0,896 | 0,962 | 0,821 |
|  |  | Trung bình 3 seed | 0,968 ± 0,006 | 0,889 ± 0,007 | 0,949 ± 0,011 | 0,770 ± 0,021 |
| 5 | s16 | Gốc | 0,864 | 0,828 | 0,891 | 0,659 |
|  |  | Trung bình 3 seed | 0,796 ± 0,137 | 0,842 ± 0,037 | 0,836 ± 0,124 | 0,505 ± 0,085 |
|  |  | Trung bình seed 0, 1 (tính sau khi xem test, chỉ để tham khảo) | 0,874 ± 0,028 | 0,862 ± 0,017 | 0,907 ± 0,011 | 0,554 ± 0,013 |

*Nguồn: nhóm thực hiện*

*Bảng 3.9: Kết quả vòng 5 theo từng seed*

| **Mô hình** | **Val R** | **Val mAP50-95** | **Test P** | **Test R** | **Test mAP50** | **Test mAP50-95** |
| --- | --- | --- | --- | --- | --- | --- |
| Gốc | 0,756 | 0,606 | 0,864 | 0,828 | 0,891 | 0,659 |
| Seed 0 | 0,818 | 0,648 | 0,894 | 0,874 | 0,915 | 0,544 |
| Seed 1 | 0,764 | 0,639 | 0,854 | 0,850 | 0,899 | 0,563 |
| Seed 2 | 0,772 | 0,631 | 0,639 | 0,801 | 0,693 | 0,408 |

*Nguồn: nhóm thực hiện*

**Vòng 1.** Ở cảnh bình thường, mô hình tinh chỉnh không kém đi (phiên s05: mAP50-95 0,793 so với 0,784), nhưng recall giảm ở hai phiên khó: s07 từ 0,940 xuống 0,779, s08 từ 0,895 xuống 0,776. Khi xem kết quả trên từng ảnh test, mô hình tinh chỉnh gộp nhiều người đứng gần nhau vào một khung, bỏ sót người bị cắt ở mép khung và vẽ khung rộng hơn người. Nguyên nhân hợp lý nhất là tập train gần như mỗi ảnh một người to (839 khung người trên 864 ảnh), nên mô hình học thói quen vẽ một khung to cho cả ảnh.

**Vòng 2.** Trộn COCO sửa được lỗi này: trên WiseNET, mAP50 tăng từ 0,014 của mô hình vòng 1 lên 0,573, nhưng vẫn thấp hơn mô hình gốc (0,619). WiseNET là cảnh khác hẳn dữ liệu tự chụp: camera nhìn từ trên xuống, một nửa số người cao dưới 20% ảnh.

**Vòng 3.** `v3_seed1` thua mô hình gốc cả về recall (0,653 so với 0,780) lẫn mAP50. Chọn seed tốt nhất trên một tập val 220 ảnh đã chọn trúng một seed may mắn: recall của nó giảm từ 0,837 trên val xuống 0,653 trên test. Vì vậy từ vòng 4 nhóm xét trung bình 3 seed.

**Vòng 4.** Recall trung bình 0,889 so với 0,896 của mô hình gốc, chênh nhỏ hơn mức dao động nên coi như ngang nhau; mAP50 thấp hơn gốc 0,013, vượt ngưỡng 0,01, nên không đạt. Phiên s15 lệch luật chụp ở hai điểm, đều bất lợi cho mô hình tinh chỉnh: chụp ở một hành lang khác, và nhãn được vẽ nháp bằng chính mô hình gốc. Kết quả này cho thấy vòng 4 không vượt mô hình gốc trên s15, nhưng không chứng minh được tinh chỉnh kém hơn tại chỗ đặt camera.

**Vòng 5.** Recall tăng (0,842 so với 0,828) nhưng mAP50 thấp hơn mô hình gốc 0,055. Nguyên nhân là seed 2: bình thường trên val nhưng báo nhầm nhiều trên s16 (P 0,639). Theo luật viết trước (trung bình 3 seed), vòng 5 không đạt. Sau khi xem kết quả test, nhóm có thử tính trung bình của seed 0 và 1, bỏ seed 2; theo cách tính này mô hình tinh chỉnh đạt cả hai điều kiện (recall 0,862 so với 0,828, mAP50 0,907 so với 0,891). Tuy nhiên bỏ một seed sau khi xem test chính là việc mà luật trung bình 3 seed được đặt ra để ngăn, nên số của 2 seed chỉ để tham khảo; kết quả chính thức của vòng 5 là không đạt. Kết quả của seed 2 cũng cho thấy việc tinh chỉnh chưa ổn định giữa các seed khi gặp cảnh mới.

Để biết các chênh lệch ở vòng 5 có ý nghĩa hay chỉ do dao động của một tập test 220 ảnh, nhóm ước lượng khoảng tin cậy 95% bằng phương pháp bootstrap theo ảnh: lấy mẫu có hoàn lại 220 ảnh từ s16, lặp 2.000 lần, mỗi lần tính lại recall và mAP50 của mọi mô hình trên cùng bộ ảnh đó, rồi lấy phân vị 2,5% và 97,5% của chênh lệch so với mô hình gốc. Khi chạy lại `model.val` trên laptop để lấy kết quả từng ảnh, các chỉ số lệch tối đa 0,004 so với Bảng 3.9. Với trung bình 3 seed, recall cao hơn mô hình gốc 0,015 (khoảng tin cậy từ −0,031 đến +0,052), còn mAP50 thấp hơn 0,056 (từ −0,089 đến −0,022). Như vậy mức tăng recall không có ý nghĩa thống kê, còn mức giảm mAP50 có ý nghĩa. Riêng `v5_seed0`, recall cao hơn 0,047 (từ +0,002 đến +0,083) và mAP50 cao hơn 0,024 (từ −0,011 đến +0,058); nhưng ở ngưỡng conf = 0,25 dùng trên Pi, recall của `v5_seed0` và mô hình gốc bằng nhau (0,920; chênh lệch từ −0,026 đến +0,026).

Trên toàn tập test, mAP50-95 của mô hình tinh chỉnh thấp hơn mô hình gốc ở cả năm vòng; ở vòng 5, `v5` đạt 0,544 so với 0,659 của mô hình gốc, tức khung vẽ kém khít với người hơn. Một phần chênh lệch có thể do nhãn s15, s16 được vẽ nháp bằng mô hình gốc nên khung nhãn theo kiểu khung của mô hình gốc. Với hệ thống này, khu của người được xét theo tâm ngang của khung (mục 2.3.3), nên khung lệch vài điểm ảnh ít ảnh hưởng tới việc báo động; việc không bỏ sót người (recall) quan trọng hơn.

Để xem kết quả ở đúng ngưỡng chạy trên Pi, nhóm đếm lại trên cả 220 ảnh s16 ở conf = 0,25, coi một phát hiện là đúng khi khớp với một nhãn (IoU ≥ 0,5). Mô hình gốc nhận đúng 243 trong 261 người, sót 18, có 94 khung không khớp nhãn; `v5` nhận đúng 240, sót 21, có 69 khung không khớp. Khung không khớp gồm cả khung trùng và khung lệch so với nhãn, không chỉ khung đặt lên đồ vật. Như vậy ở ngưỡng dùng trên Pi, hai mô hình bỏ sót gần như nhau và `v5` có ít khung thừa hơn; mức tăng recall ở Bảng 3.8, đo ở ngưỡng cho F1 cao nhất, không còn thấy rõ ở ngưỡng 0,25.

### 3.3.4 Chạy thử mô hình tinh chỉnh trên Raspberry Pi

Mô hình `v5` được xuất sang NCNN ngay trên Pi (Ultralytics 8.4.194, NCNN 1.0.20261020), đầu ra chỉ có một lớp người. Đo bằng cùng phần mềm, 50 lần suy luận trên ảnh 640×480, mô hình gốc đạt 10,17 ảnh/giây (91,6 ms mỗi ảnh), `v5` đạt 10,72 ảnh/giây (86,9 ms). Hai mô hình cùng kiến trúc nên nhanh như nhau. Hai số này cao hơn số đo ở mục 3.2.2 vì phần mềm trên Pi đã được cập nhật và cách đo khác, nên không so trực tiếp với Bảng 3.3. Khi chạy trong chương trình chính dưới dạng dịch vụ, tốc độ khoảng 6,8–8,3 ảnh/giây, vẫn trên mức tối thiểu 4 ảnh/giây (PCN5).

Nhóm chạy thử hệ thống với `v5`. Khi khung hình trống và khi người đi lại ở khu 0, 1, hệ thống không báo động, chỉ lên trạng thái nghi ngờ 2–4 giây rồi về bình thường. Người đi vào khu 2 làm hệ thống báo động (sự kiện I81), bấm nút thì xác nhận được. Người ngồi sau đồ vật, cúi người và đứng ở xa trong khu cấm đều được báo động (I82, I83, I84; I85 và I86 là các lần thử lại); ngồi ở khu 0, 1 thì không báo. Hai cảnh báo quan sát trong buổi thử, O24 lúc chương trình khởi động lại khi camera đang mở và O25 khi người đứng sát camera, đều được xác nhận đúng. Tuy chạy được trong hệ thống, v5 không đạt PCN2 theo luật viết trước, và mọi phép đo ở mục 3.5 đều làm với mô hình gốc. Vì vậy nhóm chọn mô hình gốc YOLO11n làm cấu hình chính thức của hệ thống; v5 được trình bày như một kết quả thử nghiệm.

Buổi thử này chỉ cho thấy mô hình tinh chỉnh chạy được trong hệ thống: mỗi bước chỉ thử 1–2 lần, hiện vẫn chưa có số liệu thống kê. Các phép đo ở mục 3.5 (độ trễ, chạy liên tục, kịch bản sự cố) đều làm với mô hình gốc, tức đúng cấu hình chính thức; mô hình tinh chỉnh chưa có số báo động giả mỗi giờ.

## 3.4 Triển khai broker và trạm cảnh báo ESP32

Broker Mosquitto được cài trên Pi bằng gói `mosquitto` của hệ điều hành, chép file cấu hình `deploy/mosquitto/safecam.conf` vào `/etc/mosquitto/conf.d/` và file phân quyền `safecam.acl` vào `/etc/mosquitto/`. Ba tài khoản `safecam_pi`, `safecam_esp32`, `safecam_dev` được tạo bằng `mosquitto_passwd`. Các bước cài đặt chi tiết nằm trong `deploy/README.md`.

Khi thử nghiệm, nhóm theo dõi đồng thời ba nguồn log: log của `main.py` trên Pi, cửa sổ `mosquitto_sub` đăng nhập bằng tài khoản `safecam_dev` để xem mọi bản tin, và cổng Serial của ESP32 trên laptop. Hình 3.4 là các bản tin nhận được trong cùng lần thử với Hình 3.1: mỗi khi trạng thái đổi, Pi gửi `state` mới, kèm `event` khi mở sự kiện; bấm nút thì ESP32 gửi `ack`, và Pi gửi lại `state` có mã vừa xác nhận trong `acked`.

*Hình 3.4: Các bản tin MQTT trong cùng lần thử với Hình 3.1, xem bằng mosquitto_sub với tài khoản safecam_dev*

*Nguồn: nhóm thực hiện*

Hình 3.5 là trạm cảnh báo sau khi hàn linh kiện: module ESP-32S, ba đèn đỏ, vàng, xanh lá, còi, bốn nút bấm, jack nguồn DC, nút RESET, FLASH và đầu cắm nạp chương trình. Trong ảnh, đèn xanh lá đang sáng, tức hệ thống ở trạng thái bình thường.

*Hình 3.5: Trạm cảnh báo ESP32 sau khi hàn linh kiện*

*Nguồn: nhóm thực hiện*

**Đo điện trên trạm cảnh báo.** Nhóm dùng đồng hồ vạn năng đo điện áp tại các điểm chính trên bo ở ba trạng thái: chỉ cấp nguồn cho bo, hệ thống bình thường (đèn xanh) và đang cảnh báo (còi kêu, ESP32 vẫn gửi và nhận bản tin qua WiFi); trạng thái cảnh báo được đo ba lượt. Điện áp vào là 5,21–5,22 V khi bình thường và 5,19 V khi cảnh báo; đường 3,3 V giữ 3,40 V ở cả ba trạng thái, nằm trong dải 3,0–3,6 V của ESP32, và chênh lệch vào ra của U2 khi cảnh báo (1,79 V) vẫn lớn hơn điện áp rơi tối thiểu 1,3 V. Khi còi kêu, điện áp giữa cực góp và cực phát của Q1 chỉ 0,02–0,05 V, xác nhận Q1 dẫn bão hòa; khi còi tắt, điểm này lên khoảng 4,8 V. Điện áp trên R13 khi đèn xanh sáng là 0,88 V, ứng với dòng LED 0,88 / 330 ≈ 2,7 mA. Tại GPIO34 và GPIO35, điện áp là 3,39 V khi không nhấn và 0 V khi nhấn SW1, SW2, xác nhận hai điện trở kéo lên ngoài R7, R8 hoạt động đúng. Dòng tổng của bo, đo bằng đồng hồ vạn năng mắc nối tiếp trên dây 5 V, là 75 mA khi bình thường và 100 mA khi cảnh báo; phần tăng thêm khoảng 25 mA chủ yếu là dòng còi, cùng chênh lệch nhỏ giữa đèn đỏ nháy và đèn xanh tắt. Đồng hồ vạn năng chỉ cho giá trị trung bình, không bắt được các đỉnh dòng ngắn khi ESP32 phát WiFi. Nhiệt độ của U2 chưa được đo.

Thử phân quyền broker. Nhóm kiểm tra phân quyền bằng chính tài khoản cần kiểm. Kết nối không có tài khoản bị broker từ chối. Tài khoản `safecam_esp32` đăng nhập được nhưng không gửi được bản tin lên `safecam/cam01/state`, topic chỉ Pi được ghi: broker trả mã 135 (Not authorized) và bản tin không tới thiết bị nào. Cùng tài khoản đó gửi lên `safecam/alarm01/test`, thuộc nhánh ESP32 được ghi, thì thành công, chứng tỏ bản tin trước bị chặn do phân quyền chứ không do sai mật khẩu. Thử tương tự với tài khoản `safecam_pi`: gửi ACK giả lên `safecam/alarm01/ack` bị chặn (mã 135), gửi lên `safecam/cam01/test` thì thành công.

Nhóm chạy lõi hệ thống đầu cuối trên phần cứng thật với mô hình gốc. Người đi vào khu 2 hoặc 3 làm ESP32 nháy đỏ và còi kêu; bấm nút thì ESP32 gửi ACK một lần, Pi xác nhận, ESP32 ngừng gửi; người rời khu thì đèn về xanh. Nhóm lặp lại chu trình này nhiều lần trước khi thử các kịch bản sự cố. Người chỉ thoáng qua khu cấm thì trạng thái lên nghi ngờ rồi về bình thường, không báo động. Che camera làm ESP32 nháy vàng, bấm nút thì đèn vàng sáng, bỏ che thì về xanh. Dừng `main.py` làm ESP32 chuyển sang đỏ vàng xen kẽ, chạy lại thì về xanh.

Chạy khi không có Internet. Nhóm rút dây WAN của router; router vẫn bật và phát WiFi, nhưng lệnh `ping` từ Pi tới 8.8.8.8 không còn nhận được phản hồi. Người đi vào khu 3 vẫn làm hệ thống báo động: còi kêu, đèn đỏ nháy; bấm nút thì sự kiện được xác nhận, người rời khu thì sự kiện kết thúc. Trạm ESP32 không lần nào báo mất tín hiệu từ Pi. Phép thử dùng mô hình v5, chương trình chạy dưới dạng dịch vụ; kết quả không phụ thuộc mô hình vì phép thử chỉ kiểm tra đường đi của bản tin giữa Pi, broker và ESP32.

## 3.5 Đánh giá hoạt động hệ thống

### 3.5.1 Tham số dùng trong thử nghiệm

Mọi thử nghiệm ở mục 3.5 dùng cùng một bộ tham số ở Bảng 2.5: T = 2 s, K_min = 5, p = 0,5, n_min = 8 và conf = 0,25. Các giá trị này được đặt từ tốc độ đo được trên Pi (mục 2.3.4). Ở tốc độ 7,5–8,3 ảnh/giây (mục 3.2), cửa sổ 2 giây chứa khoảng 15–16 ảnh; K_min = 5 đòi người xuất hiện trong ít nhất khoảng 0,6–0,7 giây; n_min = 8 ứng với mức tối thiểu 4 ảnh/giây; conf = 0,25 là giá trị mặc định của Ultralytics.

Nhóm giữ nguyên bộ tham số này, không chọn lại trên tập val như kế hoạch ban đầu. Lý do là ảnh trong tập val là các ảnh rời, thưa hơn nhiều so với khoảng 8 ảnh/giây mà Pi xử lý. Luật cửa sổ đếm số ảnh trong T giây, nên chuỗi ảnh val chỉ cho vài ảnh trong cửa sổ 2 giây, ít hơn n_min, và không mô phỏng đúng các giá trị n, k mà Pi thấy khi chạy thật. Ngưỡng conf ảnh hưởng trực tiếp tới k, nên cũng được giữ cùng bộ.

Với bộ tham số này, hệ thống chạy liên tục trên 6 giờ không có báo động giả, và ba lần YOLO thấy người trong vài ảnh đều chỉ dừng ở trạng thái nghi ngờ (mục 3.5.3); độ trễ cảnh báo trung bình 1,31 giây, 7/8 lượt dưới 2 giây (mục 3.5.2). Như vậy, tại nơi thử nghiệm, bộ tham số tạm vừa chặn được các lần thấy người thoáng qua, vừa giữ độ trễ quanh mức 1,3 giây. Đây chưa phải bộ tham số tốt nhất, mà là bộ được chọn theo kinh nghiệm: tăng T hoặc p làm giảm báo giả nhưng tăng độ trễ (độ trễ xấp xỉ p × T), và ngược lại.

### 3.5.2 Độ trễ cảnh báo

Phép đo này xác định thời gian từ lúc người bước vào khu cấm tới lúc trạm ESP32 báo động (PCN1). Nó cũng cho biết luật cửa sổ T giây làm hệ thống báo chậm đi bao nhiêu. Luật này chờ đủ bằng chứng rồi mới báo để chống báo giả, nên hệ thống không thể báo ngay khi người vừa bước vào khu. Phép đo này đi cặp với phép chạy liên tục ở mục 3.5.3: chạy liên tục kiểm tra hệ thống không báo nhầm, còn đo độ trễ kiểm tra hệ thống không báo quá chậm.

Cách làm. Nhóm dán một băng dính dọc trên tường, đúng cột x = 320 điểm ảnh, là ranh giới giữa khu 1 và khu 2 (khu cấm). Vị trí băng dính được kiểm tra trên ảnh chụp từ C270. Một điện thoại đặt cố định sát C270, cùng hướng nhìn, quay video thường 30 khung hình/giây; khung hình thấy cả băng dính, đường đi và đèn đỏ của ESP32. Mỗi lượt, một người đứng ở khu 1 rồi đi bình thường sang khu 2. Khi đèn đỏ sáng, người trực bấm nút xác nhận; người thử rời khu, chờ đèn về xanh thêm 5 giây rồi làm lượt sau. Toàn bộ các lượt nằm trong một video liền. Nhóm đọc video từng khung bằng phần mềm Avidemux để lấy hai thời điểm:

- tA: khung đầu tiên mà đường giữa thân người (giữa hai vai) đã qua băng dính. Nhóm lấy giữa thân thay cho tay chân vì Pi xét khu theo tâm ngang của khung người.

- tB: khung đầu tiên đèn đỏ của ESP32 sáng.

Độ trễ của mỗi lượt là tB − tA. Mỗi thời điểm lệch tối đa một khung hình (1/30 giây), nên sai số mỗi lượt khoảng ±0,07 giây, nhỏ so với mức 2 giây của chỉ tiêu. Log có gắn giờ của `main.py` được dùng để kiểm tra mỗi lượt đều có báo động và xác nhận. Phép đo dùng mô hình gốc và các tham số tạm ở Bảng 2.5: conf = 0,25, T = 2 s, K_min = 5, p = 0,5, n_min = 8, khu cấm 2 và 3. Bảng 3.10 ghi số đo của từng lượt, Bảng 3.11 tổng hợp kết quả.

*Bảng 3.10: Độ trễ cảnh báo của 8 lượt đo*

| **Lượt** | **tA (giây)** | **tB (giây)** | **Độ trễ (s)** |
| --- | --- | --- | --- |
| 1 | 15,335 | 16,301 | 0,97 |
| 2 | 29,003 | 30,470 | 1,47 |
| 3 | 41,470 | 42,969 | 1,50 |
| 4 | 52,904 | 53,805 | 0,90 |
| 5 | 66,873 | 67,540 | 0,67 |
| 6 | 81,908 | 84,208 | 2,30 |
| 7 | 93,008 | 94,234 | 1,23 |
| 8 | 108,909 | 110,376 | 1,47 |

*Nguồn: nhóm thực hiện*

*Bảng 3.11: Tổng hợp độ trễ cảnh báo*

| **Chỉ số** | **Giá trị** |
| --- | --- |
| Trung bình ± độ lệch chuẩn (chia n − 1) | 1,31 ± 0,50 s |
| Trung vị | 1,35 s |
| Nhỏ nhất / lớn nhất | 0,67 s / 2,30 s |
| Số lượt dưới 2 s | 7/8 (87,5%) |
| Bỏ sót (đi vào khu mà không báo động) | 0 |

*Nguồn: nhóm thực hiện*

So với ước tính theo từng khâu. Để biết độ trễ nằm chủ yếu ở đâu, nhóm ước tính thời gian của từng khâu trên đường đi từ camera tới ESP32 (Bảng 3.12).

*Bảng 3.12: Ước tính độ trễ theo từng khâu*

| **Khâu** | **Ước tính** | **Cơ sở** |
| --- | --- | --- |
| Camera chụp, nén MJPG, truyền USB, luồng đọc camera | 0,1–0,2 s | Giả định |
| Chờ ảnh đầu tiên có người và YOLO xử lý ảnh đó | 0,13–0,27 s | 7,47 ảnh/giây đo trên Pi (mục 3.2.2) |
| Luật cửa sổ: đủ 50% số ảnh thấy người trong cửa sổ 2 s | khoảng 1,0 s | ≈ p × T; điều kiện K_min = 5 ảnh chỉ cần khoảng 0,67 s nên điều kiện tỷ lệ p quyết định |
| MQTT trong mạng nội bộ, ESP32 nhận bản tin | 0,01–0,05 s |  |
| **Tổng, tới lúc còi kêu** | **1,2–1,5 s** | Còi bật ngay khi ESP32 nhận `state` |
| Đèn đỏ | thêm 0–0,5 s | Đèn nháy theo đồng hồ của ESP32 (sáng 0,5 s, tắt 0,5 s); bản tin tới đúng nửa tắt thì đèn phải chờ |

*Nguồn: nhóm thực hiện*

Độ trễ trung bình đo được 1,31 giây nằm trong khoảng ước tính, nên không khâu nào chậm bất thường. Phần lớn độ trễ đến từ luật cửa sổ: trong cửa sổ 2 giây phải có ít nhất một nửa số ảnh thấy người, tức người phải được thấy liên tục khoảng p × T ≈ 1 giây. Thời gian suy luận của YOLO chỉ khoảng 0,1 giây mỗi ảnh. Vì vậy độ trễ do cấu hình cửa sổ quyết định, không do tốc độ mô hình: giảm T hoặc p thì báo nhanh hơn nhưng dễ báo giả hơn.

Hai lượt lệch xa trung bình:

- **Lượt 6 (2,30 s)**: có thể bản tin tới ESP32 đúng lúc đèn đang ở nửa tắt của nhịp nháy, khi đó còi có thể đã kêu từ khoảng 1,8 giây; hoặc YOLO bỏ sót vài ảnh lúc người đang đi.

- **Lượt 5 (0,67 s)**, nhanh hơn mức khoảng 1 giây của luật cửa sổ: có thể tâm khung người đã sang khu 2 trước khi giữa thân qua băng dính (tay chân vung ra, hoặc người đứng sát vạch), nên cửa sổ đã có sẵn vài ảnh thấy người.

So với chỉ tiêu PCN1. Độ trễ trung bình 1,31 giây và 7/8 lượt dưới 2 giây. Chỉ tiêu PCN1 yêu cầu 95% số lần thử dưới 2 giây. Kết quả hiện tại chưa chứng minh được PCN1: để khẳng định ít nhất 95% số lần dưới 2 giây với độ tin cậy 95%, cần ít nhất 59 lượt liên tiếp đều dưới 2 giây (vì 0,95^59 ≈ 0,05), trong khi phép đo mới có 8 lượt và có một lượt 2,30 giây. Mặt khác, số đo tính tới lúc đèn đỏ sáng là cận trên của độ trễ tới lúc còi kêu, thời điểm mà PCN1 dùng.

Giới hạn của phép đo:

- Chỉ có 8 lượt, vì chỉ 8 lượt có video quay đủ cả hai thời điểm tA và tB. Các lượt đều do một người thực hiện, trong một buổi, một phòng, đi cùng một hướng từ khu 1 sang khu 2.

- Số đo tính tới lúc đèn đỏ sáng chứ chưa tới lúc còi kêu; nhịp nháy của đèn làm số đo dài thêm tới 0,5 giây. Thời điểm còi kêu có thể đọc từ dạng sóng âm thanh của video, nhóm chưa làm bước này.

- tA được chọn bằng mắt theo giữa thân người, có thể lệch với tâm khung người mà YOLO tính.

- Ở môi trường khác (người ở xa hơn, bị che, ánh sáng khác), mô hình bỏ sót nhiều ảnh hơn nên cần thêm thời gian mới đủ 50% số ảnh thấy người, và độ trễ sẽ tăng. Tăng T hoặc p để giảm báo giả cũng làm độ trễ tăng theo (≈ p × T). Khi triển khai ở nơi khác hoặc đổi tham số cửa sổ, cần đo lại tại chỗ.

### 3.5.3 Chạy liên tục và báo động giả

Mục đích của phép thử là đếm số lần báo động giả mỗi giờ khi hệ thống chạy liên tục (PCN3), đồng thời xem chạy lâu có bị treo, mất kết nối, quá nóng hay hạ xung không.

Cách làm. Nhóm chạy main.py với mô hình gốc trong `tmux`, mỗi dòng log được gắn giờ và lưu ra file. Một phiên `tmux` khác ghi nhiệt độ CPU và cờ hạ xung mỗi phút. Phòng bật đèn, sinh hoạt bình thường; người trực ngồi gần ESP32, còi kêu thì xem ai đang ở khu cấm rồi bấm nút. Số sự kiện được đếm bằng bộ đếm `next_id` trong `state.json` lúc bắt đầu và lúc dừng, rồi đối chiếu từng mã với log. Sự kiện có người thật trong khu cấm không tính là báo giả. Giờ trên Pi đã đồng bộ NTP. Kết quả ở Bảng 3.13.

*Bảng 3.13: Kết quả chạy liên tục 6,4 giờ*

| **Mục** | **Kết quả** |
| --- | --- |
| Thời gian chạy | 6 giờ 24 phút, từ buổi tối tới sau nửa đêm |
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

*Nguồn: nhóm thực hiện*

Sự kiện I22 xảy ra 3 giây sau khi chương trình khởi động, vì lúc đó có người đang ở trong khu 3. Sự kiện I23 xảy ra khi một thành viên nhóm đi vào khu 3. Cả hai được người trực xác nhận trong vòng 10 giây. Ba lần nghi ngờ cho thấy cửa sổ 2 giây đã làm đúng việc của nó: có những lần YOLO thấy người trong vài ảnh nhưng không đủ K_min ảnh, nên không gây báo động.

Kết quả 0 báo động giả trong 6,4 giờ không có nghĩa là tỷ lệ báo giả bằng 0. Theo quy tắc “ba chia n” dùng cho trường hợp không quan sát thấy sự kiện nào, với độ tin cậy 95%, tỷ lệ báo giả thật không quá khoảng 3 / 6,4 ≈ 0,47 lần mỗi giờ. Phép thử cũng chỉ được thực hiện trong một phòng, ít người qua lại, và nguyên nhân từng sự kiện dựa vào lời người trực vì hệ thống chưa lưu ảnh bằng chứng.

### 3.5.4 Kịch bản sự cố

Nhóm thử 7 kịch bản sự cố trên phần cứng thật với mô hình gốc. Mỗi kịch bản thử một lần; riêng K4 thử hai lần, lần đầu dừng chương trình bằng Ctrl+C, lần sau khởi động lại cả Pi bằng `sudo reboot`. Nhóm chỉ thử một lần vì các kịch bản như rút điện, khởi động lại lặp nhiều lần có nguy cơ làm hỏng thẻ nhớ của Pi. Bảng kết quả chỉ ghi những lần có log làm bằng chứng, và mã sự kiện ghi trong bảng phải khớp với bộ đếm `next_id` trong `state.json`. Các nhánh phụ không thử được trên phần cứng được kiểm bằng giả lập vòng lặp chính trên laptop hoặc bằng kiểm thử tự động. Bảng 3.14 ghi kết quả từng kịch bản.

*Bảng 3.14: Kết quả thử 7 kịch bản sự cố*

| **Kịch bản** | **Mô tả** | **Kết quả đúng** | **Kết quả thử** | **Số đo** |
| --- | --- | --- | --- | --- |
| K1 | Đang cảnh báo → che camera → ACK → bỏ che | Sự kiện vẫn mở, chỉ kết thúc khi thấy khu cấm vắng đủ T giây | Đạt (I4, O4): rời khu lúc còn che, chờ 10 s sự kiện không bị đóng | – |
| K2 | Che camera, đi vào khu, bỏ che | Cảnh báo ngay, nhãn xâm nhập sau mất quan sát | Đạt (I8, O6): `after_blind: true`, một lần bấm xác nhận cả I8 và O6 | Bỏ che → còi kêu: khoảng 2 s |
| K3 | Đang cảnh báo → tắt router → bấm nút → bật router | Còi tắt tại chỗ, kết nối lại thì ACK được đồng bộ | Đạt (I19): log Pi nhận một ACK I19 | Cắm router → đèn đỏ sáng: 45 s |
| K4 lần 1 | Đang cảnh báo → dừng chương trình (Ctrl+C) → chạy lại | Sự kiện được khôi phục, ESP32 báo tiếp | Đạt: khôi phục `alarm` I12, sự kiện sau là I13; khôi phục `lost` O7, xác nhận được, che lại ra O8 | – |
| K4 lần 2 | Đang cảnh báo → `sudo reboot` → chạy lại | Như trên | Đạt: khôi phục `alarm` I15, sự kiện sau là I16 | Chạy `main.py` → ESP32 nghe được Pi: 3,5 s |
| K5 | Người vẫn trong khu sau khi sự kiện kết thúc | Mở sự kiện mới | Đạt: I9 → kết thúc → I10, còi kêu lại | – |
| K6 | Rút cáp camera rồi cắm lại | Cảnh báo quan sát, camera tự mở lại | Đạt (O2): Pi tự mở lại camera, tần số điện lưới được đặt lại 50 Hz, vào khu sau đó ra I2 | Cắm cáp → quan sát tốt: 9,48 s |
| K7 | Mất điện ngay sau khi trạng thái đổi | File trạng thái không bị hỏng | Đạt: rút điện ngay sau `alarm` I20; `state.json` đọc được, không có file `.bad`, khôi phục `alarm` I20, `next_id` = 21 | – |

*Nguồn: nhóm thực hiện*

Kết quả: cả 8 lần thử trên 7 kịch bản đều đạt. Một số quan sát rút ra từ các lần thử:

- K1 xác nhận quy tắc chỉ tin kết luận là vắng khi camera nhìn tốt liên tục T giây: trong suốt thời gian camera bị che, kể cả khi người đã rời khu, sự kiện không bị đóng.

- K3 có thời gian khôi phục 45 giây, tính từ lúc cắm điện router, gồm cả thời gian router khởi động và ESP32 kết nối lại WiFi, broker. Trong lúc đó ESP32 vẫn giữ đèn đỏ nháy, và nút bấm vẫn tắt được còi tại chỗ.

- K4 khôi phục đúng đồng thời cả trạng thái xâm nhập và trạng thái quan sát, và mã sự kiện tiếp theo không bị trùng.

- K6: camera tự mở lại sau 9,48 giây kể từ lúc cắm cáp, và tần số điện lưới được đặt lại 50 Hz, đúng như thiết kế ở mục 2.3.1.

Các nhánh phụ đã kiểm bằng giả lập hoặc kiểm thử tự động: K1 khi bỏ che lúc người vẫn còn trong khu (sự kiện phải giữ ở trạng thái đã xác nhận cho tới khi người rời khu); K6 khi cắm lại cáp trước lúc bấm nút; K7 ở các thời điểm đổi trạng thái khác, qua các ca kiểm thử trong `pi/tests/test_persistence.py` như ghi bị ngắt giữa chừng thì file cũ còn nguyên, file hỏng không làm dừng chương trình, khôi phục đúng từng trạng thái.

Giới hạn của phép thử: mỗi kịch bản chỉ thử một lần nên chưa có số liệu thống kê; số đo thời gian ở K2 được ước lượng bằng đồng hồ, độ trễ chính thức đo riêng ở mục 3.5.2.

### 3.5.5 Dịch vụ tự chạy và tự khôi phục

Các kịch bản ở mục trước cho thấy trạng thái được khôi phục đúng sau khi chương trình chạy lại, nhưng lúc đó người thử phải tự chạy lại chương trình. Để hệ thống tự vận hành, nhóm cài chương trình thành dịch vụ systemd, trình quản lý dịch vụ mặc định của Raspberry Pi OS. Dịch vụ dùng các thiết lập sau:

- Tự chạy khi khởi động. Dịch vụ được bật để chạy mỗi lần Pi khởi động, sau khi mạng và broker Mosquitto đã chạy.

- Báo sẵn sàng. Dịch vụ có kiểu `Type=notify`: chương trình gửi tín hiệu `READY=1` cho systemd ngay sau khi in dòng `Sẵn sàng`, tức sau khi đã mở camera, nạp mô hình và khôi phục trạng thái. Lần khởi động ngay sau khi bật Pi đo được tới 89,7 giây, sát mức chờ mặc định 90 giây của systemd, nên thời gian chờ khởi động được đặt 180 giây.

- Tự chạy lại khi bị dừng. Với `Restart=always`, chương trình dừng vì bất kỳ lý do gì cũng được chạy lại sau 5 giây.

- Watchdog. Vòng lặp chính gửi tín hiệu `WATCHDOG=1` ở cùng chỗ gửi heartbeat `hb`, tức mỗi 2 giây. Nếu 15 giây không nhận được tín hiệu này, systemd coi chương trình bị treo, dừng hẳn tiến trình rồi chạy lại. Heartbeat để ESP32 báo cho người trực biết Pi không còn theo dõi, còn watchdog để Pi tự sửa lỗi treo.

- Tắt gọn. Lệnh `systemctl stop` gửi tín hiệu SIGTERM; chương trình đổi tín hiệu này thành ngắt như khi bấm Ctrl+C, nên đóng camera và ngắt MQTT đúng cách trước khi thoát.

Nhóm thử dịch vụ trên Pi với mô hình gốc. Thời điểm thao tác được in ngay trên dòng lệnh, thời điểm khôi phục lấy từ log của systemd (`journalctl`, giờ có mili giây) ở dòng `Sẵn sàng`. Kết quả ở Bảng 3.15.

*Bảng 3.15: Kết quả thử dịch vụ systemd*

| **Phép thử** | **Cách làm** | **Kết quả** | **Thời gian khôi phục** |
| --- | --- | --- | --- |
| Chương trình bị dừng đột ngột | `kill -9` tiến trình | systemd phát hiện sau 0,14 s, chạy lại chương trình | 14,2 s |
| Chương trình bị treo | `kill -STOP` tiến trình | Sau 14,7 s watchdog hết hạn, systemd dừng tiến trình và chạy lại | 28,9 s |
| Dừng đột ngột khi đang báo động | `kill -9` khi sự kiện I69 chưa xác nhận | Khôi phục `alarm` I69, ESP32 vẫn đỏ nháy; bấm nút xác nhận đúng I69; `next_id` = 70 | 14,2 s |
| Dừng dịch vụ | `systemctl stop` | Chương trình tắt gọn, mã thoát 0, không tự chạy lại | Tắt xong sau 2,6 s |
| Khởi động lại Pi | Khởi động lại, không thao tác gì thêm | Dịch vụ tự chạy; ESP32 về xanh khoảng 2 phút sau khi bấm khởi động lại | `Sẵn sàng` sau 64,6 s kể từ lúc dịch vụ bắt đầu |

*Nguồn: nhóm thực hiện*

Khi Pi đang chạy, thời gian từ lúc dịch vụ bắt đầu tới `Sẵn sàng` khoảng 9 giây (ba lần đo 8,9; 9,0 và 8,9 giây); phần còn lại của 14,2 giây là 5 giây chờ trước khi chạy lại. Ngay sau khi bật Pi, thời gian này tăng lên 64,6 và 89,7 giây, phần lớn là để nạp các thư viện Python từ thẻ nhớ. Trong thời gian khởi động, hệ thống chưa canh gác. Trong buổi thử, watchdog còn tự phát hiện một lần vòng lặp chính bị treo thật, ngay sau một cảnh báo quan sát, và chương trình được chạy lại sau 21 giây.

Khi thử, nhóm phát hiện có lần Pi không tự vào WiFi sau khi khởi động lại: trình quản lý mạng thử kết nối vài lần không được rồi bỏ cuộc, và ESP32 báo mất tín hiệu từ Pi. Nhóm đặt cho Pi thử kết nối lại không giới hạn và tắt chế độ tiết kiệm điện của WiFi; lần khởi động lại sau đó Pi tự vào WiFi. Thiết lập này nằm trong cấu hình mạng của Pi, không nằm trong mã nguồn.

Giới hạn của phép thử: mỗi phép thử làm một lần; khởi động lại sau khi sửa cấu hình WiFi mới thử một lần; chưa thử rút điện rồi cắm lại; thời điểm ESP32 về xanh ước lượng bằng mắt. Dịch vụ được cài sau các phép đo ở mục 3.5.2 đến 3.5.4, nên độ trễ, chạy liên tục và kịch bản sự cố chưa được đo lại khi chương trình chạy dưới dạng dịch vụ.

## 3.6 Đánh giá chung

Mục này đối chiếu kết quả đo ở các mục 3.2 đến 3.5 với các yêu cầu phi chức năng đặt ra ở Bảng 2.2, sau đó nêu các hạn chế của hệ thống và hướng phát triển.

### 3.6.1 Đối chiếu với các yêu cầu

Bảng 3.16 tóm tắt kết quả của từng yêu cầu phi chức năng.

*Bảng 3.16: Đối chiếu yêu cầu và kết quả*

| **Mã** | **Chỉ tiêu** | **Kết quả** | **Đạt** |
| --- | --- | --- | --- |
| PCN1 | Độ trễ, 95% số lần dưới 2 s | Trung bình 1,31 s, 7/8 lượt dưới 2 s | Chưa kết luận (số lần thử là 8 chưa đủ nhiều để kết luận) |
| PCN2 | Recall tăng trên điều kiện khó | Vòng 1–4 không vượt mô hình gốc. Vòng 5, trung bình 3 seed: recall 0,842 so với 0,828 (chênh lệch không có ý nghĩa thống kê), mAP50 0,836 so với 0,891 | Chưa đạt |
| PCN3 | Đo báo động giả mỗi giờ | 0 lần trong 6,4 giờ (≤ khoảng 0,47 lần/giờ, độ tin cậy 95%) | Đã đo |
| PCN4 | 7 kịch bản sự cố | 8 lần thử trên 7 kịch bản, đều đạt | Đạt |
| PCN5 | ≥ 4 ảnh/giây, không hạ xung | 7,47 ảnh/giây khi chỉ chạy YOLO; thấp nhất 8,17 ảnh/giây khi chạy đủ chương trình với mô hình gốc; không hạ xung trong 45 phút đo và 6,4 giờ chạy | Đạt |
| PCN6 | Hoạt động khi không có Internet | Rút dây WAN: vẫn báo động, còi kêu, xác nhận được; ESP32 không mất tín hiệu từ Pi | Đạt |
| PCN7 | Tài khoản và phân quyền broker | Không tài khoản: bị từ chối; ESP32 ghi lên topic trạng thái của Pi và Pi ghi lên topic ACK của ESP32: đều bị chặn | Đạt |
| PCN8 | Mất điện không hỏng file trạng thái | K7 đạt, kiểm thử tự động đạt | Đạt |

*Nguồn: nhóm thực hiện*

Các yêu cầu về độ tin cậy khi có sự cố (PCN4, PCN8) và về tài nguyên của Raspberry Pi (PCN5) đã đạt. Với PCN5, tốc độ 7,47 ảnh/giây gần gấp đôi mức tối thiểu 4 ảnh/giây; chương trình chính chạy đủ thành phần đạt 8,2–8,3 ảnh/giây với mô hình gốc, kể cả khi bật luồng hình, và khoảng 6,8–8,3 ảnh/giây với `v5` khi chạy dịch vụ; nhiệt độ không vượt 51,1 °C khi có tản nhiệt và quạt. Yêu cầu PCN3 chỉ đòi hỏi đo được số báo động giả mỗi giờ; phép đo cho kết quả 0 lần trong 6,4 giờ, nhưng chỉ đủ kết luận tỷ lệ không quá khoảng 0,47 lần/giờ. Với PCN1, độ trễ trung bình 1,31 giây thấp hơn mức 2 giây, nhưng 8 lượt đo chưa đủ để khẳng định 95% số lần dưới 2 giây, và có một lượt 2,30 giây. Độ trễ này chủ yếu do luật cửa sổ T giây quyết định, nên có thể điều chỉnh qua T và p, đổi lại hệ thống dễ báo giả hơn.

Với PCN2, năm vòng tinh chỉnh cho thấy vượt được mô hình gốc bằng một bộ dữ liệu nhỏ tự thu là không dễ. Theo luật viết trước, cả năm vòng đều không đạt: ở vòng 5, trung bình 3 seed có recall 0,842 so với 0,828 của mô hình gốc nhưng mAP50 thấp hơn 0,055. Bootstrap theo ảnh cho thấy mức tăng recall này không có ý nghĩa thống kê, còn mức giảm mAP50 có ý nghĩa (mục 3.3.3). Cách tính trên 2 seed cho kết quả đạt nhưng được đổi sau khi xem test nên chỉ để tham khảo. Ở ngưỡng conf = 0,25 dùng trên Pi, mô hình gốc và `v5_seed0` bỏ sót gần như nhau; vế cảnh bình thường không giảm chưa được đo riêng. Vì vậy PCN2 được đánh giá là chưa đạt, và hệ thống dùng mô hình gốc làm cấu hình chính thức (mục 3.3.4).

Hai yêu cầu PCN6 và PCN7 cũng đạt (mục 3.4). Hệ thống vẫn báo động và nhận xác nhận khi router mất Internet, vì broker chạy ngay trên Pi và bản tin chỉ đi qua router. Broker chỉ nhận thiết bị có tài khoản; ESP32 không giả được trạng thái do Pi gửi, và Pi cũng không giả được ACK của ESP32. Mỗi phép thử chỉ làm một lần.

### 3.6.2 Hạn chế

Các hạn chế của hệ thống:

- Khu cấm theo hướng nhìn. Mỗi khu là một dải dọc của khung hình, ứng với một hướng nhìn từ camera chứ không phải một vùng trên sàn. Hệ thống chỉ phù hợp khi khu cấm nằm về một phía của căn phòng theo hướng nhìn của camera. Người đứng sát ranh giới hai khu có thể bị xếp sang khu bên cạnh, vì tay chân vung ra làm lệch tâm khung người.

- Mô hình và dữ liệu. Dữ liệu tinh chỉnh gồm 16 phiên, chụp trong hai phòng và một hành lang; mỗi vòng chỉ có một phiên test khoảng 220 ảnh. Mô hình tinh chỉnh chưa vượt mô hình gốc theo luật viết trước và chưa ổn định giữa các seed, nên hệ thống dùng mô hình gốc YOLO11n; khả năng nhận người ở xa, bị che hay ngồi sau đồ vật vì vậy chỉ ở mức của mô hình gốc. Hệ thống không được thiết kế cho điều kiện thiếu sáng.

- Tham số cửa sổ. Các thử nghiệm dùng tham số tạm T = 2 s, K_min = 5, p = 0,5, n_min = 8, conf = 0,25, chọn theo kinh nghiệm và chưa được tối ưu (mục 3.5.1). Bộ tham số này quyết định cả số báo động giả lẫn độ trễ cảnh báo, nên cần chọn lại theo từng nơi lắp đặt.

- Giám sát camera. Phương pháp dựa trên độ chi tiết ảnh không phát hiện được vật che mỏng hoặc che một phần, và có thể coi người đứng sát camera là camera bị che. Hệ thống chưa phát hiện được camera bị che ngắn nhưng lặp lại nhiều lần, camera bị mờ hay bị xoay hướng. Người đã ở trong khu cấm từ lúc chương trình khởi động được báo kèm nhãn “xâm nhập sau mất quan sát”.

- Vận hành. Chương trình đã chạy dưới dạng dịch vụ systemd có watchdog, nhưng mỗi phép thử dịch vụ chỉ làm một lần và chưa thử rút điện. Sau khi bật Pi, chương trình cần 65–90 giây mới sẵn sàng, trong thời gian đó hệ thống chưa canh gác. Một lần vòng lặp chính bị treo đã được watchdog chạy lại nhưng chưa rõ nguyên nhân, và Pi chưa lưu log qua các lần khởi động nên khó tìm lại lỗi cũ. Raspberry Pi 4 không có đồng hồ thời gian thực, nên nếu khởi động lúc router không có Internet thì giờ trong log và bản tin có thể sai cho tới khi đồng bộ được. Hệ thống chưa lưu ảnh bằng chứng khi có cảnh báo, và log của chương trình mới chỉ in ra màn hình, chưa được ghi ra file theo kiểu ghi vòng để giới hạn dung lượng trên thẻ nhớ. Khi Pi tắt hẳn mà WiFi vẫn còn, đèn của trạm ESP32 ngừng nháy vài giây mỗi lần thử kết nối lại broker.

- Bảo mật. Broker yêu cầu tài khoản và phân quyền theo topic, nhưng kết nối MQTT chưa mã hóa bằng TLS, nên mật khẩu và bản tin đi dưới dạng rõ trong mạng nội bộ. Luồng hình xem trên laptop cũng không yêu cầu mật khẩu. Hệ thống dựa vào việc mạng WiFi nội bộ được bảo vệ bằng mật khẩu riêng.

Các hạn chế của phép đánh giá:

- Mỗi kịch bản sự cố chỉ thử một lần, chưa có số liệu thống kê.

- Chạy liên tục 6,4 giờ trong một căn phòng, ít người qua lại.

- Độ trễ đo 8 lượt, một người, một hướng đi, đo tới lúc đèn sáng thay cho lúc còi kêu.

- Các chỉ số CPU, RAM và thời gian suy luận chỉ đo khi chạy riêng YOLO, với OpenCV 5.0; khi chạy đủ thành phần mới đo FPS của vòng lặp chính, mỗi trường hợp một lần trong khoảng 5 phút.

- Đánh giá mô hình: vòng 3, 4, 5 được thiết kế sau khi đã xem kết quả test của vòng trước; tập test vòng 1 (s07, s08) được dùng lại làm val ở vòng 2, tập val s09, s10 được dùng qua ba vòng; trừ s10, nhãn các phiên test được vẽ nháp bằng mô hình YOLO rồi sửa tay nên có thể nghiêng về mô hình gốc; độ lệch chuẩn tính từ 3 seed chỉ là ước lượng thô.

- Độ trễ, chạy liên tục và kịch bản sự cố đều đo với mô hình gốc, đúng cấu hình chính thức, nhưng khi chương trình còn chạy tay, trước khi cài dịch vụ systemd; chưa đo lại khi chạy dưới dạng dịch vụ.

### 3.6.3 Hướng phát triển

- Hoàn thiện đánh giá. Thử thêm các kịch bản sự cố: đã xác nhận, người còn trong khu thì che camera vài phút rồi bỏ che; che camera ngắn lặp lại trong lúc người đi vào; mất kết nối, bấm nút, trong lúc đó có sự kiện mới; khởi động lại Pi rồi che camera ngay; khởi động lại khi không có Internet; vòng lặp YOLO treo trong khi MQTT vẫn chạy. Chạy liên tục 24 giờ ở nhiều thời điểm trong ngày; đo độ trễ nhiều lượt hơn, nhiều hướng đi, đo tới lúc còi kêu. Ghi chuỗi ảnh hoặc kết quả YOLO của từng ảnh ở đúng tốc độ của Pi tại nơi lắp đặt, rồi chọn T, K_min, p và conf trên dữ liệu đó làm tập val, không chọn trên tập test.

- Mô hình. Chạy liên tục nhiều giờ, đo lại độ trễ và các kịch bản sự cố với mô hình tinh chỉnh. Đánh giá trên nhiều phiên test hơn, nhiều ngày, nhiều người lạ, với nhãn gán tay hoàn toàn và luật chọn giữ cố định từ đầu. Tìm nguyên nhân kết quả dao động giữa các seed (train nhiều seed hơn, giữ nguyên đầu phân loại 80 lớp thay vì đổi sang 1 lớp, không khóa xương sống) và cải thiện độ khít của khung. Thử ảnh đầu vào 416 điểm ảnh cho người ở xa và các thế hệ YOLO mới hơn như YOLO26n.

- Chức năng. Chế độ bật, tắt canh gác theo lịch, phát hiện camera bị mờ hoặc bị xoay hướng; lưu ảnh bằng chứng và tự xóa sau một số ngày; ghi log ra file theo kiểu ghi vòng; gửi thông báo qua Telegram khi có Internet; giao cho ba nút còn lại của trạm ESP32 các chức năng riêng.

- Vận hành và bảo mật. Thử rút điện cắm lại Pi nhiều lần khi chạy dịch vụ, tìm nguyên nhân lần vòng lặp chính bị treo, lưu log qua các lần khởi động và rút ngắn thời gian khởi động; mã hóa kết nối MQTT bằng TLS và thêm mật khẩu cho luồng hình; nếu lắp được camera nhìn chéo xuống sàn thì chuyển từ 4 khu dọc sang vùng đa giác trên sàn xét theo điểm chân của người, mà không phải đổi các phần khác của hệ thống.

## 3.7 Kết luận chương 3

Chương 3 đã triển khai thiết kế ở chương 2 lên phần cứng thật và đo các chỉ tiêu đặt ra. Raspberry Pi 4 chạy YOLO11n NCNN ở ảnh 320 điểm ảnh đạt trung bình 7,47 ảnh/giây khi chỉ chạy mô hình và khoảng 6,8–8,3 ảnh/giây khi chạy đủ chương trình, không bị hạ xung. Hệ thống chạy đầu cuối từ camera tới trạm cảnh báo ESP32: cả 8 lần thử 7 kịch bản sự cố đều đúng, chạy liên tục 6,4 giờ không có báo động giả, độ trễ cảnh báo trung bình 1,31 giây; chương trình chạy dưới dạng dịch vụ tự khởi động cùng Pi và tự chạy lại khi bị dừng hoặc bị treo; hệ thống vẫn cảnh báo khi router mất Internet, và broker chặn được kết nối không có tài khoản cũng như việc Pi và ESP32 ghi lên topic của nhau. Năm vòng tinh chỉnh YOLO11n cho thấy vượt mô hình gốc bằng một bộ dữ liệu nhỏ tự thu là không dễ: theo luật viết trước, cả năm vòng đều không vượt mô hình gốc; ở vòng 5, recall trung bình 3 seed chỉ cao hơn mô hình gốc trong phạm vi dao động, còn mAP50 thấp hơn rõ, nên hệ thống dùng mô hình gốc làm cấu hình chính thức.

Đối chiếu với Bảng 2.2, các yêu cầu PCN4 đến PCN8 đạt, PCN3 đã đo được (0 báo động giả trong 6,4 giờ), PCN2 chưa đạt, còn PCN1 chưa chứng minh được vì số lượt đo ít. Phần lớn phép thử chỉ làm một lần, và các phép đo dài (độ trễ, chạy liên tục, kịch bản sự cố) làm khi chương trình còn chạy tay, trước khi cài dịch vụ; các giới hạn này đã nêu ở mục 3.6.2. Phần Kết luận tiếp theo tổng kết những gì đồ án đã làm được so với đề cương và hướng phát triển của hệ thống.

# KẾT LUẬN, KIẾN NGHỊ

Đồ án đã xây dựng hoàn chỉnh một hệ thống giám sát phát hiện người xâm nhập chạy hoàn toàn trong mạng nội bộ. Raspberry Pi đọc camera USB, phát hiện người bằng mô hình YOLO định dạng NCNN ở ảnh 320 điểm ảnh, xác định người thuộc khu nào trong 4 khu dọc của khung hình, và chỉ báo động khi cửa sổ T giây của một khu cấm có đủ bằng chứng. Pi giữ hai trạng thái độc lập là trạng thái xâm nhập và trạng thái quan sát của camera, ghi trạng thái ra file theo cách nguyên tử để khôi phục sau khi khởi động lại, và gửi trạng thái qua broker Mosquitto chạy ngay trên Pi. Trạm cảnh báo ESP32 bật đèn, còi theo trạng thái Pi gửi, gửi xác nhận khi người trực bấm nút và tự báo khi mất tín hiệu từ Pi. Laptop trong cùng mạng xem được luồng hình có vẽ khu cấm và khung người. Hệ thống đã chạy đầu cuối trên phần cứng thật.

Các kết quả đo trên phần cứng với mô hình gốc cho thấy hệ thống đáp ứng phần lớn các yêu cầu đặt ra. Raspberry Pi xử lý trung bình 7,47 ảnh mỗi giây khi chỉ chạy YOLO và khoảng 8,2 ảnh mỗi giây khi chạy đủ chương trình, kể cả khi bật luồng hình, tức gấp đôi mức tối thiểu 4 ảnh/giây, và không bị hạ xung khi có tản nhiệt và quạt. Cả 8 lần thử 7 kịch bản sự cố đều cho kết quả đúng, gồm che camera khi đang cảnh báo, mất mạng, khởi động lại Pi, rút cáp camera và mất điện. Sau khi cài thành dịch vụ systemd, chương trình tự chạy khi Pi khởi động; bị dừng đột ngột thì tự chạy lại sau khoảng 14 giây, bị treo thì watchdog phát hiện và khôi phục sau khoảng 29 giây. Chạy liên tục 6,4 giờ không có báo động giả nào, tức tỷ lệ báo giả không quá khoảng 0,47 lần mỗi giờ ở độ tin cậy 95%. Độ trễ cảnh báo trung bình 1,31 giây, 7/8 lượt đo dưới 2 giây; số lượt đo còn ít nên chưa khẳng định được chỉ tiêu 95% số lần dưới 2 giây. Phép đo cũng cho thấy độ trễ chủ yếu do luật cửa sổ quyết định, không do tốc độ mô hình.

Đối chiếu với các mục tiêu đặt ra: (1) phát hiện người vào khu cấm và cảnh báo qua MQTT tới trạm ESP32 trong mạng nội bộ: đã hoàn thành, chạy trên phần cứng thật và vẫn hoạt động khi mất Internet; (2) giám sát camera khi mất hình, chương trình treo hoặc camera bị che: đã hoàn thành, kiểm bằng các kịch bản sự cố và dịch vụ có watchdog; (3) đo hiệu năng YOLO11n NCNN trên Raspberry Pi 4: đã đo, đạt mức tối thiểu 4 ảnh/giây; (4) độ trễ dưới 2 giây ở 95% số lần thử: chưa chứng minh được vì mới có 8 lượt đo, trung bình 1,31 giây; (5) tinh chỉnh YOLO11n để tăng recall ở điều kiện khó: chưa đạt, sau năm vòng mô hình tinh chỉnh chưa vượt mô hình gốc theo luật chọn viết trước, nên hệ thống dùng mô hình gốc.

Hệ thống còn một số hạn chế. Khu cấm được xác định theo hướng nhìn của camera chứ không theo vùng trên sàn; kết quả tinh chỉnh dựa trên mỗi vòng một phiên test và chưa ổn định giữa các seed; các tham số cửa sổ được chọn theo kinh nghiệm, chưa được tối ưu trên tập val; các phép đo dài trên phần cứng (chạy liên tục, độ trễ, kịch bản sự cố) làm khi chương trình còn chạy tay, chưa đo lại khi chạy dưới dạng dịch vụ; kết nối MQTT chưa mã hóa. Hướng phát triển tiếp theo là thử nghiệm thêm các kịch bản sự cố còn lại và chạy liên tục dài hơn, chọn tham số cửa sổ trên dữ liệu ghi đúng tốc độ của Pi, mở rộng dữ liệu và đánh giá mô hình tinh chỉnh trên nhiều phiên test hơn, bổ sung chế độ canh gác theo lịch và lưu ảnh bằng chứng.

**Kiến nghị.** Trước khi dùng hệ thống ở một nơi thật, nhóm kiến nghị: (1) nếu được, lắp camera nhìn chéo xuống sàn để khu cấm được xác định theo vùng trên sàn thay vì theo hướng nhìn; (2) cho hệ thống chạy thử nhiều ngày tại đúng nơi lắp đặt và chọn lại các tham số cửa sổ trên dữ liệu ghi tại đó; (3) chỉ thay mô hình gốc bằng mô hình tinh chỉnh khi mô hình mới vượt mô hình gốc trên nhiều phiên test chụp vào nhiều ngày, với người lạ; (4) mã hóa kết nối MQTT bằng TLS, đặt mật khẩu cho luồng hình và thông báo cho người trong khu vực biết có camera giám sát.

# TRÁCH NHIỆM ĐẠO ĐỨC NGHỀ NGHIỆP

Trách nhiệm đạo đức nghề nghiệp của người làm kỹ thuật là trách nhiệm với những người chịu ảnh hưởng từ sản phẩm mình làm ra, không chỉ với người đặt hàng. Với đồ án này, điều đó có ý nghĩa cụ thể: hệ thống dùng camera quan sát con người, hình ảnh người là dữ liệu cá nhân, và hệ thống đưa ra cảnh báo an ninh mà người trực dựa vào để hành động. Một hệ thống như vậy có thể gây hại theo nhiều cách: lộ hình ảnh, bị dùng để theo dõi người khác, báo nhầm làm mất lòng tin, hoặc bỏ sót khiến người dùng yên tâm sai. Phần này trình bày cách nhóm nhìn nhận các trách nhiệm đó, những biện pháp đã áp dụng trong đồ án và những điểm còn chưa làm được.

**Quyền riêng tư và sự đồng ý của người trong ảnh.** Hình ảnh người là dữ liệu cá nhân theo Luật Bảo vệ dữ liệu cá nhân số 91/2025/QH15 và Nghị định 356/2025/NĐ-CP. Toàn bộ ảnh dùng để huấn luyện và đánh giá mô hình do nhóm tự chụp; người xuất hiện trong ảnh là thành viên nhóm và người quen đã được giải thích mục đích và đồng ý cho chụp, dùng ảnh trong đồ án. Quyển đồ án không đưa ảnh có người vào các hình minh họa kết quả.

**Lưu trữ và hủy dữ liệu ảnh.** Ảnh và nhãn được lưu trên máy của nhóm, không đưa lên kho mã nguồn hay dịch vụ công khai. Để gán nhãn và huấn luyện, ảnh được tải lên tài khoản CVAT riêng, Google Drive của nhóm và một máy thuê có GPU; dữ liệu trên máy thuê được xóa ngay sau khi huấn luyện. Sau khi đồ án được chấm, nhóm xóa ảnh gốc và nhãn trên CVAT, Google Drive và máy cá nhân, chỉ giữ số liệu tổng hợp và mã nguồn. Khi chạy, hệ thống không lưu ảnh hay video: ảnh chỉ nằm trong bộ nhớ của Raspberry Pi đủ lâu để xử lý, bản tin gửi tới ESP32 chỉ có mã sự kiện, khu và thời gian, luồng hình chỉ phát khi có người mở xem và không được ghi lại. Hệ thống không nhận diện khuôn mặt hay danh tính.

**Điều khoản sử dụng dữ liệu và phần mềm.** Chú thích của bộ dữ liệu COCO được phát hành theo giấy phép CC BY 4.0, còn ảnh COCO thuộc người chụp và được dùng theo điều khoản sử dụng của COCO; nhóm chỉ dùng ảnh COCO để huấn luyện, không phân phối lại. Bộ dữ liệu WiseNET được phát hành theo CC0, cho phép dùng tự do. Thư viện Ultralytics dùng giấy phép AGPL-3.0: chương trình của nhóm gọi thư viện này, nên nếu phân phối hệ thống hoặc cho người khác dùng qua mạng thì phải công bố toàn bộ mã nguồn theo cùng giấy phép, hoặc mua giấy phép thương mại của Ultralytics. Các thành phần khác dùng giấy phép mở cho phép dùng lại: NCNN (BSD-3-Clause), Mosquitto (EPL-2.0), PubSubClient và ArduinoJson (MIT).

**Rủi ro bỏ sót và báo nhầm.** Hệ thống có thể bỏ sót người: trên phiên test s16, ở ngưỡng conf = 0,25, mô hình gốc bỏ sót 18 trong 261 người, chủ yếu là người ở xa, bị che hoặc ở mép khung. Hệ thống cũng có thể báo nhầm; số 0 lần trong 6,4 giờ chỉ cho biết tỷ lệ báo giả không quá khoảng 0,47 lần/giờ tại nơi thử. Vì vậy hệ thống chỉ hỗ trợ người trực, không thay thế người trực hay các biện pháp an ninh khác, và người dùng cần được thông báo rõ các giới hạn này: khu cấm xác định theo hướng nhìn của camera, không dùng được khi thiếu sáng, chưa canh gác trong 65–90 giây sau khi bật Pi. Thiết kế đã giảm hậu quả của lỗi: cảnh báo không tự tắt mà phải có người xác nhận, camera không nhìn được thì báo mất quan sát chứ không coi là không có người, và trạm ESP32 tự báo khi mất tín hiệu từ Pi.

**Giới hạn bảo mật.** Broker yêu cầu tài khoản riêng cho từng thiết bị, tắt kết nối ẩn danh và phân quyền theo topic; mật khẩu nằm trong file cấu hình riêng, không đưa vào mã nguồn. Tuy vậy, kết nối MQTT chưa mã hóa bằng TLS nên mật khẩu và bản tin đi dạng rõ trong mạng WiFi, và luồng hình xem trên laptop không yêu cầu mật khẩu: ai vào được mạng WiFi đều có thể xem hình và đọc trộm bản tin. Trước khi dùng thật, cần đặt hệ thống trong mạng WiFi riêng có mật khẩu mạnh, đổi các mật khẩu đã dùng khi thử nghiệm, bật TLS cho MQTT và đặt mật khẩu cho luồng hình.

**Nguy cơ lạm dụng.** Camera kèm phát hiện người có thể bị dùng để theo dõi người khác khi họ không biết hoặc không đồng ý, như theo dõi nhân viên, người thuê nhà hay nhà bên cạnh. Hệ thống của nhóm chỉ trả lời có người trong khu cấm hay không, không nhận dạng người và không lưu hình. Nhóm đề nghị chỉ lắp hệ thống ở khu vực mà người lắp có quyền quản lý, có biển thông báo đang có camera giám sát, không hướng camera vào nơi riêng tư như phòng ngủ, nhà vệ sinh hay nhà người khác, và tuân thủ quy định về bảo vệ dữ liệu cá nhân.

**Những điểm còn chưa làm được.** Hệ thống chưa mã hóa kết nối MQTT, chưa có mật khẩu cho luồng hình, chưa có quy trình viết thành văn bản để thông báo cho người trong khu vực và để xóa dữ liệu theo định kỳ. Đây là các việc cần làm trước khi hệ thống được dùng ngoài phạm vi đồ án.

# TÀI LIỆU THAM KHẢO

[1] Vũ Hữu Tiến, Hoàng Thị Thu, *Bài giảng Phát triển ứng dụng Internet of Things*, Học viện Công nghệ Bưu chính Viễn thông, 2022.

[2] Gareth Halfacree, *The Official Raspberry Pi Beginner's Guide*, 4th ed., Raspberry Pi Press, 2020.

[3] Vũ Hữu Tiệp, *Machine Learning cơ bản*, 2018.

[4] Agus Kurniawan, *Internet of Things Projects with ESP32*, Packt Publishing, 2019.

[5] Ian Goodfellow, Yoshua Bengio, Aaron Courville, *Deep Learning*, MIT Press, 2016.
