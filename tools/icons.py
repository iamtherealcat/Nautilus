"""Writes framework/headers/icons.hpp: the shell of Nautilus and the icons of the menu, all drawn for this project.
python tools/icons.py"""
import math, pathlib
ROOT = pathlib.Path(__file__).resolve().parent.parent
def n(v): return ("%.2f" % v).rstrip("0").rstrip(".") or "0"
def line(*p): return "M" + "L".join(f"{n(p[i])} {n(p[i+1])}" for i in range(0, len(p), 2))
def circle(x, y, r): return f"M{n(x+r)} {n(y)}A{n(r)} {n(r)} 0 1 1 {n(x-r)} {n(y)}A{n(r)} {n(r)} 0 1 1 {n(x+r)} {n(y)}Z"
def rect(x, y, w, h, r=0):
    if not r: return line(x, y, x + w, y, x + w, y + h, x, y + h) + "Z"
    a = f"A{n(r)} {n(r)} 0 0 1 "
    return f"M{n(x+r)} {n(y)}H{n(x+w-r)}{a}{n(x+w)} {n(y+r)}V{n(y+h-r)}{a}{n(x+w-r)} {n(y+h)}H{n(x+r)}{a}{n(x)} {n(y+h-r)}V{n(y+r)}{a}{n(x+r)} {n(y)}Z"
def soft(points, r):            # a polygon with round corners
    d = ""
    m = len(points)
    for i in range(m):
        a, b, c = points[i-1], points[i], points[(i+1) % m]
        rr = r[i] if isinstance(r, (list, tuple)) else r
        u = lambda p, q, l: (p[0] + (q[0]-p[0]) * l, p[1] + (q[1]-p[1]) * l)
        s, e = u(b, a, min(.5, rr / max(1e-6, math.dist(a, b)))), u(b, c, min(.5, rr / max(1e-6, math.dist(b, c))))
        d += ("M" if not d else "L") + f"{n(s[0])} {n(s[1])}Q{n(b[0])} {n(b[1])} {n(e[0])} {n(e[1])}"
    return d + "Z"
def turned(points, a, cx, cy):
    c, s = math.cos(math.radians(a)), math.sin(math.radians(a))
    return [(cx + (x-cx)*c - (y-cy)*s, cy + (x-cx)*s + (y-cy)*c) for x, y in points]

