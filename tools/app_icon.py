"""Draws framework/data/app.ico: the shell of framework/headers/icons.hpp on a dark tile. python tools/app_icon.py  (needs Pillow)"""
import io, math, re, struct
from pathlib import Path
from PIL import Image, ImageDraw
ROOT = Path(__file__).resolve().parents[1]
SIZES, FINE = (16, 20, 24, 32, 40, 48, 64, 128, 256), 8

def flat(d):
    out, at = [], (0, 0)
    for verb, numbers in re.findall(r"([A-Z])([^A-Z]*)", d):
        v = [float(n) for n in re.findall(r"-?\d*\.?\d+", numbers)]
        if verb == "M": at = (v[0], v[1]); out.append([at]); v = v[2:]; verb = "L"
        if verb == "L":
            for i in range(0, len(v), 2): at = (v[i], v[i + 1]); out[-1].append(at)
        elif verb in "CQ":
            n = 6 if verb == "C" else 4
            for i in range(0, len(v), n):
                p = [at] + [(v[i + k], v[i + k + 1]) for k in range(0, n, 2)]; at = p[-1]
                for s in range(1, 25):
                    q, t = p, s / 24
                    while len(q) > 1: q = [((1 - t) * a[0] + t * b[0], (1 - t) * a[1] + t * b[1]) for a, b in zip(q, q[1:])]
                    out[-1].append(q[0])
        elif verb == "A":                       # circles only: both radii are the same
            for i in range(0, len(v), 7):
                r, large, sweep, end = v[i], v[i + 3], v[i + 4], (v[i + 5], v[i + 6])
                d2 = math.dist(at, end); r = max(r, d2 / 2); high = math.sqrt(r * r - d2 * d2 / 4) * (-1 if large == sweep else 1)
                x, y = (at[0] + end[0]) / 2 - high * (end[1] - at[1]) / d2, (at[1] + end[1]) / 2 + high * (end[0] - at[0]) / d2
                a, b = (math.atan2(p[1] - y, p[0] - x) for p in (at, end)); at = end
                turn = (b - a) % (2 * math.pi) if sweep else -((a - b) % (2 * math.pi))
                for s in range(1, 49): out[-1].append((x + r * math.cos(a + turn * s / 48), y + r * math.sin(a + turn * s / 48)))
        elif verb != "Z": raise SystemExit(f"{verb} is not drawn here")
    return out

def picture(size):
    n = size * FINE
    text = re.search(r"Shape shell\{.*?\}\};", (ROOT / "framework/headers/icons.hpp").read_text("utf-8"), re.S)[0]
    tile, rows = Image.new("RGBA", (n, n)), Image.new("RGB", (1, n))
    for y in range(n): rows.putpixel((0, y), tuple(round(a + (b - a) * y / n) for a, b in zip((52, 50, 66), (20, 19, 26))))
    mask, sign = Image.new("L", (n, n)), Image.new("L", (n, n))
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, n - 1, n - 1), n * .23, 255)
    k = n * (.86 if size < 32 else .76) / 660
    for d, stroke in re.findall(r'\{"([^"]*)", ([\d.]+)', text):
        for path in flat(d):
            points = [((x - 330) * k + n / 2, (y - 280) * k + n / 2) for x, y in path]
            draw = ImageDraw.Draw(sign)
            if float(stroke): draw.line(points, 255, round(float(stroke) * k), "curve")
            else: draw.polygon(points, 255)
    tile.paste(rows.resize((n, n)), (0, 0), mask), tile.paste((244, 243, 250), (0, 0), sign)
    return tile.resize((size, size), Image.LANCZOS)

pictures = []
for size in SIZES:
    data = io.BytesIO(); picture(size).save(data, "PNG"); pictures.append(data.getvalue())
head, at = struct.pack("<HHH", 0, 1, len(SIZES)), 6 + 16 * len(SIZES)
for size, data in zip(SIZES, pictures): head += struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0, 1, 32, len(data), at); at += len(data)
(ROOT / "framework/data/app.ico").write_bytes(head + b"".join(pictures))
