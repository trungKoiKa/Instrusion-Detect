# Fine-tune vòng 2–5: so với mô hình gốc trên tập test

03/12–08/12/2026. Tiếp theo vòng 1 (`mo_hinh_test.md`, PCN2 không đạt). Mục đích vẫn là PCN2: recall tăng ở điều kiện khó, cảnh bình thường không giảm. Nguồn: các dòng 02/12–08/12 trong `docs/tom_tat_trao_doi.md` và các file CSV ghi ở từng vòng.

Mọi số P, R, mAP50, mAP50-95 lấy bằng `model.val(..., classes=[0], imgsz=320)`. P, R ở ngưỡng có F1 cao nhất, **không phải** `conf` = 0,25 như trên Pi. Trung bình ± độ lệch chuẩn tính bằng `np.std` như vòng 1 (xem ghi chú ở vòng 5).

## Tóm tắt

| Vòng | Train thêm so với vòng trước | Val | Test | Kết quả trên test | Pi dùng |
| --- | --- | --- | --- | --- | --- |
| 1 | s01, s02, s04, s06 | s03 | s05, s07, s08 | Thua gốc ở điều kiện khó | Gốc |
| 2 | bỏ s04; thêm s03, s05 + 800 ảnh COCO | s07, s08 | 477 ảnh WiseNET | Thua gốc | Gốc |
| 3 | thêm s07, s08 | s09 | s10 | Thua gốc | Gốc |
| 4 | thêm s11–s14, COCO lên khoảng 3.000 ảnh | s09 + s10 | s15 | Thua gốc (sát) | Gốc |
| 5 | thêm s15 | s09 + s10 | s16 | Không đạt theo luật 3 seed; đạt theo 2 seed (đổi sau khi xem test) | `v5_seed0` |

COCO 2017 chỉ vào train (ảnh 2–6 người, cảnh trong nhà, chỉ nhãn `person`), để mô hình không quên cách tách từng người. Từ vòng 2 mọi mô hình dùng `freeze=10`, 1 lớp, 320 px.

## Luật chọn, viết trước khi train

- **Vòng 2:** giữa v2a (không khóa) và v2b (`freeze=10`) chọn cấu hình có mAP50-95 trung bình 3 seed trên val cao hơn; chênh ít hơn một độ lệch chuẩn thì chọn theo recall; trong cấu hình đã chọn lấy seed có mAP50-95 val cao nhất.
- **Vòng 3:** chọn seed có mAP50-95 trên val s09 cao nhất. Cổng: recall val không thấp hơn gốc. Pi chuyển khi trên test (1) recall cao hơn gốc và (2) mAP50 không thấp hơn gốc quá 0,01.
- **Vòng 4, 5:** như vòng 3 nhưng tính trên **trung bình 3 seed** (vòng 3 chọn trúng seed may mắn). Cổng: recall trung bình 3 seed trên val cao hơn gốc. Seed đưa lên Pi (mAP50-95 val cao nhất) chốt trước khi test.

## Vòng 2: thêm COCO, test trên WiseNET

- Train s01, s02, s03, s05, s06 + khoảng 800 ảnh COCO; val s07, s08; test 477 khung hình WiseNET (CC0, camera trong nhà, 1.146 người). Train 03/12 0:29–3:12 trên Colab T4.
- Val: v2a mAP50-95 0,809 ± 0,006, R 0,910; v2b 0,804 ± 0,008, R 0,930. Chênh 0,005 nhỏ hơn một độ lệch chuẩn nên chọn v2b theo recall, seed 0 (`v2b_seed0`).
- Val riêng từng phiên (R / mAP50-95): `v2b_seed0` s07 0,936 / 0,829, s08 0,914 / 0,796; gốc s07 0,940 / 0,858, s08 0,895 / 0,839.

| Test WiseNET | P | R | mAP50 | mAP50-95 |
| --- | --- | --- | --- | --- |
| Gốc | 0,720 | 0,587 | 0,619 | 0,236 |
| `ft_seed2` (vòng 1) | 0,178 | 0,029 | 0,014 | 0,005 |
| `v2b_seed0` | 0,757 | 0,514 | 0,573 | 0,205 |

