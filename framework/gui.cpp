#include "headers/menu.hpp"
#include "data/ids.h"
#include <windows.h>
#include <filesystem>
#include <fstream>
#include <random>
#include <sstream>

namespace nautilus {
namespace {
constexpr float third = 1.f / 3;
bool WindowsIsLight() {
    DWORD v = 0, size = sizeof v;
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size) == ERROR_SUCCESS && v;
}
// the shell as a texture for the chrome: its shape, a height that rises from the edges, and a wide glow
ImTextureID MakeChrome(Gpu& gpu) {
    constexpr int w = 780, h = 700;
    std::vector<float> shape, high, wide;
    Cover(icon::shell, 1, 1, (w - icon::shell.w) / 2, (h - icon::shell.h) / 2, w, h, shape);
    const auto blur = [&](std::vector<float> v, int r, int times) {
        std::vector<float> o(v.size());
        for (int n = 0; n < times; n++)
            for (const bool across : {true, false}) {
                const int lines = across ? h : w, length = across ? w : h, step = across ? 1 : w, next = across ? w : 1;
                for (int l = 0; l < lines; l++) {
                    float sum = 0;
                    const float* a = v.data() + size_t(l) * next;
                    for (int k = 0; k < r; k++) sum += a[size_t(k) * step];
                    for (int k = 0; k < length; k++) {
                        if (k + r < length) sum += a[size_t(k + r) * step];
                        if (k - r - 1 >= 0) sum -= a[size_t(k - r - 1) * step];
                        o[size_t(l) * next + size_t(k) * step] = sum / float(2 * r + 1);
                    }
                }
                std::swap(v, o);
            }
        return v;
    };
    high = blur(shape, 4, 3), wide = blur(shape, 26, 3);
    std::vector<uint32_t> rgba(shape.size());
    for (size_t i = 0; i < rgba.size(); i++) rgba[i] = 0xff000000u | uint32_t(unit(shape[i]) * 255 + .5f) | uint32_t(unit(high[i] * high[i]) * 255 + .5f) << 8 | uint32_t(unit(wide[i]) * 255 + .5f) << 16;
    return gpu.Create(w, h, rgba.data());
}
} // namespace

