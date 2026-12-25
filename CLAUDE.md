# CLAUDE.md – ĐATN Nhóm 17: Hệ thống phát hiện người xâm nhập

Đọc file này đầu mỗi phiên. Thiết kế đầy đủ: @docs/de_xuat_trien_khai_DATN_nhom17_12.md
Những gì đã trao đổi và lý do các quyết định: @docs/tom_tat_trao_doi.md

## Dự án
- **Trạng thái: đã bảo vệ xong (12/2026), dự án đã chốt.** Không sửa quyển, slide nếu Trung Anh không yêu cầu. Tổng kết: `README.md`.
- Đồ án tốt nghiệp PTIT, nhóm 2 người: Hoàng Trung Anh (phía Pi, mô hình, dữ liệu), Nguyễn Nhật Thăng (ESP32, giám sát camera, broker, watchdog).
- Raspberry Pi 4 + webcam Logitech C270 (USB) chạy YOLO11n NCNN, ảnh 320 px, chỉ lớp người. Pi gửi cảnh báo qua MQTT (Mosquitto chạy trên Pi) tới ESP32 bật đèn, còi, nhận nút xác nhận (ACK). Chạy trong WiFi nội bộ, không cần Internet.
- Hạn nộp quyển **16/12/2026** (dời từ 06/12, cập nhật 05/12). Mốc: 03/11 YOLO chạy trên Pi; 10/11 lõi đầu-cuối; 17/11 fine-tune lần đầu; 24/11 số liệu chương 3; 01/12 hoàn thiện báo cáo.

## Quyết định đã chốt (không tự ý đổi)
- Camera đặt ngang, cao khoảng 1,6 m. Khung hình chia **4 khu dọc**; khu của người xét theo **tâm ngang bbox**; file cấu hình chọn khu cấm. Không dùng ROI đa giác hay điểm chân.
- Báo động khi cửa sổ T giây của một khu cấm có đủ K_min lần thấy người và tỷ lệ ≥ p. Tham số giữ giá trị tạm trong `config/detection.yaml` (25/11: cắt bước chọn trên val); không bao giờ chỉnh theo test.
- **Không có chế độ canh gác (arm/disarm)**: chương trình chạy là canh gác. Arm/disarm, RTC chỉ là mở rộng.
- Hai trạng thái độc lập: xâm nhập và quan sát camera. Pi giữ trạng thái, ESP32 chỉ làm theo. Khung không quan sát được không bao giờ coi là "không có người".
- Fine-tune cho **người xa, bị che một phần, góc nhìn lạ, cúi/ngồi**. **Không làm thiếu sáng**, không chặn trần phơi sáng; camera để phơi sáng tự động, chỉ cố định MJPG 640×480 30 fps, 50 Hz.
- Dữ liệu: `tools/capture_frames.py` tự chụp 2 ảnh/giây, 8 phiên × 110 giây (~1.760 ảnh) tại hiện trường (6 phiên một ngày; s07, s08 ngày khác (29/11) chỉ dùng cho test, s08 là phiên khó ở phòng khác; mỗi phiên đổi ánh sáng và trang phục, vài giây đầu không người), lưu `data/raw/<phiên>/`. Không quay video, không `extract_frames.py`. Gán nhãn trên CVAT, **chia tập theo phiên**, đúng ba tập `train`, `val`, `test`. Vòng 1 (18/11–02/12, xong): train s01, s02, s04, s06; val s03; test s05, s07, s08; Pi giữ mô hình gốc vì fine-tune kém hơn ở ảnh nhiều người. **Vòng 2 (02/12)**: train s01, s02, s03, s05, s06 + khoảng 800 ảnh COCO 2017 (2–6 người, trong nhà); **bỏ s04**; val s07, s08; test khoảng 500 khung WiseNET (dự phòng Roboflow CCTV Indoor); thử v2a và v2b (`freeze=10`), chọn theo luật viết trước (dòng 02/12 trong `tom_tat_trao_doi.md`); mốc dừng trưa 05/12. Vòng 2 xong 03/12: `v2b_seed0` thua gốc trên WiseNET. **Vòng 3 (03/12)**: train s01, s02, s03, s05, s06, s07, s08 + 800 COCO; val s09, test s10 (hai phiên mới, chụp bằng phím ở góc cửa sổ; s10 gán tay hoàn toàn); v3 = cấu hình v2b; WiseNET chỉ tham khảo; luật chọn ở dòng 03/12 trong `tom_tat_trao_doi.md`. Vòng 3 xong 05/12: `v3_seed1` thua gốc trên test s10, Pi giữ gốc. **Vòng 4 (05/12)**: train thêm s11, s12, s13, s14 + khoảng 3.000 COCO; val s09 + s10; test **s15** (06/12 đổi: s13, s14 lệch luật nên chuyển sang train; s15 phiên mới, camera cố định, trang phục chưa có ở s01–s14, gán tay hoàn toàn; s15 chụp ở hành lang khác, ngược sáng, nhóm vẫn giữ làm test); `freeze=10`, 1 lớp, `patience=100`, 3 seed; cổng và luật chuyển Pi theo trung bình 3 seed (dòng 05/12 trong `tom_tat_trao_doi.md`); mốc dừng trưa 12/12. Vòng 4 xong 06/12: cổng val đạt sát, trung bình 3 seed thua gốc trên test s15, Pi giữ gốc. **Vòng 5 (06/12, chốt sau khi xem test s15, đổi luật "thua thì không làm vòng 5")**: train thêm **s15**; val s09 + s10; test **s16** (chụp 07/12 ở phòng có sofa, 220 ảnh, đủ điều kiện khó; nhóm cố ý đổi góc camera giữa phiên, lệch luật "camera cố định", giữ làm test, xem dòng 07/12 trong `tom_tat_trao_doi.md`); cấu hình, cổng val và luật chuyển Pi như vòng 4 (dòng 06/12 trong `tom_tat_trao_doi.md`); mốc dừng trưa 12/12. Vòng 5 xong 07/12: cổng val đạt; luật 3 seed không đạt trên test s16, **Trung Anh đổi sang trung bình 2 seed (bỏ seed 2) sau khi xem test**, đạt; **Pi chuyển sang `v5_seed0`** sau khi chạy thử (dòng 07/12 trong `tom_tat_trao_doi.md`). **Vòng 6 (14/12, vòng cuối)**: train s01, s07, s08, s11–s15 + 2.000 COCO; val s09, s10, s16; v6 khóa (SHA256) trước khi chụp test; test s17 + s20 (nhãn vẽ nháp bằng `yolo11n` rồi sửa tay); cổng val đạt nhưng trung bình 3 seed thua gốc trên test (R 0,700 so với 0,791), **PCN2 không đạt, Pi quay về mô hình gốc `yolo11n_ncnn_model`**, không làm vòng 7 (các dòng 14/12 trong `tom_tat_trao_doi.md`). COCO chỉ vào train, không bao giờ vào val/test. Augmentation để mặc định. Không script tự gán nhãn, trừ s11–s16 (06/12: gán nháp bằng `yolo11n` rồi sửa tay, script nằm trong `data/`, không lên git; s15, s16 là test, nhóm chốt dù nhãn nghiêng về mô hình gốc, xem dòng 06/12 trong `tom_tat_trao_doi.md`).
- Phạm vi đánh giá (17/11): chỉ 7 kịch bản sự cố K1, K4, K5, K7, K10, K12, K13 (23/11: mỗi kịch bản thử 1 lần trên phần cứng, K7 2 lần; chỉ ghi lần có log, mã sự kiện khớp `next_id`); chạy nền 4–6 giờ; đo độ trễ 10–15 lần (24/11, Trung Anh làm); không thí nghiệm 416 px; `freeze=10` làm trong vòng 2 (02/12).
- Đã cắt (25/11): chọn `conf`/T/K_min/p trên val, ảnh bằng chứng, log ghi vòng, `tools/calibrate_zones.py` (chỉnh khu bằng stream + `config/zones.yaml`), `tools/latency_led.py`, lưu lại log Serial K5. Quyết định Trung Anh chốt là quyết định của nhóm.