**Không đạt.** Trộn COCO sửa được lỗi "quên" của vòng 1 (mAP50 từ 0,014 lên 0,573) nhưng chưa vượt gốc ở cảnh lạ: một nửa số người trong WiseNET cao dưới 20% ảnh, camera nhìn từ trên xuống.

## Vòng 3: chụp thêm s09, s10 tại hiện trường

- Train thêm s07, s08: 1.522 ảnh + 800 COCO = 2.322 ảnh. Val s09 (220 ảnh, 354 khung); test s10 (220 ảnh, 518 khung, **gán tay hoàn toàn**). Chụp 05/12 bằng `capture_frames.py --manual`. `patience` đổi 20 → 100 trước khi train.

| Val s09 | P | R | mAP50 | mAP50-95 |
| --- | --- | --- | --- | --- |
| Gốc | 0,944 | 0,734 | 0,842 | 0,574 |
| `v2b_seed0` | 0,829 | 0,644 | 0,724 | 0,478 |
| v3 seed 0 | 0,893 | 0,720 | 0,844 | 0,533 |
| v3 seed 1 | 0,858 | 0,837 | 0,890 | 0,561 |
| v3 seed 2 | 0,896 | 0,703 | 0,814 | 0,550 |
| v3 trung bình | | 0,753 ± 0,060 | | 0,548 ± 0,012 |

Chọn `v3_seed1`; cổng đạt (R 0,837 ≥ 0,734).

| Test s10 | P | R | mAP50 | mAP50-95 |
| --- | --- | --- | --- | --- |
| Gốc | 0,850 | 0,780 | 0,845 | 0,632 |
| `v2b_seed0` | 0,908 | 0,708 | 0,815 | 0,576 |
| `v3_seed1` | 0,882 | 0,653 | 0,787 | 0,547 |

**Không đạt cả hai điều kiện.** Recall của seed 1 trên val cao bất thường so với hai seed kia; chọn seed tốt nhất trên một tập 220 ảnh là chọn trúng seed may mắn (R từ 0,837 ở val xuống 0,653 ở test). Vì vậy vòng 4 chọn theo trung bình 3 seed.

## Vòng 4: thêm s11–s14 và COCO

- Train s01, s02, s03, s05, s06, s07, s08, s11–s14 + khoảng 3.000 COCO. Val s09 + s10 (440 ảnh, 872 khung); test s15 (220 ảnh, 404 khung).
- s11–s14 (880 ảnh, 1.075 khung, 33 ảnh không người) và s15 gán nháp bằng script `yolo11n.pt` (`conf` 0,25, 640 px) rồi sửa tay từng ảnh.
- Seed 0, 1 train trên Colab T4; seed 2 train epoch 1–87 trên T4, epoch 88–100 (`resume=True`) trên máy thuê RTX 5060 Ti (PyTorch 2.11.0+cu128, Ultralytics 8.4.228).

| Mô hình | Val s09 + s10 (P / R / mAP50 / mAP50-95) | Test s15 (P / R / mAP50 / mAP50-95) |
| --- | --- | --- |
| Gốc | 0,884 / 0,756 / 0,841 / 0,606 | 0,980 / 0,896 / 0,962 / 0,821 |
| Seed 0 | 0,923 / 0,782 / 0,882 / 0,632 | 0,968 / 0,894 / 0,957 / 0,785 |
| Seed 1 | 0,916 / 0,749 / 0,877 / 0,632 | 0,962 / 0,881 / 0,937 / 0,746 |
| Seed 2 (chốt) | 0,934 / 0,772 / 0,882 / 0,634 | 0,974 / 0,891 / 0,953 / 0,779 |
| Trung bình 3 seed | 0,924 ± 0,007 / 0,768 ± 0,014 / 0,880 ± 0,002 / 0,633 ± 0,001 | 0,968 ± 0,005 / 0,889 ± 0,006 / 0,949 ± 0,009 / 0,770 ± 0,017 |

