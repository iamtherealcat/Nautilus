# Nautilus

![Nautilus interface on the Code Engine background](docs/preview.jpg)

Choose an accent from a grid of glowing dots. Switch between light and dark to watch the new palette spread from the pointer. The three pages, floating HUD and keyboard shortcuts run locally with sample data.

| Color picker | Turn dial | Light theme | Key binding |
| --- | --- | --- | --- |
| ![Dot picker](docs/picker.png) | ![Angle control](docs/redirect.png) | ![Light theme](docs/light.png) | ![Key dialog](docs/key.png) |

## Try it

- Click a color under either crosshair to open the picker.
- Try the 90°, 180°, 360° and 540° presets on KB Redirect. Scroll the right column and the dial shrinks to make room.
- Under Settings, change the theme, hue and saturation. Drag the HUD cards to rearrange them.
- Click a key field and enter a shortcut with Ctrl, Alt or Shift. **F8** pauses the UI. **Ctrl + Alt + Home** reduces the window to a shell icon.
- Use the folder menu to save, load or reset your preferences. An explicit save writes `Nautilus.cfg` beside the executable.

This standalone Dear ImGui interface uses C++20 and DirectX 11 on Windows. It runs independently of games and online services.

## Build on Windows

1. Download the entire repository and extract the ZIP, or clone the repository.
2. Open [Nautilus.sln](Nautilus.sln) in Visual Studio 2026 with **Desktop development with C++** and a Windows SDK installed.
3. Select **Release | x64** and press **Ctrl+F5**. The build embeds its fonts, shaders and artwork in `bin/Release/Nautilus.exe`.

From PowerShell in the repository root, `.\build.ps1 -Test` builds the solution and runs 6,000 frames of offline input tests. CMake is also supported.

```powershell
cmake -S . -B build/cmake -A x64
cmake --build build/cmake --config Release
```

## Source layout

Open [gui.cpp](framework/gui.cpp) for the interface or [main.cpp](framework/main.cpp) for the Windows host. The [Visual Studio project](framework/Nautilus.vcxproj) groups [headers](framework/headers), [helpers](framework/helpers), [widgets](framework/widgets), [settings](framework/settings), [resources](framework/data) and [input tests](framework/tests). The [property sheet](framework/settings/Project.props) defines the build paths. [Dear ImGui](thirdparty/imgui) is included.

The [settings](framework/settings/settings.hpp) define the ranges. The [shaders](framework/data/shaders) draw the controls and transitions. [Tools](tools) contains optional scripts for the icons and test tour.

## Credits

Original interface design by **Past Owl**. Independent UI recreation by **Code Engine**. See [third-party licenses](LICENSES.md).
