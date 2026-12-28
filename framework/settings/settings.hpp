#pragma once
#include "../headers/base.hpp"

// Everything the menu can change. All of it is sample data for the interface: nothing reads or controls a game.
namespace nautilus {
using namespace rez;

struct Key {
    int key = 0;                                // ImGuiKey
    bool ctrl = false, alt = false, shift = false, hold = false;
    bool operator==(const Key&) const = default;
};
struct Settings {
    // Triggerbot
    bool trigger = true, moving = false;
    Key triggerKey{ImGuiKey_MouseX2};
    bool held[4]{true, false, false, false};    // W A S D
    float heldDelay = 50, sound = 0;
    int click = 0, weapon = 0;
    float clickFrom = 90, clickTo = 140, jitterFrom = -20, jitterTo = 20;
    float markHue[2]{.5f, .5f}, markSat[2]{0, .004f}, markTone[2]{.42f, .42f};      // the two colours of the crosshair
    int crossX = 960, crossY = 539, delay = 1;
    float checks = 2, repeat = 300;
    // KB Redirect
    bool redirect = true, randomAngle = false, returnCamera = true;
    Key redirectKey{ImGuiKey_MouseX1};
    int activation = 0, direction = 1;
    float dpi = 800, sensitivity = 50, speedFrom = 70, speedTo = 90, pauseFrom = 50, pauseTo = 60, waitFrom = 4, waitTo = 12;
    float angle = 90, accuracy = 100;
    // Settings
    int theme = 0, weight = 0, font = 0, tips = 0, hud = 0, language = 0;
    float hue = .68f, saturation = .949f, scale = 100, hudScale = 100, fontSize = 100, dimming = 50, speed = 100;
    Key menuKey{ImGuiKey_Home, true, true}, pauseKey{ImGuiKey_F8};
    bool hudInGame = true, streamer = false, fullscreen = true, particles = true, blur = true;

    // calls f(name, value) for every value that is kept in a file or set by a script
    template <class F> void Each(F f) {
        f("trigger", trigger), f("moving", moving), f("held.w", held[0]), f("held.a", held[1]), f("held.s", held[2]), f("held.d", held[3]), f("held.delay", heldDelay);
        f("sound", sound), f("click", click), f("weapon", weapon), f("click.from", clickFrom), f("click.to", clickTo), f("jitter.from", jitterFrom), f("jitter.to", jitterTo);
        f("mark.hue", markHue[0]), f("mark.sat", markSat[0]), f("mark.tone", markTone[0]), f("mark2.hue", markHue[1]), f("mark2.sat", markSat[1]), f("mark2.tone", markTone[1]);
        f("cross.x", crossX), f("cross.y", crossY), f("delay", delay), f("checks", checks), f("repeat", repeat);
        f("redirect", redirect), f("random", randomAngle), f("return", returnCamera), f("activation", activation), f("direction", direction), f("dpi", dpi), f("sensitivity", sensitivity);
        f("speed.from", speedFrom), f("speed.to", speedTo), f("pause.from", pauseFrom), f("pause.to", pauseTo), f("wait.from", waitFrom), f("wait.to", waitTo), f("angle", angle), f("accuracy", accuracy);
        f("theme", theme), f("weight", weight), f("font", font), f("tips", tips), f("hud", hud), f("language", language), f("hue", hue), f("saturation", saturation);
        f("scale", scale), f("hud.scale", hudScale), f("font.size", fontSize), f("dimming", dimming), f("speed", speed);
        f("hud.game", hudInGame), f("streamer", streamer), f("fullscreen", fullscreen), f("particles", particles), f("blur", blur);
        int n = 0;
        for (Key* k : {&triggerKey, &redirectKey, &menuKey, &pauseKey}) {
            int packed = k->key << 4 | int(k->ctrl) << 3 | int(k->alt) << 2 | int(k->shift) << 1 | int(k->hold);
            f(std::array{"key.trigger", "key.redirect", "key.menu", "key.pause"}[size_t(n++)], packed);
            k->key = packed >> 4, k->ctrl = packed >> 3 & 1, k->alt = packed >> 2 & 1, k->shift = packed >> 1 & 1, k->hold = packed & 1;
        }
    }
    void Tidy();                                // a file that was edited by hand stays in the limits
    std::string Write();
    void Read(std::string_view text);
    void Put(std::string_view name, float value);
};
std::string Name(const Key& k, bool brief);     // "Ctrl + Alt + Home"; brief: M5 instead of Mouse5
} // namespace nautilus
