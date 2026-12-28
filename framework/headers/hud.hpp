#pragma once
#include "canvas.hpp"
#include "theme.hpp"

namespace nautilus {
// The parts at the edges of the screen. Sizes are pixels of a screen of 1920 x 1080 at a HUD scale of 100 %.
struct Hud {
    struct State {
        const Settings* set = nullptr;
        bool on = true, paused = false, sample = false;         // sample: fixed values, for pictures
        float scale = 1;
    };
    void Draw(const Canvas& stage, ImVec2 room, const State& s);
    std::vector<Box> places;                                    // where something stands, in units of the stage
private:
    float hit = 0, turn = 99, song = 38, load = 24, memory = 46, second = 9;
    unsigned long long idle = 0, all = 0;
    float bars[8]{};
    void Plate(const Canvas& c, Box b, float r, float strength = 1) const;
    void Keys(const Canvas& c);
    void Hit(const Canvas& c, const Settings& s);
    void Turn(const Canvas& c, const Settings& s, bool paused);
    void List(const Canvas& c, const Settings& s, bool paused);
    void Song(const Canvas& c);
    void Stats(const Canvas& c, bool sample);
    bool blur = true;
};
} // namespace nautilus
