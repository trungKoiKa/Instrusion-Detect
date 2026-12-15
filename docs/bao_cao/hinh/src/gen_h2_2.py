"""Sinh file draw.io cho Hình 2.2 (sơ đồ tuần tự)."""
import sys
from xml.sax.saxutils import escape

FONT = "fontFamily=Times New Roman;fontSize=17;fontColor=#000000;"
cells = []
nid = [2]


def new_id():
    nid[0] += 1
    return f"c{nid[0]}"


def box(x, y, w, h, text, style):
    cells.append(f'<mxCell id="{new_id()}" value="{escape(text, {chr(34): "&quot;"})}" style="{style}" vertex="1" parent="1">'
                 f'<mxGeometry x="{x}" y="{y}" width="{w}" height="{h}" as="geometry"/></mxCell>')


def line(x1, y1, x2, y2, style):
    cells.append(f'<mxCell id="{new_id()}" style="{style}" edge="1" parent="1"><mxGeometry relative="1" as="geometry">'
                 f'<mxPoint x="{x1}" y="{y1}" as="sourcePoint"/><mxPoint x="{x2}" y="{y2}" as="targetPoint"/></mxGeometry></mxCell>')


X = {"cam": 90, "pi": 330, "broker": 570, "esp": 810}
names = {"cam": "Camera", "pi": "Raspberry Pi", "broker": "Broker", "esp": "ESP32"}
LEFT, RIGHT = 10, 960
TOP = 20
HDR_H = 44
BOTTOM = 1010

# lifelines trước (nằm dưới các hình khác)
for k, x in X.items():
    line(x, TOP + HDR_H, x, BOTTOM, "endArrow=none;dashed=1;strokeColor=#888888;strokeWidth=1.2;html=1;")
for k, x in X.items():
    box(x - 75, TOP, 150, HDR_H, names[k],
        "rounded=1;whiteSpace=wrap;html=1;fillColor=#EEF1F6;strokeColor=#222222;strokeWidth=1.5;fontStyle=1;" + FONT)

y = TOP + HDR_H + 22
ARROW = "endArrow=block;endFill=1;html=1;strokeColor=#222222;strokeWidth=1.4;"


def section(title, color):
    global y
    box(LEFT, y, RIGHT - LEFT, 28, title,
        f"rounded=0;whiteSpace=wrap;html=1;fillColor={color};strokeColor=none;align=left;spacingLeft=8;fontStyle=1;opacity=90;" + FONT)
    y += 28 + 22


def msg(a, b, text):
    global y
    x1, x2 = X[a], X[b]
    lo, hi = min(x1, x2), max(x1, x2)
    box(lo, y - 26, hi - lo, 24, text, "text;html=1;align=center;verticalAlign=bottom;whiteSpace=wrap;labelBackgroundColor=#FFFFFF;" + FONT)
    line(x1, y, x2, y, ARROW)
    y += 46


def note(at, text, h=48, w=200, color="#FFFFFF"):
    global y
    x = X[at]
    box(x - w / 2, y - 8, w, h, text,
        f"rounded=1;whiteSpace=wrap;html=1;fillColor={color};strokeColor=#222222;strokeWidth=1.1;" + FONT)
    y += h + 26


section("Phát hiện và cảnh báo", "#F6D5D1")
y += 6
msg("cam", "pi", "ảnh mới")
note("pi", "ALERT: mở sự kiện I3,<br>ghi state.json")
msg("pi", "broker", "event I3")
msg("pi", "broker", "state: red_blink, pending [I3]")
msg("broker", "esp", "state")
note("esp", "đỏ nháy, còi kêu", h=32, color="#FBE7E4")

section("Xác nhận (ACK)", "#DCE6F2")
note("esp", "bấm nút: tắt còi,<br>nhớ [I3]")
msg("esp", "broker", "ack [I3], mỗi 1 s")
msg("broker", "pi", "ack [I3]")
note("pi", "I3 → acked,<br>ghi state.json")
msg("pi", "esp", "state: red, acked [I3] (qua broker)")
note("esp", "thấy I3 trong acked:<br>ngừng gửi lặp")

section("Heartbeat", "#E3F0E6")
y += 6
msg("pi", "esp", "hb mỗi 2 s (qua broker)")
note("esp", "6 s không có hb:<br>mất tín hiệu Pi", color="#FDF5DC")

end = y + 4
out = "".join(cells).replace(f'y="{BOTTOM}"', f'y="{end}"')
xml = ('<mxfile host="drawio"><diagram name="h2_2" id="h2_2"><mxGraphModel dx="1000" dy="1000" grid="0" gridSize="10" '
       'guides="1" tooltips="1" connect="1" arrows="1" fold="1" page="0" pageScale="1" pageWidth="1000" pageHeight="1100" math="0" shadow="0">'
       '<root><mxCell id="0"/><mxCell id="1" parent="0"/>' + out + '</root></mxGraphModel></diagram></mxfile>')
open(sys.argv[1], "w", encoding="utf-8").write(xml)
print("cao", end)
