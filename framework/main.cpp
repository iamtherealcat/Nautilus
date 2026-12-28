#include "headers/sound.hpp"
#include "data/ids.h"
#include "headers/menu.hpp"
#include <windows.h>

namespace nautilus {
struct Program final : App {
    Menu menu;
    bool live = false, intro = false;           // somebody sits in front of it: neither a script nor a test
    const wchar_t* Title() const override { return L"Nautilus"; }
    float TextScale() const override { return menu.Scale(); }
    int TextState() const override { return menu.TextState(); }
    void Fonts(FontSet& f) override { menu.Fonts(f); }
    bool Start(Gpu& gpu, Context&) override {
        static constexpr struct { const char* name; int id; } shaders[]{{"toggle", SHADER_TOGGLE}, {"night", SHADER_NIGHT}, {"tone", SHADER_TONE}, {"chrome", SHADER_CHROME}, {"clouds", SHADER_CLOUDS}, {"focus", SHADER_FOCUS}};
        for (const auto& s : shaders) if (!gpu.AddShader(s.name, ResourceText(s.id))) return false;
        menu.Start(gpu, live);
        if (intro) menu.Intro();
        return true;
    }
    void Command(const std::vector<std::string>& words) override { menu.Command(words); }
    void Frame(Canvas& stage) override { menu.Draw(stage, played), close = menu.quit; }
    void Over(Canvas& stage) override {
        menu.Above(stage);
        if (live && stage.ctx->taken && ImGui::IsMouseClicked(0)) Click(menu.set.click, menu.set.sound / 100);
    }
    void Solid(std::vector<Box>& parts) override { menu.Solid(parts); }
    void Shown(std::vector<Box>& parts) override { menu.Shown(parts); }
};
} // namespace nautilus

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR line, int) {
    nautilus::Program program;
    const std::wstring_view options = line;
    program.live = options.empty() || options.starts_with(L"--near");
    program.intro = program.live || options.find(L"--hidden") != options.npos;
    return rez::Main(instance, program);
}
