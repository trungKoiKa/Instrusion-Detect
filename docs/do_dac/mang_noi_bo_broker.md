# Chạy khi không có Internet (PCN6) và phân quyền broker (PCN7)

Thử 08/12/2026 trên Pi, chương trình chạy dưới dạng dịch vụ `safecam` với mô hình `v5_seed0`. Pi và ESP32 nối WiFi của router sẵn có trong phòng. Mục đích: kiểm tra chỉ tiêu PCN6 (hệ thống chạy được khi router mất Internet) và PCN7 (broker bắt đăng nhập, mỗi tài khoản chỉ ghi được topic của mình).

## PCN6: rút dây WAN

### Cách làm

- Rút dây WAN của router (dây từ modem nhà mạng vào cổng WAN), router vẫn cắm nguồn và vẫn phát WiFi.
- Trên Pi chạy `date +%T; ping -c 3 8.8.8.8` trước và sau khi rút.
- Đi vào khu 3, chờ còi kêu, bấm nút xác nhận, đi ra.
- Giờ sự kiện lấy từ `sudo journalctl -u safecam -o short-precise`, giờ WiFi của Pi lấy từ `journalctl -u NetworkManager`.

### Kết quả

| Giờ | Sự việc | Nguồn |
| --- | --- | --- |
| 16:43:27 | Còn Internet: ping 8.8.8.8 nhận 3/3 gói, 55–60 ms | ping trên Pi |
| 16:51:29 | Đã rút WAN: ping nhận 0/3 gói, router `192.168.2.1` trả `Destination Host Unreachable` | ping trên Pi |
| 16:51:53,1 | `Xâm nhập: suspected` | log safecam |
| 16:51:54,0 | `Xâm nhập: alarm khu [3]`, sự kiện **I88**; còi kêu, đèn đỏ nháy | log safecam, người thử |
| 16:51:57,1 | `ACK: ['I88'] -> acked` | log safecam |
| 16:51:57,3 | `Xâm nhập: none` | log safecam |
| 16:52:47 → 16:56:48 | Ping vẫn 0/3 gói (5 lần); lúc 16:56 laptop cũng không ra Internet | ping trên Pi, laptop |
| 17:02:53 | Cắm đúng cổng WAN: ping nhận 3/3 gói, 38–45 ms | ping trên Pi |

- **Đạt.** Khi không có Internet, người vào khu cấm vẫn làm còi kêu, nút xác nhận vẫn dùng được. ACK đi từ ESP32 qua broker trên Pi tới `main.py`, nên MQTT trong mạng nội bộ vẫn chạy.
- ESP32 không lúc nào nháy đỏ vàng xen kẽ (không mất tín hiệu Pi). Pi giữ WiFi suốt từ 16:47:16, NetworkManager không ghi lần mất kết nối nào sau đó.
- FPS trong log 6,67–6,77 (16:51:27 → 16:58:28).

### Phát hiện khi thử

- Khoảng 16:52–16:56 dây WAN bị cắm nhầm vào cổng LAN nên router vẫn chưa có Internet (Pi và laptop cùng nhận `Destination Host Unreachable` từ `192.168.2.1`). Cắm đúng cổng WAN thì có lại: 17:02:53 ping nhận 3/3 gói, 38–45 ms.
- SSH từ laptop bị `Connection reset` sau lần ping 16:51:29 dù Pi không mất WiFi: lỗi phía laptop, không ảnh hưởng hệ thống.
- Trước lần thử, khoảng 16:43–16:47, Pi khởi động lại do dây nguồn của Pi bị lỏng, nhóm đã cắm lại (dịch vụ `Starting` 16:44:24, `Sẵn sàng` 16:45:55, khôi phục `alarm` I87). Pi mất WiFi từ 16:46:14 tới 16:47:15; có lại WiFi thì ESP32 gửi ACK `I87`, `O26`. Không tính vào PCN6.

## PCN7: phân quyền broker

### Cách làm

- Hai cửa sổ SSH trên Pi. Mật khẩu nhập bằng `read -rsp`, không ghi vào lệnh.
- Không đăng nhập: `mosquitto_sub -h localhost -t 'safecam/#' -C 1 -W 5`.
- Cửa sổ 1 nghe bằng `safecam_dev` hai topic `safecam/cam01/state` và `safecam/alarm01/test`.
- Cửa sổ 2 gửi bằng **chính tài khoản `safecam_esp32`** (bài học lỗi ACL 22/11: kiểm quyền phải dùng đúng tài khoản được kiểm), MQTT 5, QoS 1, `-d` để thấy mã trả về của broker:
  - gửi lên `safecam/cam01/state` (topic của Pi, ESP32 chỉ được đọc);
  - đối chứng: gửi lên `safecam/alarm01/test` (ESP32 được ghi `safecam/alarm01/#`; topic không ai dùng nên Pi và ESP32 bỏ qua). Lệnh này chứng minh mật khẩu đúng và cửa sổ 1 đang nghe được.

### Kết quả

| Giờ | Phép thử | Broker trả về | Cửa sổ nghe `safecam_dev` |
| --- | --- | --- | --- |
| – | Kết nối không tài khoản | `Connection Refused: not authorised`, mã thoát 5 | – |
| 17:06:59 | `safecam_esp32` gửi lên `safecam/cam01/state` | CONNACK 0, `PUBACK (RC:135)`, `Publish 1 failed: Not authorized` | Không hiện |
| 17:07:05 | `safecam_esp32` gửi lên `safecam/alarm01/test` | CONNACK 0, `PUBACK (RC:0)` | 17:07:05 hiện `{"thu":"esp32_ghi_alarm01"}` |
| 17:07:38 | Lặp lại gửi lên `state` | `RC:135`, `Not authorized` | Không hiện |
| 17:07:42 | Lặp lại gửi lên `alarm01/test` | `RC:0` | 17:07:42 hiện |

- **Đạt.** Broker từ chối kết nối không đăng nhập; `safecam_esp32` đăng nhập được (CONNACK 0) nhưng không ghi được lên topic trạng thái của Pi, chỉ ghi được nhánh `safecam/alarm01/`.
- Cửa sổ nghe chỉ thấy bản `state` giữ lại (retain) của Pi lúc 17:06:37 (`seq` 14, `green`), không thấy bản tin thử nào trên `state`.

## Thông số

Lấy 08/12 trên Pi, dùng cho Bảng 3.1, 3.2 và Bảng 1.6 của quyển.

| Mục | Lệnh | Kết quả |
| --- | --- | --- |
| Bo | `cat /proc/device-tree/model` | Raspberry Pi 4 Model B Rev 1.5 |
| RAM | `free -h` | Tổng 3,7 GiB (bo 4 GB), lúc đo dùng 674 MiB |
| Mosquitto | `mosquitto -h` | 2.0.21 |
| paho-mqtt | `pip show paho-mqtt` (trong `.venv`) | 2.1.0 |

## Giới hạn

- PCN6 thử một lần; PCN7 gửi lên `state` hai lần, chưa thử chiều ngược lại của Bảng 2.2 (`safecam_pi` gửi ACK giả lên `safecam/alarm01/ack`).
- PCN6 không lưu log `mosquitto_sub`; bằng chứng MQTT nội bộ vẫn chạy là ACK đi qua broker và ESP32 không báo mất Pi.
- Thử với `v5_seed0` dưới dạng dịch vụ, sau các phép đo ở mục 3.5 của quyển (làm với mô hình gốc, chạy tay).
