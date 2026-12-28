"""Writes framework/tests/tour.play: every control of the three pages, the lists, the picker, both dialogs and the shortcuts once.
Places are units of the window of 1280 x 720, which stands in the middle of a screen of 1920 x 1080 at 75 %. python tools/tour.py"""
from pathlib import Path
out, frame = ["# Written by tools/tour.py; `cmd` lines are those of Menu::Command", "0 cmd intro", "0 move 1500 900"], 175

def at(x, y): return f"{480 + x * .75:.0f} {270 + y * .75:.0f}"
def go(x, y, wait=26):
    global frame; frame += wait; out.append(f"{frame} move {at(x, y)}"); frame += 4
def click(x, y, wait=26):
    global frame; go(x, y, wait); out.extend([f"{frame} down", f"{frame + 3} up", f"{frame + 4} move {at(x, y)}"]); frame += 6
def drag(x, y, to, ty):
    global frame; go(x, y); out.append(f"{frame} down"); frame += 3; go(to, ty, 22); out.append(f"{frame} up"); frame += 3
def wheel(n):
    global frame; out.append(f"{frame} wheel {n}"); frame += 34
def key(*names):
    global frame
    for k in names: out.append(f"{frame} key {k} down"); frame += 2
    for k in reversed(names): out.append(f"{frame} key {k} up"); frame += 2
    frame += 26
def cmd(text): out.append(f"{frame} cmd {text}")

out.append(f"{frame} move 1500 900")
click(590, 115); click(590, 115); click(500, 115)                       # switch, then its key
click(866, 346); key("Ctrl", "K"); click(861, 474); click(500, 115, 40); click(440, 474); click(861, 474)
click(531, 184, 40); click(520, 331); key("D"); drag(620, 414, 700, 414); click(870, 480)
drag(522, 253, 565, 253); click(602, 253); click(602, 253)
click(300, 304); click(200, 414); click(330, 450); click(515, 450)
drag(295, 548, 200, 548); drag(434, 548, 520, 548); click(606, 509); click(489, 518)
click(800, 230, 30); drag(655, 560, 655, 500); drag(850, 640, 740, 500); click(638, 760); drag(655, 500, 655, 640); click(890, 385); click(980, 748); click(1100, 230)
click(1100, 600, 40); key("Escape"); click(740, 381); click(1095, 381); click(1160, 381)
click(770, 522); go(900, 600); wheel(-4)
click(490, 34, 40); click(470, 242); click(531, 115); drag(105, 372, 300, 372); drag(322, 473, 250, 473)
click(1172, 275); click(1225, 338); drag(1230, 442, 900, 442); go(900, 560); wheel(-4); click(765, 520); go(300, 500); wheel(-4)
click(660, 34, 40); click(323, 170); out.append(f"{frame + 60} move {at(323, 170)}"); frame += 60
click(520, 170); click(125, 170, 60); drag(408, 362, 180, 362); drag(536, 456, 300, 456); click(597, 362); click(49, 456)
click(1100, 307); click(813, 307); click(1222, 371); click(1222, 450); click(1222, 519); click(1222, 519); click(1222, 598); click(1222, 666)
go(300, 600); wheel(-10); click(466, 390); click(300, 521); click(150, 436); click(323, 657); click(515, 657); click(130, 657)
go(950, 600); wheel(-10); click(900, 560); click(760, 500); frame += 30; click(900, 560, 30); click(760, 455); drag(956, 674, 1040, 674)
click(1242, 34); click(1130, 95); click(1242, 34, 40); click(1130, 186, 30)
key("Ctrl", "Alt", "Home"); frame += 30; click((1874 - 480) / .75, (920 - 270) / .75); frame += 30; key("F8"); key("F8")
drag(900, 34, 960, 80); key("Space"); key("W")
(Path(__file__).resolve().parents[1] / "framework/tests/tour.play").write_text("\n".join(out) + "\n", "utf-8", newline="\n")
print(frame, "frames")
