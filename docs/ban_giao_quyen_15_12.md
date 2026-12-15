# Bàn giao sửa quyển (15/12/2026)

File bản nộp: `docs/bao_cao/word/do_an_tot_nghiep (1).docx` (thư mục chính). Mở Word, **Ctrl+A rồi F9** trước khi in/xuất PDF để cập nhật mục lục và số trang.

## Đã xong

| Việc | PR |
| --- | --- |
| Header chỉ ghi "Chương n"; sửa số trang La Mã phần đầu | #99 (đã merge) |
| Gộp yêu cầu thành 4 chức năng + 4 phi chức năng, bỏ mã CN/PCN trong quyển; sửa câu chữ | #100 (đã merge) |
| Làm trên bản Word nhóm sửa tay chiều 15/12: chú thích 37 bảng chuyển xuống dưới bảng; bỏ 54 dòng "Nguồn: nhóm thực hiện/tổng hợp"; chương 1 bỏ 32 trích dẫn lặp (mỗi mục trích mỗi nguồn một lần); vẽ lại Hình 1.4 (người + xe buýt); thêm Hình 1.7 hộp neo, 1.8 NMS, 1.9 biểu đồ YOLO11 của Ultralytics; chương 2 bỏ mã K2, K3, K5, K6; 2.5.2 liệt kê 4 trạng thái trước hình; 2.5.3 đưa hình xuống sau danh sách; thêm Hình 2.7 broker và quyền tài khoản (2.6.1); viết lại đoạn khối nguồn (sửa 1,8 → 1,7 V, 0,17 W, 26 °C) và đoạn gán nhãn tập test; sửa "[6]" → Ai-Thinker, "một phong" → "một phòng", hoàn chỉnh câu "Mức 4 ảnh/giây..."; bỏ phụ lục; đánh số lại hình, dựng lại danh mục | #101 (**chưa merge**) |

Hình mới nằm trong `docs/bao_cao/hinh/` (`h1_4_phan_doan.png`, `h1_anchor.png`, `h1_nms.png`, `h1_yolo11_ultralytics.png`, `h2_broker_acl.png`); script vẽ: `tools/ve_hinh_chuong1.py`, `tools/ve_hinh_broker.py`.

## Đang dở: biểu đồ train vòng 6 (mục 3.3)

- Số liệu đã lấy từ máy Thăng, ở `data/runs_v6/v6_seed{0,1,2}/results.csv` + `args.yaml` (không lên git). Mã băm `best.pt` cả 3 seed khớp bản đã khóa 14/12.
- Không có file TensorBoard (lúc train chưa bật); muốn ảnh TensorBoard thì chuyển `results.csv` sang tfevents (`torch.utils.tensorboard.SummaryWriter`) rồi mở `tensorboard --logdir`.
- Số rút ra (val trong lúc train): mAP50-95 cao nhất ở epoch 31 (seed 0, 0,632), 62 (seed 1, 0,625), 46 (seed 2, 0,638); epoch 100 còn 0,613 / 0,615 / 0,602. Box loss của val thấp nhất đúng các epoch đó rồi tăng lại (≈1,03 → 1,12–1,15), trong khi box loss train giảm đều 1,16 → 0,68: dấu hiệu quá khớp sau khoảng epoch 30–60.
- Việc còn lại: vẽ 2 hình (loss train/val theo epoch, 3 seed; recall và mAP50-95 trên val theo epoch kèm đường ngang mô hình gốc R 0,768, mAP50-95 0,613), chèn vào 3.3.2 sau Bảng 3.6, kèm một đoạn nhận xét như trên. Hình chương 3 sau đó đánh số lại: 3.4, 3.5 mới; log chương trình chính và bản tin MQTT thành 3.6, 3.7 (sửa cả câu "Hình 3.5 ... với Hình 3.4"). Cập nhật danh mục hình.

## Còn chờ nhóm

- Merge PR #101.
- Ảnh minh chứng chương 3 (không có người trong ảnh): kết quả val/test, khung hình video đo độ trễ (vạch khu + đèn đỏ), log chạy liên tục 6,4 giờ, log 1–2 kịch bản sự cố, `systemctl status safecam` và log watchdog, ảnh thật bố trí hệ thống.
- Bản nhóm sửa tay đã bỏ Lời cam đoan, Tóm tắt, Abstract: kiểm tra mẫu Khoa có bắt buộc không.
- Đoạn giới hạn cuối 3.3.2 vẫn ghi nhãn test "có thể nghiêng về mô hình gốc"; xem có cần thống nhất với đoạn gán nhãn mới ở chương 2 không.
- Điền lớp/ngành/khóa trên bìa bản in; làm slide; viết giải trình cho thầy.
