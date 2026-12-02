# So sánh mô hình gốc và fine-tune trên tập test (vòng 1)

Chạy 02/12/2026 trên Google Colab (Tesla T4), Ultralytics 8.4.225, ảnh 320 px. Mục đích: kiểm tra chỉ tiêu PCN2 (recall tăng trên điều kiện khó, cảnh bình thường không giảm). Mô hình đang chạy trên Pi vẫn là mô hình gốc; mọi số liệu khác của chương 3 đều đo bằng mô hình gốc.

## Mô hình và dữ liệu

- **Gốc:** `yolo11n.pt` (học trên COCO), chỉ lấy lớp 0 (`classes=[0]`).
- **Fine-tune:** train 18/11 từ `yolo11n.pt`, 3 seed (0, 1, 2), tối đa 100 epoch, dừng sớm `patience=20`, batch 16, optimizer tự chọn AdamW lr 0,002, augmentation mặc định, Ultralytics 8.4.215, Tesla T4. `ft_seed2` có mAP50-95 trên val cao nhất nên được chọn trước khi xem test.

  | Seed | Số epoch chạy | Epoch tốt nhất | Thời gian train |
  | --- | --- | --- | --- |
  | 0 | 72 | 52 | 0,203 giờ |
  | 1 | 90 | 70 | 0,264 giờ |
  | 2 | 92 | 72 | 0,268 giờ |

- **Chia tập theo phiên:** train s01, s02, s04, s06 (864 ảnh, 839 khung, 25 ảnh nền); val s03 (219 ảnh); test s05, s07, s08 (657 ảnh, 774 khung, 1 ảnh nền).

  | Phiên test | Chỗ chụp | Ảnh | Khung | Đặc điểm |
  | --- | --- | --- | --- | --- |
  | s05 | góc cửa sổ, 17/11 | 219 | 219 | một người, đứng rõ giữa khung |
  | s07 | góc cửa sổ, 29/11 | 219 | 299 | 68 ảnh 2–3 người; người thứ hai ngồi sau bàn |
  | s08 | phòng khác, 29/11 | 219 | 256 | người xa ở khung cửa, nấp sau mép tường, 2–3 người che nhau |

## Kết quả `model.val(split="test")`

Chạy lúc 21:03 ngày 02/12 (giờ Việt Nam), mỗi mô hình mỗi tập một lần, ngưỡng mặc định của `val`. Một lần chạy trước trên CPU cho ra đúng các số này. Kết quả gốc: `runs/test/ket_qua_test.csv` trên Drive.

| Tập | Mô hình | P | R | mAP50 | mAP50-95 |
| --- | --- | --- | --- | --- | --- |
| Cả test | Gốc | 0,982 | 0,929 | 0,973 | 0,820 |
| | Fine-tune (3 seed) | 0,900 ± 0,025 | 0,838 ± 0,042 | 0,896 ± 0,016 | 0,623 ± 0,009 |
| s05 | Gốc | 0,986 | 0,998 | 1,000 | 0,784 |
| | Fine-tune (3 seed) | 1,000 ± 0,000 | 1,000 ± 0,000 | 1,000 ± 0,000 | 0,793 ± 0,011 |
| s07 | Gốc | 0,976 | 0,940 | 0,977 | 0,858 |
| | Fine-tune (3 seed) | 0,815 ± 0,065 | 0,779 ± 0,057 | 0,835 ± 0,041 | 0,545 ± 0,023 |
| s08 | Gốc | 0,953 | 0,895 | 0,945 | 0,839 |
| | Fine-tune (3 seed) | 0,920 ± 0,017 | 0,776 ± 0,049 | 0,852 ± 0,008 | 0,559 ± 0,029 |

Fine-tune ghi trung bình ± độ lệch chuẩn của 3 seed (`np.std`, như lúc báo trên val). Số từng seed:

| Seed | Tập | P | R | mAP50 | mAP50-95 |
| --- | --- | --- | --- | --- | --- |
| 0 | cả test / s05 / s07 / s08 | 0,868 / 1,000 / 0,723 / 0,909 | 0,779 / 0,999 / 0,699 / 0,706 | 0,874 / 1,000 / 0,777 / 0,841 | 0,626 / 0,790 / 0,519 / 0,583 |
| 1 | cả test / s05 / s07 / s08 | 0,902 / 0,999 / 0,866 / 0,907 | 0,872 / 1,000 / 0,819 / 0,816 | 0,907 / 1,000 / 0,869 / 0,854 | 0,633 / 0,782 / 0,574 / 0,575 |
| 2 | cả test / s05 / s07 / s08 | 0,930 / 1,000 / 0,857 / 0,945 | 0,862 / 1,000 / 0,819 / 0,805 | 0,908 / 1,000 / 0,859 / 0,860 | 0,611 / 0,808 / 0,541 / 0,518 |

