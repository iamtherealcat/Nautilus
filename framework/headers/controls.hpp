#pragma once
#include "../settings/words.hpp"
#include "canvas.hpp"
#include "theme.hpp"
#include "icons.hpp"

// The controls of the menu. Lengths are units of the window of 1280 x 720; every control draws itself and changes its value.
namespace nautilus {
enum FaceId { fText, fSmall, fTitle, fNumber, fNumberSmall, fTab, fHex, fKeyCap, fStat, fStatThin, fHud, fHudSmall, fTiny, fIntro, fIntroSmall, fTip, faces };
constexpr Way quick{.12f, ease::cssOut}, calm{.2f, ease::standard};
extern ImVec2 windowCorner;                                      // pixels: lists stay inside of the window

struct Tip { std::string text; float age = 0; ImVec2 at{}; ImGuiID id = 0; bool pinned = false; };
extern Tip tip;
extern int tipMode;                                             // 0 on hover, 1 right click, 2 off
void Hint(const Canvas& c, Box b, const char* text);            // english; shown by DrawTip
void DrawTip(const Canvas& stage);

void Label(const Canvas& c, float x, float y, const char* english, bool on = true, const char* hint = nullptr);
void Hair(const Canvas& c, float x, float y, float w = 583);
void Card(const Canvas& c, Box b);
float Outline(const Canvas& c, ImGuiID id, bool on);             // a thin line around the last card while a list of it is open
bool Toggle(const Canvas& c, ImGuiID id, float right, float y, bool& on);
bool Chip(const Canvas& c, ImGuiID id, float right, float y, const std::string& text);      // a key; true when it was clicked
bool Slider(const Canvas& c, ImGuiID id, float x, float y, float w, float& v, float from, float to, float step);
bool Range(const Canvas& c, ImGuiID id, float x, float y, float w, float& a, float& b, float from, float to, float step);
// a number with two arrows whose right edge is `right`; returns the left edge
float Spin(const Canvas& c, ImGuiID id, float right, float y, const std::string& text, float& v, float from, float to, float step);
// a labelled slider as a whole row: label at y, track 34.5 below
bool SliderRow(const Canvas& c, const char* name, float x, float y, float& v, float from, float to, float step, const char* format, const char* suffix = "", const char* hint = nullptr);
bool RangeRow(const Canvas& c, const char* name, float x, float y, float& a, float& b, float from, float to, float step, const char* format, const char* suffix = "", const char* hint = nullptr);
bool Segments(const Canvas& c, ImGuiID id, Box b, std::span<const char* const> names, int& value, const Shape* const* icons = nullptr, float iconSize = 24);
bool Select(const Canvas& c, ImGuiID id, Box b, std::span<const char* const> names, int& value, const Shape* icon = nullptr);
bool Stepper(const Canvas& c, ImGuiID id, Box b, int& v, int from, int to);
bool Button(const Canvas& c, ImGuiID id, Box b, const char* english, ImU32 fill, ImU32 text, const Shape* icon = nullptr, float textX = -1);
bool IconHit(const Canvas& c, ImGuiID id, float x, float y, const Shape& icon, float size, ImU32 color, ImU32 hot, float hit = 0);
void Dial(const Canvas& c, float x, float y, float r, float degrees, const Shape& icon, float iconSize);
std::string Number(float v, const char* format, const char* suffix);
bool Repeat(const Canvas& c, ImGuiID id, Box b);                // a click, and again while the button stays down
} // namespace nautilus
