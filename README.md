# SafeCam: hệ thống phát hiện người xâm nhập khu cấm

**Đồ án tốt nghiệp PTIT, Nhóm 17: đã bảo vệ xong, tháng 12/2026.** Tên đề tài: *Thiết kế hệ thống giám sát phát hiện người xâm nhập và cảnh báo ứng dụng học sâu trên nền tảng Raspberry Pi và ESP32*.

Camera USB quan sát một khu vực; Raspberry Pi 4 chạy YOLO11n để phát hiện người trong khu cấm, rồi gửi cảnh báo qua MQTT tới trạm ESP32 có đèn, còi và nút xác nhận. Toàn bộ hệ thống chạy trong mạng WiFi nội bộ, không cần Internet.

![Python](https://img.shields.io/badge/Python-3-3776AB?logo=python&logoColor=white)
![Raspberry Pi 4](https://img.shields.io/badge/Raspberry%20Pi-4-A22846?logo=raspberrypi&logoColor=white)
![YOLO11n](https://img.shields.io/badge/YOLO11n-NCNN%20320px-111F68)
![MQTT](https://img.shields.io/badge/MQTT-Mosquitto-660066?logo=eclipsemosquitto&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-PlatformIO-E7352C?logo=espressif&logoColor=white)

![Sơ đồ thiết lập: camera và Pi trong phòng, trạm ESP32 ở bàn người trực](docs/bao_cao/hinh/h3_1_thiet_lap.png)

## Mục lục

- [Tổng kết dự án](#tổng-kết-dự-án)
- [Tính năng](#tính-năng)
- [Kiến trúc](#kiến-trúc)
- [Kết quả đo](#kết-quả-đo)
- [Phần cứng](#phần-cứng)
- [Cấu trúc thư mục](#cấu-trúc-thư-mục)
- [Cài đặt](#cài-đặt)
- [Sử dụng](#sử-dụng)
- [Cấu hình](#cấu-hình)
- [Bản tin MQTT](#bản-tin-mqtt)
- [Dữ liệu và huấn luyện](#dữ-liệu-và-huấn-luyện)
- [Kiểm thử](#kiểm-thử)
- [Xử lý sự cố khi chạy](#xử-lý-sự-cố-khi-chạy)
- [Hạn chế đã biết](#hạn-chế-đã-biết)
- [Hướng phát triển](#hướng-phát-triển)
- [Tài liệu](#tài-liệu)
- [Nhóm thực hiện](#nhóm-thực-hiện)
- [Quy ước đóng góp](#quy-ước-đóng-góp)

## Tổng kết dự án

Hệ thống chạy đầu cuối trên phần cứng thật: camera → YOLO trên Pi → MQTT → đèn, còi ESP32 → nút xác nhận.

| Loại | Yêu cầu | Đánh giá |
| --- | --- | --- |
| Chức năng | Phát hiện người ngay trên Raspberry Pi | Đạt |
| Chức năng | Báo động xâm nhập theo khu cấm | Đạt |
| Chức năng | Giám sát camera (mất hình, bị che) | Đạt |
| Chức năng | Cảnh báo và xác nhận tại trạm ESP32 | Đạt |
| Phi chức năng | Hiệu năng trên Raspberry Pi | Đạt, 7,47 ảnh/giây |
| Phi chức năng | Hoạt động ổn định khi có sự cố | Đạt, mỗi kịch bản mới thử một lần (K7 hai lần) |
| Phi chức năng | Cảnh báo nhanh và ít báo nhầm | Độ trễ chưa kết luận (7/8 lượt dưới 2 s); 0 báo động giả trong 6,4 giờ |
| Phi chức năng | Tinh chỉnh mô hình | **Chưa đạt**, hệ thống dùng mô hình gốc |

**Bài học rút ra:**

- Kết quả tốt trên tập val chưa đủ. Ở vòng cuối, cả 3 seed đều hơn mô hình gốc trên val nhưng trung bình lại thua trên test.
- Phải viết luật chọn mô hình trước khi xem test và xét nhiều seed; chọn seed tốt nhất dễ chọn trúng may mắn.
- "Không nhìn thấy" khác "không có người": tách trạng thái xâm nhập và quan sát để sự cố này không xóa mất sự cố kia.
- Phần lớn độ trễ đến từ cửa sổ chống báo nhầm, không phải từ tốc độ YOLO.

## Tính năng

- **Phát hiện người** bằng YOLO11n định dạng NCNN, ảnh vào 320 px, chỉ lấy lớp người.
- **4 khu dọc**: người thuộc khu nào xét theo tâm ngang khung người; file cấu hình chọn khu nào là khu cấm.
- **Chống báo nhầm bằng cửa sổ T giây**: chỉ báo khi trong T giây có đủ K_min lần thấy người và tỷ lệ thấy người từ p trở lên.
- **Hai trạng thái độc lập**: xâm nhập và quan sát camera. Camera bị che không làm một cảnh báo xâm nhập đang mở bị đóng.
- **Giám sát camera**: phát hiện mất hình, camera bị che, Pi chạy quá chậm; camera rút cáp thì tự mở lại.
- **Xác nhận bằng nút**: cảnh báo không tự tắt; người trực bấm nút trên ESP32, ESP32 gửi ACK lặp lại tới khi Pi xác nhận.
- **Lưu trạng thái bền vững**: ghi file kiểu nguyên tử mỗi lần trạng thái đổi; khởi động lại thì cảnh báo chưa xác nhận được khôi phục.
- **Chịu mất mạng**: mất kết nối thì ESP32 giữ báo động, nút tắt còi tại chỗ, có mạng lại thì ACK tự đồng bộ.
- **Tự chạy và tự khôi phục**: dịch vụ systemd có watchdog; chương trình chết hoặc treo thì tự chạy lại.
- **Luồng hình xem trên laptop** (MJPEG) có vẽ vạch khu và khung người, dùng khi demo.

## Kiến trúc

```mermaid
flowchart LR
    CAM[Logitech C270<br/>MJPG 640×480 30 fps] -->|USB| R

    subgraph PI[Raspberry Pi 4]
        R[camera.py<br/>luồng đọc riêng] --> D[detector.py<br/>YOLO11n NCNN 320]
        D --> Z[zones.py<br/>4 khu + cửa sổ T]
        Z --> I[intrusion.py<br/>trạng thái xâm nhập]
        R --> O[observation.py<br/>trạng thái quan sát]
        I --> OUT[outputs.py<br/>bảng ưu tiên đèn/còi]
        O --> OUT
        OUT --> M[mqtt_client.py]
        OUT <--> P[persistence.py<br/>state.json]
        R --> S[stream.py<br/>MJPEG :8080]
        M <--> B[(Mosquitto<br/>:1883)]
    end

    B <-->|WiFi nội bộ| E[ESP32<br/>3 đèn, còi, 4 nút]
    S -.-> L[Laptop<br/>trình duyệt, MQTTX]
```

- **Pi là nơi duy nhất giữ trạng thái**; ESP32 chỉ làm theo bản tin `state` và gửi ACK khi bấm nút.
- Broker Mosquitto chạy ngay trên Pi, nên mất Internet hệ thống vẫn cảnh báo được.

### Trạng thái

| Trục | Các trạng thái |
| --- | --- |
| Xâm nhập | `none` → `suspected` → `alarm` → `acked` (sau ACK) → `none` khi khu cấm vắng đủ T giây |
| Quan sát | `ok` → `suspect` → `lost` (lỗi kéo dài 5 s) → `lost_acked` (sau ACK) → `ok` |

| Ưu tiên | Tình huống | Đèn | Còi |
| --- | --- | --- | --- |
| 1 | Đang cảnh báo xâm nhập | Đỏ nháy | Kêu |
| 2 | ESP32 mất tín hiệu từ Pi | Đỏ và vàng xen kẽ | Bíp ngắn |
| 3 | Cảnh báo quan sát chưa ACK | Vàng nháy | Nhịp chậm |
| 4 | Xâm nhập đã ACK, chờ vắng người | Đỏ sáng | Tắt |
| 5 | Mất quan sát, đã ACK | Vàng sáng | Tắt |
| 6 | Bình thường | Xanh lá | Tắt |

## Kết quả đo

Đo trên phần cứng thật. Các phép đo dài (tốc độ 45 phút, độ trễ, chạy nền, 7 kịch bản sự cố, dịch vụ) làm với **mô hình gốc** YOLO11n NCNN 320 px, cũng là mô hình Pi đang chạy. Riêng phép thử chạy khi không có Internet và phân quyền broker (08/12) làm lúc Pi chạy thử mô hình tinh chỉnh `v5_seed0`. Chi tiết, cách đo và giới hạn ở các file trong cột Nguồn; tổng hợp theo yêu cầu ở chương 3 của quyển.

| Nội dung | Kết quả | Nguồn |
| --- | --- | --- |
| Tốc độ suy luận (đo 45 phút) | 7,47 FPS trung bình, YOLO 99 ms/ảnh, CPU 74 %, cao nhất 51,1 °C, không hạ xung | PR #7, `tools/bench_pi.py` |
| Tốc độ vòng lặp `main.py` đầy đủ | 8,29 FPS; bật stream có laptop xem 8,23 FPS | [docs/do_dac/stream_fps.md](docs/do_dac/stream_fps.md) |
| Độ trễ người vào khu → đèn đỏ | 1,31 ± 0,50 s, 7/8 lượt dưới 2 s (chưa đủ chứng minh chỉ tiêu 95 %) | [docs/do_dac/do_tre.md](docs/do_dac/do_tre.md) |
| Báo động giả khi chạy liên tục | 0 lần trong 6,4 giờ | [docs/do_dac/chay_nen.md](docs/do_dac/chay_nen.md) |
| 7 kịch bản sự cố (K1, K4, K5, K7, K10, K12, K13) | 8/8 lần thử đạt | [docs/kich_ban_su_co.md](docs/kich_ban_su_co.md) |
| Tự khôi phục (systemd) | Chết: 14,2 s; treo (watchdog): 28,9 s; khởi động nguội: 65–90 s | [docs/do_dac/dich_vu.md](docs/do_dac/dich_vu.md) |
| Chạy khi không có Internet | Rút dây WAN: vẫn báo động, còi kêu, ACK được; ESP32 không mất tín hiệu Pi | [docs/do_dac/mang_noi_bo_broker.md](docs/do_dac/mang_noi_bo_broker.md) |
| Phân quyền broker | Không tài khoản bị từ chối; ESP32 không ghi được `state`, Pi không ghi được `ack` | [docs/do_dac/mang_noi_bo_broker.md](docs/do_dac/mang_noi_bo_broker.md) |
| Fine-tune vòng 1–4 (tập test) | Không vượt mô hình gốc | [docs/do_dac/mo_hinh_test.md](docs/do_dac/mo_hinh_test.md), [docs/do_dac/mo_hinh_vong2_5.md](docs/do_dac/mo_hinh_vong2_5.md) |
| Fine-tune vòng 5 (test s16, 261 người) | Trung bình 3 seed: recall 0,842 so với 0,828 của gốc nhưng mAP50 thấp hơn gốc 0,055, không đạt luật viết trước | [docs/do_dac/mo_hinh_vong2_5.md](docs/do_dac/mo_hinh_vong2_5.md) |
| Fine-tune vòng 6, vòng cuối (test s17 + s20, 425 người; mô hình khóa bằng SHA256 trước khi chụp test) | Trung bình 3 seed: recall 0,701 so với 0,791 của gốc, mAP50 0,691 so với 0,847 | dòng 14/12 trong [docs/tom_tat_trao_doi.md](docs/tom_tat_trao_doi.md) |

Kết luận về fine-tune (yêu cầu tinh chỉnh mô hình): **chưa đạt**. Không vòng nào vượt mô hình gốc theo luật viết trước (trung bình 3 seed); các seed cho kết quả rất khác nhau trên phiên mới. Hệ thống dùng **mô hình gốc** `yolo11n_ncnn_model` làm cấu hình chính thức (Pi quay về mô hình gốc từ 14/12). Quyển báo cáo chỉ trình bày vòng 6; ghi chép vòng 1–5 vẫn giữ trong `docs/`.

## Phần cứng

| Thiết bị | Vai trò |
| --- | --- |
| Raspberry Pi 4 (4 GB), tản nhiệt và quạt, nguồn 5 V 3 A | Chạy YOLO, xác định khu, giữ trạng thái, chạy broker MQTT |
| Logitech C270 (USB) | Quay 640×480, 30 fps; đặt ngang ở độ cao khoảng 1,6 m |
| Router WiFi hoặc hotspot (2,4 GHz) | Nối Pi và ESP32 vào cùng một mạng, không cần Internet |
| Bo tự thiết kế, module ESP-32S | 3 đèn (đỏ, vàng, xanh lá), còi qua transistor, 4 nút (SW1, SW4 là nút xác nhận), màn hình OLED SH1106 1,3 inch |

Chân đèn, nút, còi của bo ESP32: [hardware/sododaunoi_d.md](hardware/sododaunoi_d.md). File Gerber và sơ đồ nguyên lý: `hardware/PCB_Layout/`. File in 3D hộp trạm cảnh báo và hộp Pi: `hardware/hop_3d/v4/`.

## Cấu trúc thư mục

```
.
├── pi/                  Chương trình Python chạy trên Pi
│   ├── safecam/         camera, detector, zones, intrusion, observation, outputs,
│   │                    persistence, mqtt_client, stream, sdnotify, main
│   └── tests/           pytest, chạy được trên laptop không cần phần cứng
├── esp32/               Firmware trạm cảnh báo (PlatformIO, Arduino)
├── config/              Cấu hình YAML: camera, khu, phát hiện, MQTT, quan sát, stream
├── deploy/              Dịch vụ systemd, cấu hình Mosquitto và ACL
├── tools/               Script phụ: chụp ảnh thu dữ liệu, gộp dataset, đo hiệu năng
├── ml/                  Các vòng huấn luyện, cách chia tập và train
├── hardware/            Sơ đồ đấu nối, Gerber, sơ đồ nguyên lý bo ESP32, file in 3D hộp
├── docs/                Đề xuất, bản tin MQTT, kịch bản sự cố, số đo, quyển báo cáo và slide
├── data/                Ảnh, dataset, mô hình, log, state.json (không lên git)
├── .env.example         Mẫu file mật khẩu MQTT của Pi
└── CLAUDE.md            Bối cảnh và quy ước cho Claude Code
```

## Cài đặt

### Yêu cầu

- Raspberry Pi 4 chạy Raspberry Pi OS, Python 3, thẻ nhớ từ 32 GB.
- Laptop có Python 3 (chạy test, chụp dữ liệu) và [PlatformIO](https://platformio.org/) (nạp ESP32).
- Mô hình `yolo11n_ncnn_model/` ở gốc repo trên Pi (xuất từ `yolo11n.pt` bằng Ultralytics, `format="ncnn"`, `imgsz=320`). Muốn thử mô hình khác thì đổi `model:` trong `config/detection.yaml`. Thư mục mô hình không lên git.

### 1. Lấy mã nguồn

```bash
git clone https://github.com/trungKoiKa/Instrusion-Detect.git
cd Instrusion-Detect
```

### 2. Cài trên Pi

```bash
mkdir -p ~/tmp && export TMPDIR=~/tmp   # /tmp nằm trong RAM, không đủ chỗ cho pip
python3 -m venv .venv && source .venv/bin/activate
pip install torch torchvision --index-url https://download.pytorch.org/whl/cpu
pip install -r pi/requirements.txt
cp .env.example .env                    # rồi điền SAFECAM_MQTT_PASS
```

- Phải cài torch bản CPU trước, nếu không pip kéo theo vài GB thư viện CUDA vô dụng trên Pi.
- `requirements.txt` đã chặn `opencv-python<5` vì bản 5 không chạy được trên Pi 4.
- Sau mỗi lần `git pull`, chạy lại `pip install -r pi/requirements.txt`.

Chi tiết: [pi/README.md](pi/README.md).

### 3. Cài Mosquitto và dịch vụ safecam

Cài broker, tạo 3 tài khoản (`safecam_pi`, `safecam_esp32`, `safecam_dev`), rồi cài dịch vụ systemd để Pi cắm điện là tự chạy. Các lệnh đầy đủ: [deploy/README.md](deploy/README.md).

### 4. Nạp firmware ESP32

```bash
cd esp32
cp include/secrets.h.example include/secrets.h   # điền WiFi, IP của Pi, mật khẩu safecam_esp32
pio run -t upload                                # giữ FLASH, bấm RESET trước khi nạp
```

Bo không tự vào chế độ nạp. Cách nạp và xem log: [esp32/README.md](esp32/README.md).

## Sử dụng

**Chạy bằng dịch vụ (bình thường):**

```bash
sudo systemctl enable --now safecam             # bật và tự chạy mỗi lần khởi động
sudo journalctl -u safecam -f -o short-precise  # xem log
sudo systemctl stop safecam                     # tắt hệ thống
```

**Chạy tay (khi đo hoặc thử):** dừng dịch vụ trước, rồi từ thư mục `pi/`:

```bash
sudo systemctl stop safecam
python -u -m safecam.main
```

**Xem luồng hình:** đặt `enabled: true` trong `config/stream.yaml`, rồi trên laptop cùng WiFi mở `http://<ip-pi>:8080`.

**Xem bản tin MQTT** bằng MQTTX trên laptop, hoặc trên Pi:

```bash
mosquitto_sub -h localhost -u safecam_dev -P <mật-khẩu> -t 'safecam/#' -v
```

## Cấu hình

Mọi tham số nằm trong `config/`, không cần sửa code.

| File | Nội dung |
| --- | --- |
| `camera.yaml` | Thiết bị `/dev/v4l/by-id/...`, MJPG 640×480 30 fps, 50 Hz |
| `zones.yaml` | 3 mốc x chia 4 khu, danh sách khu cấm (mặc định khu 2, 3) |
| `detection.yaml` | Thư mục mô hình, `imgsz`, `conf`, T (`window_s`), `k_min`, `p`, `n_min` |
| `observation.yaml` | Ngưỡng độ chi tiết ảnh coi là bị che, thời gian lỗi trước khi cảnh báo |
| `mqtt.yaml` | Địa chỉ broker, tài khoản, topic, nhịp heartbeat |
| `stream.yaml` | Bật/tắt luồng hình, cổng, chất lượng JPEG |

Tham số đang dùng là giá trị tạm, chọn theo kinh nghiệm: `conf` 0,25, T = 2 s, K_min = 5, p = 0,5, `n_min` = 8. Mật khẩu MQTT để trong `.env`, không để trong file YAML.

## Bản tin MQTT

| Topic | Chiều | Nội dung |
| --- | --- | --- |
| `safecam/cam01/state` | Pi → ESP32 (retain) | Trạng thái, đèn và còi cần bật, mã sự kiện chờ ACK |
| `safecam/cam01/event` | Pi → ESP32 | Mở sự kiện mới: mã (`I3`, `O1`), loại, khu |
| `safecam/cam01/hb` | Pi → ESP32 | Heartbeat mỗi 2 giây |
| `safecam/alarm01/ack` | ESP32 → Pi | Danh sách mã sự kiện được xác nhận |
| `safecam/cam01/status`, `safecam/alarm01/status` | LWT | `online` / `offline` |

Định dạng JSON từng bản tin và ví dụ theo kịch bản: [docs/mqtt.md](docs/mqtt.md).

## Dữ liệu và huấn luyện

1. **Chụp ảnh tại hiện trường** bằng `tools/capture_frames.py`: mở camera qua `safecam.camera` nên đúng cấu hình lúc chạy thật. Phiên s01–s08 tự chụp 2 ảnh/giây trong 110 giây; từ s09 chụp bằng phím (`--manual`, tối đa 220 ảnh/phiên). Tổng cộng 20 phiên s01–s20 (s04, s18, s19 không dùng).
2. **Gán nhãn trên CVAT**, một lớp `person`, xuất định dạng YOLO. Khung nháp do mô hình YOLO vẽ sẵn rồi sửa tay từng ảnh (riêng s10 gán tay hoàn toàn).
3. **Gộp dataset** bằng `tools/build_dataset.py`: chia tập `train`, `val`, `test` **theo phiên chụp** (không chia ngẫu nhiên theo ảnh, để tránh ảnh gần giống nhau rơi vào cả train và test). Từ vòng 2 trộn thêm ảnh COCO 2017 (2–6 người, trong nhà) vào train để mô hình không quên cách tách từng người; COCO không bao giờ vào val, test.
4. **Fine-tune** từ `yolo11n.pt` ở 320 px, 1 lớp, augmentation mặc định, 3 seed; từ vòng 2 khóa xương sống (`freeze=10`). Vòng 1–4 train trên Google Colab, vòng 5, 6 trên máy thuê có GPU. Chọn mô hình trên val theo luật viết trước, chạy test một lần; xuất NCNN và chạy thử trên Pi.

Sáu vòng fine-tune, cách chia tập từng vòng và luật chọn: [ml/README.md](ml/README.md), [docs/do_dac/mo_hinh_vong2_5.md](docs/do_dac/mo_hinh_vong2_5.md).

Ảnh có người thật nên không đưa lên git và không đưa vào quyển; chỉ chụp người đã ký giấy đồng ý.

## Kiểm thử

**Test tự động** (laptop, không cần camera hay MQTT thật), chạy từ gốc repo:

```bash
pip install -r pi/requirements.txt
python -m pytest pi/tests
```

Test dùng khung giả và thời gian giả, phủ các module `zones`, `intrusion`, `observation`, `outputs`, `persistence`, `mqtt_client`, `stream`, `sdnotify`.

**Kịch bản sự cố trên phần cứng thật**: các bước thử và bảng kết quả trong [docs/kich_ban_su_co.md](docs/kich_ban_su_co.md).

## Xử lý sự cố khi chạy

| Hiện tượng | Cách kiểm tra và xử lý |
| --- | --- |
| `safecam` chết ngay khi khởi động, `signal=SEGV` | Thử nạp từng thư viện: `python -X faulthandler -c "import torch"`. Gặp ngày 25/12/2026: `torch` không nạp được, cùng lúc `dmesg` báo `EXT4-fs error`, nghi thẻ nhớ hỏng (chưa xác nhận). Sao lưu `.env` và `/etc/mosquitto` trước, sửa hoặc thay thẻ, rồi mới cài lại `torch` |
| ESP32 đỏ vàng xen kẽ | Mất tín hiệu từ Pi: xem `systemctl status safecam`, Pi và ESP32 có cùng mạng không, IP của Pi có khớp `secrets.h` không |
| Đổi router hoặc hotspot | IP của Pi có thể đổi: sửa `secrets.h` rồi nạp lại ESP32, hoặc đặt IP cố định cho Pi |
| Vừa bật Pi chưa thấy canh gác | Chờ 65–90 giây để nạp thư viện từ thẻ nhớ |

Tắt Pi bằng `sudo poweroff` rồi mới rút điện, để tránh hỏng hệ thống file trên thẻ nhớ.

## Hạn chế đã biết

- Mỗi dải dọc ứng với một hướng nhìn từ camera, không phải một ô cố định trên sàn.
- Tham số `conf`, T, K_min, p chọn theo kinh nghiệm, chưa tối ưu trên tập val.
- Fine-tune chưa vượt mô hình gốc: dữ liệu tự chụp ít (vài người, một phòng), kết quả không ổn định giữa các seed và không tổng quát được sang phiên mới; tập test mỗi vòng chỉ một, hai phiên.
- Độ trễ, chạy nền và 7 kịch bản sự cố đo khi còn chạy tay, chưa đo lại với dịch vụ systemd. Các phép thử dịch vụ mỗi phép một lần, chưa thử rút điện Pi.
- Mỗi kịch bản sự cố thử một lần; độ trễ đo 8 lượt; chạy nền một buổi 6,4 giờ. Chưa có thống kê nhiều lần.
- Không xử lý thiếu sáng và bóng tối.
- Chưa lưu ảnh bằng chứng khi cảnh báo; log chưa giới hạn dung lượng.
- Luồng hình không có mật khẩu và MQTT chưa mã hóa TLS, chỉ dùng trong mạng nội bộ có mật khẩu WiFi.
- Pi không có RTC: khởi động khi chưa có Internet thì giờ trong log có thể sai.

## Hướng phát triển

- Đo độ trễ ít nhất 59 lượt tới lúc còi kêu; thử mỗi kịch bản sự cố nhiều lần; chạy liên tục 24 giờ dưới dạng dịch vụ.
- Thu thêm dữ liệu nhiều ngày, nhiều người, nhiều phòng; gán tay hoàn toàn tập test; chỉ thay mô hình gốc khi mô hình mới vượt trên nhiều phiên test.
- Chọn tham số cửa sổ trên dữ liệu ghi tại nơi lắp đặt.
- Lưu ảnh bằng chứng, canh gác theo lịch, mã hóa MQTT bằng TLS, đặt mật khẩu cho luồng hình.
- Lắp camera nhìn chéo xuống sàn để dùng khu cấm dạng đa giác.

## Tài liệu

| Tài liệu | Nội dung |
| --- | --- |
| [docs/de_xuat_trien_khai_DATN_nhom17_12.md](docs/de_xuat_trien_khai_DATN_nhom17_12.md) | Bản đề xuất triển khai: mục tiêu, thiết kế, đánh giá, tiến độ |
| [docs/tom_tat_trao_doi.md](docs/tom_tat_trao_doi.md) | Các quyết định đã chốt và lý do |
| [docs/mqtt.md](docs/mqtt.md) | Bản tin MQTT, bảng đèn còi, chức năng nút |
| [docs/kich_ban_su_co.md](docs/kich_ban_su_co.md) | 7 kịch bản sự cố và kết quả thử |
| [docs/do_dac/](docs/do_dac/) | Số đo: độ trễ, chạy nền, FPS khi bật stream, dịch vụ, mạng nội bộ và phân quyền broker, mô hình trên tập test (vòng 1–5; vòng 6 ghi trong `tom_tat_trao_doi.md`) |
| [docs/bao_cao/](docs/bao_cao/) | Quyển báo cáo: bản chính `word/do_an_tot_nghiep_nhom_17_(2).docx` (bản nộp), ảnh gốc các hình trong `hinh/`, [slide bảo vệ](docs/bao_cao/slide/slide_bao_ve.pdf), kịch bản thuyết trình, câu hỏi phản biện |

## Nhóm thực hiện

| Thành viên | Phụ trách |
| --- | --- |
| Hoàng Trung Anh | Chương trình trên Pi, dữ liệu và huấn luyện mô hình, đo hiệu năng và độ trễ, giám sát camera |
| Nguyễn Nhật Thăng | Firmware ESP32, broker Mosquitto và bảo mật, dịch vụ systemd và watchdog, gán nhãn dữ liệu |

## Quy ước đóng góp

- Mỗi phần việc một nhánh (`feat/...`, `fix/...`, `docs/...`, `chore/...`) và một pull request vào `main`. Không xóa nhánh sau khi merge.
- Đầu mỗi phiên làm việc: `git checkout main && git pull`.
- Tên biến, hàm, file bằng tiếng Anh; comment, tài liệu và commit message bằng tiếng Việt.
- Sửa code Python thì chạy `python -m pytest pi/tests` trước khi commit.
- Không commit `.env`, `esp32/include/secrets.h`, ảnh, video, mô hình hay log (đã có trong `.gitignore`).

Đây là đồ án học tập. Dữ liệu ảnh có người thật không được công bố.