# ---- the shell: nine ribs around a coil, on a grid of 660 x 560
def shell():
    ox, oy = 637.5 - 330, 388 - 280
    q = lambda x, y: f"{n(x-ox)} {n(y-oy)}"
    def ribs(m):
        f = (lambda x, y: q(2*637.5 - x, y)) if m else q
        return [
            f"M{f(588,408)}C{f(575,335)} {f(552,265)} {f(521,188)}Q{f(512,160)} {f(480,167)}C{f(446,178)} {f(420,206)} {f(405,240)}Q{f(396,262)} {f(414,278)}C{f(462,322)} {f(505,380)} {f(541,436)}C{f(556,424)} {f(570,415)} {f(588,408)}Z",
            f"M{f(531,448)}C{f(492,390)} {f(446,336)} {f(392,295)}Q{f(368,280)} {f(350,301)}C{f(330,325)} {f(321,350)} {f(320,372)}Q{f(320,392)} {f(343,401)}C{f(400,422)} {f(455,462)} {f(508,512)}C{f(513,488)} {f(519,467)} {f(531,448)}Z",
            f"M{f(504,517)}C{f(455,478)} {f(405,450)} {f(350,435)}Q{f(320,428)} {f(316,455)}C{f(314,475)} {f(318,490)} {f(326,501)}Q{f(332,510)} {f(352,513)}C{f(410,522)} {f(460,545)} {f(513,581)}C{f(507,560)} {f(504,540)} {f(504,517)}Z",
        ]
    top = f"M{q(606,403)}C{q(600,330)} {q(580,250)} {q(549,170)}Q{q(540,142)} {q(563,129)}C{q(585,117)} {q(612,113)} {q(640,113)}C{q(668,113)} {q(692,118)} {q(715,129)}Q{q(740,142)} {q(730,170)}C{q(700,250)} {q(680,330)} {q(671,403)}C{q(650,399)} {q(626,399)} {q(606,403)}Z"
    left = f"M{q(512,585)}C{q(465,560)} {q(420,545)} {q(375,538)}Q{q(348,536)} {q(352,555)}C{q(356,572)} {q(366,583)} {q(382,588)}C{q(440,600)} {q(505,615)} {q(597,664)}C{q(560,640)} {q(535,612)} {q(521,583)}Z"
    right = f"M{q(764,583)}C{q(810,560)} {q(855,545)} {q(900,537)}Q{q(928,536)} {q(927,553)}C{q(922,574)} {q(908,586)} {q(890,591)}C{q(810,605)} {q(775,618)} {q(745,640)}C{q(700,672)} {q(640,670)} {q(604,640)}C{q(560,604)} {q(552,540)} {q(588,500)}C{q(618,468)} {q(664,466)} {q(690,488)}C{q(704,500)} {q(707,512)} {q(707,527)}L{q(673,495)}C{q(640,488)} {q(606,510)} {q(604,552)}C{q(603,590)} {q(640,618)} {q(680,614)}C{q(722,609)} {q(750,585)} {q(757,548)}Z"
    ring = f"M{q(524,598)}A128 128 0 1 1 {q(753,588)}"
    ball = circle(673 - ox, 527 - oy, 33.5)
    return [(" ".join([top] + ribs(0) + ribs(1)), 0), (left, 0), (right, 0), (ring, 13), (ball, 0)], 660, 560

def gear():
    p = []
    for i in range(6):
        a = i * 60 - 90
        for d, r in ((-16, 10.6), (16, 10.6), (30 - 8.5, 8.1), (30 + 8.5, 8.1)):
            t = math.radians(a + d); p.append((12 + r * math.cos(t), 12 + r * math.sin(t)))
    return soft(p, 1.7)
