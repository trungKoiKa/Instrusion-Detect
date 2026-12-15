"""Xuất quyển báo cáo Word sang Markdown để đọc, tìm kiếm và so sánh giữa các lần sửa.

File Markdown chỉ để tham chiếu, không sửa tay; bản chính là file Word.
Chạy: python tools/docx_to_md.py "docs/bao_cao/word/do_an_tot_nghiep_nhom_17_(2).docx" docs/bao_cao/do_an_tot_nghiep.md
"""
import os
import sys

import docx
from docx.oxml.ns import qn

HEADINGS = {"Heading 1": "#", "Heading 2": "##", "Heading 3": "###"}
CODE_FONTS = ("Consolas", "Courier New")


def run_parts(p):
    """Trả về các đoạn chữ (text, đậm, nghiêng, mã) của đoạn văn, bỏ phần kết quả của field (số trang)."""
    parts = []
    in_field_result = 0
    for r in p.iter(qn("w:r")):
        for fc in r.findall(qn("w:fldChar")):
            kind = fc.get(qn("w:fldCharType"))
            if kind == "separate":
                in_field_result += 1
            elif kind == "end" and in_field_result:
                in_field_result -= 1
        if in_field_result:
            continue
        rpr = r.find(qn("w:rPr"))
        bold = rpr is not None and rpr.find(qn("w:b")) is not None and rpr.find(qn("w:b")).get(qn("w:val")) not in ("0", "false")
        italic = rpr is not None and rpr.find(qn("w:i")) is not None and rpr.find(qn("w:i")).get(qn("w:val")) not in ("0", "false")
        fonts = rpr.find(qn("w:rFonts")) if rpr is not None else None
        code = fonts is not None and fonts.get(qn("w:ascii")) in CODE_FONTS
        for child in r:
            if child.tag == qn("w:t"):
                parts.append([child.text or "", bold, italic, code])
            elif child.tag == qn("w:tab"):
                parts.append(["\t", False, False, False])
            elif child.tag in (qn("w:br"), qn("w:cr")):
                parts.append([" ", False, False, False])
    return parts


def render(parts, allow_format=True):
    # gộp các đoạn liền nhau cùng định dạng rồi mới thêm dấu Markdown
    merged = []
    for text, b, i, c in parts:
        if merged and merged[-1][1:] == [b, i, c]:
            merged[-1][0] += text
        else:
            merged.append([text, b, i, c])
    out = []
    for text, b, i, c in merged:
        if not text.strip() or not allow_format:
            out.append(text)
            continue
        lead = text[: len(text) - len(text.lstrip())]
        tail = text[len(text.rstrip()):]
        core = text.strip()
        if c:
            core = f"`{core}`"
        else:
            if b:
                core = f"**{core}**"
            if i:
                core = f"*{core}*"
        out.append(lead + core + tail)
    return "".join(out)


def style_of(p, names):
    """Tên style của đoạn. Tra theo tên vì WPS đổi mã style (Heading1 thành 2) khi lưu file."""
    ppr = p.find(qn("w:pPr"))
    if ppr is None or ppr.find(qn("w:pStyle")) is None:
        return ""
    style_id = ppr.find(qn("w:pStyle")).get(qn("w:val"))
    return names.get(style_id, style_id)


def paragraph_md(p, names):
    style = style_of(p, names)
    if style.lower().startswith("toc") or style == "Tieu de khong muc luc":
        return None  # bỏ mục lục: số trang không có nghĩa trong Markdown
    parts = run_parts(p)
    if style in HEADINGS:
        text = render(parts, allow_format=False).strip()
        return f"{HEADINGS[style]} {text}" if text else None
    if style == "Caption":
        text = render(parts, allow_format=False).strip()
        return f"*{text}*" if text else None
    text = render(parts)
    if not text.strip():
        return None
    if text.startswith("-\t"):
        return "- " + text[2:].strip()
    return text.replace("\t", " ").strip()


def cell_text(tc):
    lines = [render(run_parts(p)).replace("\t", " ").strip() for p in tc.iter(qn("w:p"))]
    return "<br>".join(x for x in lines if x).replace("|", "\\|")


def table_md(tbl):
    rows = []
    for tr in tbl.findall(qn("w:tr")):
        rows.append([cell_text(tc) for tc in tr.findall(qn("w:tc"))])
    if not rows:
        return None
    width = max(len(r) for r in rows)
    rows = [r + [""] * (width - len(r)) for r in rows]
    out = ["| " + " | ".join(rows[0]) + " |", "|" + " --- |" * width]
    out += ["| " + " | ".join(r) + " |" for r in rows[1:]]
    return "\n".join(out)


def main(src, dst):
    doc = docx.Document(src)
    names = {s.style_id: s.name for s in doc.styles}
    body = doc.element.body
    blocks = [
        f"<!-- Xuất tự động từ word/{os.path.basename(src)} bằng tools/docx_to_md.py. Không sửa tay; bản chính là file Word. Hình không chép vào đây, xem chú thích Hình và thư mục hinh/. -->"
    ]
    for el in body.iterchildren():
        if el.tag == qn("w:p"):
            md = paragraph_md(el, names)
        elif el.tag == qn("w:tbl"):
            md = table_md(el)
        else:
            md = None
        if md:
            blocks.append(md)
    with open(dst, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n\n".join(blocks) + "\n")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("Dùng: python tools/docx_to_md.py <file.docx> <file.md>")
    main(sys.argv[1], sys.argv[2])