void Menu::Start(Gpu& gpu, bool keeps) {
    real = keeps;
    systemLight = real && WindowsIsLight();
    chrome = MakeChrome(gpu);
    std::mt19937 dice(7);
    const auto roll = [&] { return float(dice() % 10000) / 10000; };
    for (int i = 0; i < 90; i++) specks.push_back({{roll(), roll()}, .7f + 1.5f * roll() * roll(), .3f + .7f * roll(), 6.28f * roll()});
    if (real)
        if (std::ifstream in{std::filesystem::path(File())}; in) {
            std::stringstream text;
            text << in.rdbuf(), set.Read(text.str());
        }
    scale = set.scale, hudScale = set.hudScale, fontSize = set.fontSize, weight = set.weight, font = set.font;
    theme = set.theme, look = theme == 1 || (theme == 2 && systemLight) ? light : dark;
}
std::wstring Menu::File() const {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    return std::filesystem::path(path).replace_filename(L"Nautilus.cfg").wstring();
}
void Menu::Fonts(FontSet& f) const {
    f.cyrillic = true;
    f.gamma = .84f;
    const float k = 1 + (fontSize - 100) * .004f;           // 50 to 150 % on the slider: the rows still have room for it
    int normal = weight ? FONT_500 : FONT_400, strong = FONT_600, bold = FONT_700;
    if (font == 1) normal = weight ? FONT_TEXT500 : FONT_TEXT400;
    if (font == 2) normal = weight ? FontSet::File(L"C:\\Windows\\Fonts\\seguisb.ttf", FONT_500) : FontSet::File(L"C:\\Windows\\Fonts\\segoeui.ttf", FONT_400), strong = FontSet::File(L"C:\\Windows\\Fonts\\seguisb.ttf", FONT_600), bold = FontSet::File(L"C:\\Windows\\Fonts\\segoeuib.ttf", FONT_700);
    f.Add(fText, normal, 17.3f * k);
    f.Add(fTab, normal, 15.9f * k);
    f.Add(fSmall, normal, 13.6f * k);
    f.Add(fTitle, normal, 19.6f * k);
    f.Add(fNumber, normal, 35, -.4f, .64f);
    f.Add(fNumberSmall, normal, 26, -.3f, .64f);
    f.Add(fHex, normal, 24, .3f, .66f);
    f.Add(fTip, normal, 13.5f, 0, 0, f.stage);
    const float h = f.stage * hudScale / 100;
    f.Add(fKeyCap, strong, 20, 0, 0, h);
    f.Add(fHud, normal, 16.8f, 0, 0, h);
    f.Add(fHudSmall, normal, 13.6f, 0, 0, h);
    f.Add(fStat, bold, 14.1f, 0, 0, h);
    f.Add(fStatThin, normal, 14.1f, 0, 0, h);
    f.Add(fTiny, normal, 11.6f, 0, 0, h);
    f.Add(fIntro, normal, 50, 17, 0, f.stage);
    f.Add(fIntroSmall, normal, 17, .3f, 0, f.stage);
}
void Menu::Command(const std::vector<std::string>& w) {
    if (w.empty()) return;
    const auto n = [&](size_t i) { return i < w.size() ? float(atof(w[i].c_str())) : 0.f; };
    if (w[0] == "page") page = shownPage = std::clamp(int(n(1)), 0, pages - 1), turned = 1;
    else if (w[0] == "set" && w.size() > 2) set.Put(w[1], n(2)), scale = set.scale, hudScale = set.hudScale, fontSize = set.fontSize, weight = set.weight, font = set.font;
    else if (w[0] == "intro") intro = 0;
    else if (w[0] == "backdrop") backdrop = int(n(1));
    else if (w[0] == "close") open = false;
    else if (w[0] == "open") open = true;
    else if (w[0] == "place") window.x = n(1), window.y = n(2), placed = true;
}
void Menu::Solid(std::vector<Box>& parts) const {
    if (open || shown > 0) parts.push_back(window);
    else parts.push_back(Box::Around(Corner(), 60, 60));
}
void Menu::Shown(std::vector<Box>& parts) const {
    if ((set.fullscreen && shown > 0) || intro < 4) parts.push_back({0, 0, room.x, room.y});
    else parts.insert(parts.end(), hud.places.begin(), hud.places.end());
}
bool Menu::Pressed(const Key& k) const {
    const auto& io = ImGui::GetIO();
    return k.key && dialog == None && ImGui::IsKeyPressed(ImGuiKey(k.key), false) && k.ctrl == io.KeyCtrl && k.alt == io.KeyAlt && k.shift == io.KeyShift;
}

