# -*- coding: utf-8 -*-
"""生成报告 3.3 / 4.1 配图的 SVG 与 HTML；PNG 由浏览器无头模式从 HTML 截图导出。"""
from pathlib import Path
from xml.sax.saxutils import escape

OUT = Path(__file__).resolve().parent / "figures"
OUT.mkdir(exist_ok=True)


def text(x, y, s, size=22, fill="#243447", anchor="middle", weight="400",
         family="Microsoft YaHei, Segoe UI, sans-serif", extra=""):
    return (f'<text xml:space="preserve" x="{x}" y="{y}" font-size="{size}" fill="{fill}" text-anchor="{anchor}" '
            f'font-weight="{weight}" font-family="{family}" {extra}>{escape(s)}</text>')


def rect(x, y, w, h, fill, stroke, rx=12, sw=2.2, dash=""):
    d = f' stroke-dasharray="{dash}"' if dash else ""
    return (f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{rx}" fill="{fill}" '
            f'stroke="{stroke}" stroke-width="{sw}"{d}/>')


def box(x, y, w, h, label, fill, stroke, fs=23, weight="500", color="#1e2d3d", family="Microsoft YaHei, Segoe UI, sans-serif"):
    cx = x + w / 2
    cy = y + h / 2 + fs * 0.35
    return rect(x, y, w, h, fill, stroke) + text(cx, cy, label, fs, color, weight=weight, family=family)


def line(points, stroke="#46586b", sw=2.2, arrow="arrow", dash=""):
    d = " ".join(("M" if i == 0 else "L") + f" {px} {py}" for i, (px, py) in enumerate(points))
    dash_attr = f' stroke-dasharray="{dash}"' if dash else ""
    marker = f' marker-end="url(#{arrow})"' if arrow else ""
    return f'<path d="{d}" fill="none" stroke="{stroke}" stroke-width="{sw}"{dash_attr}{marker}/>'


def svg(w, h, body, extra_defs=""):
    defs = f'''<defs>
<marker id="arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="11" markerHeight="11" orient="auto" markerUnits="userSpaceOnUse"><path d="M 0 0 L 10 5 L 0 10 z" fill="#46586b"/></marker>
<marker id="arrowOrange" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="12" markerHeight="12" orient="auto" markerUnits="userSpaceOnUse"><path d="M 0 0 L 10 5 L 0 10 z" fill="#B87A20"/></marker>
<marker id="arrowPurple" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="11" markerHeight="11" orient="auto" markerUnits="userSpaceOnUse"><path d="M 0 0 L 10 5 L 0 10 z" fill="#6C57B0"/></marker>
<marker id="arrowBlue" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="11" markerHeight="11" orient="auto" markerUnits="userSpaceOnUse"><path d="M 0 0 L 10 5 L 0 10 z" fill="#3D6B9A"/></marker>
{extra_defs}
</defs>'''
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">'
            + defs + f'<rect width="{w}" height="{h}" fill="#ffffff"/>' + body + '</svg>')


# ----------------------------------------------------------------------------
# 图 3-2  带头结点的单链表数据结构示意
# ----------------------------------------------------------------------------
s = []
W, H = 1600, 850
BLUE_FILL, BLUE_BORDER = "#EAF2FB", "#3D6B9A"
ORANGE_FILL, ORANGE_BORDER = "#FFF5E2", "#B87A20"
INK = "#213247"

# top row: head pointer + sentinel + two data nodes + nullptr terminal
s.append(rect(38, 92, 178, 68, "#EAF2FB", BLUE_BORDER, rx=13))
s.append(text(127, 120, "LinkList", 24, "#214D77", weight="700", family="Consolas, Microsoft YaHei, sans-serif"))
s.append(text(127, 148, "head（头指针）", 21, "#214D77", weight="500"))
s.append(line([(216, 126), (282, 126)], stroke="#3D6B9A", arrow="arrowBlue", sw=2.4))