## Cấu trúc
- `pi/safecam/`: chương trình chính (camera, detector, zones, intrusion, observation, outputs, persistence, mqtt_client, stream, main). `pi/tests/`: pytest, chạy được trên laptop không cần phần cứng.
- `config/` cấu hình dùng chung · `esp32/` firmware · `tools/` script phụ · `ml/` notebook Colab · `deploy/` systemd, Mosquitto · `hardware/` PCB · `data/` không lên git.

## Môi trường
- Code viết trên laptop Windows. Pi (Raspberry Pi OS) chỉ `git pull` về để chạy; người dùng tự chạy lệnh trên Pi qua SSH, Claude không tự SSH.
- Train trên Google Colab.

## Quy ước
- Tên biến, hàm, file: tiếng Anh. Comment, docstring, tài liệu, commit message: tiếng Việt.
- Tài liệu **ngắn, dễ hiểu**; chi tiết cài đặt để trong code/README, không nhồi vào bản đề xuất.
- Không thêm tính năng ngoài đề xuất; cần thì đề xuất và chờ đồng ý.

## Git
- Đầu phiên: `git checkout main && git pull` trước khi đọc code; code trên GitHub có thể mới hơn bản trên máy.
- Không cho hai phiên cùng làm trong một thư mục; cần làm song song thì mỗi phiên một worktree riêng.
- Mỗi phần việc một nhánh (`feat/...`, `fix/...`, `docs/...`, `chore/...`) và **một PR riêng** vào `main`.
- Làm tới đâu commit tới đó. **Không xóa nhánh** sau khi merge (đồ án cần giữ lịch sử).
- **Không thêm dòng `Co-Authored-By: Claude`** hay "Generated with Claude Code" vào commit hoặc PR.
- Trước khi commit: chạy `pytest pi/tests` nếu có sửa code Python.
