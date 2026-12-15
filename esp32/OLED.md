# Màn hình OLED trên trạm cảnh báo (08/12/2026)

Màn chỉ hiển thị, không đổi logic: đèn, còi vẫn do Pi quyết định; nội dung màn chọn theo đúng kiểu đèn đang bật nên màn và đèn luôn khớp nhau. Không cắm màn thì firmware chạy như cũ (Serial in `[OLED] khong tim thay man hinh`).

Code: `src/oled.cpp`, `include/oled.h`; `src/main.cpp` chỉ gọi `oledBegin()`, `screenParseState()`, `refreshOled()`, `handleSw4()`, `handlePageButton()`.

## Phần cứng

| Mục | Giá trị |
| --- | --- |
| Màn | 1,3" 128×64, chip **SH1106** (thư viện `Adafruit_SH110X`) |
| Giao tiếp | I2C, địa chỉ `0x3C`, 400 kHz |
| Chân | Header OLED: GND – 3V3 – SCL – SDA; SDA GPIO21, SCL GPIO22 |

Thông số chỉnh ở đầu `src/oled.cpp`:

| Hằng | Hiện đặt | Khi nào đổi |
| --- | --- | --- |
| `OLED_SH1106` | `1` | Đổi sang màn 0,96" SSD1306 thì đặt `0` |
| `OLED_ROTATION` | `0` | Chữ lộn đầu thì đặt `2` (xoay 180°) |
| `OLED_MIRROR_X`, `OLED_MIRROR_Y` | `false` | Chữ bị lật gương trái phải / trên dưới |
| `OLED_REFRESH_MS` | `120` | Khoảng 8 khung/giây, mỗi khung vẽ ~25 ms |
| `PAGE_TIMEOUT_MS` | `30000` | Trang 2 tự về trang 1 sau 30 giây |

## Trang 1: trạng thái

Dòng đầu: `W:OK M:OK Pi:OK` (WiFi, MQTT, nhịp `hb` của Pi), góc phải `1/2`. Dưới là khung tiêu đề có biểu tượng, rồi 4 dòng chi tiết.

| Ưu tiên | Đèn, còi | Biểu tượng | Tiêu đề | Chi tiết | Hiệu ứng |
| --- | --- | --- | --- | --- | --- |
| 1 | Đỏ nháy, còi kêu | Người | XAM NHAP | Mã sự kiện, khu, "Da tat coi tai cho", "Bam nut de xac nhan" | Khung nháy đảo màu cùng nhịp đèn, viền nét đứt chạy vòng |
| 2 | Đỏ vàng xen kẽ, bíp ngắn | Sóng WiFi bị gạch | MAT PI | Lý do (mất WiFi / broker / không có `hb`), nhịp cuối, số ACK chờ gửi | Như trên |
| 3 | Vàng nháy, còi chậm | Camera bị gạch | MAT HINH | Mã sự kiện, "Camera bi che/mat anh" | Như trên |
| 4 | Đỏ sáng | Đồng hồ cát | CHO VANG | Mã đã xác nhận, khu, "Cho khu cam vang..." | Cát đổi chiều, dấu chấm chạy |
| 5 | Vàng sáng | Camera bị gạch | CAMERA | Mã (đã XN), "Cho camera nhin lai..." | Dấu chấm chạy |
| 6 | Xanh lá | Dấu tích | AN TOAN | "Khong co canh bao", nhịp Pi, `seq` | Tim nhỏ đập mỗi lần nhận `hb` |

Lúc khởi động: 2 giây màn chào "SafeCam / Tram canh bao" có thanh tiến trình.

## Trang 2: kết nối

Tên WiFi, IP của ESP32, độ mạnh sóng (dBm), IP broker, mã lỗi MQTT kèm nghĩa (`0` OK, `-2` không tới broker, `4` sai mật khẩu, `5` không có quyền), nhịp `hb` cuối. Dùng để sửa lỗi mạng ngay trên bo, không cần laptop.

Trang 2 tự về trang 1 sau 30 giây, hoặc ngay khi có cảnh báo chưa xác nhận (ưu tiên 1, 3), nên người trực không bỏ lỡ cảnh báo.

## Nút bấm

| Nút | Bấm nhanh | Giữ ≥ 0,6 giây |
| --- | --- | --- |
| SW1 | Xác nhận (lúc nhấn) | Xác nhận |
| SW4 | Ở trang 1: xác nhận (lúc nhả); ở trang 2: về trang 1 | Đổi trang, không xác nhận |
| SW2, SW3 | Dự phòng, firmware không dùng | – |

Từ 15/12 chỉ SW1 và SW4 là nút xác nhận, khớp quyển (mục 2.7.2); trước đó SW2 cũng là ACK và SW3 chuyển trang. Mạch SW3 trên bo vẫn hỏng: bấm không tới GPIO32 (chân 8 module), chỗ đứt ở đường nút–GPIO32 hoặc nút–GND, không phải R9.

## Nạp code

`pio run -t upload` trên bo này lỗi giữa chừng (`Invalid head of packet (0x65)`, `Unable to verify flash chip connection`). Nạp bằng `esptool` trực tiếp, tắt phần tự reset qua RTS/DTR:

1. Đóng Serial Monitor (Ctrl+C).
2. Giữ FLASH, bấm thả RESET, thả FLASH.
3. Trong thư mục `esp32` (đã chạy `pio run` để có file `.bin`):

```powershell
& "$env:USERPROFILE\.platformio\packages\tool-esptool\esptool.exe" --chip esp32 --port COM9 --baud 115200 --before no-reset --after no-reset write-flash -z --flash-mode dio --flash-freq 40m --flash-size 4MB 0x1000 .pio\build\esp32dev\bootloader.bin 0x8000 .pio\build\esp32dev\partitions.bin 0xe000 "$env:USERPROFILE\.platformio\packages\framework-arduinoespressif32\tools\partitions\boot_app0.bin" 0x10000 .pio\build\esp32dev\firmware.bin
```

4. Thấy `Hash of data verified` cho cả 4 file thì bấm RESET. Xem log: `pio device monitor -p COM9`.

Cổng COM của mạch CP2102 trên laptop nhóm là `COM9` (xem bằng `pio device list`).

## Lỗi đã gặp

| Hiện tượng | Nguyên nhân | Cách sửa |
| --- | --- | --- |
| Cả màn đầy nhiễu, một dải chữ méo | Dùng thư viện SSD1306 cho màn SH1106 | `OLED_SH1106 1` |
| Chữ lộn hoặc lật gương | Sai hướng | Chỉnh `OLED_ROTATION`, `OLED_MIRROR_X/Y` (màn trên bo dùng mặc định) |
| SW3 không đổi trang | Mạch SW3 đứt | Giữ SW4 để đổi trang (15/12: SW3 không còn chuyển trang) |

## Chưa làm

Quyển (mục 2.7) đã có phần màn hình và nút SW1, SW4 (15/12); còn phải đối chiếu loại màn (SH1106 1,3"), hai trang và tiêu đề trên màn với firmware này.
