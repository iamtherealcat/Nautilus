# The second way to build beside Nautilus.sln:
#   cmake -S . -B build/cmake -A x64
#   cmake --build build/cmake --config Release
cmake_minimum_required(VERSION 3.21)
project(Nautilus LANGUAGES CXX RC)
if(NOT MSVC)
    message(FATAL_ERROR "Build with the C++ compiler of Visual Studio 2022 or newer.")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")     # the program starts on a PC without the C++ runtime

add_library(imgui STATIC
    thirdparty/imgui/imgui.cpp
    thirdparty/imgui/imgui_draw.cpp
    thirdparty/imgui/imgui_impl_dx11.cpp
    thirdparty/imgui/imgui_impl_win32.cpp
    thirdparty/imgui/imgui_tables.cpp
    thirdparty/imgui/imgui_widgets.cpp)
target_include_directories(imgui PUBLIC thirdparty/imgui)
target_compile_options(imgui PRIVATE /MP)

add_executable(Nautilus WIN32
    framework/main.cpp
    framework/helpers/sound.cpp
    framework/settings/settings.cpp
    framework/settings/words.cpp
    framework/helpers/dialogs.cpp
    framework/helpers/hud.cpp
    framework/gui.cpp
    framework/helpers/pages.cpp
    framework/helpers/theme.cpp
    framework/widgets/controls.cpp
    framework/helpers/host.cpp
    framework/helpers/gpu.cpp
    framework/helpers/canvas.cpp
    framework/helpers/kern.cpp
    framework/helpers/shape.cpp
    framework/data/menu.rc
    framework/data/app.rc)
target_include_directories(Nautilus PRIVATE framework framework/headers framework/settings framework/data framework/data/fonts)
target_compile_definitions(Nautilus PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_compile_options(Nautilus PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/utf-8> $<$<COMPILE_LANGUAGE:CXX>:/W4> $<$<COMPILE_LANGUAGE:CXX>:/MP>)
target_link_libraries(Nautilus PRIVATE imgui d3d11 dxgi d3dcompiler dcomp dwmapi windowscodecs ole32 shell32 advapi32 winmm)
set_target_properties(Nautilus PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIG>")
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Nautilus)

# fonts, pictures and shaders are part of the program: a change of them builds it again
file(GLOB_RECURSE embedded CONFIGURE_DEPENDS framework/data/*)
list(FILTER embedded EXCLUDE REGEX "\\.rc$")
set_source_files_properties(framework/data/menu.rc framework/data/app.rc PROPERTIES OBJECT_DEPENDS "${embedded}")
