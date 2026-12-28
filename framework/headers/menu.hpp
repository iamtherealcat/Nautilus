#pragma once
#include "host.hpp"
#include "hud.hpp"
#include "controls.hpp"

namespace nautilus {
constexpr float menuW = 1280, menuH = 720, bar = 71;            // the window and its bar
constexpr float baseScale = .75f;                               // pixels per unit at an interface scale of 100 %

class Menu {
public:
    Settings set;
    Box window{0, 0, menuW * baseScale, menuH * baseScale};
    bool quit = false;
    void Start(Gpu& gpu, bool real);                            // real: it keeps its settings in a file beside the program
    void Fonts(FontSet& f) const;
    float Scale() const { return baseScale * scale / 100; }
    int TextState() const { return weight + font * 2 + int(fontSize) * 8 + int(hudScale) * 2048; }
    void Draw(Canvas& stage, bool played);
    void Above(Canvas& stage) { DrawTip(stage); }
    void Solid(std::vector<Box>& parts) const;
    void Shown(std::vector<Box>& parts) const;
    void Command(const std::vector<std::string>& words);
    void Intro() { intro = 0; }

private:
    enum Page { Trigger, Redirect, Options, pages };
    enum Dialog { None, ChooseKey, HeldKeys };
    Hud hud;
    int page = Trigger, shownPage = Trigger;
    float turned = 1;                                           // since the page was changed, 0 to 1
    float scale = 100, hudScale = 100, fontSize = 100;          // in use: they follow the sliders when these are let go
    int weight = 0, font = 0;
    bool placed = false, open = true, paused = false, real = false;
    float intro = 99, shown = 1;                                // seconds since the start; how far the window is open
    Theme before = dark;                                        // the look that goes away, and the circle of the new one
    int theme = 0;
    float circle = 1;
    ImVec2 center{};
    bool systemLight = false;
    Dialog dialog = None, drawn = None;
    float lift = 0;                                             // how far the dialog is open
    Key edit, was, usual;
    Key* target = nullptr;
    bool heldEdit[4]{}, heldWas[4]{};
    float delayEdit = 50, delayWas = 50;
    Box focusCard;                                              // the card of the open picker; the rest steps back
    float focus = 0;
    int mark = 0;                                               // the colour that the picker changes
    std::vector<std::array<float, 3>> kept;                     // colours put aside with the plus
    std::string notice;
    float noticeAge = 99;
    int backdrop = 0;                                           // pictures of the documentation: the grey clouds of the reference
    ImTextureID chrome = 0;
    struct Speck { ImVec2 at; float size, speed, phase; };
    std::vector<Speck> specks;

    void Window(const Canvas& c);
    void Header(const Canvas& c);
    void Column(const Canvas& c, int side, float end, const std::function<void(const Canvas&, float)>& draw);
    void TriggerPage(const Canvas& c);
    void RedirectPage(const Canvas& c);
    void OptionsPage(const Canvas& c);
    void Preview(const Canvas& c, Box b, int which);
    void Picker(Canvas& c, Popup& p);
    void Themes(const Canvas& c);
    void Hue(const Canvas& c, const char* name, float y, float& v, bool rainbow);
    void Files(const Canvas& c, ImGuiID id);
    void Ask(Key& key, const Key& usual);
    void DrawDialog(const Canvas& c);
    void Capture();
    void Behind(const Canvas& stage);
    void DrawIntro(const Canvas& stage);
    void Bubble(const Canvas& stage);
    void Say(const char* english) { notice = english, noticeAge = 0; }
    ImVec2 Corner() const;                                      // where the closed menu waits
    std::wstring File() const;
    bool Pressed(const Key& k) const;
    ImVec2 room{1920, 1080};
};
} // namespace nautilus
