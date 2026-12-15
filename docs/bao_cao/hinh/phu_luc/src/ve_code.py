"""Vẽ mã nguồn thành ảnh PNG cho Phụ lục quyển báo cáo.

Mỗi ảnh là một trang A4 (khoảng 15,5 cm × 21 cm ở 360 dpi), chia hai cột:
cột trái các dòng đầu, cột phải các dòng tiếp theo của cùng một file.
Dòng dài được ngắt xuống dòng (dòng nối thụt vào, không có số dòng).

Chạy: python docs/bao_cao/hinh/phu_luc/src/ve_code.py
"""
import unicodedata
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont
from pygments.lexers import get_lexer_for_filename
from pygments.styles import get_style_by_name

REPO = Path(__file__).resolve().parents[5]
OUT = Path(__file__).resolve().parents[1]

FILES = [
    "pi/safecam/main.py", "pi/safecam/camera.py", "pi/safecam/detector.py",
    "pi/safecam/zones.py", "pi/safecam/intrusion.py", "pi/safecam/observation.py",
    "pi/safecam/persistence.py", "pi/safecam/outputs.py", "pi/safecam/mqtt_client.py",
    "esp32/src/main.cpp",
]

# Kích thước trang và chữ (35 px ở 360 dpi = 7 pt)
W, H_MAX = 2200, 3000
FONT_PX = 35
LINE_H = 41
MARGIN = 30          # lề trái, phải
GUTTER = 40          # khoảng giữa hai cột (có vạch xám ở giữa)
TITLE_H = 64
PAD_TOP = 20
PAD_BOTTOM = 20
NUM_CHARS = 3        # số dòng tối đa 3 chữ số
CONT_INDENT = 4      # dòng nối thụt thêm 4 ký tự

FONT_DIR = "C:/Windows/Fonts/"
FONTS = {
    (False, False): ImageFont.truetype(FONT_DIR + "consola.ttf", FONT_PX),
    (True, False): ImageFont.truetype(FONT_DIR + "consolab.ttf", FONT_PX),
    (False, True): ImageFont.truetype(FONT_DIR + "consolai.ttf", FONT_PX),
    (True, True): ImageFont.truetype(FONT_DIR + "consolaz.ttf", FONT_PX),
}
TITLE_FONT = ImageFont.truetype(FONT_DIR + "consolab.ttf", 34)
CHAR_W = FONTS[(False, False)].getlength("M")