## Ai bị bỏ sót lúc chạy thật (`conf` 0,25)

Đếm bằng ngưỡng `conf` 0,25 như trên Pi; một người được tính là tìm thấy nếu có khung dự đoán chồng IoU ≥ 0,5. So mô hình gốc với `ft_seed2`. "Nhỏ/xa": khung cao dưới 40% ảnh.

| Phiên | Nhóm | Số người | Gốc sót | `ft_seed2` sót |
| --- | --- | --- | --- | --- |
| s05 | 1 người | 219 | 2 | 0 |
| s07 | 1 người | 151 | 0 | 0 |
| s07 | ≥ 2 người | 148 | 14 | 35 |
| s07 | nhỏ/xa | 47 | 9 | 29 |
| s08 | 1 người | 185 | 25 | 23 |
| s08 | ≥ 2 người | 71 | 12 | 25 |
| s08 | nhỏ/xa | 7 | 4 | 7 |

Có 39 ảnh `ft_seed2` sót người mà mô hình gốc thấy, và 15 ảnh ngược lại.

## Ảnh so sánh

15 ảnh (12 ảnh `ft_seed2` sót nhiều nhất, 3 ảnh mô hình gốc sót), mỗi ảnh ghép nhãn | gốc | fine-tune, `conf` 0,25. Lưu ở `runs/test/so_sanh/` trên Drive và `data/so_sanh/`, có mặt người nên không lên git; đưa vào quyển phải làm mờ mặt.

- **Gộp nhiều người vào một khung** (s07_0112, s08_0133, s08_0177, s08_0179): fine-tune vẽ một khung lớn bao 2–3 người đứng gần nhau, hoặc bao cả người ở xa lẫn người đi ngang sát camera; mô hình gốc vẽ từng người riêng.
- **Bỏ sót người bị cắt ở mép phải** (s07_0003, 0010, 0035, 0036, 0082, 0110, 0112): người thứ hai ngồi sau bàn ở mép phải, mô hình gốc thấy, fine-tune không vẽ khung.
- **Khung rộng hơn người** (s07_0035, 0036): khung fine-tune lấn sang nền bên trái, làm giảm mAP50-95.
- **Báo nhầm ở ghế sofa** (s07_0003, 0010): fine-tune vẽ một khung ở góc dưới bên trái, chỗ không có người.
- **Chỗ fine-tune tốt hơn** (s05_0088, s05_0201): người đứng nghiêng và người ngồi xếp bằng; mô hình gốc chỉ khoanh nửa trên (IoU dưới 0,5 nên tính là sót), fine-tune khoanh đủ cả người như nhãn. Ở s07_0098 fine-tune được tính là tìm thấy nhờ một khung lớn bao hai người, không phải tách đúng từng người.

Các kiểu lỗi này khớp với tập train: gần như mỗi ảnh một người, khung cao khoảng 85% ảnh. Mô hình học thói quen "một khung to cho cả ảnh".

## Kết luận

- **PCN2 không đạt ở vòng 1.** Cảnh bình thường không giảm (s05: mAP50-95 0,793 so với 0,784), nhưng ở điều kiện khó recall giảm: s07 từ 0,940 xuống 0,779, s08 từ 0,895 xuống 0,776. Cả 3 seed đều thấp hơn gốc.
- **Chỗ thua nằm ở ảnh nhiều người.** Với ảnh một người, fine-tune sót bằng hoặc ít hơn gốc, kể cả ở phòng lạ s08 (23 so với 25). Với ảnh từ 2 người, fine-tune sót gấp khoảng 2,3 lần (60 so với 26): nó gộp nhiều người vào một khung và bỏ sót người thứ hai bị cắt ở mép.
- **Nguyên nhân hợp lý nhất:** tập train gần như mỗi ảnh một người to (839 khung / 864 ảnh), một phòng, nên mô hình học thuộc kiểu cảnh này. Val (s03) cùng kiểu nên không phát hiện được: trên val fine-tune hơn gốc (0,870 so với 0,831), trên test thì kém.
- **Cả hai mô hình cùng yếu** với người nấp sau mép tường, đứng trong khung cửa tối ở s08 (sót khoảng 10% ảnh một người).
- **Pi giữ mô hình gốc.**

## Giới hạn

- Test có 3 phiên, 2 người tham gia; s08 ở phòng khác chỗ đặt camera thật; s07 có đoạn camera bị xê dịch; s07, s08 không có đoạn không người nên không đo được báo nhầm trên ảnh nền.
- Bảng đếm bỏ sót chỉ so `ft_seed2` với gốc; nhóm "chạm mép" bị loại vì tiêu chí tính cả mép dưới (người đứng gần luôn bị cắt chân).
- Nhãn test gán bằng Automatic annotation của CVAT rồi sửa tay từng ảnh, có thể còn lệch nhỏ ở mép khung, ảnh hưởng mAP50-95 hơn recall.