Cổng val đạt sát (R 0,768 > 0,756, chênh nhỏ hơn dao động khoảng ±0,02). **Test không đạt cả hai điều kiện** (R 0,889 < 0,896; mAP50 thấp hơn gốc 0,013 > 0,01). Recall coi như ngang gốc; v4 thua rõ ở mAP50-95 (0,770 so với 0,821). s15 ở hành lang khác, ngược sáng, và nhãn vẽ nháp bằng `yolo11n`: hai lệch này đều bất lợi cho v4, nên kết quả không chứng minh fine-tune kém tại hiện trường.

## Vòng 5: thêm s15, test s16 tại phòng đặt camera

- Train thêm s15: 5.622 ảnh (3.000 COCO). Val s09 + s10; test s16 (220 ảnh, 261 khung, chụp 07/12 18:41–18:43, phòng có sofa). Nhãn s16 vẽ nháp bằng `yolo11n` rồi sửa tay.
- Cả 3 seed train 100 epoch trên máy thuê RTX 5060 Ti, mỗi seed khoảng 1.530 giây; epoch tốt nhất: seed 0 là 47, seed 1 là 62, seed 2 là 34.

| Mô hình | Val s09 + s10 (P / R / mAP50 / mAP50-95) | Test s16 (P / R / mAP50 / mAP50-95) |
| --- | --- | --- |
| Gốc | 0,884 / 0,756 / 0,841 / 0,606 | 0,864 / 0,828 / 0,891 / 0,659 |
| Seed 0 (chốt) | 0,939 / 0,818 / 0,898 / 0,648 | 0,894 / 0,874 / 0,915 / 0,544 |
| Seed 1 | 0,922 / 0,764 / 0,864 / 0,639 | 0,854 / 0,850 / 0,899 / 0,563 |
| Seed 2 | 0,923 / 0,772 / 0,880 / 0,631 | 0,639 / 0,801 / 0,693 / 0,408 |
| Trung bình 3 seed | 0,928 ± 0,008 / 0,785 ± 0,024 / 0,881 ± 0,014 / 0,639 ± 0,007 | 0,796 ± 0,112 / 0,842 ± 0,030 / 0,836 ± 0,101 / 0,505 ± 0,069 |
| Trung bình seed 0, 1 | – | 0,874 ± 0,020 / 0,862 ± 0,012 / 0,907 ± 0,008 / 0,554 ± 0,010 |

Ghi chú: `tom_tat_trao_doi.md` (dòng 07/12) ghi độ lệch chuẩn vòng 5 theo công thức mẫu (chia n − 1): val ± 0,010 / 0,029 / 0,017 / 0,009; test 3 seed ± 0,137 / 0,037 / 0,124 / 0,085; test 2 seed ± 0,028 / 0,017 / 0,011 / 0,013. Trung bình như nhau; bảng trên dùng `np.std` cho cùng cách với vòng 1–4.

- Cổng val đạt, cả 3 seed có recall cao hơn gốc. Seed đưa lên Pi chốt trước khi test: `v5_seed0`.
- **Theo luật viết trước (trung bình 3 seed): không đạt**, mAP50 thấp hơn gốc 0,055.
- **Đổi luật sau khi xem test:** Trung Anh chốt tính trung bình seed 0, 1, bỏ seed 2. Theo cách này đạt cả hai điều kiện: R 0,862 > 0,828; mAP50 0,907 ≥ 0,881.
- Seed 2 bình thường trên val nhưng báo nhầm nhiều ở s16 (P 0,639): fine-tune chưa ổn định giữa các seed ở cảnh mới.
- mAP50-95 của `v5_seed0` thấp hơn gốc (0,544 so với 0,659): khung kém khít, một phần do nhãn s16 vẽ nháp bằng `yolo11n`. Khu xét theo tâm ngang bbox nên khung kém khít ít ảnh hưởng tới báo động.

## Chạy thử `v5_seed0` trên Pi (07/12–08/12)

