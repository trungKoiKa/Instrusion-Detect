# tools

- `capture_frames.py`: tự chụp ảnh từ C270 để gán nhãn, `--session s01` (mỗi lần chạy một phiên), mặc định 110 giây × 2 ảnh/giây. Ảnh lưu `data/raw/<phiên>/<phiên>_0001.jpg`; không ghi đè phiên đã có.
- `build_dataset.py`: gộp ảnh `data/raw` và nhãn CVAT `data/labels_cvat/*.zip` thành `data/dataset/{images,labels}/{train,val,test}` + `data.yaml`, nén thành `data/dataset.zip` để tải lên Drive. Chia theo phiên (bảng trong `ml/README.md`); ảnh đã xóa khỏi `data/raw` thì bỏ nhãn; ảnh chưa có nhãn thì dừng.
- `bench_pi.py`: đo FPS, CPU, RAM, nhiệt độ, `get_throttled` trong 30–60 phút.
- `bench_report.py`: tóm tắt file CSV của `bench_pi.py` và vẽ biểu đồ cho báo cáo.
- `measure_detail.py`: đo độ chi tiết ảnh (dùng chọn ngưỡng phát hiện camera bị che).
- `ve_hinh_chuong1.py`: vẽ Hình 1.4 (phân đoạn), hộp neo, NMS và biểu đồ YOLO11 cho chương 1 (`docs/bao_cao/hinh/`).
- `ve_hinh_train_v6.py`: vẽ biểu đồ huấn luyện vòng 6 nền trắng từ `results.csv` (bản dự phòng của Hình 3.6, 3.7 dạng TensorBoard).
- `docx_to_md.py`: xuất quyển báo cáo Word sang Markdown để tham chiếu (`docs/bao_cao/do_an_tot_nghiep.md`), không sửa tay file xuất ra.
