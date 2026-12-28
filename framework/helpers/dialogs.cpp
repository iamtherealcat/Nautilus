#include "../headers/menu.hpp"

namespace nautilus {
void Menu::Ask(Key& key, const Key& own) {
    dialog = ChooseKey, target = &key, edit = was = key, usual = own;
}
// the next key or mouse button becomes the shortcut, with the modifiers that are held
void Menu::Capture() {
    const auto& io = ImGui::GetIO();
    for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; k++) {
        if (k == ImGuiKey_Escape || k == ImGuiKey_MouseLeft || k == ImGuiKey_MouseRight || k == ImGuiKey_MouseWheelX || k == ImGuiKey_MouseWheelY) continue;
        if ((k >= ImGuiKey_LeftCtrl && k <= ImGuiKey_RightSuper) || (k >= ImGuiKey_GamepadStart && k <= ImGuiKey_GamepadRStickDown) || k >= ImGuiKey_ReservedForModCtrl) continue;
        if (!ImGui::IsKeyPressed(ImGuiKey(k), false)) continue;
        edit = {k, io.KeyCtrl, io.KeyAlt, io.KeyShift, edit.hold};
        return;
    }
}
void Menu::DrawDialog(const Canvas& c0) {
    if (dialog != None) drawn = dialog;
    lift = unit(lift + (dialog != None ? c0.ctx->dt / .22f : -c0.ctx->dt / .16f));
    const float e = dialog != None ? ease::outCubic(lift) : ease::inCubic(lift);
    if (e <= 0) return;
    if (c0.ctx->gpu) c0.ctx->gpu->Snapshot(c0.dl, 3.2f * e * c0.z + .5f);
    c0.Fade(unit(e * 3)).Glass({0, 0, menuW, menuH}, hex(look.light ? 0x8F8E9C : 0x08080A, (look.light ? .38f : .52f) * e), -28);

    const bool keys = drawn == HeldKeys;
    const float w = 604, h = keys ? 302.f : 284.f;
    const ImVec2 at{(menuW - w) / 2, (menuH - h) / 2 + 10};
    const Box all{0, 0, w, h};
    c0.Begin();
    const Canvas c = c0.At(at.x, at.y).In(keys ? "held" : "key").Dead(dialog == None);
    c.Shadow(all, -27, 26, hex(0, look.light ? .25f : .55f), {0, 16});
    c.Fill(all, look.plate, -27), c.Frame(all, look.rim, -27, 1.1f);
    const Box in{14, keys ? 12.f : 14.5f, w - 28, keys ? 208.f : 180.f};
    c.Fill(in, look.light ? look.inner : hex(0x1C1B20), -24);
    bool done = false;
    if (!keys) {
        Capture();
        c.Text(32.5f, 37, L("Choose a key"), look.text, fTitle), c.Text(32.5f, 61.5f, L("Press a key to assign it to this action."), look.dim, fText);
        const Box field{32.5f, 92, 540, 52};
        c.Fill(field, look.field, 26);
        // the old name makes room for the new one
        const std::string name = edit.key ? Name(edit, false) : L("Press a key");
        std::string& last = c.ctx->texts[c.Id("name")];
        if (last != name) c.Set(c.Id("fresh"), 0), last = name;
        float& fresh = *c.ctx->store.GetFloatRef(c.Id("fresh"), 1.f);
        fresh = std::min(1.f, fresh + c.ctx->dt / .18f);
        c.Fade(fresh).Moving(fresh < 1).Text(51.5f + 7 * (1 - ease::cssOut(fresh)), 118, name, look.text, fText, 0, c.ctx->faces[fText].size * .93f);
        c.Text(495 - c.Width(L("Hold"), fText) + 0.f, 118, L("Hold"), look.text, fText);
        Toggle(c, c.Id("hold"), 562, 118, edit.hold);
        c.Text(w / 2, 170, L("Combine any key with Ctrl, Alt or Shift"), look.dim, fText, .5f, c.ctx->faces[fText].size * .96f);
    } else {
        c.Text(32.5f, 34, L("Activation keys"), look.text, fTitle), c.Text(32.5f, 56.5f, L("Only trigger while these keys are held."), look.dim, fText);
        static constexpr const char* names[]{"W", "A", "S", "D"};
        static constexpr ImGuiKey real_[]{ImGuiKey_W, ImGuiKey_A, ImGuiKey_S, ImGuiKey_D};
        for (int i = 0; i < 4; i++) {
            const Box k{32.5f + 138 * float(i), 84, 126.5f, 49};
            const float on = c.Go(c.Id("on", i), heldEdit[i], calm), over = c.Go(c.Id("over", i), c.Hot(k), quick);
            c.Fill(k, mix(mix(look.field, look.over, .5f * over), look.light ? look.listOn : hex(0x2A2D35), on), -12);
            const float line = 40 * ease::out(on);
            if (on > 0) c.Fill({k.Center().x - line / 2, 129.3f, line, 4}, accent, 2);
            c.Text(k.Center().x, 108.5f, names[i], look.text, fTitle, .5f);
            if (c.Click(c.Id("key", i), k) || (c.live && ImGui::IsKeyPressed(real_[i], false))) heldEdit[i] = !heldEdit[i];
        }
        Label(c, 32.5f, 157, "Delay after key press");
        Spin(c, c.Id("spin"), 575, 157, Number(delayEdit, "%.0f", "ms"), delayEdit, 5, 105, 1);
        Slider(c, c.Id("slider"), 32.5f, 191.5f, 541, delayEdit, 5, 105, 1);
    }
    const float line = keys ? 232.5f : 208, y = keys ? 245.f : 221.f, tall = keys ? 45.5f : 49.f;
    c.Fill({14, line - .5f, w - 28, 1.2f}, look.light ? look.hair : hex(0xFFFFFF, .035f));
    const float wide = std::max(189.f, c.Width(L("Defaults"), fText) + 100);
    if (Button(c, c.Id("defaults"), {14, y, wide, tall}, "Defaults", look.button, look.text, &icon::undo, 71)) {
        if (keys) { const Settings own; for (int i = 0; i < 4; i++) heldEdit[i] = own.held[i]; delayEdit = own.heldDelay; }
        else edit = usual;
    }
    if (Button(c, c.Id("reset"), {314, y, 127, tall}, "Reset", look.button, look.text)) {
        if (keys) { for (int i = 0; i < 4; i++) heldEdit[i] = heldWas[i]; delayEdit = delayWas; }
        else edit = was;
    }
    if (Button(c, c.Id("apply"), {453, y, 139, tall}, "Apply", accent, look.light ? white : hex(0xF3F1FA))) {
        if (keys) { for (int i = 0; i < 4; i++) set.held[i] = heldEdit[i]; set.heldDelay = delayEdit; }
        else if (target) *target = edit;
        done = true;
    }
    if (c.live && ImGui::IsKeyPressed(ImGuiKey_Escape, false)) done = true;
    if (c.live && lift > .6f && !c.Over(all) && ImGui::IsMouseClicked(0) && !c.ctx->taken) done = c.ctx->taken = true;
    if (done) dialog = None;
    LayerStyle s;
    s.box = all.Move(at.x, at.y).Grow(90), s.scale = lerp(.93f, 1, e), s.opacity = unit(e * 1.3f), s.pivot = {menuW / 2, menuH / 2 + 10};
    c0.End(s);
}