nodes_y, nodes_h, split_y = 48, 250, 206
# sentinel
sent_x, sent_w = 285, 255
s.append(rect(sent_x, nodes_y, sent_w, nodes_h, "#FFF9EF", ORANGE_BORDER, rx=15))
s.append(text(sent_x + sent_w / 2, 89, "哨兵头结点", 26, "#895918", weight="700"))
s.append(text(sent_x + sent_w / 2, 125, "data：不存放商品", 22, "#6D4B1D"))
s.append(f'<line x1="{sent_x}" y1="{split_y}" x2="{sent_x+sent_w}" y2="{split_y}" stroke="{ORANGE_BORDER}" stroke-width="2.2"/>')
s.append(text(sent_x + 24, 254, "next", 24, "#895918", weight="700", anchor="start", family="Consolas, Microsoft YaHei, sans-serif"))

# data nodes
node_specs = [
    (620, 101, "珍珠奶茶", "12.00", 30),
    (980, 102, "四季春茶", "9.00", 8),
]
node_xs = []
for nx, nid, nm, price, stock in node_specs:
    node_xs.append(nx)
    s.append(rect(nx, nodes_y, 270, nodes_h, "#FFFFFF", "#4D6C8B", rx=15))
    s.append(text(nx + 135, 88, "data：Product", 24, "#28455F", weight="700"))
    s.append(text(nx + 135, 124, f"id={nid}　price={price}", 22, "#263748", family="Consolas, Microsoft YaHei, sans-serif"))
    s.append(text(nx + 135, 158, f'name="{nm}"', 22, "#263748", family="Consolas, Microsoft YaHei, sans-serif"))
    s.append(text(nx + 135, 190, f"stock={stock}", 22, "#263748", family="Consolas, Microsoft YaHei, sans-serif"))
    s.append(f'<line x1="{nx}" y1="{split_y}" x2="{nx+270}" y2="{split_y}" stroke="#4D6C8B" stroke-width="2.2"/>')
    s.append(text(nx + 24, 254, "next", 24, "#28455F", weight="700", anchor="start", family="Consolas, Microsoft YaHei, sans-serif"))

# next arrows (row center of next field = 252)
s.append(line([(sent_x + sent_w, 252), (node_xs[0] - 3, 252)], stroke="#B87A20", arrow="arrowOrange", sw=2.5))
s.append(line([(node_xs[0] + 270, 252), (node_xs[1] - 3, 252)], stroke="#46586b", sw=2.5))
s.append(line([(node_xs[1] + 270, 252), (1324, 252)], stroke="#46586b", sw=2.5))
s.append(rect(1328, 215, 180, 74, "#F1F3F6", "#75808F", rx=13, dash="7 5"))
s.append(text(1418, 248, "nullptr", 25, "#485668", weight="700", family="Consolas, Microsoft YaHei, sans-serif"))
s.append(text(1418, 274, "尾结点的 next", 19, "#5C6A77"))

# labels above node groups
s.append(text(412, 28, "哨兵结点：首元的前驱，不计入长度", 23, "#895918", weight="600"))
s.append(text(935, 28, "数据结点：由 createNode 分配，经 next 相连", 23, "#28455F", weight="600"))

# three invariant callouts
callouts = [
    (40, 360, "空表：head->next == nullptr", 450),
    (515, 520, "首元结点：head->next；删首元不改 head", 560),
    (1100, 460, "listLength 只统计数据结点", 460),
]
for cx0, cw, label, _ in callouts:
    s.append(rect(cx0, 338, cw, 63, "#F7FAFD", "#A7BFD4", rx=13, sw=1.8))
    s.append(text(cx0 + cw / 2, 378, label, 23, "#2C4D69", weight="500"))

# bottom three cards: value type, node type, aliases/contract
card_y, card_h, card_w = 440, 326, 492
card_fill, card_border = "#FFFFFF", "#9BB4CA"
for cx0, title, title_color in [(38, "Product｜商品值对象", "#28567F"), (554, "Node｜单链表结点", "#895918"), (1070, "LinkList 与 Compare｜类型约定", "#2C6A55")]:
    s.append(rect(cx0, card_y, card_w, card_h, "#FBFDFF" if cx0 != 554 else "#FFFCF7", card_border, rx=17, sw=2.0))
    s.append(text(cx0 + 25, card_y + 42, title, 23, title_color, anchor="start", weight="700"))
    s.append(f'<line x1="{cx0+20}" y1="{card_y+57}" x2="{cx0+card_w-20}" y2="{card_y+57}" stroke="#D9E2EA" stroke-width="1.7"/>')

