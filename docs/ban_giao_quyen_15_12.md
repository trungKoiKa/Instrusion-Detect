# Bàn giao sửa quyển (15/12/2026)

File bản nộp: `docs/bao_cao/word/do_an_tot_nghiep_nhom_17_(2).docx` (thư mục chính). Mở Word, **Ctrl+A rồi F9** trước khi in/xuất PDF để cập nhật mục lục và số trang.

## Đã xong

| Việc | PR |
| --- | --- |
| Header chỉ ghi "Chương n"; sửa số trang La Mã phần đầu | #99 (đã merge) |
| Gộp yêu cầu thành 4 chức năng + 4 phi chức năng, bỏ mã CN/PCN trong quyển; sửa câu chữ | #100 (đã merge) |
| Làm trên bản Word nhóm sửa tay chiều 15/12: chú thích 37 bảng chuyển xuống dưới bảng; bỏ 54 dòng "Nguồn: nhóm thực hiện/tổng hợp"; chương 1 bỏ 32 trích dẫn lặp (mỗi mục trích mỗi nguồn một lần); vẽ lại Hình 1.4 (người + xe buýt); thêm Hình 1.7 hộp neo, 1.8 NMS, 1.9 biểu đồ YOLO11 của Ultralytics; chương 2 bỏ mã K2, K3, K5, K6; 2.5.2 liệt kê 4 trạng thái trước hình; 2.5.3 đưa hình xuống sau danh sách; thêm Hình 2.7 broker và quyền tài khoản (2.6.1); viết lại đoạn khối nguồn (sửa 1,8 → 1,7 V, 0,17 W, 26 °C) và đoạn gán nhãn tập test; sửa "[6]" → Ai-Thinker, "một phong" → "một phòng", hoàn chỉnh câu "Mức 4 ảnh/giây..."; bỏ phụ lục; đánh số lại hình, dựng lại danh mục | #101 (đã merge) |
| Biểu đồ train vòng 6: thêm Hình 3.4 (box loss train, val) và Hình 3.5 (recall, mAP50-95 trên val) kèm nhận xét vào 3.3.2; log chương trình chính và bản tin MQTT thành Hình 3.6, 3.7; cập nhật danh mục hình | #103 (đã merge) |
| Dựng lại mục lục (chương 3 còn tên mục cũ), điền số trang cho mục lục và hai danh mục; xóa dòng thừa "Hình 2.10 ... OLED 49" sau danh mục hình (dòng này chiếm riêng trang 1, làm Lời mở đầu bắt đầu ở trang 2) | #104 (đã merge) |
| Viết lại phần nhận xét Hình 3.4, 3.5 ở 3.3.2 theo lối diễn giải: giải thích box loss, so box loss trên val bằng trung bình từng giai đoạn (epoch 31–60: 1,09; 1,11; 1,09; 10 epoch cuối: 1,14; 1,15; 1,16) | #105 (đã merge) |
| Thăng sửa tay quyển (rút gọn kết luận chương 1, 3 và phần đạo đức nghề nghiệp, bỏ một số câu dẫn hình, bảng); 2.7.4 chuyển câu dẫn Hình 2.17, Bảng 2.17 xuống ngay dưới hình và trước bảng; mục 2.7 sửa theo firmware đang chạy (màn OLED 1,3 inch SH1106, vẽ lại khoảng 8 lần/giây, hai trang màn hình, giữ SW4 0,6 giây để chuyển trang, Hình 2.16 đủ chín bước), chú thích Hình 2.13 đặt dưới cả ba phần, bỏ ký hiệu tA, tB | nhánh `docs/oled-va-sua-quyen` |

Hình mới nằm trong `docs/bao_cao/hinh/` (`h1_4_phan_doan.png`, `h1_anchor.png`, `h1_nms.png`, `h1_yolo11_ultralytics.png`, `h2_broker_acl.png`); script vẽ: `tools/ve_hinh_chuong1.py`, `tools/ve_hinh_broker.py`.

## Biểu đồ train vòng 6 (mục 3.3.2, đã xong)

- **Quyển dùng ảnh chụp TensorBoard** (Thăng chốt): `hinh/h3_tb_loss_v6.png`, `hinh/h3_tb_val_v6.png`. Lúc train chưa bật TensorBoard nên log được chuyển từ `results.csv` của 3 seed (giá trị giữ nguyên), mở với smoothing 0 và tắt "Ignore outliers". Nếu hội đồng hỏi thì trả lời đúng như vậy.
- Bản vẽ nền trắng có đường mô hình gốc để dự phòng hoặc làm slide: `hinh/h3_train_loss_v6.png`, `hinh/h3_train_val_v6.png`, vẽ lại bằng `python tools/ve_hinh_train_v6.py <thư mục chứa v6_seed0..2> docs/bao_cao/hinh`.
- `results.csv` ở `data/runs_v6/` (máy Trung Anh) hoặc `data/runs_v6_tai/runs_v6/` (máy Thăng), không lên git.
- Box loss của train rơi từ 0,83 xuống 0,71 ở epoch 91 do `close_mosaic=10`, không phải giảm đều như ghi chép trước. Số epoch có mAP50-95 trên val cao hơn mô hình gốc: 30, 18, 20 trong 100 (seed 0, 1, 2).

## Còn chờ nhóm

- Merge nhánh `docs/oled-va-sua-quyen`.
- Hình 1.2, 2.2, 2.3, 2.16 và Bảng 1.1, 1.2, 2.1, 2.3, 2.4, 2.6, 3.12 chưa được nhắc số trong lời văn (Thăng chốt: để nguyên).
- Ảnh minh chứng chương 3 (không có người trong ảnh): kết quả val/test, khung hình video đo độ trễ (vạch khu + đèn đỏ), log chạy liên tục 6,4 giờ, log 1–2 kịch bản sự cố, `systemctl status safecam` và log watchdog, ảnh thật bố trí hệ thống.
- Bản nhóm sửa tay đã bỏ Lời cam đoan, Tóm tắt, Abstract: kiểm tra mẫu Khoa có bắt buộc không.
- Đoạn giới hạn cuối 3.3.2 vẫn ghi nhãn test "có thể nghiêng về mô hình gốc"; xem có cần thống nhất với đoạn gán nhãn mới ở chương 2 không.
- Điền lớp/ngành/khóa trên bìa bản in; làm slide; viết giải trình cho thầy.
