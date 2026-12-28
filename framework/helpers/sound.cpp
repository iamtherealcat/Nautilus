#include "../headers/sound.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <cmath>
#include <cstring>
#include <vector>

namespace nautilus {
void Click(int kind, float volume) {
    if (volume <= 0) return;
    // a short tone with a little noise, as a wave file in memory: 16 bit, mono
    constexpr int rate = 44100, count = rate * 30 / 1000, head = 44;
    struct Voice { float tone, fall, noise; };
    static constexpr Voice voices[]{{2350, 420, .55f}, {920, 260, .12f}, {1750, 330, 0}};
    const Voice& v = voices[kind >= 0 && kind < 3 ? kind : 2];
    static std::vector<unsigned char> f;
    PlaySoundW(nullptr, nullptr, 0);                                    // the last one may still read the buffer
    f.assign(head + size_t(count) * 2, 0);
    const auto put = [&](size_t at, auto value) { std::memcpy(f.data() + at, &value, sizeof value); };
    std::memcpy(f.data(), "RIFF", 4), put(4, unsigned(36 + count * 2)), std::memcpy(f.data() + 8, "WAVEfmt ", 8);
    put(16, 16u), put(20, short(1)), put(22, short(1)), put(24, unsigned(rate)), put(28, unsigned(rate * 2)), put(32, short(2)), put(34, short(16));
    std::memcpy(f.data() + 36, "data", 4), put(40, unsigned(count * 2));
    unsigned dice = 7;
    for (int i = 0; i < count; i++) {
        const float t = float(i) / float(rate);
        dice = dice * 1664525u + 1013904223u;
        const float noise = float(dice >> 16) / 32768 - 1, wave = std::sin(6.2832f * v.tone * t) * (1 - v.noise) + noise * v.noise;
        put(size_t(head + i * 2), short(11000 * volume * wave * std::exp(-t * v.fall) * std::fmin(1.f, t * 2500)));
    }
    PlaySoundW(reinterpret_cast<LPCWSTR>(f.data()), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}
} // namespace nautilus
