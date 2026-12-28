#include "../headers/theme.hpp"

namespace nautilus {
const Theme dark{
    .light = false,
    .body = hex(0x232327), .header = hex(0x1B1A1F), .card = hex(0x1C1B20), .edge = hex(0xFFFFFF, .012f), .hair = hex(0xFFFFFF, .022f),
    .text = hex(0xEEEDF2), .dim = hex(0x8D8C96), .faint = hex(0x63626C),
    .control = hex(0x222327), .over = hex(0x2A2B31), .chip = hex(0x26262B),
    .cell = hex(0x212226), .cellOn = hex(0x2A2C34), .back = hex(0x1A191E), .backLine = hex(0xFFFFFF, .025f), .tabOn = hex(0x26262F),
    .track = hex(0x26262C), .dot = hex(0x3E3E46), .knob = hex(0xF3F2F6), .knobOff = hex(0x565867), .off = hex(0x28282F),
    .list = hex(0x2A2B30), .listOn = hex(0x37363F), .listOver = hex(0x30323A),
    .plate = hex(0x26252D), .inner = hex(0x1E1D22), .field = hex(0x262630), .button = hex(0x303136), .rim = hex(0xFFFFFF, .11f)};
const Theme light{
    .light = true,
    .body = hex(0xE9E8EE), .header = hex(0xEFEFF2), .card = hex(0xF2F2F4), .edge = hex(0x2A2844, .055f), .hair = hex(0x2A2844, .07f),
    .text = hex(0x26252F), .dim = hex(0x82818F), .faint = hex(0xACABBA),
    .control = hex(0xE6E5EB), .over = hex(0xDEDDE6), .chip = hex(0xE7E6EC),
    .cell = hex(0xE6E5EB, 0), .cellOn = hex(0xF4F4F6), .back = hex(0xE6E5EB), .backLine = hex(0x2A2844, .02f), .tabOn = hex(0xE5E4EA),
    .track = hex(0xE9E8EF), .dot = hex(0xCBCAD8), .knob = hex(0xF6F6F8), .knobOff = hex(0xF6F6F8), .off = hex(0xCFCEDC),
    .list = hex(0xEFEFF3), .listOn = hex(0xDFDEE8), .listOver = hex(0xE6E5EC),
    .plate = hex(0xEAE9EF), .inner = hex(0xF3F3F5), .field = hex(0xE6E5EB), .button = hex(0xDDDCE4), .rim = hex(0x2A2844, .12f)};
Theme look = dark;
ImU32 accent = hex(0x9B86E8), accentPale = hex(0xCFC9EF);

ImU32 Accent(float hue, float saturation, bool lit) {
    return Color::Hsv(std::fmod(hue + .016f, 1.f), saturation * (lit ? .56f : .45f), lit ? .88f : .905f).Opaque();
}
ImU32 Mark(const Settings& s, int which) {
    const float tone = s.markTone[which];
    const ImU32 c = Color::Hsv(std::min(s.markHue[which], .9999f), s.markSat[which], 1).Opaque();
    return tone < pure ? mix(white, c, tone / pure) : mix(c, black, (tone - pure) / (1 - pure));
}
} // namespace nautilus