// ---------------------------------------------------------------- the start
// the shell in chrome comes out of the dark, its name spreads, a line is typed; then it gives way to the window
void Menu::DrawIntro(const Canvas& stage) {
    const float t = intro, out = ramp(2.25f, 2.75f, t), a = (1 - ease::css(out));
    if (a <= 0) return;
    stage.Fill({0, 0, room.x, room.y}, hex(0x060608, .93f * a * unit(t / .2f)));
    const float x = room.x / 2, y = room.y / 2 - 62;
    for (const auto& s : specks) {
        const float b = a * unit(t * 2) * (.35f + .3f * std::sin(t * 3 * s.speed + s.phase));
        stage.Disc(s.at.x * room.x, s.at.y * room.y, s.size, hex(0xE6E8F2, b));
    }
    const float in = ease::outQuint(unit(t / .9f)), size = lerp(420, 330, in) * (1 + .10f * ease::in(out));
    if (chrome && stage.ctx->gpu) {
        Quad q = stage.Make(Box::Around({x, y}, size, size * 700 / 780), 0, stage.ctx->gpu->Shader("chrome"));
        q.opacity = unit(t / .45f) * (1 - ease::css(ramp(2.2f, 2.5f, t))), q.texture[0] = chrome;
        q.Set(0, t + .4f, 1, 1.f / 780);
        stage.Effect(q);
    }
    static constexpr const char* letters[]{"N", "A", "U", "T", "I", "L", "U", "S"};
    const float spread = lerp(.55f, 1, ease::outQuint(ramp(.45f, 1.5f, t)));
    float total = 0, w[8];
    for (int i = 0; i < 8; i++) w[i] = stage.Width(letters[i], fIntro) + 21, total += w[i];
    float pen = -total / 2;
    for (int i = 0; i < 8; i++) {
        const float seen = ease::css(ramp(.45f + .045f * std::abs(float(i) - 3.5f), .85f + .045f * std::abs(float(i) - 3.5f), t));
        stage.Fade(seen * a).Moving().Text(x + (pen + w[i] / 2) * spread, y + 200, letters[i], hex(0xF1F1F5), fIntro, .5f);
        pen += w[i];
    }
    static constexpr std::string_view line = "The interface, rebuilt as an example";
    const size_t n = size_t(std::clamp((t - 1.05f) / .024f, 0.f, float(line.size())));
    const float all = stage.Width(line, fIntroSmall), done = stage.Fade(a).Text(x - all / 2, y + 252, line.substr(0, n), hex(0xA2A2AE), fIntroSmall);
    if (n && t < 2.2f && std::fmod(t, .5f) < .32f) stage.Fill({x - all / 2 + (n ? done : 0) + 3, y + 243, 1.6f, 18}, hex(0xC9C9D4, a));
}
} // namespace nautilus
