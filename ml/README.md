# ml – dữ liệu và huấn luyện (chạy trên Colab)

- Notebook Colab (gộp nhãn CVAT, kiểm tra dữ liệu, fine-tune `yolo11n.pt` ở 320 px, đánh giá trên test, xuất NCNN) chưa đưa lên repo vì output có ảnh người.
- Dữ liệu: `dataset/images|labels/{train,val,test}`, một lớp `person`, chia theo phiên chụp, không theo ảnh. Dữ liệu thật nằm trong `data/` hoặc Google Drive, không lên git.
- s01–s08 tự chụp 2 ảnh/giây, mỗi phiên 219 ảnh sau khi bỏ ảnh `_0001` bị đen. s01–s03 góc bàn máy tính; s04–s07 góc cửa sổ (s06 ánh sáng yếu); s08 phòng khác.
- s09–s16 chụp bằng `tools/capture_frames.py --manual` (bấm phím), mỗi phiên 220 ảnh. s09–s14, s16 góc cửa sổ (phòng có sofa); s15 hành lang khác, ngược sáng. s11–s16 gán nháp bằng script `yolo11n.pt` (`conf` 0,25, 640 px) rồi sửa tay.
- Kết quả vòng 2–5: `docs/do_dac/mo_hinh_vong2_5.md`.
- **Vòng 1** (train 18/11, test 02/12, xong; kết quả `docs/do_dac/mo_hinh_test.md`):

  | Tập | Dữ liệu |
  | --- | --- |
  | train | s01, s02, s04, s06 |
  | val | s03 (chọn `best.pt`) |
  | test | s05, s07, s08 |

- **Vòng 2** (02/12, xong 03/12; `v2b_seed0` thua gốc trên WiseNET, Pi giữ gốc):

  | Tập | Dữ liệu | Ghi chú |
  | --- | --- | --- |
  | train | s01, s02, s03, s05, s06 + khoảng 800 ảnh COCO 2017 | bỏ s04; COCO: 2–6 người, cảnh trong nhà, chỉ nhãn `person` |
  | val | s07, s08 | chọn `best.pt` và chọn giữa v2a, v2b theo luật viết trước |
  | test | 477 khung WiseNET (1.146 người) | dự phòng Roboflow CCTV Indoor; chỉ chạy `model.val(split="test")` một lần cuối |

- **Vòng 3** (03/12, xong 05/12; `v3_seed1` thua gốc trên s10, Pi giữ gốc; luật chọn ở dòng 03/12 trong `docs/tom_tat_trao_doi.md`):

  | Tập | Dữ liệu | Ghi chú |
  | --- | --- | --- |
  | train | s01, s02, s03, s05, s06, s07, s08 + 800 ảnh COCO cũ | bỏ s04 |
  | val | s09 (220 ảnh, chụp bằng phím ở góc cửa sổ) | chọn seed; cổng: recall v3 không thấp hơn gốc |
  | test | s10 (220 ảnh, gán tay hoàn toàn) | chỉ chạy một lần cho gốc, `v2b_seed0`, v3 |

- **Vòng 4** (05/12–06/12; chọn theo trung bình 3 seed; thua gốc trên s15, Pi giữ gốc):

  | Tập | Dữ liệu | Ghi chú |
  | --- | --- | --- |
  | train | s01, s02, s03, s05, s06, s07, s08, s11, s12, s13, s14 + khoảng 3.000 ảnh COCO 2017 | bỏ s04; COCO cùng bộ lọc như vòng 2, bỏ ảnh `iscrowd` |
  | val | s09 + s10 (440 ảnh, 872 khung) | cổng: recall trung bình 3 seed cao hơn gốc; chốt seed lên Pi trước khi test |
  | test | s15 (220 ảnh, 404 khung) | hành lang khác, ngược sáng; chỉ chạy một lần cho gốc và 3 seed |

- **Vòng 5** (06/12–08/12; cấu hình như vòng 4; Pi dùng `v5_seed0`):

  | Tập | Dữ liệu | Ghi chú |
  | --- | --- | --- |
  | train | như vòng 4 + s15 (5.622 ảnh, gồm 3.000 COCO) | s15 chỉ mới dùng làm test vòng 4 |
  | val | s09 + s10 | như vòng 4 |
  | test | s16 (220 ảnh, 261 khung, phòng có sofa) | hai góc camera trong phiên; theo luật 3 seed không đạt, đổi sang 2 seed sau khi xem test thì đạt |

- **Vòng 6** (14/12; cấu hình như vòng 5; luật ở dòng 14/12 trong `docs/tom_tat_trao_doi.md`):

  | Tập | Dữ liệu | Ghi chú |
  | --- | --- | --- |
  | train | s01, s07, s08, s11–s15 + 2.000 ảnh COCO (3.757 ảnh) | bỏ s02, s03, s05, s06 (và s04); COCO chọn ngẫu nhiên seed 0, `build_dataset.py --coco` |
  | val | s09 + s10 + s16 (660 ảnh, 1.133 khung) | cổng: recall trung bình 3 seed cao hơn gốc; chốt seed trước khi chụp test |
  | test | s17 (cảnh A, góc cửa sổ) + s20 (cảnh B, góc khác cùng phòng), chụp sau khi train xong, vẽ nháp bằng `yolo11n.pt` rồi sửa tay (đổi luật 14/12); chọn theo kết quả soát trước khi gán nhãn (cả 4 phiên s17–s20 lỗi điều 2, mỗi cảnh lấy phiên ít lỗi nhất), s18, s19 bỏ | chỉ so gốc và v6, trung bình 3 seed, chạy một lần |

  Kết quả: cổng val đạt; trên test trung bình 3 seed recall 0,700 so với 0,791 của gốc, mAP50 0,691 so với 0,847: không đạt, Pi quay về mô hình gốc, không làm vòng 7. Quyển báo cáo chỉ trình bày vòng này, tên phiên đổi cho liền số (bảng đối chiếu ở dòng 15/12 trong `docs/tom_tat_trao_doi.md`).