void Menu::Draw(Canvas& stage, bool played) {
    auto& ctx = *stage.ctx;
    ctx.dt *= set.speed / 100;
    const float dt = ctx.dt;
    room = {ctx.size.x / stage.z, ctx.size.y / stage.z};
    language = set.language, tipMode = set.tips;
    // sizes and fonts change when the control is let go: a slider must not move away under the pointer
    if (!ctx.active) scale = set.scale, hudScale = set.hudScale, fontSize = set.fontSize, weight = set.weight, font = set.font;
    if (!played) scale = std::min(scale, std::max(40.f, 100 * std::min((room.x - 24) / (menuW * baseScale), (room.y - 24) / (menuH * baseScale))));
    const float z = Scale();
    const ImVec2 middle = window.Center();
    if (window.w != menuW * z) window.w = menuW * z, window.h = menuH * z, window.x = middle.x - window.w / 2, window.y = middle.y - window.h / 2;
    if (!placed) window.x = (room.x - window.w) / 2, window.y = (room.y - window.h) / 2, placed = true;
    window.x = std::round(window.x), window.y = std::round(window.y);

    if (Pressed(set.menuKey)) open = !open, ctx.CloseAll();
    if (Pressed(set.pauseKey)) paused = !paused;
    if (intro < 4) intro += ImGui::IsMouseClicked(0) && intro < 2.3f ? 2.35f - intro : dt;
    const bool waiting = intro < 2.4f;
    shown = unit(shown + (open && !waiting ? dt / .3f : waiting ? -1 : -dt / .2f));

    // another look grows as a circle out of the pointer
    if (theme != set.theme) {
        const bool lit = set.theme == 1 || (set.theme == 2 && systemLight);
        theme = set.theme, center = stage.Mouse();
        if (!ImGui::IsMousePosValid()) center = window.Center();
        if (lit != look.light) before = look, look = lit ? light : dark, circle = 0;
    }
    if (circle < 1) circle = std::min(1.f, circle + dt / .78f);
    const auto tint = [&](const Theme& t) {
        look = t, accent = Accent(set.hue, set.saturation, t.light);
        accentPale = mix(accent, white, t.light ? .46f : .6f);
    };
    const Theme now = look;
    tint(now);

    if (backdrop && ctx.gpu) stage.Effect(stage.Make({0, 0, room.x, room.y}, 0, ctx.gpu->Shader("clouds")).Set(0, float(ctx.clock)));
    Behind(stage);
    Hud::State h;
    h.set = &set, h.on = set.hud == 0 && (!open || set.hudInGame) && !waiting, h.paused = paused, h.sample = played, h.scale = hudScale / 100;
    look = dark, hud.Draw(stage, room, h), look = now;

    if (shown > 0) {
        const float e = open ? ease::outCubic(shown) : ease::inCubic(shown);
        const Canvas c = stage.At(window.x, window.y).Scaled(z).Dead(!open || waiting);
        windowCorner = c.P(0, 0);
        if (shown < 1) stage.Begin();
        c.Shadow({0, 0, menuW, menuH}, -28, 34, hex(0, look.light ? .22f : .5f), {0, 18});
        if (circle < 1) {
            tint(before), ctx.dt = 0;
            Window(c.Dead());
            tint(now), ctx.dt = dt;
            const ImVec2 m = c.Local(stage.P(center));
            float reach = 0;
            for (const ImVec2 k : {ImVec2{0, 0}, ImVec2{menuW, 0}, ImVec2{0, menuH}, ImVec2{menuW, menuH}}) reach = std::max(reach, std::hypot(k.x - m.x, k.y - m.y));
            const float r = 4 + (reach + 4) * ease::inOut(circle);
            stage.Begin();
            Window(c);
            LayerStyle s;
            s.box = Box::Around(m, 2 * r, 2 * r), s.radius = r;
            c.End(s);
        } else Window(c);
        if (shown < 1) {
            LayerStyle s;
            s.box = {0, 0, room.x, room.y}, s.scale = lerp(.955f, 1, e), s.opacity = e, s.pivot = window.Center();
            stage.End(s);
        }
    }
    if (!open && shown <= 0) Bubble(stage);
    if (intro < 4) DrawIntro(stage);
}

// the screen behind the window: dimmed, with a few specks of dust in the light
void Menu::Behind(const Canvas& stage) {
    if (!set.fullscreen) return;
    const float e = stage.Go(stage.Id("behind"), open && shown > 0, {.3f, ease::css}), t = float(stage.ctx->clock);
    if (e <= 0) return;
    stage.Fill({0, 0, room.x, room.y}, hex(0x08080B, set.dimming / 100 * e * .9f));
    const float seen = stage.Go(stage.Id("specks"), set.particles, {.4f, ease::css}) * e;
    if (seen <= 0) return;
    for (const auto& s : specks) {
        const float x = (s.at.x + .02f * std::sin(t * .11f * s.speed + s.phase)) * room.x, y = std::fmod(s.at.y + 1 - t * .006f * s.speed + 40, 1.f) * room.y;
        const float a = seen * (.28f + .24f * std::sin(t * s.speed + s.phase)) * std::min(1.f, std::min(y, room.y - y) / 60);
        stage.Disc(x, y, s.size * 2.8f, alpha(accentPale, a * .16f)), stage.Disc(x, y, s.size, alpha(mix(accentPale, white, .5f), a));
    }
}
ImVec2 Menu::Corner() const { return {room.x - 46, room.y - 46 - (set.hud == 0 ? 114 * hudScale / 100 : 0.f)}; }      // above the song of the HUD
void Menu::Bubble(const Canvas& stage) {
    const Box b = Box::Around(Corner(), 52, 52);
    const float over = stage.Go(stage.Id("bubble"), stage.Hot(b), quick);
    stage.Disc(b.Center().x, b.Center().y, 26, hex(0x17171B, .92f)), stage.Ring(b.Center().x, b.Center().y, 25.5f, hex(0xFFFFFF, .08f + .14f * over), 1);
    stage.Symbol(b.Center().x, b.Center().y - 1, icon::shell, mix(hex(0xC9C8D0), white, over), 34);
    if (stage.Click(stage.Id("reopen"), b)) open = true;
}