keys = [rect(x, 6.1 + 4.1 * r, 2.5, 2.7, .5) for r in range(3) for x in ([1.2, 4.95, 8.7, 12.45, 16.2, 19.95] if r == 0 else [2.4, 6.15, 9.9, 13.65, 17.4] if r == 1 else [1.2, 19.95])] + [rect(4.95, 14.3, 13.75, 2.7, .5)]
sword = [soft([(6.6, 13), (15.9, 2.4), (21.6, 2.4), (21.8, 8), (10.9, 17.6)], .5)]
swordCut = line(8.6, 15.7, 18.6, 5.6)
axe = ["M6 12.4C5.8 8.7 8.7 5.9 12.5 6.1L12.9 7.2L7.2 12.7Z", "M12 18.4C15.7 18.6 18.5 15.7 18.3 11.9L17.2 11.5L11.7 17.2Z"]
axeBlade = "M3.1 13.3C3.4 7.6 7.2 3.7 12.9 3.4M11.1 21.3C16.8 21 20.7 17.2 21 11.5"
axeShaft = [line(2.9, 21.5, 9, 15.4)]
mace = [soft([(10.4, 6.3), (13.3, 3), (14.9, 3.6), (17.8, 2.8), (21.7, 6.8), (21.2, 8.8), (21.9, 10.9), (18.3, 14.7), (16.7, 13.9), (14.3, 14.1), (11.6, 11.4), (11.4, 8.7)], .5)]
maceShaft = [line(3.3, 21, 13.2, 11.1)]
icons = {
    "bolt": [("M14.6 1.2L13.1 9.3L19.9 11.9L8.7 22.8L10.4 14.6L3.9 12Z", 0)],
    "swap": [(line(3, 9.4, 21, 9.4) + "M3 9.4L8.2 4.2", 1.5), (line(3, 14.6, 21, 14.6) + "M21 14.6L15.8 19.8", 1.5)],
    "gear": [(gear(), 0), (circle(12, 12, 3.7), "cut")],
    "folder": [("M5.4 19.2C3.5 19.1 3 17.4 3 15.6V9C3 6.6 3.8 5.3 5.6 5.3H7.4C9.2 5.3 9.2 7.3 11 7.3H17.2C19.4 7.3 20 8.4 20.2 10.4", 1.6), ("M9.8 10.1H20.8C22.6 10.1 23.2 11.2 22.6 12.8L20.9 17C20.2 18.8 19.3 20 17.2 20H5.2C4.4 20 4.6 18.9 4.9 18.2L7.5 11.9C8 10.7 8.6 10.1 9.8 10.1Z", 0)],
    "keyboard": [(" ".join(keys), 0)],
    "mute": [("M10.3 7.2L16.2 2.3V12.2Z", 0), ("M1.8 8.1L8.6 14.7V14.8L10.6 16.6L6.4 14.8H1.8Z", 0), (line(2.4, 1.9, 22.6, 22.1), 1.7)],
    "speaker": [("M3.4 8.6H6.6L13.2 3.4V20.6L6.6 15.4H3.4A.8 .8 0 0 1 2.6 14.6V9.4A.8 .8 0 0 1 3.4 8.6Z", 0), ("M16.6 8.4A5.2 5.2 0 0 1 16.6 15.6M19.2 5.6A9.2 9.2 0 0 1 19.2 18.4", 1.8)],
    "mouse": [(rect(6, 2.4, 12, 19.2, 6), 1.9), (line(12, 6.4, 12, 10), 1.9)],
    "sword": [(" ".join(sword), 0), (swordCut, "line"), (line(3.8, 13.6, 10.4, 20.6), 2.1), (line(3, 21.2, 7, 17.2), 2.1)],
    "axe": [(" ".join(axe), 0), (axeBlade, 1.9), (" ".join(axeShaft), 1.8), (line(10.6, 13.8, 14.6, 9.8), 2.7)],
    "mace": [(" ".join(maceShaft), 2.2), (" ".join(mace), 0), (line(13.8, 10.6, 18.3, 6.4), "line")],
    "help": [(circle(12, 12, 10.1), 1.75), ("M9 9.4A3 3 0 1 1 13.4 12C12.4 12.6 12 13.1 12 14.2", 1.75), (circle(12, 17.1, 1.15), 0)],
    "monitor": [(rect(2.6, 4.2, 18.8, 12.6, 2), 1.7), (line(7.6, 20.4, 16.4, 20.4), 1.7)],
    "undo": [("M4.6 9.2A8.4 8.4 0 1 1 4.5 15.2", 1.9), (soft([(2.6, 3.4), (3.2, 10.9), (10.4, 9.6)], .6), 0)],
    "caret": [(line(5.4, 9, 12, 15.4, 18.6, 9), 2.6)],
    "left": [(line(14.4, 6.6, 9.4, 12, 14.4, 17.4), 2)],
    "right": [(line(9.6, 6.6, 14.6, 12, 9.6, 17.4), 2)],
    "check": [(line(4.2, 12.8, 9.4, 18, 20, 6.6), 2.2)],
    "plus": [(line(12, 5, 12, 19), 1.8), (line(5, 12, 19, 12), 1.8)],
    "minus": [(line(5, 12, 19, 12), 1.8)],
    "copy": [(rect(3.2, 3.2, 11.6, 11.6, 2.6), 1.7), ("M18 9.2H18.4A2.6 2.6 0 0 1 21 11.8V18.2A2.6 2.6 0 0 1 18.4 20.8H12A2.6 2.6 0 0 1 9.4 18.2V17.8", 1.7)],
    "chip": [(rect(5.2, 5.2, 13.6, 13.6, 1.6), 0), (rect(8.6, 8.6, 6.8, 6.8, .8), "cut"), (" ".join(rect(x, y, 2, 3.4) for x in (7.2, 11, 14.8) for y in (1.6, 19)) + " " + " ".join(rect(x, y, 3.4, 2) for y in (7.2, 11, 14.8) for x in (1.6, 19)), 0)],
    "memory": [("M2.6 6.6H21.4A1 1 0 0 1 22.4 7.6V15.4H1.6V7.6A1 1 0 0 1 2.6 6.6Z", 0), (" ".join(rect(x, 8.8, 2.5, 4.6) for x in (3.9, 8.2, 12.5, 16.8)), "cut"), (" ".join(rect(x, 16.2, 2.2, 1.8) for x in (2.4, 6.6, 10.9, 15.2, 19.4)), 0)],
    "calendar": [(rect(3, 4.4, 18, 17, 2), 0), (rect(3, 8.6, 18, 1.3), "cut"), (" ".join(rect(x, y, 2.3, 2.3, .4) for x in (6.2, 10.85, 15.5) for y in (12, 16.2)), "cut"), (" ".join(rect(x, 1.8, 2, 4.2, .6) for x in (6.6, 15.4)), 0)],
    "clock": [(circle(12, 12, 10), 0), (line(12, 6.4, 12, 12.4, 16.2, 12.4), "line")],
    "back": [(soft([(19.4, 3.8), (19.4, 20.2), (6.6, 12)], 1), 0), (rect(3, 4, 2.4, 16, .6), 0)],
    "next": [(soft([(4.6, 3.8), (17.4, 12), (4.6, 20.2)], 1), 0), (rect(18.6, 4, 2.4, 16, .6), 0)],
    "pause": [(rect(4.6, 3.4, 5.4, 17.2, 1.2) + " " + rect(14, 3.4, 5.4, 17.2, 1.2), 0)],
    "play": [(soft([(6, 2.8), (20.6, 12), (6, 21.2)], 1.6), 0)],
    "star": [(soft([(12 + (11.2 if i % 2 == 0 else 3.7) * math.cos(math.radians(i * 22.5 - 90)), 12 + (11.2 if i % 2 == 0 else 3.7) * math.sin(math.radians(i * 22.5 - 90))) for i in range(16)], .5), 0)],
    "power": [("M7.4 5.4A8.6 8.6 0 1 0 16.6 5.4", 1.9), (line(12, 2.4, 12, 11), 1.9)],
    "disk": [("M4.6 3.4H15.8L20.6 8.2V19.4A1.2 1.2 0 0 1 19.4 20.6H4.6A1.2 1.2 0 0 1 3.4 19.4V4.6A1.2 1.2 0 0 1 4.6 3.4Z", 1.8), (line(8, 20.4, 8, 14, 16, 14, 16, 20.4), 1.8)],
    "open": [("M12 14.6V3.4M7.4 8L12 3.4L16.6 8M3.6 14V19.4A1.2 1.2 0 0 0 4.8 20.6H19.2A1.2 1.2 0 0 0 20.4 19.4V14", 1.8)],
}
def part(d, k):
    if k == "cut": return f'{{"{d}", 0, 1, false, true}}'
    if k == "line": return f'{{"{d}", 1.7f, 1, false, true}}'
    return f'{{"{d}", {("%g" % k) + ("f" if "." in "%g" % k else "")}}}'
def shape(name, parts, w=24, h=24): return f"inline constexpr Shape {name}{{{w}, {h}, {{\n    " + ",\n    ".join(part(*p) for p in parts) + "}};\n"
p, w, h = shell()
out = "#pragma once\n#include \"shape.hpp\"\n\n// Written by tools/icons.py. The shell of Nautilus and the icons of the menu.\nnamespace nautilus::icon {\nusing rez::Shape;\n"
out += shape("shell", p, w, h) + "".join(shape(k, v) for k, v in icons.items()) + "} // namespace nautilus::icon\n"
(ROOT / "framework/headers/icons.hpp").write_text(out, "utf-8")
print(len(icons) + 1, "icons,", max(len(v) for v in icons.values()), "parts at most")