code_font = "Consolas, Microsoft YaHei, sans-serif"
# card 1
cx0 = 38
code_lines = [
    ("struct Product {", "#70418C"),
    ("    int id;           // 编号唯一且 > 0", "#25384A"),
    ("    std::string name; // 1～20 个字符", "#25384A"),
    ("    double price;     // 单价 ≥ 0", "#25384A"),
    ("    int stock;        // 库存 ≥ 0", "#25384A"),
    ("};", "#70418C"),
]
for i, (t, col) in enumerate(code_lines):
    s.append(text(cx0 + 24, card_y + 100 + i * 35, t, 21, col, anchor="start", family=code_font))
# card 2
cx0 = 554
lines2 = [
    ("struct Node {", "#70418C"),
    ("    Product data; // 保存完整商品值", "#25384A"),
    ("    Node* next;  // 后继地址或 nullptr", "#25384A"),
    ("};", "#70418C"),
]
for i, (t, col) in enumerate(lines2):
    s.append(text(cx0 + 24, card_y + 100 + i * 35, t, 21, col, anchor="start", family=code_font))
s.append(text(cx0 + 24, card_y + 250, "结点由 new 逐个分配、delete 释放；", 20, "#5A4524", anchor="start"))
s.append(text(cx0 + 24, card_y + 281, "data 为值拷贝，next 为直接后继地址。", 20, "#5A4524", anchor="start"))
# card 3
cx0 = 1070
lines3 = [
    ("typedef Node* LinkList;", "#70418C"),
    ("// 始终指向哨兵头结点，不指向首元", "#496477"),
    ("typedef bool (*Compare)(", "#70418C"),
    ("    const Product& a,", "#70418C"),
    ("    const Product& b);", "#70418C"),
    ("// a 应排在 b 前时返回 true", "#496477"),
]
for i, (t, col) in enumerate(lines3):
    s.append(text(cx0 + 24, card_y + 92 + i * 31, t, 20.2, col, anchor="start", family=code_font))
s.append(text(cx0 + 24, card_y + 302, "Compare 由 sortList 经函数指针复用", 20, "#2C6A55", anchor="start"))

# footnote
s.append(text(38, 820, "注：类型、成员与签名均对齐 include/product.h；链表示例用于说明指针关系，不代表数据文件中的固定内容。", 20, "#576777", anchor="start"))

(OUT / "fig3-2_data_structure.svg").write_text(svg(W, H, "".join(s), ""), encoding="utf-8")
(OUT / "fig3-2_data_structure.html").write_text('<!doctype html><meta charset="utf-8"><style>html,body{margin:0;padding:0;overflow:hidden}svg{display:block}</style>' + svg(W, H, "".join(s), ""), encoding="utf-8")


# ----------------------------------------------------------------------------
# 图 4-1  函数调用关系图
# ----------------------------------------------------------------------------
s = []
W, H = 1600, 1410
BLUE = ("#EAF2FB", "#3D6B9A")
TEAL = ("#E8F4F1", "#2D887C")
PURPLE = ("#F0ECFA", "#6C57B0")
GREEN = ("#ECF4E7", "#5C893F")
ORANGE = ("#FFF5E2", "#B87A20")
GREY = ("#F2F4F7", "#8793A0")

# --- main and entry row ---
main_fill, main_border = BLUE
s.append(box(650, 26, 300, 64, "main", main_fill, main_border, fs=29, weight="700", color="#183B5A"))
row1_y, row1_h = 137, 64
row1 = [
    (65, 230, "createList", ORANGE),
    (340, 250, "loadFromFile", GREEN),
    (630, 340, "runSystem", BLUE),
    (1050, 260, "destroyList", ORANGE),
]
for x, w, label, pair in row1:
    s.append(box(x, row1_y, w, row1_h, label, pair[0], pair[1], fs=24, weight="600"))
# main fan-out
s.append(line([(800, 90), (800, 116)], arrow=None, sw=2.3))
s.append(line([(180, 116), (1180, 116)], arrow=None, sw=2.3))
for c in (180, 465, 800, 1180):
    s.append(line([(c, 116), (c, 134)], sw=2.3))

