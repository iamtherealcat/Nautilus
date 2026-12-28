#include "settings.hpp"
#include <sstream>
#include <type_traits>

namespace nautilus {
void Settings::Tidy() {
    const auto keep = [](auto& v, auto from, auto to) { if (!(v >= from && v <= to)) v = v > to ? to : from; };      // also what is not a number
    keep(heldDelay, 5.f, 105.f), keep(sound, 0.f, 100.f), keep(click, 0, 2), keep(weapon, 0, 2);
    const auto pair = [&](float& a, float& b, float from, float to) { keep(a, from, to), keep(b, a, to); };
    pair(clickFrom, clickTo, 0, 200), pair(jitterFrom, jitterTo, -50, 50), pair(speedFrom, speedTo, 10, 200), pair(pauseFrom, pauseTo, 0, 150), pair(waitFrom, waitTo, 0, 100);
    for (int i = 0; i < 2; i++) keep(markHue[i], 0.f, 1.f), keep(markSat[i], 0.f, 1.f), keep(markTone[i], 0.f, 1.f);
    keep(crossX, 0, 1919), keep(crossY, 0, 1079), keep(delay, 0, 2), keep(checks, 1.f, 4.f), keep(repeat, 0.f, 1000.f);
    keep(activation, 0, 1), keep(direction, 0, 2), keep(dpi, 100.f, 6400.f), keep(sensitivity, 0.f, 100.f), keep(angle, 1.f, 540.f), keep(accuracy, 0.f, 100.f);
    keep(theme, 0, 2), keep(weight, 0, 1), keep(font, 0, 2), keep(tips, 0, 2), keep(hud, 0, 1), keep(language, 0, 1), keep(hue, 0.f, 1.f), keep(saturation, 0.f, 1.f);
    keep(scale, 50.f, 150.f), keep(hudScale, 50.f, 150.f), keep(fontSize, 50.f, 150.f), keep(dimming, 0.f, 100.f), keep(speed, 50.f, 150.f);
    for (Key* k : {&triggerKey, &redirectKey, &menuKey, &pauseKey}) if (k->key && (k->key < ImGuiKey_NamedKey_BEGIN || k->key >= ImGuiKey_NamedKey_END)) *k = {};
}
void Settings::Put(std::string_view name, float value) {
    Each([&](const char* n, auto& v) {
        using T = std::remove_reference_t<decltype(v)>;
        if (name != n) return;
        if constexpr (std::is_same_v<T, bool>) v = value > .5f;
        else v = T(value);
    });
    Tidy();
}
std::string Settings::Write() {
    std::ostringstream out;
    Each([&](const char* n, auto& v) { out << n << ' ' << v << '\n'; });
    return out.str();
}
void Settings::Read(std::string_view text) {
    std::istringstream in{std::string(text)};
    for (std::string line; std::getline(in, line);) {
        std::istringstream words(line);
        std::string name;
        float value = 0;
        if (words >> name >> value) Put(name, value);
    }
}
std::string Name(const Key& k, bool brief) {
    std::string out;
    if (k.ctrl) out += "Ctrl + ";
    if (k.alt) out += "Alt + ";
    if (k.shift) out += "Shift + ";
    if (!k.key) return out.empty() ? "None" : out.substr(0, out.size() - 3);
    if (k.key >= ImGuiKey_MouseLeft && k.key <= ImGuiKey_MouseX2) return out + (brief ? "M" : "Mouse") + char('1' + k.key - ImGuiKey_MouseLeft);
    const std::string_view name = ImGui::GetKeyName(ImGuiKey(k.key));
    return out + std::string(name == "GraveAccent" ? "`" : name);
}
} // namespace nautilus