// ---------------------------------------------------------------- window
void Menu::Window(const Canvas& c0) {
    const float dim = lift;
    const Canvas c = c0.Dead(dialog != None || dim > .4f);
    const Box all{0, 0, menuW, menuH};
    c.Fill(all, look.body, -28);
    turned = std::min(1.f, turned + c.ctx->dt / .2f);
    if (shownPage != page && turned >= .4f) shownPage = page;
    const float e = page != shownPage ? 1 - unit(turned / .4f) : unit((turned - .4f) / .6f);
    {
        const Canvas p = (turned < 1 ? c.At(0, 7 * (1 - ease::cssOut(e))).Fade(e) : c).In(shownPage + 1).Dead(turned < 1);
        if (shownPage == Trigger) TriggerPage(p);
        else if (shownPage == Redirect) RedirectPage(p);
        else OptionsPage(p);
    }
    Header(c);
    if (focus > 0 && c.ctx->gpu) {
        c.ctx->gpu->Snapshot(c.dl, 2.4f * focus * c.z + .5f);
        c.Effect(c.Make(all, -28, c.ctx->gpu->Shader("focus")).Set(0, hex(look.light ? 0x9B9AA8 : 0x060608, (look.light ? .26f : .34f) * focus))
                     .Set(1, focusCard.x * c.z, focusCard.y * c.z, focusCard.Right() * c.z, focusCard.Bottom() * c.z).Set(2, 30 * c.z, unit(focus * 4)));
    }
    focus = 0;
    c.Frame(all, look.light ? hex(0xFFFFFF, .55f) : hex(0xFFFFFF, .035f), -28, 1);

    noticeAge += c.ctx->dt;
    if (noticeAge < 2.2f) {
        const float a = ease::css(std::min(ramp(0, .16f, noticeAge), 1 - ramp(1.95f, 2.2f, noticeAge))), w = c.Width(L(notice.c_str()), fText) + 74;
        const Canvas q = c.At(menuW / 2 - w / 2, 648 + 14 * (1 - a)).Fade(a);
        q.Shadow({0, 0, w, 46}, 23, 10, hex(0, .3f), {0, 5}), q.Fill({0, 0, w, 46}, look.list, 23);
        q.Symbol(27, 23, icon::check, accent, 21), q.Text(48, 23, L(notice.c_str()), look.text, fText);
    }
    if (dialog != None || lift > 0) DrawDialog(c0);

    if (dialog == None && c.Drag(c.Id("window"), {0, 0, menuW, bar})) {
        const ImVec2 m = c.Mouse(), g = c.ctx->grab;
        window.x += (m.x - g.x) * Scale(), window.y += (m.y - g.y) * Scale();
        window.x = std::clamp(window.x, 80 - window.w, room.x - 80), window.y = std::clamp(window.y, 0.f, std::max(0.f, room.y - 50));
        c.ctx->CloseAll();
    }
}
void Menu::Header(const Canvas& c) {
    c.Fill({0, 0, menuW, bar}, look.header, -26);
    const ImU32 ink = look.light ? look.text : hex(0xE9E8ED);
    c.Symbol(34.5f, 34, icon::shell, ink, 36.5f);
    float x = 68.5f + c.Text(68.5f, 34.5f, "Nautilus", look.text, fTab, 0, c.ctx->faces[fTab].size * 1.045f);
    x = std::max(151.f, x + 19), x += c.Text(x, 34.5f, "0.1.45", look.dim, fTab);
    x = std::max(215.f, x + 19);
    c.Fill({x - .75f, 21, 1.5f, 27}, look.light ? hex(0x2A2844, .13f) : hex(0xFFFFFF, .07f));

    static constexpr const char* names[pages]{"Triggerbot", "KB Redirect", "Settings"};
    static constexpr const Shape* icons[pages]{&icon::bolt, &icon::swap, &icon::gear};
    static constexpr float ends[pages]{29, 41, 42};
    Box tabs[pages];
    float at = x + 19;
    for (int i = 0; i < pages; i++) tabs[i] = {at, 11.5f, 55 + c.Width(L(names[i]), fTab) + ends[i], 45.5f}, at += tabs[i].w;
    // the front edge of the pill leads
    const float goal = float(page), l = c.Go(c.Id("l"), goal, {.24f, goal < c.Seen(c.Id("l"), goal) ? ease::out : ease::inOut}), r = c.Go(c.Id("r"), goal, {.24f, goal > c.Seen(c.Id("r"), goal) ? ease::out : ease::inOut});
    const auto edge = [&](float v, bool right) { const int i = std::clamp(int(v), 0, pages - 2); const float f = v - float(i); return right ? lerp(tabs[i].Right(), tabs[i + 1].Right(), f) : lerp(tabs[i].x, tabs[i + 1].x, f); };
    const float from = edge(l, false), to = edge(r, true);
    c.Fill({from, 11.5f, to - from, 45.5f}, look.tabOn, 22.7f);
    for (int i = 0; i < pages; i++) {
        const float on = c.Go(c.Id("on", i), page == i, calm), hot = c.Go(c.Id("hot", i), c.Hot(tabs[i]), quick);
        const ImU32 color = mix(mix(look.dim, look.text, .4f * hot), look.text, on);
        c.Symbol(tabs[i].x + 30, 34.5f, *icons[i], color, i == 1 ? 22.f : 23.f);
        c.Text(tabs[i].x + 55, 34.5f, L(names[i]), color, fTab);
        if (c.Click(c.Id("tab", i), tabs[i]) && page != i) page = i, turned = 0, c.ctx->CloseAll();
    }
    const ImGuiID files = c.Id("files");
    if (IconHit(c, c.Id("folder"), 1242, 34.5f, icon::folder, 36, look.dim, look.text, 44)) {
        if (c.IsOpen(files)) c.ctx->Close(files);
        else Files(c, files);
    }
}
void Menu::Files(const Canvas& c, ImGuiID id) {
    Popup& p = c.Open(id, {1266 - 270.f, 64, 270, 4 * 46 + 14}, [this](Canvas& c, Popup& p) {
        const float e = p.open ? ease::out(p.t) : ease::in(p.t);
        const Canvas q = c.At(0, -10 * (1 - e)).Fade(e);
        const Box all{0, 0, p.size.x, p.size.y};
        q.Shadow(all, 20, 10, hex(0, look.light ? .16f : .4f), {0, 6}), q.Fill(all, look.list, -20), q.Frame(all, look.rim, -20, 1);
        static constexpr const char* names[]{"Save settings", "Load settings", "Reset settings", "Close Nautilus"};
        static constexpr const Shape* icons[]{&icon::disk, &icon::open, &icon::undo, &icon::power};
        for (int i = 0; i < 4; i++) {
            const Box r{8, 8 + 46 * float(i), p.size.x - 16, 43.5f};
            q.Fill(r, alpha(look.listOver, q.Go(q.Id("hot", i), q.Hot(r), quick)), -14);
            q.Symbol(32, r.Center().y, *icons[i], look.dim, 20), q.Text(55, r.Center().y, L(names[i]), look.text, fText);
            if (!q.Click(q.Id("row", i), r)) continue;
            p.open = false;
            if (i == 0) {
                if (real) std::ofstream(std::filesystem::path(File())) << set.Write();
                Say("Settings saved");
            } else if (i == 1) {
                std::ifstream in;
                if (real) in.open(std::filesystem::path(File()));
                if (in.is_open()) {
                    std::stringstream text;
                    text << in.rdbuf(), set.Read(text.str()), Say("Settings loaded");
                } else Say("No saved settings yet");
            } else if (i == 2) set = {}, Say("Settings reset");
            else quit = true;
        }
    });
    p.in = .14f, p.out = .12f;
}

// One of the two columns. It scrolls for itself; `end` is where its content ends when it is not scrolled
void Menu::Column(const Canvas& c, int side, float end, const std::function<void(const Canvas&, float)>& draw) {
    const Box view{side ? 646.f : 12.f, bar, 622, 708 - bar};
    const ImGuiID id = c.Id("scroll", side);
    const float s = c.Scroll(id, view, end - 12 - bar, 105);
    {
        const Clip k(c, view);
        draw(k.At(0, 0), s);
    }
    const ImU32 clear = alpha(look.body, 0), full = look.body;
    c.Gradient({view.x, 662, view.w, 47}, clear, full, 0, 0, 1);
    if (s > .5f) {
        const ImU32 top = alpha(full, unit(s / 24));
        c.Fill({view.x, bar - 2, view.w, 7}, top), c.Gradient({view.x, bar + 5, view.w, 24}, top, clear, 0, 0, 1);
    }
}
} // namespace nautilus
