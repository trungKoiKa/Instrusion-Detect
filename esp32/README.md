# esp32 – firmware trạm cảnh báo (Thăng)

PlatformIO + Arduino + PubSubClient + ArduinoJson. Chức năng: kết nối MQTT có LWT (`safecam/alarm01/status`), bật đèn/còi theo `state` của Pi, mất 3 nhịp `hb` (6 giây) thì đỏ vàng xen kẽ và bíp ngắn (đang cảnh báo xâm nhập thì giữ đỏ nháy và còi), SW1 và SW4 bấm nhanh là ACK (giữ SW4 từ 0,6 giây thì chuyển trang OLED; ở trang 2 bấm nhanh SW4 là về trang 1; SW2, SW3 để dự phòng): tắt còi tại chỗ, gửi ACK mỗi giây tới khi thấy mã trong `acked`, mất mạng thì nhớ ACK và gửi khi có mạng lại (K5).

Bản tin MQTT, bảng đèn còi: `docs/mqtt.md`. Chân đèn, nút, còi: `hardware/sododaunoi_d.md`.

## Cấu hình

Chép `include/secrets.h.example` thành `include/secrets.h` (đã gitignore), điền tên và mật khẩu WiFi 2,4 GHz, IP cố định của Pi, mật khẩu tài khoản `safecam_esp32`.

## Nạp code

Bo nạp qua header P1 (TX0, RX0, GND), không có DTR/RTS nên không tự vào chế độ nạp. Cấp nguồn qua jack DC, nối mạch USB–UART chéo TX↔RX.

1. Tắt Serial Monitor (nó giữ cổng COM).
2. Giữ FLASH, bấm và thả RESET, thả FLASH.
3. Trong thư mục `esp32`: `pio run -t upload`.
4. Bấm RESET để chạy code mới; xem log: `pio device monitor`.

Mới khởi động, chưa có `hb` thì bo báo mất Pi vài giây: đúng thiết kế, không báo "bình thường" khi chưa nghe thấy Pi.

## Màn hình OLED

Ghi chú đầy đủ (trạng thái, trang, nút, cách nạp, lỗi đã gặp): `OLED.md`.

`src/oled.cpp`, `include/oled.h`: OLED 128×64 (SH1106 1,3"; SSD1306 0,96" thì đặt `OLED_SH1106 0`), I2C `0x3C`, cắm vào header OLED (GND – 3V3 – SCL – SDA; SDA GPIO21, SCL GPIO22). Màn hình chỉ hiển thị, không đổi logic: nội dung chọn theo đúng kiểu đèn đang bật (an toàn, xâm nhập, mất hình, chờ vắng, camera, mất Pi), kèm mã sự kiện, khu, tình trạng WiFi/MQTT/Pi. Có màn hình chào lúc khởi động, biểu tượng cho từng trạng thái, khung tiêu đề nháy đảo màu và viền chạy vòng khi đang cảnh báo, tim đập theo nhịp `hb` khi bình thường; vẽ khoảng 8 khung/giây (mỗi khung ~25 ms). Màn trên bo là SH1106 (`OLED_SH1106 1`), màn lắp ngược thì chỉnh `OLED_ROTATION`. Hai trang, giữ SW4 từ 0,6 giây (hoặc bấm SW3, mạch SW3 trên bo đang hỏng) để chuyển: trang 1 trạng thái (như trên), trang 2 kết nối (tên WiFi, IP ESP32, sóng dBm, IP broker, mã lỗi MQTT, nhịp `hb` cuối). Trang 2 tự về trang 1 sau 30 giây hoặc ngay khi có cảnh báo chưa xác nhận. Không cắm màn hình thì Serial in `[OLED] khong tim thay man hinh`, firmware chạy như cũ.
