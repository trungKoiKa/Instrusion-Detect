# ml – dữ liệu và huấn luyện (chạy trên Colab)

- `notebooks/`: một notebook: gộp nhãn CVAT, kiểm tra dữ liệu, fine-tune `yolo11n.pt` ở 320 px (augmentation mặc định), đánh giá gốc và fine-tune trên test, xuất NCNN.
- Dữ liệu: `dataset/images|labels/{train,val,test}`, một lớp `person`, chia theo phiên chụp, không theo ảnh. Dữ liệu thật nằm trong `data/` hoặc Google Drive, không lên git.
- Mỗi phiên 219 ảnh sau khi bỏ ảnh `_0001` bị đen. s01–s03 góc bàn máy tính; s04–s07 góc cửa sổ (s06 ánh sáng yếu); s08 phòng khác.
- **Vòng 1** (train 18/11, test 02/12, xong; kết quả `docs/do_dac/mo_hinh_test.md`):

  | Tập | Dữ liệu |
  | --- | --- |
  | train | s01, s02, s04, s06 |
  | val | s03 (chọn `best.pt`) |
  | test | s05, s07, s08 |

- **Vòng 2** (02/12, xong 03/12; `v2b_seed0` thua gốc trên WiseNET):

  | Tập | Dữ liệu | Ghi chú |
  | --- | --- | --- |
  | train | s01, s02, s03, s05, s06 + khoảng 800 ảnh COCO 2017 | bỏ s04; COCO: 2–6 người, cảnh trong nhà, chỉ nhãn `person` |
  | val | s07, s08 | chọn `best.pt` và chọn giữa v2a, v2b theo luật viết trước |
  | test | khoảng 500 khung WiseNET | dự phòng Roboflow CCTV Indoor; chỉ chạy `model.val(split="test")` một lần cuối |

- **Vòng 3** (03/12; luật chọn ở dòng 03/12 trong `docs/tom_tat_trao_doi.md`):

  | Tập | Dữ liệu | Ghi chú |
  | --- | --- | --- |
  | train | s01, s02, s03, s05, s06, s07, s08 + 800 ảnh COCO cũ | bỏ s04 |
  | val | s09 (220 ảnh, chụp bằng phím ở góc cửa sổ) | chọn seed; cổng: recall v3 không thấp hơn gốc |
  | test | s10 (220 ảnh, gán tay hoàn toàn) | chỉ chạy một lần cho gốc, `v2b_seed0`, v3 |