# showMainMenu and runSystem → entries bus
s.append(box(1110, 225, 270, 55, "showMainMenu", main_fill, main_border, fs=23, weight="600"))
s.append(line([(880, 201), (880, 216), (1245, 216), (1245, 222)], sw=2.2))
# runSystem down to bus y=298
s.append(line([(800, 201), (800, 298)], arrow=None, sw=2.3))
s.append(line([(96, 298), (1504, 298)], arrow=None, sw=2.3))

handlers = [
    ("menuQuery", TEAL),
    ("addProduct", TEAL),
    ("deleteProduct", TEAL),
    ("updateProduct", TEAL),
    ("menuSort", PURPLE),
    ("menuStat", PURPLE),
    ("lowStockAlert", PURPLE),
    ("saveToFile", GREEN),
    ("reloadFromFile", GREEN),
]
handler_centers = [96, 272, 448, 624, 800, 976, 1152, 1328, 1504]
for i, (lab, pair) in enumerate(handlers):
    hx = 12 + i * 176
    fs = 20.5 if lab in ("deleteProduct", "updateProduct", "reloadFromFile", "lowStockAlert") else 22
    s.append(box(hx, 315, 168, 68, lab, pair[0], pair[1], fs=fs, weight="600"))
    s.append(line([(handler_centers[i], 298), (handler_centers[i], 312)], sw=2.2))

# --- query branch ---
queries = [
    (8, 164, "queryById", "queryById"),
    (180, 164, "queryByName", "queryByName"),
    (352, 207, "queryByStockRange", "queryByStockRange"),
    (567, 141, "queryAll", "queryAll"),
]
query_centers = [90, 262, 455.5, 637.5]
# elbowed bus from menuQuery
s.append(line([(96, 383), (96, 441)], arrow=None, sw=2.1))
s.append(line([(96, 441), (637.5, 441)], arrow=None, sw=2.1))
for q_center in query_centers:
    s.append(line([(q_center, 441), (q_center, 465)], sw=2.1))
for (x, w, lab, _), pair in zip(queries, [TEAL, TEAL, TEAL, TEAL]):
    s.append(box(x, 468, w, 64, lab, "#F7FBFA", pair[1], fs=19.5, weight="600"))

# --- sorting branch: sortList then comparator callbacks ---
s.append(line([(800, 383), (800, 465)], sw=2.2))
s.append(box(720, 468, 160, 64, "sortList", PURPLE[0], PURPLE[1], fs=22, weight="600"))
s.append(line([(800, 532), (800, 552)], arrow=None, stroke="#6C57B0", sw=2.2))
s.append(line([(628, 552), (1027, 552)], arrow=None, stroke="#6C57B0", sw=2.2))
cmp_centers = [628, 761, 894, 1027]
for cc in cmp_centers:
    s.append(line([(cc, 552), (cc, 600)], stroke="#6C57B0", sw=2.2, arrow="arrowPurple", dash="7 5"))
for cc, lab in zip(cmp_centers, ["cmpById", "cmpByName", "cmpByPrice", "cmpByStock"]):
    s.append(box(cc - 62, 603, 124, 56, lab, "#F8F5FF", PURPLE[1], fs=18.5, weight="600"))
# callback-bus label, placed in the whitespace to the right of sortList
s.append(text(1002, 522, "Compare cmp 函数指针回调（紫色虚线）", 18.5, "#6C57B0", weight="500", anchor="start"))

# --- bridge to list_core ---
s.append(rect(273, 704, 1054, 48, "#FFF8EB", "#E0C188", rx=15, sw=1.8))
s.append(text(800, 736, "业务处理层按需调用 list_core 的判空、查找、插入、删除、清空等接口", 22, "#7A5519", weight="600"))
s.append(line([(800, 752), (800, 757)], arrow="arrowOrange", stroke="#B87A20", sw=2.4))

# list_core panel
panel_y = 762
s.append(rect(40, panel_y, 1520, 260, "#FFF9EF", ORANGE[1], rx=20, sw=2.5))
s.append(text(68, panel_y + 35, "单链表核心 list_core.cpp：结点的创建、定位、释放与遍历（不含 createList / destroyList，二者见入口层）", 21.5, "#7A5519", anchor="start", weight="700"))