- Xuất NCNN trên Pi: Ultralytics 8.4.194, NCNN 1.0.20261020, PNNX 20260526; đầu ra `(1, 5, 2100)`, `names {0: 'person'}`. PR #59 đổi `config/detection.yaml` sang `v5_seed0_ncnn_model`, giữ `yolo11n_ncnn_model` để quay về.
- Tốc độ, cùng phần mềm, 50 lần trên ảnh 640×480:

  | Mô hình | FPS | Suy luận |
  | --- | --- | --- |
  | Gốc | 10,17 | 91,6 ms |
  | `v5_seed0` | 10,72 | 86,9 ms |

  Trong dịch vụ khoảng 6,8–8,3 FPS. Hai mô hình nhanh như nhau; mức tăng so với 8,3 FPS ngày 25/11 là do phần mềm trên Pi mới hơn. Con số 16,6 FPS trong log không phải tốc độ mô hình: `main.py` đếm cả ảnh bị che hoặc quá tối, là ảnh bỏ qua YOLO.
- Thử 08/12 (log `journalctl`): khung trống và đi ở khu 0, 1 không có `alarm`, chỉ `suspected` 2–4 giây rồi `none`; vào khu 2 → `alarm` I81, ACK, `none`; ngồi sau sofa, cúi, đứng xa trong khu cấm đều báo (I82, I83, I84; I85, I86 là thử lại); ngồi ở khu 0, 1 không báo. `lost` O24 (lúc dịch vụ khởi động lại) và O25 (người đứng sát camera), ACK đúng.
- Nhóm giữ `v5_seed0` trên Pi.

## Kết luận

- **PCN2 đạt ở vòng 5, có điều kiện.** Trên test s16, recall trung bình hai seed tăng từ 0,828 lên 0,862 và mAP50 từ 0,891 lên 0,907. Theo luật viết trước (trung bình ba seed) thì không đạt, và mAP50-95 giảm (khung kém khít).
- Vòng 1–4 không vượt gốc trên test. Lỗi chính của vòng 1 (gộp nhiều người vào một khung, quên cảnh lạ) được sửa dần bằng COCO và dữ liệu hiện trường nhiều người; từ vòng 4 recall đã ngang gốc.
- Chọn seed tốt nhất trên một tập val nhỏ dễ chọn trúng seed may mắn (vòng 3); kết quả giữa các seed còn dao động lớn (vòng 5 seed 2).

## Giới hạn (phải ghi trong quyển)

- Vòng 3, 4, 5 đều được thiết kế **sau khi đã xem test** vòng trước. Vòng 5 làm dù luật 05/12 ghi "thua ở test thì dừng, không làm vòng 5". Thêm vòng sau khi thấy test thua làm tăng khả năng có một vòng "thắng" do may.
- Vòng 5 đổi luật 3 seed → 2 seed sau khi xem test; đây là chọn theo test, đúng điều luật trung bình 3 seed muốn chặn.
- Lệch luật của từng tập test:
  - s10: camera xoay nhiều góc; cùng trang phục với s09 (val); không có đoạn không người; chụp sau mốc.
  - s15: hành lang khác, ngược sáng; nhãn vẽ nháp bằng `yolo11n` (nghiêng về gốc).
  - s16: nhóm cố ý đổi góc camera giữa phiên (ảnh 2–94 và 95–220 hai góc); nhãn vẽ nháp bằng `yolo11n`; áo phông trắng có thể trùng s15 (nay ở train).
- Mỗi tập test chỉ một phiên khoảng 220 ảnh: recall dao động khoảng ±0,02.
- Chụp bằng `--manual` (bấm phím) nên người chụp chọn lúc bấm, ảnh có thể nghiêng về cảnh dễ.
- Chưa chạy nền với `v5_seed0`: chưa có số báo động giả mỗi giờ cho v5 (0 lần trong 6,4 giờ là của mô hình gốc). Thử trên Pi mỗi bước 1–2 lần, chưa thống kê.
- Vòng 4 seed 2 train trên hai máy nên không lặp lại y hệt được.
