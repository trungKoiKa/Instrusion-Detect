# docs

- `de_xuat_trien_khai_DATN_nhom17_12.md`: bản đề xuất triển khai (đọc file này).
- `tom_tat_trao_doi.md`: tóm tắt các câu hỏi, giải thích và quyết định khi trao đổi với Claude.
- `mqtt.md`: bản tin MQTT giữa Pi và ESP32, bảng đèn còi, chức năng nút (chốt 19/11).
- `kich_ban_su_co.md`: các bước thử 7 kịch bản sự cố và bảng ghi kết quả.
- `bao_cao/`: quyển báo cáo (bản chính Word, bản PDF, ảnh gốc các hình), xem `bao_cao/README.md`.
- `do_dac/`: số đo trên phần cứng và kết quả mô hình:
  - `stream_fps.md`: FPS của `main.py` khi bật, tắt luồng hình.
  - `do_tre.md`: độ trễ từ lúc người vào khu tới lúc đèn đỏ.
  - `chay_nen.md`: chạy liên tục 6,4 giờ, báo động giả.
  - `dich_vu.md`: dịch vụ systemd, tự chạy lại, watchdog.
  - `mang_noi_bo_broker.md`: chạy khi không có Internet, phân quyền broker (thử với `v5_seed0`).
  - `mo_hinh_test.md`: fine-tune vòng 1 trên tập test.
  - `mo_hinh_vong2_5.md`: fine-tune vòng 2–5, luật chọn và chạy thử `v5_seed0` trên Pi.
  - Vòng 6 (vòng cuối, cũng là vòng duy nhất trình bày trong quyển): luật và kết quả ghi ở các dòng 14/12, 15/12 trong `tom_tat_trao_doi.md`.