core_top = [
    (70, "createNode"),
    (360, "insertTail"),
    (650, "findPrevById"),
    (940, "deleteById"),
    (1230, "clearList"),
]
core_bottom = [
    (70, "isEmpty"),
    (360, "findById"),
    (650, "findByName"),
    (940, "findByNameLike"),
    (1230, "listLength"),
]
for x, lab in core_top:
    s.append(box(x, 815, 260, 55, lab, "#FFFDF8", ORANGE[1], fs=22.5, weight="600"))
for x, lab in core_bottom:
    s.append(box(x, 903, 260, 55, lab, "#FFFDF8", ORANGE[1], fs=22.5, weight="600"))
# internal short arrows
s.append(line([(360, 842), (333, 842)], stroke="#B87A20", sw=2.4, arrow="arrowOrange"))
s.append(line([(940, 842), (913, 842)], stroke="#B87A20", sw=2.4, arrow="arrowOrange"))
# note inside panel on left? use a thin row for internal hints
s.append(text(70, 999, "链内调用：insertTail → createNode；deleteById → findPrevById", 19.5, "#8A6223", anchor="start"))

# --- common utilities (names only) ---
util_y = 1052
s.append(rect(40, util_y, 1520, 243, "#F5F7FA", "#8793A0", rx=20, sw=2.4))
s.append(text(68, util_y + 35, "公共工具：由主控与业务函数按需调用（重复箭头省略，下列函数均取自 include/product.h）", 21.5, "#435162", anchor="start", weight="700"))

# separator lines
for xx in [574, 1082]:
    s.append(f'<line x1="{xx}" y1="{util_y+50}" x2="{xx}" y2="{util_y+225}" stroke="#C8D1DA" stroke-width="1.6"/>')

s.append(text(68, util_y + 83, "键盘输入 input_util.cpp", 21, "#315777", anchor="start", weight="700"))
intro_lines = [
    "isInputClosed · readLine · readInt",
    "readDouble · readName",
    "askYesNo · pauseScreen",
]
for i, t in enumerate(intro_lines):
    s.append(text(68, util_y + 119 + i * 31, t, 20.5, "#2B3D4F", anchor="start", family="Consolas, Microsoft YaHei, sans-serif"))

s.append(text(602, util_y + 83, "显示输出 display.cpp", 21, "#315777", anchor="start", weight="700"))
disp_lines = ["clearScreen · showTip", "printHeader · printProduct", "printList"]
for i, t in enumerate(disp_lines):
    s.append(text(602, util_y + 119 + i * 31, t, 20.5, "#2B3D4F", anchor="start", family="Consolas, Microsoft YaHei, sans-serif"))

s.append(text(1110, util_y + 83, "文件辅助 file_io.cpp", 21, "#315777", anchor="start", weight="700"))
file_lines = ["formatPrice · fileExists", "parseLine · backupFile"]
for i, t in enumerate(file_lines):
    s.append(text(1110, util_y + 119 + i * 31, t, 20.5, "#2B3D4F", anchor="start", family="Consolas, Microsoft YaHei, sans-serif"))

# footnote
s.append(text(40, 1337, "图例：实线箭头为直接函数调用；虚线箭头表示 sortList 通过 Compare 函数指针选择 cmpById / cmpByName / cmpByPrice / cmpByStock 之一。", 20.5, "#425366", anchor="start"))
s.append(text(40, 1373, "调用约定：loadFromFile 逐行调用 parseLine，再用 findById 查重后 insertTail；reloadFromFile 依次调用 fileExists、backupFile、clearList、loadFromFile。", 20.5, "#425366", anchor="start"))

html = ('<!doctype html><meta charset="utf-8"><style>html,body{margin:0;padding:0;overflow:hidden}svg{display:block}</style>' + svg(W, H, "".join(s), ""))
(OUT / "fig4-1_call_graph.svg").write_text(svg(W, H, "".join(s), ""), encoding="utf-8")
(OUT / "fig4-1_call_graph.html").write_text(html, encoding="utf-8")
print("generated to", OUT)