COL_W = (W - 2 * MARGIN - GUTTER) / 2
NUM_W = (NUM_CHARS + 1) * CHAR_W
CODE_CHARS = int((COL_W - NUM_W) // CHAR_W)
ROWS_MAX = (H_MAX - TITLE_H - PAD_TOP - PAD_BOTTOM) // LINE_H

STYLE = get_style_by_name("default")


def style_of(ttype):
    """Màu và kiểu chữ của một loại token theo style Pygments."""
    s = STYLE.style_for_token(ttype)
    color = "#" + (s["color"] or "000000")
    return color, bool(s["bold"]), bool(s["italic"])


def colored_lines(path):
    """Trả về danh sách dòng; mỗi dòng là danh sách (ký tự, kiểu)."""
    text = unicodedata.normalize("NFC", path.read_text(encoding="utf-8"))
    text = text.replace("\r\n", "\n")
    lexer = get_lexer_for_filename(path.name, stripnl=False, ensurenl=False)
    lines = [[]]
    for ttype, value in lexer.get_tokens(text):
        st = style_of(ttype)
        for ch in value:
            if ch == "\n":
                lines.append([])
            else:
                lines[-1].append((ch, st))
    if lines and not lines[-1]:
        lines.pop()
    return lines


def wrap(line):
    """Ngắt một dòng thành nhiều đoạn vừa cột; ưu tiên ngắt sau dấu cách."""
    indent = 0
    while indent < len(line) and line[indent][0] == " ":
        indent += 1
    cont = min(indent + CONT_INDENT, CODE_CHARS // 2)
    rows, rest, width = [], line, CODE_CHARS
    while len(rest) > width:
        cut = width
        # Không ngắt trong phần thụt đầu dòng (tránh đoạn đầu chỉ có dấu cách)
        low = max(width // 2, indent if not rows else 0)
        for i in range(width, low, -1):
            if rest[i - 1][0] in " ,(.=":
                cut = i
                break
        rows.append(rest[:cut])
        rest = rest[cut:]
        width = CODE_CHARS - cont
    rows.append(rest)
    # Đoạn nối: (số dòng None, thụt vào)
    return [(r, 0 if k == 0 else cont) for k, r in enumerate(rows)]


def paginate(lines):
    """Chia trang; trang cuối chỉ còn vài hàng thì cho mỗi cột thêm tối đa 3 hàng."""
    pages = paginate_rows(lines, ROWS_MAX)
    last_rows = sum(len(r) for c in pages[-1] for _, r in c)
    if len(pages) > 1 and last_rows <= 6:
        pages = paginate_rows(lines, ROWS_MAX + 3)
    return pages


def paginate_rows(lines, rows_max):
    """Chia file thành các trang; mỗi trang là danh sách cột, mỗi cột là các dòng nguồn."""
    pages, cols, cur, used = [], [], [], 0
    for no, line in enumerate(lines, 1):
        rows = wrap(line)
        if used + len(rows) > rows_max:
            cols.append(cur)
            cur, used = [], 0
            if len(cols) == 2:
                pages.append(cols)
                cols = []
        cur.append((no, rows))
        used += len(rows)
    cols.append(cur)
    if len(cols) == 1:
        cols = balance(cols[0])
    pages.append(cols)
    return pages


def balance(items):
    """Trang cuối ngắn: chia đều số hàng cho hai cột."""
    total = sum(len(r) for _, r in items)
    left, used = [], 0
    for k, (no, rows) in enumerate(items):
        if used + len(rows) > (total + 1) // 2 and left:
            return [left, items[k:]]
        left.append((no, rows))
        used += len(rows)
    return [left, []]


def draw_page(rel, cols, out_path):
    """Vẽ một trang hai cột, trả về (dòng đầu, dòng cuối, rộng, cao)."""
    n_rows = max(sum(len(r) for _, r in c) for c in cols)
    h = TITLE_H + PAD_TOP + n_rows * LINE_H + PAD_BOTTOM
    first = cols[0][0][0]
    last = (cols[1] or cols[0])[-1][0]
    img = Image.new("RGB", (W, h), "white")
    d = ImageDraw.Draw(img)
    # Thanh tiêu đề
    d.rectangle([0, 0, W, TITLE_H], fill="#e8e8e8")
    d.line([0, TITLE_H, W, TITLE_H], fill="#b0b0b0", width=2)
    d.text((MARGIN, TITLE_H // 2), f"{rel} (dòng {first}–{last})",
           font=TITLE_FONT, fill="#202020", anchor="lm")
    # Vạch chia hai cột
    x_mid = MARGIN + COL_W + GUTTER / 2
    d.line([x_mid, TITLE_H + 8, x_mid, h - 8], fill="#c0c0c0", width=2)
    for ci, col in enumerate(cols):
        x0 = MARGIN + ci * (COL_W + GUTTER)
        y = TITLE_H + PAD_TOP
        for no, rows in col:
            for k, (seg, ind) in enumerate(rows):
                if k == 0:
                    d.text((x0 + NUM_CHARS * CHAR_W, y), str(no), font=FONTS[(False, False)],
                           fill="#9a9a9a", anchor="ra")
                x = x0 + NUM_W + ind * CHAR_W
                for ch, (color, bold, italic) in seg:
                    d.text((x, y), ch, font=FONTS[(bold, italic)], fill=color)
                    x += CHAR_W
                y += LINE_H
    img.save(out_path, dpi=(360, 360))
    return first, last, W, h


def main():
    import sys
    sys.stdout.reconfigure(encoding="utf-8")
    manifest, idx = [], 0
    for rel in FILES:
        lines = colored_lines(REPO / rel)
        for cols in paginate(lines):
            idx += 1
            name = f"pl_{idx:02d}.png"
            a, b, w, h = draw_page(rel, cols, OUT / name)
            manifest.append(f"{name} | {rel} | dòng {a}–{b} | {w}x{h}")
    (OUT / "pl_manifest.txt").write_text("\n".join(manifest) + "\n", encoding="utf-8")
    print("\n".join(manifest))
    print(f"Cột: {CODE_CHARS} ký tự, {ROWS_MAX} hàng")


if __name__ == "__main__":
    main()
