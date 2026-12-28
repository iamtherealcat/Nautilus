#include "../headers/controls.hpp"

namespace nautilus {
Tip tip;
int tipMode = 0;
ImVec2 windowCorner{};

// ---------------------------------------------------------------- tooltips
void Hint(const Canvas& c, Box b, const char* text) {
    if (tipMode == 2 || !text || !c.Over(b) || c.ctx->active) return;
    const ImGuiID id = ImHashStr(text);
    const bool right = ImGui::IsMouseClicked(1);
    if (tip.id != id) tip.id = id, tip.age = 0, tip.pinned = false;
    if (right) tip.pinned = true;
    tip.text = L(text), tip.at = c.P(c.Mouse());
    tip.age = tipMode == 1 && !tip.pinned ? 0 : tip.age + c.ctx->dt * 2;       // DrawTip lets it sink by one again
}
void DrawTip(const Canvas& stage) {
    if (ImGui::IsMouseDown(0)) tip.age = 0;
    tip.age = std::clamp(tip.age - stage.ctx->dt, 0.f, .75f);
    const float e = ease::css(ramp(.42f, .58f, tip.age));
    if (e <= 0 || tip.text.empty()) { if (tip.age <= 0) tip.id = 0, tip.pinned = false; return; }
    const Canvas s = stage.Scaled(stage.ctx->faces[fTip].font ? 1.f : 1.f);
    const auto lines = s.Wrap(tip.text, 300, fTip);
    float w = 0;
    for (const auto& l : lines) w = std::max(w, s.Width(l, fTip));
    const float h = float(lines.size()) * 18 + 15;
    ImVec2 at = s.Local(tip.at);
    at.x = std::min(at.x + 14, s.ctx->size.x / s.z - w - 34), at.y += 20;
    if (at.y + h > s.ctx->size.y / s.z - 10) at.y -= h + 34;
    const Canvas c = s.At(at.x, at.y + 4 * (1 - e)).Fade(e);
    const Box b{0, 0, w + 26, h};
    c.Shadow(b, 11, 8, hex(0, look.light ? .16f : .4f), {0, 4});
    c.Fill(b, look.list, 11), c.Frame(b, look.rim, 11, 1);
    for (size_t i = 0; i < lines.size(); i++) c.Text(13, 16.5f + float(i) * 18, lines[i], look.text, fTip);
}

// ---------------------------------------------------------------- small parts
void Label(const Canvas& c, float x, float y, const char* english, bool on, const char* hint) {
    const float a = c.Go(sub(c.Id("label"), english), on, calm);
    const float w = c.Text(x, y, L(english), mix(look.dim, look.text, a), fText);
    Hint(c, {x - 4, y - 16, w + 8, 32}, hint);
}
void Hair(const Canvas& c, float x, float y, float w) { c.Fill({x, y - .5f, w, 1}, look.hair); }
namespace { Box lastCard; }
void Card(const Canvas& c, Box b) {
    lastCard = b;
    c.Fill(b, look.card, -27);
    if (look.light) c.Frame(b, look.edge, -27, 1);
}
float Outline(const Canvas& c, ImGuiID id, bool on) {
    const float a = c.Go(id, on, {.16f, ease::css});
    if (a > 0) c.Fade(a).Frame(lastCard.Grow(3.5f), look.light ? hex(0x2A2844, .30f) : hex(0xFFFFFF, .27f), -30, 1.3f);
    return a;
}
bool Repeat(const Canvas& c, ImGuiID id, Box b) {
    const ImGuiID since = sub(id, 77);
    if (c.Press(b)) { c.ctx->active = id, c.Set(since, 0); return true; }
    if (c.ctx->active != id) return false;
    const float before = c.Get(since), now = before + c.ctx->dt;
    c.Set(since, now);
    return now > .38f && int((now - .38f) / .055f) != int(std::max(0.f, before - .38f) / .055f) && c.Pixels(b).Has(ImGui::GetIO().MousePos);
}
std::string Number(float v, const char* format, const char* suffix) {
    std::string out = Format(format, double(v));
    if (out == "-0") out = "0";
    if (*suffix == '%' || *suffix == '\xc2') return out + suffix;
    return *suffix ? out + " " + L(suffix) : out;
}
bool IconHit(const Canvas& c, ImGuiID id, float x, float y, const Shape& icon, float size, ImU32 color, ImU32 hot, float hit) {
    const Box b = Box::Around({x, y}, hit > 0 ? hit : size + 12, hit > 0 ? hit : size + 12);
    c.Symbol(x, y, icon, mix(color, hot, c.Go(id, c.Hot(b), quick)), size);
    return c.Click(sub(id, 1), b);
}

bool Toggle(const Canvas& c, ImGuiID id, float right, float y, bool& on) {
    const Box b{right - 48, y - 14.2f, 48, 28};
    const float over = c.Go(sub(id, 1), c.Hot(b.Grow(6)), quick);
    const bool hit = c.Click(id, b.Grow(8, 9));
    if (hit) on = !on;
    const float t = c.Go(sub(id, 2), on, {.15f, ease::cssOut}), rest = c.Go(sub(id, 3), on, {.3f, ease::standard});     // the pattern grows after the knob
    Quad q = c.Make(b, 14, c.ctx->gpu ? c.ctx->gpu->Shader("toggle") : -1);
    const float lit = std::max(over, unit(t * 1.4f));
    q.Set(0, mix(look.off, accent, t)).Set(1, mix(look.knobOff, look.knob, look.light ? 1.f : lit)).Set(2, t, std::abs(2 * rest - 1), look.light ? 1.f : 0.f, float(b.w * c.z / 48));
    c.Effect(q);
    return hit;
}
bool Chip(const Canvas& c, ImGuiID id, float right, float y, const std::string& text) {
    const float w = c.Width(text, fSmall), all = c.Ease(sub(id, 2), w + 44.5f, 22);
    const Box b{right - all, y - 14.5f, all, 29};
    const float over = c.Go(id, c.Hot(b), quick);
    c.Fill(b, mix(look.chip, look.over, over), 14.5f);
    c.Text(b.x + 10.5f, y, text, mix(look.dim, look.text, over), fSmall);
    c.Symbol(right - 17.5f, y, icon::keyboard, mix(look.dim, look.text, over), 17);
    return c.Click(sub(id, 1), b);
}

// ---------------------------------------------------------------- sliders
namespace {
constexpr float inset = 12, tall = 20.5f, knobR = 12;
float Place(float v, float from, float to, float x, float w) { return x + inset + ramp(from, to, v) * (w - 2 * inset); }
float Value(float at, float from, float to, float step, float x, float w) {
    return std::clamp(from + std::round(unit((at - x - inset) / (w - 2 * inset)) * (to - from) / step) * step, from, to);
}
void Track(const Canvas& c, float x, float y, float w, float a, float b) {
    const Box t{x, y - tall / 2, w, tall};
    c.Fill(t, look.track, tall / 2);
    const int n = 47;
    for (int i = 0; i < n; i++) {
        const float at = x + 9 + (w - 21.8f) * float(i) / (n - 1);
        const float gone = std::min(std::abs(at - a), std::abs(at - b)) - knobR;            // the dots beside a knob make room for it
        if (at > a && at < b) continue;
        c.Disc(at, y, 2.9f * unit(gone / 3), look.dot);
    }
}
void Part(const Canvas& c, float y, float from, float to, bool open) {     // open: it begins with the round end of the track
    const Box t{from, y - tall / 2, to - from, tall};
    if (t.w < 1) return;
    const ImU32 deep = look.light ? mix(accent, black, .04f) : mix(accent, black, .03f);
    c.Gradient(t, deep, accentPale, std::min(tall / 2, t.w / 2), 1, 0, open ? ImDrawFlags_RoundCornersLeft : ImDrawFlags_RoundCornersNone);
    const float l = from + (open ? 6.f : 0.f);
    c.Fill({l, y - 2.4f, std::max(0.f, to - l), 4.8f}, hex(0xFFFFFF, look.light ? .33f : .27f), open ? 2.4f : 0.f, ImDrawFlags_RoundCornersLeft);
}
void Knob(const Canvas& c, float x, float y, float press) {
    if (!look.light) c.Shadow(Box::Around({x, y}, 2 * knobR, 2 * knobR), knobR, 3, hex(0xE9E4FF, .10f + .10f * press));
    if (look.light) c.Disc(x, y, knobR, accent), c.Disc(x, y, knobR - 2, look.knob);
    else c.Disc(x, y, knobR, look.knob);
}
} // namespace

bool Slider(const Canvas& c, ImGuiID id, float x, float y, float w, float& v, float from, float to, float step) {
    const Box hit{x, y - 15, w, 30};
    const float before = v;
    if (c.Drag(id, hit)) v = Value(c.Mouse().x, from, to, step, x, w);
    const float at = c.Ease(sub(id, 1), Place(v, from, to, x, w), c.ctx->active == id ? 34.f : 17.f), press = c.Go(sub(id, 2), c.ctx->active == id || c.Hot(hit), quick);
    Track(c, x, y, w, x - 20, at);
    Part(c, y, x, at, true);
    Knob(c, at, y, press);
    return v != before;
}
bool Range(const Canvas& c, ImGuiID id, float x, float y, float w, float& a, float& b, float from, float to, float step) {
    const Box hit{x, y - 15, w, 30};
    const float a0 = a, b0 = b, m = c.Mouse().x;
    const ImGuiID second = sub(id, 9);
    const float pa = Place(a, from, to, x, w), pb = Place(b, from, to, x, w);
    const bool later = m > pb || (m > pa && m - pa > pb - m);           // the knob that is closer takes the click
    if (c.Drag(later ? second : id, hit) || c.ctx->active == id || c.ctx->active == second) {
        const float v = Value(m, from, to, step, x, w);
        if (c.ctx->active == second) b = std::max(v, a);
        else if (c.ctx->active == id) a = std::min(v, b);
    }
    const auto rate = [&](ImGuiID k) { return c.ctx->active == k ? 34.f : 17.f; };
    const float l = c.Ease(sub(id, 1), Place(a, from, to, x, w), rate(id)), r = c.Ease(sub(id, 2), Place(b, from, to, x, w), rate(second));
    const float press = c.Go(sub(id, 3), c.Hot(hit), quick);
    Track(c, x, y, w, l, r);
    Part(c, y, l, r, false);
    Knob(c, l, y, press), Knob(c, r, y, press);
    return a != a0 || b != b0;
}
float Spin(const Canvas& c, ImGuiID id, float right, float y, const std::string& text, float& v, float from, float to, float step) {
    const Box up{right - 16, y - 13, 20, 13}, down{right - 16, y, 20, 13};
    if (Repeat(c, sub(id, 1), up)) v = std::min(to, v + step);
    if (Repeat(c, sub(id, 2), down)) v = std::max(from, v - step);
    const float x = right - 7;
    const auto arrow = [&](float side, float hot) {
        c.dl->AddTriangleFilled(c.P(x - 6.2f, y + side * 2), c.P(x + 6.2f, y + side * 2), c.P(x, y + side * 8.6f), c.C(mix(look.dim, look.text, hot)));
    };
    arrow(-1, c.Go(sub(id, 3), c.Hot(up), quick)), arrow(1, c.Go(sub(id, 4), c.Hot(down), quick));
    return right - 21.5f - c.Text(right - 21.5f, y, text, look.text, fText, 1);
}
bool SliderRow(const Canvas& c0, const char* name, float x, float y, float& v, float from, float to, float step, const char* format, const char* suffix, const char* hint) {
    const Canvas c = c0.In(name);
    const float before = v;
    Label(c, x, y, name, true, hint);
    Spin(c, c.Id("spin"), x + 583, y, Number(v, format, suffix), v, from, to, step);
    Slider(c, c.Id("slider"), x, y + 34.8f, 583, v, from, to, step);
    return v != before;
}
bool RangeRow(const Canvas& c0, const char* name, float x, float y, float& a, float& b, float from, float to, float step, const char* format, const char* suffix, const char* hint) {
    const Canvas c = c0.In(name);
    const float a0 = a, b0 = b;
    Label(c, x, y, name, true, hint);
    Spin(c, c.Id("to"), x + 583, y, Number(b, format, suffix), b, a, to, step);
    c.Fill({x + 476.5f, y - .8f, 9, 1.6f}, look.dim);
    Spin(c, c.Id("from"), x + 466, y, Number(a, format, suffix), a, from, b, step);
    Range(c, c.Id("range"), x, y + 34.8f, 583, a, b, from, to, step);
    return a != a0 || b != b0;
}

// ---------------------------------------------------------------- choices
bool Segments(const Canvas& c, ImGuiID id, Box b, std::span<const char* const> names, int& value, const Shape* const* icons, float iconSize) {
    const int n = int(names.size()), before = value;
    c.Fill(b, look.back, -19), c.Frame(b, look.backLine, -19, 1);
    const float gap = 3.4f, pad = 5.5f, w = (b.w - 2 * pad - gap * float(n - 1)) / float(n);
    const auto cell = [&](float i) { return Box{b.x + pad + i * (w + gap), b.y + pad, w, b.h - 2 * pad}; };
    for (int i = 0; i < n; i++) if (look.cell >> 24) c.Fill(cell(float(i)), look.cell, -14);
    // the front edge of the pill leads, the other one follows
    const float goal = float(value), l = c.Go(sub(id, 1), goal, {.2f, goal < c.Seen(sub(id, 1), goal) ? ease::out : ease::inOut}), r = c.Go(sub(id, 2), goal, {.2f, goal > c.Seen(sub(id, 2), goal) ? ease::out : ease::inOut});
    const Box from = cell(std::min(l, r)), to = cell(std::max(l, r)), pill{from.x, from.y, to.Right() - from.x, from.h};
    if (look.light) c.Shadow(pill, 14, 2.5f, hex(0x2A2844, .10f), {0, 1});
    c.Fill(pill, look.cellOn, -14);
    for (int i = 0; i < n; i++) {
        const Box k = cell(float(i));
        const float on = c.Go(sub(id, 10 + i), value == i, calm), hot = c.Go(sub(id, 30 + i), c.Hot(k), quick);
        const ImU32 color = mix(mix(look.dim, look.text, .35f * hot), look.text, on);
        const char* text = L(names[size_t(i)]);
        const float tw = c.Width(text, fText), all = tw + (icons ? iconSize + 13 : 0);
        float x = k.Center().x - all / 2;
        if (icons) c.Symbol(x + iconSize / 2, k.Center().y, *icons[i], color, iconSize), x += iconSize + 13;
        c.Text(x, k.Center().y, text, color, fText);
        if (c.Click(sub(id, 50 + i), k)) value = i;
    }
    return value != before;
}

bool Select(const Canvas& c, ImGuiID id, Box b, std::span<const char* const> names, int& value, const Shape* icon) {
    const bool open = c.IsOpen(id);
    const float turn = c.Go(sub(id, 1), open, {.14f, ease::css}), over = c.Go(sub(id, 2), open || c.Hot(b), quick);
    Outline(c, sub(id, 5), open);
    c.Fill(b, mix(look.control, look.over, over * .5f), -16);
    if (icon) c.Symbol(b.x + 31.5f, b.Center().y, *icon, look.text, 22);
    c.Text(b.x + (icon ? 62.f : 26.f), b.Center().y, L(names[size_t(value)]), look.text, fText);
    c.Symbol(b.Right() - 29.5f, b.Center().y, icon::caret, look.text, 21, 1, 180 * turn);
    const bool changed = std::exchange(*c.ctx->store.GetIntRef(sub(id, 3), value), value) != value;
    if (!c.Click(sub(id, 4), b)) return changed;
    if (open) { c.ctx->Close(id); return changed; }
    const int n = int(names.size());
    const float h = float(n) * 46 + 14, below = b.Bottom() + 10;
    const bool up = (c.P(0, below + h).y - windowCorner.y) / c.z > 698;            // it stays inside of the window
    std::vector<const char*> list(names.begin(), names.end());
    Popup& p = c.Open(id, {b.x - 2.5f, up ? b.y - 10 - h : below, b.w + 2.5f, h}, [list, &value, up](Canvas& c, Popup& p) {
        const float e = p.open ? ease::out(p.t) : ease::in(p.t), h = p.size.y;
        const Canvas q = c.At(0, (up ? 10.f : -10.f) * (1 - e)).Fade(e);
        const float seen = lerp(.45f, 1, e) * h;
        const Box all{0, up ? h - seen : 0, p.size.x, seen};
        q.Shadow(all, 20, 9, hex(0, look.light ? .14f : .35f), {0, 5});
        q.Fill(all, look.list, -20);
        if (look.light) q.Frame(all, look.edge, -20, 1);
        const Clip k(q, all);
        for (int i = 0; i < int(list.size()); i++) {
            const Box r{8, 8 + 46 * float(i), p.size.x - 16.5f, 43.5f};
            const int order = up ? int(list.size()) - 1 - i : i;
            const Canvas row = k.Fade(p.open ? unit(p.t * 2.2f - .35f * float(order)) : 1);
            const float hot = row.Go(row.Id("hot", i), row.Hot(r), quick), on = row.Go(row.Id("on", i), value == i, calm);
            row.Fill(r, alpha(look.listOver, hot), -14), row.Fill(r, alpha(look.listOn, on), -14);
            row.Text(27, r.Center().y, L(list[size_t(i)]), look.text, fText, 0, row.ctx->faces[fText].size * 1.055f);
            if (on > 0) row.Fade(on).Symbol(p.size.x - 32, r.Center().y, icon::check, look.text, 23, 1, 0);
            if (row.Click(row.Id("row", i), r)) value = i, p.open = false;
        }
    });
    p.in = .13f, p.out = .13f;
    if (up) p.foot = p.pos.y + h * p.z;
    return changed;
}

bool Stepper(const Canvas& c, ImGuiID id, Box b, int& v, int from, int to) {
    const int before = v;
    const Box l{b.x, b.y, 34, b.h}, r{b.Right() - 34, b.y, 34, b.h};
    const float hl = c.Go(sub(id, 1), c.Hot(l), quick), hr = c.Go(sub(id, 2), c.Hot(r), quick);
    c.Fill(b, look.control, b.h / 2);
    if (Repeat(c, sub(id, 3), l)) v = std::max(from, v - 1);
    if (Repeat(c, sub(id, 4), r)) v = std::min(to, v + 1);
    const float y = b.Center().y;
    c.Symbol(b.x + 20.5f, y, icon::left, mix(look.dim, look.text, hl), 15), c.Symbol(b.Right() - 20.5f, y, icon::right, mix(look.dim, look.text, hr), 15);
    c.Text(b.Center().x, y, std::to_string(v), look.text, fText, .5f, c.ctx->faces[fText].size * .93f);
    if (const Box m{l.Right(), b.y, b.w - 68, b.h}; c.Hot(m) && ImGui::GetIO().MouseWheel != 0) c.Claim(id, m), v = std::clamp(v + (ImGui::GetIO().MouseWheel > 0 ? 1 : -1), from, to);
    return v != before;
}
bool Button(const Canvas& c, ImGuiID id, Box b, const char* english, ImU32 fill, ImU32 text, const Shape* icon, float textX) {
    const float over = c.Go(sub(id, 1), c.Hot(b), quick), press = c.Go(sub(id, 2), c.ctx->pressed == sub(id, 3) && c.Over(b), {.08f, ease::cssOut});
    c.Fill(b.Grow(-press), mix(fill, look.light ? black : white, over * .06f), b.h / 2);
    if (icon) c.Symbol(b.x + (b.h < 42 ? 27.f : b.h * .5f + 1), b.Center().y, *icon, text, 21);
    c.Text(textX >= 0 ? b.x + textX : b.Center().x, b.Center().y, L(english), text, fText, textX >= 0 ? 0.f : .5f);
    return c.Click(sub(id, 3), b);
}

void Dial(const Canvas& c, float x, float y, float r, float degrees, const Shape& icon, float iconSize) {
    const float k = r / 65;
    c.Disc(x, y, r, alpha(look.light ? look.back : hex(0x201F24), .9f));
    for (int i = 0; i < 60; i++) {
        const bool large = i % 15 == 0;
        const float a = float(i) * pi / 30, cs = std::cos(a), sn = std::sin(a), from = (large ? 54 : 57) * k, to = 61.5f * k;
        c.Line(x + cs * from, y + sn * from, x + cs * to, y + sn * to, alpha(look.dim, large ? .75f : .45f), (large ? 2.f : 1.5f) * std::max(k, .8f));
    }
    c.Disc(x, y, 50 * k, look.light ? hex(0xDCDBE4) : hex(0x26252B)), c.Disc(x, y, 40.5f * k, look.card);
    const float ring = 45.2f * k, first = std::min(degrees, 360.f), w = 9 * k;
    if (degrees > .5f) {
        c.Arc(x, y, ring, -90, -90 + first, accent, w);
        c.Disc(x, y - ring, w / 2, accent);
        if (degrees > 360) c.Arc(x, y, ring, -90, -90 + degrees - 360, accentPale, w);
        const float a = (degrees - 90) * pi / 180;
        c.Disc(x + ring * std::cos(a), y + ring * std::sin(a), w / 2, look.light ? white : look.knob);
    }
    c.Symbol(x, y, icon, look.text, iconSize);
}
} // namespace nautilus
