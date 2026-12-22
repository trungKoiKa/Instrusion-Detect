# Quyển báo cáo

- `word/do_an_tot_nghiep_nhom_17_(2).docx`: **bản chính** của quyển, cũng là bản nộp, nhóm sửa trực tiếp trên Word. Gồm danh mục ký hiệu và chữ viết tắt, danh mục hình, danh mục bảng, Lời mở đầu, chương 1–3, Kết luận, Trách nhiệm đạo đức nghề nghiệp, Tài liệu tham khảo. Đầu quyển có bìa, trang lót (một section riêng, không đánh số trang) và lời cảm ơn (trang i). Đề cương và bảng phân công có chữ ký không nằm trong file: nhóm đóng bản in đã ký vào sau trang lót khi in quyển. Khi sửa trang lót phải giữ dấu ngắt section ở cuối trang (bật ¶ để thấy "Section Break").
- Sửa Word xong thì bấm Ctrl+A rồi F9 để cập nhật mục lục, danh mục hình, bảng và số trang. Bản PDF nhóm tự xuất từ Word khi cần, không để trên git.
- `do_an_tot_nghiep.md`: toàn bộ chữ và bảng của quyển ở dạng Markdown, xuất tự động từ file Word, **không sửa tay**. Dùng để đọc trên GitHub, tìm kiếm và xem `git diff` giữa các lần sửa; không có hình (chỉ có chú thích hình), không có mục lục. Sửa Word xong thì xuất lại: `python tools/docx_to_md.py "docs/bao_cao/word/do_an_tot_nghiep_nhom_17_(2).docx" docs/bao_cao/do_an_tot_nghiep.md`.
- `hinh/`: ảnh gốc các hình trong quyển (đã chèn sẵn vào file Word), dùng lại khi làm slide.
- `slide/slide_bao_ve_v2.pptx` (và bản PDF): slide bảo vệ làm lại ngày 22/12, 23 slide, đánh số mục 1.1–4, ít chữ, có trang nội dung, tài liệu tham khảo và cảm ơn; phần Notes có lời người nói. Bản `slide_bao_ve.pptx` ngày 20/12 giữ lại để đối chiếu.
- `slide/kich_ban_thuyet_trinh.docx` (và bản PDF): kịch bản nói cho slide v2, tối đa 15 phút (ước tính khoảng 13 phút 15 giây). Thăng nói slide 1–13, Trung Anh nói slide 14–23; có câu cần thuộc, cách phát âm, slide trọng tâm và slide nói nhanh. Lời nói này đã chép vào Notes của slide v2.
- `slide/slide_bao_ve.pptx`: slide bảo vệ (20 slide, khoảng 15 phút), nhóm sửa trực tiếp trên PowerPoint; mỗi slide có ghi chú người nói ([Trung Anh] hoặc [Thăng]) trong phần Notes. `slide/slide_bao_ve.pdf` là bản PDF dự phòng khi trình chiếu; sửa slide xong thì xuất lại PDF. Slide không có ảnh người, số liệu lấy từ quyển. Cập nhật 20/12 theo quyển bản nộp: tên đề tài theo đề cương, phần mô hình chỉ còn lần đánh giá cuối (vòng 6, yêu cầu tinh chỉnh chưa đạt, hệ thống dùng mô hình gốc), yêu cầu gọi bằng tên thay cho mã PCN, hình sơ đồ khối và máy trạng thái lấy từ `hinh/`.
- `cau_hoi_phan_bien.md` (bản in: `slide/cau_hoi_phan_bien.pdf`, sửa file `.md` thì xuất lại PDF): câu hỏi hội đồng có thể hỏi kèm gợi ý trả lời, bảng hoặc hình trong quyển và người trả lời; câu đánh dấu (★) tập trước. Cuối file có danh sách chỗ nên sửa trong file Word trước khi in.

Các bản nháp Markdown và Word từng chương trước đây đã bỏ (09/12) vì không còn cập nhật theo bản chính. Bản cũ `word/quyen_bao_cao.docx` và `quyen_bao_cao.pdf` bỏ ngày 15/12, thay bằng file nộp ở trên. Xem lại trong lịch sử git nếu cần.

## Quy ước

- Tài liệu tham khảo: quyển có 9 tài liệu, ký hiệu `[1]` đến `[9]`; không tự thêm nguồn mới.
- Xưng "nhóm". Số thập phân dùng dấu phẩy (0,5). Số liệu lấy từ `docs/kich_ban_su_co.md`, `docs/do_dac/`, `docs/tom_tat_trao_doi.md` và code trên `main`.
- Tên phiên dữ liệu trong quyển đánh số lại liền nhau s01–s13; bảng đối chiếu với tên trong `data/` ở dòng 15/12 của `docs/tom_tat_trao_doi.md`.
- Quyển không dùng mã yêu cầu (CN, PCN): yêu cầu được gọi bằng tên (4 chức năng, 4 phi chức năng, Bảng 2.1, 2.2). Các file trong `docs/do_dac/` ghi trước đó vẫn dùng mã PCN cũ.
- Kịch bản sự cố trong quyển đánh số lại K1–K7 theo thứ tự (K4 cũ thành K2, K5 thành K3, K7 thành K4, K10 thành K5, K12 thành K6, K13 thành K7); các tài liệu khác trong `docs/` vẫn dùng số cũ.
