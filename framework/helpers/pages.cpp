#include "../headers/menu.hpp"

namespace nautilus {
namespace {
constexpr float lx = 31.5f, rx = 665, lr = 614.5f, rr = 1248;       // the edges of the rows in both columns
}

void Menu::TriggerPage(const Canvas& c) {
    Column(c, 0, 725, [&](const Canvas& w, float s) {
        const Canvas c = w.At(0, -s);
        Card(c, {12, 81, 622, 267});
        Label(c, lx, 115, "Enable trigger", true, "Clicks when the crosshair is on a target. Click the key to change it.");
        if (Chip(c, c.Id("key"), 546.5f, 115, Name(set.triggerKey, true))) Ask(set.triggerKey, Settings{}.triggerKey);
        Toggle(c, c.Id("on"), lr, 115, set.trigger);
        Hair(c, lx, 149.5f);
        Label(c, lx, 184, "Trigger while moving", true, "Works while you walk. The gear chooses the keys.");
        if (IconHit(c, c.Id("keys"), 531.5f, 183.5f, icon::gear, 28.5f, look.light ? look.faint : hex(0x6B6A72), look.text, 38)) {
            dialog = HeldKeys, delayEdit = delayWas = set.heldDelay;
            for (int i = 0; i < 4; i++) heldEdit[i] = heldWas[i] = set.held[i];
        }
        Toggle(c, c.Id("moving"), lr, 184, set.moving);
        Hair(c, lx, 218.5f);
        Label(c, lx, 253, "Click sound");
        const Box volume{520, 250.5f, 60, 5};
        c.Fill(volume, look.track, 2.5f);
        if (c.Drag(c.Id("volume"), volume.Grow(6, 12))) set.sound = std::round(unit((c.Mouse().x - volume.x) / volume.w) * 100);
        const float loud = c.Ease(c.Id("loud"), set.sound / 100, 20);
        c.Fill({volume.x, volume.y, volume.w * loud, volume.h}, accent, 2.5f);
        const float grip = c.Go(c.Id("grip"), c.Hot(volume.Grow(6, 12)) || c.ctx->active == c.Id("volume"), quick);
        if (grip > 0) c.Fade(grip).Disc(volume.x + volume.w * loud, 253, 6, look.knob);
        c.Text(508.5f, 253, Format("%.0f%%", double(set.sound)), look.text, fText, 1, c.ctx->faces[fText].size * .9f);
        if (IconHit(c, c.Id("mute"), 602, 253, set.sound > 0 ? icon::speaker : icon::mute, 22, look.dim, look.text, 32)) set.sound = set.sound > 0 ? 0.f : 60.f;
        static constexpr const char* sounds[]{"Logitech MX Master 3", "Soft click", "Default"};
        Select(c, c.Id("sound"), {lx, 278, 583, 51}, sounds, set.click, &icon::mouse);

        Card(c, {12, 361, 622, 349});
        static constexpr const char* weapons[]{"Sword", "Axe", "Mace"};
        static constexpr const Shape* icons[]{&icon::sword, &icon::axe, &icon::mace};
        static constexpr const char* times[]{"600", "1000", "1650"};
        Label(c, lx, 395.5f, "Cooldown", true, "The time a weapon needs between two full hits.");
        c.Text(609.5f, 395.5f, std::string("( ") + times[set.weapon] + " " + L("ms") + " )", look.dim, fText, 1);
        Segments(c, c.Id("weapon"), {lx, 420.5f, 583, 58}, weapons, set.weapon, icons, 23);
        RangeRow(c, "Left click duration", lx, 513, set.clickFrom, set.clickTo, 0, 200, 1, "%.0f", "ms", "How long the left button stays down, picked at random between both values.");
        Hair(c, lx, 578.5f);
        RangeRow(c, "Randomize attack interval", lx, 613.8f, set.jitterFrom, set.jitterTo, -50, 50, 1, "%.0f", "ms", "A random offset for each attack, so no two are alike.");
    });
    Column(c, 1, 765, [&](const Canvas& w, float s) {
        const Canvas c = w.At(0, -s);
        Card(c, {646, 81, 622, 339});
        focus = Outline(c, c.Id("focus"), c.IsOpen(c.Id("picker"))), focusCard = Box{646, 81 - s, 622, 339}.Grow(4);
        c.Symbol(677, 115, icon::help, look.text, 26);
        Hint(c, Box::Around({677, 115}, 30, 30), "The color the crosshair has, and the one it takes on a target. Click a preview to change it.");
        Label(c, 708, 115, "Crosshair center");
        const float width = c.Text(1242, 115, "1920 \xc3\x97 1080", look.dim, fText, 1, c.ctx->faces[fText].size * .862f);
        c.Symbol(1242 - width - 21, 115.5f, icon::monitor, look.dim, 23);
        Preview(c, {665.5f, 146, 286.5f, 198}, 0), Preview(c, {962.5f, 146, 286.5f, 198}, 1);
        if (Button(c, c.Id("reset"), {665.5f, 362, 146, 38}, "Reset", look.control, look.text, &icon::undo, 54)) {
            const Settings usual;
            for (int i = 0; i < 2; i++) set.markHue[i] = usual.markHue[i], set.markSat[i] = usual.markSat[i], set.markTone[i] = usual.markTone[i];
            set.crossX = usual.crossX, set.crossY = usual.crossY;
        }
        c.Text(978, 381, "X:", look.text, fText, 0, c.ctx->faces[fText].size * .94f), c.Text(1121, 381, "Y:", look.text, fText, 0, c.ctx->faces[fText].size * .94f);
        Stepper(c, c.Id("x"), {1005, 362, 101, 38}, set.crossX, 0, 1919), Stepper(c, c.Id("y"), {1148, 362, 101, 38}, set.crossY, 0, 1079);

        Card(c, {646, 433, 622, 320});
        static constexpr const char* levels[]{"Low", "Medium", "High"};
        static constexpr const char* times[]{"1.50", "0.75", "0.25"};
        Label(c, 667, 467.5f, "Frame read delay", true, "How long a frame is read before it counts.");
        c.Text(1248, 467.5f, std::string("( ") + times[set.delay] + " " + L("ms") + " )", look.dim, fText, 1);
        Segments(c, c.Id("delay"), {667, 492.5f, 583, 58}, levels, set.delay);
        SliderRow(c, "Detection stability", 667, 585, set.checks, 1, 4, 1, "%.0f", set.checks > 1 ? "checks" : "check", "How many frames in a row have to agree.");
        Hair(c, 667, 650.5f);
        SliderRow(c, "Repeat hit delay", 667, 686, set.repeat, 0, 1000, 10, "%.0f", "ms");
    });
}

void Menu::Preview(const Canvas& c, Box b, int which) {
    const ImGuiID id = c.Id("picker");
    const bool own = c.IsOpen(id) && mark == which;
    const float on = c.Go(c.Id("own", which), own, {.16f, ease::css}), over = c.Go(c.Id("over", which), c.Hot(b), quick);
    c.Fill(b, mix(look.control, look.over, over * .5f), -20);
    if (c.ctx->gpu) c.Effect(c.Make(b, -20, c.ctx->gpu->Shader("night")).Set(0, accent).Set(1, 142, float(which) + .37f, look.light, c.z));
    const ImVec2 m{b.x + 143.5f, b.y + 70.5f};
    const ImU32 line = mix(accent, white, .72f), color = Mark(set, which);
    c.Ring(m.x, m.y, 46, alpha(line, .85f), 1.3f);
    for (int i = 0; i < 48; i++) {
        const float a = float(i) * pi / 24, cs = std::cos(a), sn = std::sin(a);
        if (i % 12 == 0) c.Line(m.x + cs * 37.5f, m.y + sn * 37.5f, m.x + cs * 59.5f, m.y + sn * 59.5f, line, 1.9f);
        else c.Line(m.x + cs * 49.3f, m.y + sn * 49.3f, m.x + cs * (i % 3 ? 53.f : 58.f), m.y + sn * (i % 3 ? 53.f : 58.f), alpha(line, i % 3 ? .55f : .7f), 1.1f);
    }
    const float dx = std::clamp(float(set.crossX - 960) * .5f, -30.f, 30.f), dy = std::clamp(float(set.crossY - 539) * .5f, -30.f, 30.f);
    const ImVec2 q{m.x + c.Ease(c.Id("dx", which), dx, 18), m.y + c.Ease(c.Id("dy", which), dy, 18)};
    c.Fill(Box::Around(q, 23.5f, 6.4f), color), c.Fill(Box::Around(q, 6.4f, 23.5f), color);
    const float y = b.y + 170;
    c.Text(b.x + 17.5f, y, L(which ? "Activation" : "Default"), look.text, fText, 0, c.ctx->faces[fText].size * .878f);
    c.Text(b.Right() - 50.5f, y, Format("#%06X", Color::From(color).Rgb24()), look.dim, fText, 1, c.ctx->faces[fText].size * .876f);
    c.Disc(b.Right() - 28, y, 10.8f, color);
    if (look.light) c.Ring(b.Right() - 28, y, 10.8f, hex(0x2A2844, .18f), 1);
    if (on > 0) c.Fade(on).Frame(b.Grow(1), accent, -21, 2);
    if (!c.Click(c.Id("preview", which), b)) return;
    if (own) { c.ctx->Close(id); return; }
    mark = which;
    const ImVec2 swatch{b.Right() - 28, y};
    Popup& p = c.Open(id, {608, 345, 400, 458}, [this](Canvas& c, Popup& p) { Picker(c, p); });
    p.in = .2f, p.out = .16f;
    c.Set(ImHashStr("picker.x"), c.P(swatch).x), c.Set(ImHashStr("picker.y"), c.P(swatch).y);
}

// It unfolds out of the colour dot: first high and narrow, then wide; then the dots spread from the top
void Menu::Picker(Canvas& c0, Popup& p) {
    const float w = p.size.x, h = p.size.y, high = p.open ? ease::out(unit(p.t * 1.35f)) : ease::inOut(p.t), wide = p.open ? ease::inOut(p.t) : ease::in(p.t);
    const ImVec2 from = c0.Local({c0.Get(ImHashStr("picker.x")), c0.Get(ImHashStr("picker.y"))});
    const bool whole = p.t >= 1;
    if (!whole) c0.Begin();
    const Canvas c = c0.Dead(!whole);
    const Box all{0, 0, w, h};
    c.Shadow(all, 24, 13, hex(0, look.light ? .2f : .5f), {0, 8});
    c.Fill(all, look.light ? look.card : hex(0x1D1C21), -24), c.Frame(all, look.light ? look.rim : hex(0xFFFFFF, .025f), -24, 1);

    // which of both colours
    const Box tabs{15, 15, 370, 53};
    c.Fill(tabs, look.control, -17);
    const float at = c.Go(c.Id("tab"), float(mark), {.2f, ease::inOut});
    c.Fill({19.5f + at * 180.5f, 19.5f, 180.5f, 44}, look.light ? look.cellOn : hex(0x35333E), -13);
    for (int i = 0; i < 2; i++) {
        const Box k{19.5f + float(i) * 180.5f, 19.5f, 180.5f, 44};
        const char* name = L(i ? "Activation" : "Default");
        const float tw = c.Width(name, fText, c.ctx->faces[fText].size * .97f), x = k.Center().x - (tw + 23) / 2, on = c.Go(c.Id("tabon", i), mark == i, calm);
        c.Disc(x + 6.5f, k.Center().y, 6.6f, Mark(set, i));
        if (look.light) c.Ring(x + 6.5f, k.Center().y, 6.6f, hex(0x2A2844, .2f), 1);
        c.Text(x + 23, k.Center().y, name, mix(look.dim, look.text, on), fText, 0, c.ctx->faces[fText].size * .97f);
        if (c.Click(c.Id("which", i), k)) mark = i;
    }
    float &hue = set.markHue[mark], &sat = set.markSat[mark], &tone = set.markTone[mark];
    const ImU32 color = Mark(set, mark), clean = Color::Hsv(std::min(hue, .9999f), sat, 1).Opaque();

    // white, colour, black in three pieces; the middle one is the grip
    const Box tones{15, 80, 68, 291};
    constexpr float grip = 18, gap = 7;
    if (c.Drag(c.Id("tone"), tones.Grow(3))) tone = unit((c.Mouse().y - tones.y - grip / 2) / (tones.h - grip));
    const float t = c.Ease(c.Id("toneat"), tone, 24), y = tones.y + t * (tones.h - grip);
    const auto piece = [&](float a, float b) {
        if (b - a < 2 || !c.ctx->gpu) return;
        c.Effect(c.Make({tones.x, a, tones.w, b - a}, std::min(9.f, (b - a) / 2), c.ctx->gpu->Shader("tone")).Set(0, clean).Set(1, (a - tones.y) / tones.h, (b - tones.y) / tones.h, pure));
    };
    piece(tones.y, y - gap), piece(y + grip + gap, tones.Bottom());
    c.Fill({tones.x, y, tones.w, grip}, color, 8);
    if (look.light) c.Frame({tones.x, y, tones.w, grip}, hex(0x2A2844, .14f), 8, 1);

    // hue from left to right, less colour from top to bottom
    const Box field{96, 80, 289, 291};
    constexpr int n = 13;
    constexpr float step = 20.25f, fx = 119, fy = 104;
    c.Fill(field, look.control, -14);
    if (c.Drag(c.Id("field"), field)) hue = unit((c.Mouse().x - fx) / (step * (n - 1))), sat = 1 - unit((c.Mouse().y - fy) / (step * (n - 1)));
    const float mx = c.Ease(c.Id("mx"), hue * (n - 1), 26), my = c.Ease(c.Id("my"), (1 - sat) * (n - 1), 26), since = p.age - p.in * .8f;
    for (int j = 0; j < n; j++)
        for (int i = 0; i < n; i++) {
            const float away = std::hypot(float(i) - mx, float(j) - my), close = std::exp(-away * away / 5.2f), s = 1 - float(j) / (n - 1);
            const float come = p.open ? ease::outBack(ramp(0, .12f, since - .019f * std::hypot(float(i) - 6, float(j)))) : 1;
            if (come <= 0) continue;
            const float v = lerp(look.light ? .80f : .50f + .15f * (1 - s), 1, unit(close * 1.5f));
            c.Disc(fx + float(i) * step, fy + float(j) * step, (3.7f + 5.3f * close) * come, Color::Hsv(std::min(float(i) / (n - 1), .9999f), (1 - (1 - s) * (1 - s)) * (look.light ? .9f : .86f + .10f * close), v).Opaque());
        }
    const float seen = p.open ? ease::outBack(ramp(.02f, .2f, since)) : 1, r = 19 * seen, x = fx + mx * step, z = fy + my * step;
    if (r > 0) {
        c.Shadow(Box::Around({x, z}, 2 * r, 2 * r), r, 9, alpha(color, .55f));
        c.Disc(x, z, r, color);
        c.Fade(unit(seen)).Symbol(x, z, icon::plus, luma(color) > .72f ? hex(0x5A5866) : white, 25 * std::min(1.f, seen));
    }

    // keep it, its number, copy it
    const Box keep{15, 383, 60, 60}, hex_{87, 383, 298, 60};
    const float over = c.Go(c.Id("keepover"), c.Hot(keep), quick);
    c.Fill(keep.Grow(over), color, -16);
    if (look.light) c.Frame(keep.Grow(over), hex(0x2A2844, .14f), -16, 1);
    c.Symbol(keep.Center().x, keep.Center().y, icon::plus, luma(color) > .72f ? hex(0x5A5866) : white, 26);
    if (c.Click(c.Id("keep"), keep)) {
        kept.push_back({hue, sat, tone});
        if (kept.size() > 5) kept.erase(kept.begin());
    }
    c.Fill(hex_, look.control, -16);
    const std::string text = Format("#%06X", Color::From(color).Rgb24());
    float pen = 106;
    for (int i = 0; i < 7; i++) {                       // a digit that changes fades over the old one
        const ImGuiID id = c.Id("digit", i);
        const int now = int(text[size_t(i)]), last = c.ctx->store.GetInt(id, now);
        float& age = *c.ctx->store.GetFloatRef(sub(id, 1), 1.f);
        if (now != last) c.ctx->store.SetInt(sub(id, 2), last), age = 0;
        c.ctx->store.SetInt(id, now), age = std::min(1.f, age + c.ctx->dt / .13f);
        const char a[2]{char(now), 0}, b[2]{char(c.ctx->store.GetInt(sub(id, 2), now)), 0};
        const float wide_ = i ? 16.4f : 17.f;
        if (age < 1) c.Fade(1 - age).Moving().Text(pen + wide_ / 2, 413 - 5 * age, b, look.text, fHex, .5f);
        c.Fade(age).Moving(age < 1).Text(pen + wide_ / 2, 413 + 5 * (1 - age), a, look.text, fHex, .5f);
        pen += wide_;
    }
    for (size_t i = 0; i < kept.size(); i++) {
        const float kx = 338 - 21 * float(kept.size() - i), size = c.Go(c.Id("kept", int(i)), 1, {.2f, ease::out});
        Settings s;
        s.markHue[0] = kept[i][0], s.markSat[0] = kept[i][1], s.markTone[0] = kept[i][2];
        const Box k = Box::Around({kx, 413}, 20, 30);
        c.Disc(kx, 413, 7 * size + c.Go(c.Id("kepthot", int(i)), c.Hot(k), quick) * 1.2f, Mark(s, 0));
        if (c.Click(c.Id("take", int(i)), k)) hue = kept[i][0], sat = kept[i][1], tone = kept[i][2];
    }
    if (IconHit(c, c.Id("copy"), 360, 413, icon::copy, 21, look.dim, look.text, 38)) ImGui::SetClipboardText(text.c_str()), Say("Color copied");

    if (!whole) {
        LayerStyle s;
        const Box to{lerp(from.x - 4, 0, wide), lerp(from.y - 2, 0, high), lerp(8, w, wide), lerp(8, h, high)};
        constexpr float edge = 60;                      // the shadow belongs to it
        const float kx = to.w / w, ky = to.h / h;
        s.box = all.Grow(edge), s.plane = true, s.opacity = unit(p.t * 5);
        const float l = to.x - edge * kx, tt = to.y - edge * ky, rr_ = to.Right() + edge * kx, b = to.Bottom() + edge * ky;
        s.corner[0] = {l, tt}, s.corner[1] = {rr_, tt}, s.corner[2] = {rr_, b}, s.corner[3] = {l, b};
        c0.End(s);
    }
}

void Menu::RedirectPage(const Canvas& c) {
    // Minecraft: counts of the mouse = angle / (0.15 * 8 * f^3) with f = 0.6 * sensitivity + 0.2
    const float f = .6f * set.sensitivity / 100 + .2f, cm = set.angle / (.15f * 8 * f * f * f) / std::max(1.f, set.dpi) * 2.54f;
    Column(c, 0, 829, [&](const Canvas& w, float s) {
        const Canvas c = w.At(0, -s);
        Card(c, {12, 81, 622, 210});
        Label(c, lx, 115, "Enable KB Redirect", true, "Turns the view for one hit and brings it back.");
        if (Chip(c, c.Id("key"), 546.5f, 115, Name(set.redirectKey, true))) Ask(set.redirectKey, Settings{}.redirectKey);
        Toggle(c, c.Id("on"), lr, 115, set.redirect);
        Hair(c, lx, 149.5f);
        static constexpr const char* ways[]{"On key press", "With trigger"};
        Label(c, lx, 184, "Activation");
        c.Text(614, 184, L(set.activation ? "One hit per trigger" : "One hit per press"), look.dim, fText, 1, c.ctx->faces[fText].size * .89f);
        Segments(c, c.Id("way"), {lx, 213.5f, 583, 58}, ways, set.activation);
        Card(c, {12, 304, 622, 199});
        SliderRow(c, "Mouse DPI", lx, 337.5f, set.dpi, 100, 6400, 50, "%.0f");
        Hair(c, lx, 403);
        SliderRow(c, "In-game sensitivity", lx, 438.3f, set.sensitivity, 0, 100, 1, "%.0f", "%");
        Card(c, {12, 515, 622, 299});
        RangeRow(c, "Turn speed", lx, 548.5f, set.speedFrom, set.speedTo, 10, 200, 1, "%.0f", "cm/s");
        Hair(c, lx, 614);
        RangeRow(c, "Pause during turn", lx, 649, set.pauseFrom, set.pauseTo, 0, 150, 1, "%.0f", "ms");
        Hair(c, lx, 714.5f);
        RangeRow(c, "Delay before click", lx, 749.3f, set.waitFrom, set.waitTo, 0, 100, 1, "%.0f", "ms");
    });
    Column(c, 1, 780, [&](const Canvas& w, float s) {
        // the card with the dial gets smaller first, then everything below moves
        const float k = unit(s / 60), up = s;
        Card(w, {646, 81, 622, 390 - up});
        const float x = lerp(731, 714, k), y = lerp(168, 132.5f, k), r = lerp(65, 40.5f, k), tx = lerp(826, 776, k);
        const float shown_ = w.Go(w.Id("angle"), set.angle, {w.ctx->active ? .12f : .55f, ease::inOut});
        Dial(w, x, y, r, shown_, icon::swap, lerp(33, 21, k));
        Hint(w, Box::Around({x, y}, 2 * r, 2 * r), "From DPI and sensitivity: how away the mouse moves and how long it takes.");
        const float size = w.ctx->faces[fText].size;
        w.Moving(k > 0 && k < 1).Text(tx, lerp(129.5f, 102.5f, k), L("Turn angle"), mix(look.dim, look.text, .55f), fText, 0, size * lerp(.99f, .77f, k));
        w.Moving(k > 0 && k < 1).Text(tx, y, Format("%.0f\xc2\xb0", double(shown_)), look.text, k > .5f ? fNumberSmall : fNumber, 0, lerp(35, 26.5f, k));
        const std::string sub_ = Format("%.2f ", double(cm)) + L("cm") + "  \xc2\xb7  " + Format("%.0f\xe2\x80\x93%.0f ", double(cm / set.speedTo * 1000), double(cm / set.speedFrom * 1000)) + L("ms");
        const float same = std::abs(set.angle - shown_) < .5f, seen = w.ctx->active ? 1 : w.Go(w.Id("sub"), same, {.16f, ease::css});
        w.Fade(seen).Moving(k > 0 && k < 1).Text(tx, lerp(207.5f, 165, k), sub_, look.dim, fText, 0, size * lerp(.96f, .77f, k));

        const Canvas c = w.At(0, -up);
        static constexpr const char* angles[]{"90\xc2\xb0", "180\xc2\xb0", "360\xc2\xb0", "540\xc2\xb0"};
        static constexpr float values[]{90, 180, 360, 540};
        int at = 0;
        for (int i = 0; i < 4; i++) if (std::abs(values[i] - set.angle) < std::abs(values[at] - set.angle)) at = i;
        if (Segments(c, c.Id("angles"), {rx, 246, 583, 58}, angles, at)) set.angle = values[at];
        Label(c, rx, 338, "Random angle", set.randomAngle);
        Toggle(c, c.Id("random"), rr, 338, set.randomAngle);
        Hair(c, rx, 372);
        SliderRow(c, "Exact angle", rx, 407.3f, set.angle, 1, 540, 1, "%.0f", "\xc2\xb0");
        Card(c, {646, 483.5f, 622, 281});
        static constexpr const char* sides[]{"Left", "Right", "Random"};
        Label(c, rx, 517.5f, "Direction");
        Segments(c, c.Id("side"), {rx, 542, 583, 58}, sides, set.direction);
        SliderRow(c, "Cursor return accuracy", rx, 631, set.accuracy, 0, 100, 1, "%.0f", "%", "How close the view comes back to where it was.");
        Hair(c, rx, 696.5f);
        Label(c, rx, 731, "Return camera", set.returnCamera);
        Toggle(c, c.Id("return"), rr, 731, set.returnCamera);
    });
}

// three small windows in the colours of the looks
void Menu::Themes(const Canvas& c) {
    static constexpr const char* names[]{"Dark", "Light", "System"};
    for (int i = 0; i < 3; i++) {
        const Box b{35 + 197.5f * float(i), 105.5f, 180, 131};
        const float on = c.Go(c.Id("chosen", i), set.theme == i, {.2f, ease::css}), over = c.Go(c.Id("over", i), c.Hot(b), quick);
        const auto half = [&](Box part, bool lit) {
            const Clip k(c, part);
            const ImU32 desk = lit ? hex(0xCDCED8) : hex(0x101012), side = lit ? hex(0xEAEAED) : hex(0x202123), sheet = lit ? hex(0xF4F4F5) : hex(0x18181A), ink = lit ? hex(0xCDCDD3) : hex(0x56575B), tile = lit ? hex(0xE3E3E6) : hex(0x323336);
            k.Fill(b, desk, -14);
            const Box win{b.x + 31, b.y + 27, 149, 110};
            const Clip in(k, b);
            in.Fill4(win, side, 11, 0, 0, 0);
            if (!lit) in.Line(win.x + 11, win.y + .5f, win.Right(), win.y + .5f, hex(0xFFFFFF, .14f), 1), in.Line(win.x + .5f, win.y + 11, win.x + .5f, win.Bottom(), hex(0xFFFFFF, .10f), 1);
            in.Fill4({win.x + 45, win.y + (lit ? 0.f : 1.f), 104, 110}, sheet, 11, 0, 0, 0);
            for (int d = 0; d < 3; d++) in.Disc(win.x + 9 + 7 * float(d), win.y + 8, 2.4f, ink);
            in.Fill({win.x + 7, win.y + 22.5f, 25, 4.4f}, ink, 2.2f), in.Fill({win.x + 7, win.y + 32, 19, 4.4f}, ink, 2.2f), in.Fill({win.x + 7, win.y + 41.5f, 13, 4.4f}, ink, 2.2f);
            in.Disc(win.x + 11.5f, win.y + 89.5f, 5, ink), in.Fill({win.x + 21, win.y + 87.5f, 15, 4.2f}, ink, 2.1f);
            in.Fill({win.x + 54, win.y + 22.5f, 20, 4.4f}, ink, 2.2f), in.Fill({win.x + 54, win.y + 87.5f, 29, 4.2f}, ink, 2.1f);
            for (int d = 0; d < 3; d++) in.Fill({win.x + 54 + 32 * float(d), win.y + 47.5f, 27.5f, 27.5f}, tile, 5);
        };
        if (i == 2) half({b.x, b.y, 89.5f, b.h}, true), half({b.x + 89.5f, b.y, b.w - 89.5f, b.h}, false);
        else half(b, i == 1);
        // the corners of the desk are round, what lies over them is cut off by the card
        const Box ring = b.Grow(5);
        c.Frame(b.Grow(8), look.card, -22, 8.6f);
        c.Frame(b, look.light ? hex(0x2A2844, .12f) : hex(0xFFFFFF, .07f), -14, 1);
        if (on > 0 || over > 0) c.Fade(std::max(on, over * .4f)).Frame(ring.Grow(-2 * (1 - on)), look.light ? hex(0x6D6C79) : hex(0x6A6A70), -19, 1.8f);
        c.Text(b.Center().x, 258.5f, L(names[i]), mix(look.dim, look.text, on), fText, .5f, c.ctx->faces[fText].size * .93f);
        if (c.Click(c.Id("theme", i), {b.x, b.y, b.w, 165})) set.theme = i;
    }
}
void Menu::Hue(const Canvas& c0, const char* name, float y, float& v, bool rainbow) {
    const Canvas c = c0.In(name);
    Label(c, lx, y - 42.5f, name);
    const Box b{79, y - 18.5f, 489, 37};
    const auto pure_ = [&](float h) { return Color::Hsv(std::fmod(h, 1.f), .93f, .97f).Opaque(); };
    if (rainbow) {
        for (int i = 0; i < 6; i++)
            c.Gradient({b.x + b.w / 6 * float(i) - (i ? .5f : 0.f), b.y, b.w / 6 + (i ? .5f : 0.f), b.h}, pure_(float(i) / 6), pure_(float(i + 1) / 6), i == 0 || i == 5 ? 18.5f : 0.f, 1, 0, i == 0 ? ImDrawFlags_RoundCornersLeft : i == 5 ? ImDrawFlags_RoundCornersRight : ImDrawFlags_RoundCornersNone);
    } else {
        c.Gradient(b, hex(0xE9E8EE), Color::Hsv(std::fmod(set.hue + .008f, 1.f), .87f, .97f).Opaque(), 18.5f);
    }
    const ImGuiID id = c.Id("bar");
    if (c.Drag(id, b)) v = unit((c.Mouse().x - b.x - 8) / (b.w - 16));
    const float x = b.x + 8 + c.Ease(c.Id("at"), v, c.ctx->active == id ? 34.f : 18.f) * (b.w - 16);
    for (int i = 0; i < 23; i++) {
        const float dx = b.x + 15.5f + 20.7f * float(i);
        c.Disc(dx, y, 3.6f * unit((std::abs(dx - x) - 6) / 4), rainbow || dx > b.x + b.w * .45f ? hex(0xFFFFFF, .24f) : hex(0x4A4770, .13f));
    }
    const float press = c.Go(c.Id("press"), c.ctx->active == id || c.Hot(b), quick);
    c.Fill(Box::Around({x, y}, 8 + press, 24 + 2 * press), white, 4);
    for (int i = 0; i < 2; i++) {
        const Box k = Box::Around({i ? 597.f : 49.f, y}, 34, 34);
        const float over = c.Go(c.Id("step", i), c.Hot(k), quick);
        c.Disc(k.Center().x, y, 17, mix(look.control, look.over, over));
        c.Symbol(k.Center().x, y, i ? icon::plus : icon::minus, mix(look.dim, look.text, over), 14.5f, 1.25f);
        if (Repeat(c, c.Id("button", i), k)) v = unit(v + (i ? .01f : -.01f));
    }
}

void Menu::OptionsPage(const Canvas& c) {
    Column(c, 0, 1237, [&](const Canvas& w, float s) {
        const Canvas c = w.At(0, -s);
        Card(c, {12, 81, 622, 412});
        Themes(c);
        Hair(c, lx, 284.5f);
        Hue(c, "Hue", 362.5f, set.hue, true), Hue(c, "Saturation", 456.5f, set.saturation, false);
        Card(c, {12, 506, 622, 300});
        SliderRow(c, "Interface scale", lx, 540, set.scale, 50, 150, 5, "%.0f", "%");
        Hair(c, lx, 605.5f);
        SliderRow(c, "HUD scale", lx, 640.5f, set.hudScale, 50, 150, 5, "%.0f", "%");
        Hair(c, lx, 706);
        SliderRow(c, "Font size", lx, 741, set.fontSize, 50, 150, 5, "%.0f", "%");
        Card(c, {12, 819, 622, 403});
        static constexpr const char* weights[]{"Regular", "Medium weight"};
        static constexpr const char* fonts[]{"SF Pro", "Inter", "System"};
        static constexpr const char* tips[]{"On hover", "Right click", "Off"};
        Label(c, lx, 853, "Font weight");
        Segments(c, c.Id("weight"), {lx, 877.5f, 583, 58}, weights, set.weight);
        Hair(c, lx, 954.5f);
        Label(c, lx, 988, "Interface font");
        Select(c, c.Id("font"), {lx, 1012.5f, 583, 51}, fonts, set.font);
        Hair(c, lx, 1086);
        Label(c, lx, 1120, "Tooltips");
        Segments(c, c.Id("tips"), {lx, 1144.5f, 583, 58}, tips, set.tips);
    });
    Column(c, 1, 1058, [&](const Canvas& w, float s) {
        const Canvas c = w.At(0, -s);
        Card(c, {646, 81, 622, 323});
        Label(c, rx, 115, "Menu shortcut");
        if (Chip(c, c.Id("menukey"), rr, 115, Name(set.menuKey, true))) Ask(set.menuKey, Settings{}.menuKey);
        Hair(c, rx, 149.5f);
        Label(c, rx, 184, "Pause shortcut");
        if (Chip(c, c.Id("pausekey"), rr, 184, Name(set.pauseKey, true))) Ask(set.pauseKey, Settings{}.pauseKey);
        Hair(c, rx, 218.5f);
        static constexpr const char* seen[]{"Show", "Hide"};
        Label(c, rx, 253, "HUD visibility");
        Segments(c, c.Id("hud"), {rx, 278.5f, 583, 58}, seen, set.hud);
        Label(c, rx, 371, "Show HUD in game", set.hudInGame);
        Toggle(c, c.Id("ingame"), rr, 370.5f, set.hudInGame);
        Card(c, {646, 416.5f, 622, 135});
        Label(c, rx, 450, "Streamer mode", set.streamer, "Hides the overlay from recordings. Sample switch without a function here.");
        Toggle(c, c.Id("streamer"), rr, 450, set.streamer);
        Hair(c, rx, 484.5f);
        Label(c, rx, 519, "Fullscreen", set.fullscreen, "Covers the whole screen: dimming and particles lie behind the menu.");
        Toggle(c, c.Id("full"), rr, 519, set.fullscreen);
        Card(c, {646, 564, 622, 236});
        Label(c, rx, 598, "Show particles", set.particles);
        Toggle(c, c.Id("particles"), rr, 598, set.particles);
        Hair(c, rx, 631.5f);
        Label(c, rx, 666, "Blur HUD background", set.blur);
        Toggle(c, c.Id("blur"), rr, 666, set.blur);
        Hair(c, rx, 700.5f);
        SliderRow(c, "Background dimming", rx, 735, set.dimming, 0, 100, 1, "%.0f", "%");
        Card(c, {646, 813, 622, 230});
        static constexpr const char* languages[]{"English", "Russian"};
        Label(c, rx, 847, "Interface language");
        Select(c, c.Id("language"), {rx, 872, 583, 51}, languages, set.language);
        Hair(c, rx, 943);
        SliderRow(c, "Animation speed", rx, 977.5f, set.speed, 50, 150, 5, "%.0f", "%");
    });
}
} // namespace nautilus
