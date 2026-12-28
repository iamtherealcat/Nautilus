#include "../headers/hud.hpp"
#include "../headers/controls.hpp"
#include <windows.h>
#include <ctime>

namespace nautilus {
void Hud::Draw(const Canvas& stage, ImVec2 room, const State& s) {
    const float dt = stage.ctx->dt, k = s.scale;
    places.clear();
    blur = s.set->blur;
    // sample play: a hit now and then or with the left button, a turn with the key of KB Redirect
    hit += dt, turn += dt, song = song + dt > 56 ? 0.f : song + dt;
    if (s.sample) load = 24, memory = 46;
    else if ((second += dt) > 1.5f) {
        second = 0;
        FILETIME a{}, b{}, u{};
        const auto big = [](const FILETIME& f) { return (unsigned long long)f.dwHighDateTime << 32 | f.dwLowDateTime; };
        if (GetSystemTimes(&a, &b, &u)) {
            const auto free = big(a), sum = big(b) + big(u);
            if (all && sum > all) load = 100 * (1 - float(free - idle) / float(sum - all));
            idle = free, all = sum;
        }
        MEMORYSTATUSEX m{sizeof m};
        if (GlobalMemoryStatusEx(&m)) memory = float(m.dwMemoryLoad);
    }
    if (!s.paused && s.set->trigger && (hit > 2.1f || (hit > .3f && ImGui::IsMouseClicked(0)))) hit = 0;
    if (!s.paused && s.set->redirect && turn > .9f && (turn > 5.2f || (s.set->redirectKey.key && ImGui::IsKeyPressed(ImGuiKey(s.set->redirectKey.key), false)))) turn = 0;
    if (s.set->blur && stage.ctx->gpu) stage.ctx->gpu->Snapshot(stage.dl, 9 * k * stage.z);

    // each part comes from its own edge, one after the other
    const auto part = [&](int i, Box b, ImVec2 from, auto draw) {
        const ImGuiID id = stage.Id("hud", i);
        const float e = ease::standard(stage.Tween(id, s.on, .34f + .05f * float(i), .22f));
        if (e <= 0) return;
        const Canvas c = stage.At(b.x + from.x * (1 - e), b.y + from.y * (1 - e)).Scaled(k).Fade(e).Moving(e < 1).In(i);
        places.push_back({b.x, b.y, b.w * k, b.h * k});
        draw(c);
    };
    part(0, {15, 12, 186, 224}, {-60, 0}, [&](const Canvas& c) { Keys(c); });
    part(1, {15, room.y * .414f, 276, 85}, {-90, 0}, [&](const Canvas& c) { Hit(c, *s.set); });
    part(2, {15, room.y * .414f + 100 * k, 276, 85}, {-90, 0}, [&](const Canvas& c) { Turn(c, *s.set, s.paused); });
    part(3, {room.x - 330 * k, 0, 330, 115}, {90, 0}, [&](const Canvas& c) { List(c, *s.set, s.paused); });
    part(4, {room.x - (381 + 9) * k, room.y - 112 * k, 381, 101}, {0, 70}, [&](const Canvas& c) { Song(c); });
    part(5, {15, room.y - 47 * k, 460, 37}, {0, 60}, [&](const Canvas& c) { Stats(c, s.sample); });
}
void Hud::Plate(const Canvas& c, Box b, float r, float strength) const {
    if (blur) c.Glass(b, hex(0x1D1C21, .86f * strength), -r);
    else c.Fill(b, hex(0x1D1C21, .80f * strength), -r);
}
void Hud::Keys(const Canvas& c) {
    struct Cap { const char* name; ImGuiKey key; Box b; };
    static constexpr Cap caps[]{{"W", ImGuiKey_W, {63, 0, 58.5f, 60}}, {"A", ImGuiKey_A, {0, 64, 58.5f, 60}}, {"S", ImGuiKey_S, {63, 64, 58.5f, 60}}, {"D", ImGuiKey_D, {126, 64, 59.5f, 60}},
                                {"", ImGuiKey_Space, {0, 128, 185.5f, 47}}, {"LMB", ImGuiKey_MouseLeft, {0, 179.5f, 88, 46}}, {"RMB", ImGuiKey_MouseRight, {94, 179.5f, 91.5f, 46}}};
    for (int i = 0; i < 7; i++) {
        const auto& k = caps[i];
        const float on = c.Go(c.Id("key", i), ImGui::IsKeyDown(k.key), {ImGui::IsKeyDown(k.key) ? .06f : .16f, ease::cssOut});
        Plate(c, k.b, 9);
        if (on > 0) c.Fill(k.b, alpha(mix(accent, black, .30f), .82f * on), -9);
        const ImVec2 m = k.b.Center();
        if (!*k.name) c.Fill(Box::Around(m, 70 - 12 * on, 4), hex(0xF1F0F5), 2);
        else c.Text(m.x, m.y, k.name, hex(0xF1F0F5), fKeyCap, .5f, i > 4 ? 16.5f : 20.f);
        if (on > 0 && *k.name) c.Fade(on).Fill({m.x - 14 * on, k.b.Bottom() - 5.5f, 28 * on, 2.4f}, hex(0xF1F0F5, .85f), 1.2f);
    }
}
namespace {
void Ticks(const Canvas& c, float x, float y, float from, float to, int n) {
    for (int i = 0; i < n; i++) {
        const float a = float(i) * 2 * pi / float(n);
        c.Line(x + std::cos(a) * from, y + std::sin(a) * from, x + std::cos(a) * to, y + std::sin(a) * to, hex(0xC9C8D2, .42f), 1.3f);
    }
}
} // namespace
void Hud::Hit(const Canvas& c, const Settings& s) {
    static constexpr const char* names[]{"Sword hit delay", "Axe hit delay", "Mace hit delay"};
    static constexpr const Shape* icons[]{&icon::sword, &icon::axe, &icon::mace};
    static constexpr float times[]{600, 1000, 1650};
    const float full = times[s.weapon], v = unit(hit * 1000 / full);
    Plate(c, {0, 0, 276, 85}, 14);
    Ticks(c, 42.5f, 42.7f, 29.2f, 32, 60);
    c.Ring(42.5f, 42.7f, 23.6f, hex(0x474650), 6.8f);
    if (v > .004f) c.Arc(42.5f, 42.7f, 23.6f, -90, -90 + 360 * v, accentPale, 6.8f);
    c.Disc(42.5f, 42.7f, 19.2f, hex(0x524F5E)), c.Symbol(42.5f, 42.7f, *icons[s.weapon], hex(0xF1F0F5), 22);
    c.Text(85.5f, 22.5f, L(names[s.weapon]), hex(0xEFEEF3), fHud, 0, 15.9f);
    const float x = 90 + 164.5f * v;
    c.Fill({90, 40.2f, 164.5f, 5.2f}, hex(0xE9E8EE), 2.6f), c.Gradient({90, 40.2f, std::max(1.f, x - 90), 5.2f}, mix(accentPale, accent, .25f), accentPale, 2.6f);
    for (const float k : {90.f, 254.5f, x}) c.Disc(k, 42.8f, 5.6f, hex(0xF3F2F6));
    c.Text(85.5f, 64.5f, "0", hex(0xE6E5EB), fHud, 0, 15.9f), c.Text(259.5f, 64.5f, Format("%.0f", double(full)), hex(0xE6E5EB), fHud, 1, 15.9f);
}
void Hud::Turn(const Canvas& c, const Settings& s, bool paused) {
    // there in a third of a second, a short stop, and back
    const float there = ease::inOut(ramp(0, .32f, turn)) * (1 - ease::inOut(ramp(.42f, .78f, turn))), degrees = s.angle * there * (s.direction == 0 ? -1.f : 1.f);
    Plate(c, {0, 0, 276, 85}, 14);
    Ticks(c, 42.5f, 42.7f, 29.2f, 32, 60);
    c.Ring(42.5f, 42.7f, 23.6f, hex(0x3F3E48), 6.8f);
    const float around = std::clamp(degrees, -359.9f, 359.9f);
    if (std::abs(around) > .5f) c.Arc(42.5f, 42.7f, 23.6f, -90, -90 + around, accent, 6.8f);
    const float a = (degrees - 90) * pi / 180;
    c.Disc(42.5f + 23.6f * std::cos(a), 42.7f + 23.6f * std::sin(a), 3.4f, hex(0xF3F2F6));
    c.Symbol(42.5f, 42.7f, icon::swap, hex(0xF1F0F5), 22);
    c.Text(85.5f, 22.5f, "KB Redirect", hex(0xEFEEF3), fHud);
    const std::string key = Name(s.redirectKey, false);
    const float w = c.Width(key, fTiny) + 17;
    c.Fill({263.5f - w, 12, w, 20.5f}, hex(0x3E3D49), 10.2f), c.Text(263.5f - w / 2, 22.4f, key, hex(0xE6E5EB), fTiny, .5f);
    c.Fill({87, 41.4f, 176, 3.4f}, hex(0x55545F), 1.7f);
    const float mid = 175 + 80 * degrees / 540;
    if (std::abs(degrees) > .5f) c.Fill({std::min(175.f, mid), 41.4f, std::abs(mid - 175), 3.4f}, accentPale, 1.7f);
    c.Disc(mid, 43.1f, 5, hex(0xF3F2F6));
    c.Text(85.5f, 64.5f, L(paused ? "Paused" : there > 0 ? "Turning" : "Ready"), hex(0xE6E5EB), fHud, 0, 16.4f), c.Text(263.5f, 64.5f, Format("%.0f\xc2\xb0", double(degrees)), hex(0xE6E5EB), fHud, 1, 16.4f);
}
void Hud::List(const Canvas& c, const Settings& s, bool paused) {
    struct Row { const char *kind, *name; bool on; };
    const Row rows[]{{"(Exclusive)", "Fullscreen mode", s.fullscreen}, {"(Movement)", "Triggerbot", s.trigger}, {"(Keybind)", "KB Redirect", s.redirect}};
    float y = 0;
    for (int i = 0; i < 3; i++) {
        const float e = ease::standard(c.Tween(c.Id("row", i), rows[i].on, .26f, .2f));
        if (e <= 0) continue;
        const float w = c.Width(L(rows[i].kind), fHud) + c.Width(L(rows[i].name), fHud) + 34, x = 327.5f - w + (w + 10) * (1 - e);
        const Canvas r = c.Fade(e).Moving(e < 1);
        const Box b{x, y, w, 37.4f};
        if (blur) r.Glass(b, hex(0x17161B, .88f), 0);
        else r.Fill(b, hex(0x17161B, .84f));
        r.Fill({x, y + 36.6f, w, .8f}, hex(0xFFFFFF, .05f));
        r.Fill({327.5f, y, 2.5f, 37.4f}, paused ? hex(0x6B6A74) : accent);
        const float at = x + 13 + r.Text(x + 13, y + 18.8f, L(rows[i].kind), hex(0xB4B3BC), fHud) + 9;
        r.Text(at, y + 18.8f, L(rows[i].name), hex(0xF1F0F5, paused ? .5f : 1.f), fHud);
        y += 38.2f * e;
    }
}
void Hud::Song(const Canvas& c) {
    Plate(c, {0, 0, 381, 101}, 14);
    const float v = song / 56, t = float(c.ctx->clock);
    // the cover: our own shell in front of an evening sky
    Ticks(c, 40, 41, 30.5f, 33, 48);
    for (int i = 26; i > 0; i--) c.Disc(40, 41, float(i), mix(hex(0x2B2350), accentPale, unit(1 - float(i) / 26) * .8f));
    c.Symbol(40, 41, icon::shell, white, 32, 1, 4 * std::sin(t * .8f));
    c.Text(80, 21.5f, L("Music"), hex(0xEFEEF3), fHud, 0, 16.4f), c.Text(80, 38.5f, "Nautilus", hex(0xAFAEB8), fHud, 0, 14.6f);
    for (int i = 0; i < 8; i++) {
        const float high = 3 + 9.5f * std::pow(.5f + .5f * std::sin(t * (5.1f + 1.3f * float(i % 3)) + float(i) * 1.9f), 1.4f) * (1 - .07f * float(i));
        bars[i] = approach(bars[i], high, 18, c.ctx->dt);
        c.Fill({224 + 4.2f * float(i), 32 - bars[i] / 2, 2.1f, bars[i]}, accentPale, 1);
    }
    c.Symbol(355, 22, icon::star, hex(0xF2C84B), 19, 1, 14 * t);
    const float x = 85 + 278 * v;
    c.Fill({85, 59.3f, 278, 3.4f}, hex(0x55545F), 1.7f), c.Gradient({85, 59.3f, std::max(1.f, x - 85), 3.4f}, hex(0xF1F0F5), accentPale, 1.7f);
    c.Disc(85, 61, 4.6f, hex(0xF3F2F6)), c.Disc(x, 61, 4.6f, hex(0xF3F2F6));
    c.Text(80, 82, Format("%d:%02d", int(song) / 60, int(song) % 60), hex(0xD9D8DF), fTiny), c.Text(355, 82, "0:56", hex(0xD9D8DF), fTiny, 1);
    c.Symbol(198, 82, icon::back, hex(0xF1F0F5), 15), c.Symbol(222.5f, 82, icon::pause, hex(0xF1F0F5), 16), c.Symbol(247, 82, icon::next, hex(0xF1F0F5), 15);
}
void Hud::Stats(const Canvas& c, bool sample) {
    std::tm now{};
    const std::time_t clock_ = std::time(nullptr);
    localtime_s(&now, &clock_);
    static constexpr const char* months[]{"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    const int day = sample ? 27 : now.tm_mday, hour = sample ? 12 : now.tm_hour, minute = sample ? 28 : now.tm_min;
    struct Chip { const Shape* icon; std::string big, small; };
    const Chip chips[]{{&icon::chip, Format("%.0f%%", double(load)), "CPU"}, {&icon::memory, Format("%.0f%%", double(memory)), "RAM"}, {&icon::calendar, Format("%02d", day), months[sample ? 11 : now.tm_mon]},
                       {&icon::clock, Format("%02d:%02d", hour % 12 ? hour % 12 : 12, minute), hour < 12 ? "AM" : "PM"}};
    float x = 0;
    for (const auto& k : chips) {
        const float a = c.Width(k.big, fStat), b = c.Width(k.small, fStatThin), w = 36 + a + 4 + b + 12.5f;
        Plate(c, {x, 0, w, 37}, 11);
        c.Symbol(x + 19.5f, 18.5f, *k.icon, hex(0xA9A8B2), 16);
        c.Text(x + 36, 18.5f, k.big, hex(0xF3F2F6), fStat), c.Text(x + 36 + a + 4, 18.5f, k.small, hex(0xB4B3BC), fStatThin);
        x += w + 3;
    }
}
} // namespace nautilus
