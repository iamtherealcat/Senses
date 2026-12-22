# Senses

![Senses in the Code Engine showcase](docs/preview.png)

Senses pairs a flowing silk background with an interactive 3D preview. It runs in its own window on Windows. All controls use local data, and no game connection is required.

## Try it

- Use the left navigation or F1 through F5 to switch pages. Select a group heading to collapse it.
- In **Visuals**, drag the character to rotate it. Drag the labels and bars to the edges of the preview. The gear opens the display modes and layout reset.
- Open the top-right settings to adjust the theme, accent and animation speed. Hold Ctrl and scroll to scale the window.
- Create a profile in Configuration. The Scripts panel supports a small local text preview without executing external scripts.

![Senses interface at native size](docs/interface.png)

## Build on Windows

Install Visual Studio 2026 with **Desktop development with C++**, MSVC v145 and a Windows SDK. Open [Senses.sln](Senses.sln), choose **Release | x64** and press **Ctrl+F5**. The executable is written to `bin/x64/Release/Senses.exe`.

The C++20 project includes the Dear ImGui sources and embeds its fonts and graphics at build time. For a command-line build and offline checks, run `pwsh -NoProfile -File ./build.ps1 -Test` from the repository root.

## Source

[Window and input](src/app/main.cpp) · [Menu layout](src/ui/screen.cpp) · [Widgets](src/widgets/) · [DirectX 11 renderer](src/platform/dx11/) · [Resources](src/resources/assets.rc) · [Tests](tests/)

## Credits

An independent UI recreation by Code Engine. Based on [Ostin’s Senses showcase](https://www.youtube.com/watch?v=kEKUGgP-PzY). The FBI preview uses a Counter-Strike 2 character by Valve. See the [asset information](assets/model/sources.json). The project includes [Dear ImGui](third_party/imgui/LICENSE.txt), [Inter](assets/fonts/Inter-OFL.txt) and [Font Awesome](assets/fonts/FontAwesome-LICENSE.txt).
