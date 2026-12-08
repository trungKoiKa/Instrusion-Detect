# Bản nháp quyển báo cáo

Bản nháp từng chương viết bằng Markdown, xuất ra Word để nhóm sửa tiếp. Mục lục và người viết từng mục: `../muc_luc_bao_cao.md`.

- `viet_tat.md`: Danh mục ký hiệu và chữ viết tắt (phần đầu, trước Lời mở đầu).
- `mo_dau.md`: Lời mở đầu.
- `chuong_1.md`: chương 1, tổng quan và cơ sở lý thuyết.
- `chuong_2.md`: chương 2, thiết kế hệ thống.
- `chuong_3.md`: chương 3, triển khai và đánh giá. Mục nào chưa có số liệu thì để trống, ghi rõ còn thiếu gì.
- `ket_luan.md`: Kết luận chung (sau chương 3).
- `dao_duc.md`: Trách nhiệm đạo đức nghề nghiệp (đặt sau Kết luận, trước Tài liệu tham khảo).
- `tai_lieu_tham_khao.md`: 5 tài liệu tham khảo của đề cương và các chỗ đã trích.
- `word/`: file .docx xuất từ các file trên. **Khi đã sửa trên Word thì file Word là bản chính**, không xuất đè lên nữa.
- `word/quyen_bao_cao.docx`, `quyen_bao_cao.pdf` (08/12): cả quyển ghép từ các file Word trên, có mục lục, danh mục hình, danh mục bảng, tài liệu tham khảo; phần đầu đánh số La Mã, từ Lời mở đầu đánh số Ả Rập. Chưa có bìa, trang lót, đề cương, bảng phân công, lời cảm ơn. Sửa một chương thì phải ghép lại; trên Word bấm Ctrl+A rồi F9 để cập nhật số trang.

## Quy ước trong bản nháp

- `[cần bổ sung: ...]`: chỗ còn thiếu số liệu, ảnh hoặc thông tin. Trên Word các chỗ này được tô vàng để dễ tìm. Không tự điền số khi chưa đo.
- `[1]` đến `[5]`: trích dẫn, chỉ dùng 5 tài liệu trong đề cương, ở mức vừa đủ. Không trích nguồn ngoài đề cương.
- `![Hình 2.1: ...](hinh/...)`: hình. Chưa có file hình thì trên Word hiện một khung ghi "Chèn hình", kèm mô tả cần vẽ gì.
- Xưng "nhóm". Số thập phân dùng dấu phẩy (0,5), số liệu lấy từ `docs/kich_ban_su_co.md`, `docs/do_dac/`, `docs/tom_tat_trao_doi.md` và code trên `main`.
