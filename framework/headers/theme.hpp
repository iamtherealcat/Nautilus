#pragma once
#include "../settings/settings.hpp"

namespace nautilus {
// The colours of one look, read from the flat views of the reference (tools and places: reference/NACHBAU.md)
struct Theme {
    bool light = false;
    ImU32 body, header, card, edge, hair;                   // window, its bar, cards with their outline, lines between rows
    ImU32 text, dim, faint;
    ImU32 control, over, chip;                              // selects, buttons and steppers; the same under the pointer; key chips
    ImU32 cell, cellOn, back, backLine, tabOn;              // segments: cells, the chosen one, what lies around them; the page in the bar
    ImU32 track, dot, knob, knobOff, off;                   // sliders and switches
    ImU32 list, listOn, listOver;
    ImU32 plate, inner, field, button, rim;                 // dialogs
};
extern const Theme dark, light;
extern Theme look;                                          // of what is drawn right now
extern ImU32 accent, accentPale;                            // from hue and saturation of the settings
ImU32 Accent(float hue, float saturation, bool lit);
ImU32 Mark(const Settings& s, int which);                   // colour of the crosshair
constexpr float pure = .42f;                                // the place on the tone bar where a colour is itself
} // namespace nautilus
