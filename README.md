# SFML 3 + Dear ImGui starter

A small CMake project that builds **SFML 3**, **Dear ImGui**, and **ImGui-SFML** together.
You do not need to download those three libraries manually. CMake downloads their source
code from GitHub the first time you configure the project.

## Requirements

- CMake **3.28 or newer**
- Git (available on `PATH`)
- A C++17 compiler
  - Windows: Visual Studio 2022 with **Desktop development with C++** installed
- Internet access for the first configure/build

## Build on Windows (PowerShell)

Open PowerShell in this folder and run:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

With the Visual Studio generator, run the program with:

```powershell
.\build\Release\SFML3ImGuiStarter.exe
```

If you use a single-configuration generator such as Ninja, the executable is usually at:

```powershell
.\build\SFML3ImGuiStarter.exe
```

## Build on Linux or macOS

From this folder:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/SFML3ImGuiStarter
```

Your system needs the normal development tools and graphics/OpenGL development dependencies
required to build SFML.

## Versions pinned by this starter

- SFML: `3.1.0`
- Dear ImGui: `v1.91.9`
- ImGui-SFML: `v3.0`

These versions are pinned so the project does not silently switch to an incompatible API.

## Changing the sample

Edit `src/main.cpp`. Add your own game code and ImGui widgets inside the main loop. Keep the
usual frame order:

1. Poll SFML events and pass each event to `ImGui::SFML::ProcessEvent`.
2. Call `ImGui::SFML::Update` once per frame.
3. Build your ImGui UI (`ImGui::Begin`, `ImGui::Button`, and so on).
4. Draw your SFML content, then call `ImGui::SFML::Render`.
5. Call `window.display()`.

## Troubleshooting

- If CMake says Git cannot be found, install Git and restart your terminal/IDE.
- If CMake is too old, install a newer CMake release and check `cmake --version`.
- If you change generators or compilers, delete the `build` folder and configure again.
- The first configure/build takes longer because it downloads and compiles the dependencies.
