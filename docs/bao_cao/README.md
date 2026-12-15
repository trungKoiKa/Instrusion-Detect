# Quyển báo cáo

- `word/do_an_tot_nghiep_nhom_17_(2).docx`: **bản chính** của quyển, cũng là bản nộp, nhóm sửa trực tiếp trên Word. Gồm danh mục ký hiệu và chữ viết tắt, danh mục hình, danh mục bảng, Lời mở đầu, chương 1–3, Kết luận, Trách nhiệm đạo đức nghề nghiệp, Tài liệu tham khảo. Đầu quyển có bìa, trang lót (một section riêng, không đánh số trang) và lời cảm ơn (trang i). Đề cương và bảng phân công có chữ ký không nằm trong file: nhóm đóng bản in đã ký vào sau trang lót khi in quyển. Khi sửa trang lót phải giữ dấu ngắt section ở cuối trang (bật ¶ để thấy "Section Break").
- Sửa Word xong thì bấm Ctrl+A rồi F9 để cập nhật mục lục, danh mục hình, bảng và số trang. Bản PDF nhóm tự xuất từ Word khi cần, không để trên git.
- `do_an_tot_nghiep.md`: toàn bộ chữ và bảng của quyển ở dạng Markdown, xuất tự động từ file Word, **không sửa tay**. Dùng để đọc trên GitHub, tìm kiếm và xem `git diff` giữa các lần sửa; không có hình (chỉ có chú thích hình), không có mục lục. Sửa Word xong thì xuất lại: `python tools/docx_to_md.py "docs/bao_cao/word/do_an_tot_nghiep_nhom_17_(2).docx" docs/bao_cao/do_an_tot_nghiep.md`.
- `hinh/`: ảnh gốc các hình trong quyển (đã chèn sẵn vào file Word), dùng lại khi làm slide.
- `slide/slide_bao_ve.pptx`: slide bảo vệ (20 slide, khoảng 15 phút), nhóm sửa trực tiếp trên PowerPoint; mỗi slide có ghi chú người nói ([Trung Anh] hoặc [Thăng]) trong phần Notes. `slide/slide_bao_ve.pdf` là bản PDF dự phòng khi trình chiếu; sửa slide xong thì xuất lại PDF. Slide không có ảnh người, số liệu lấy từ quyển.
- `cau_hoi_phan_bien.md`: câu hỏi hội đồng có thể hỏi kèm gợi ý trả lời, mục trong quyển và người trả lời; câu đánh dấu (★) tập trước.

Các bản nháp Markdown và Word từng chương trước đây đã bỏ (09/12) vì không còn cập nhật theo bản chính. Bản cũ `word/quyen_bao_cao.docx` và `quyen_bao_cao.pdf` bỏ ngày 15/12, thay bằng file nộp ở trên. Xem lại trong lịch sử git nếu cần.

## Quy ước

- Trích dẫn chỉ dùng 5 tài liệu trong đề cương, ký hiệu `[1]` đến `[5]`.
- Xưng "nhóm". Số thập phân dùng dấu phẩy (0,5). Số liệu lấy từ `docs/kich_ban_su_co.md`, `docs/do_dac/`, `docs/tom_tat_trao_doi.md` và code trên `main`.
- Kịch bản sự cố trong quyển đánh số lại K1–K7 theo thứ tự (K4 cũ thành K2, K5 thành K3, K7 thành K4, K10 thành K5, K12 thành K6, K13 thành K7); các tài liệu khác trong `docs/` vẫn dùng số cũ.
