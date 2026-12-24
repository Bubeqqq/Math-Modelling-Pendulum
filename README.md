# Math-Modelling-Pendulum

C++ project built with CMake (Windows and Linux).

The executable links the GCC runtime statically, so it runs on any Windows without MinGW. On Linux it still needs glibc (not older than on the build machine), X11/Wayland and OpenGL; build on an older distro for wider compatibility.

## Structure

```
src/                   source code (C++26 modules + stray header files)
CMakeLists.txt         build recipe; files in src/ are picked up automatically (glob)
CMakePresets.json      presets: release, debug
build.bat / build.sh   configure + build (release)
run.bat / run.sh       run the program (release), waits for a key at the end
build/                 build output: build/release, build/debug (not in git)
```

## Requirements

| Tool            | Windows                                 | Arch Linux                  |
|-----------------|-----------------------------------------|-----------------------------|
| GCC (>= 14)     | MSYS2: `pacman -S mingw-w64-x86_64-gcc` | `sudo pacman -S base-devel` |
| CMake (>= 3.28) | `winget install Kitware.CMake`          | `sudo pacman -S cmake`      |
| Ninja (>= 1.11) | `winget install Ninja-build.Ninja`      | `sudo pacman -S ninja`      |

CMake 3.28 and Ninja 1.11 are the minimum versions that can build C++ modules.

GUI: Dear ImGui + GLFW (OpenGL 3.3) are downloaded automatically by CMake (FetchContent, needs internet and git on the first configure). Linux additionally needs the GLFW build dependencies:

- Arch: `sudo pacman -S libx11 libxrandr libxinerama libxcursor libxi mesa wayland wayland-protocols libxkbcommon`
- Debian/Ubuntu: `sudo apt install xorg-dev libgl1-mesa-dev libwayland-dev wayland-protocols libxkbcommon-dev`

Windows: `g++` must be in `PATH`; reopen the terminal after installing. Use PowerShell or CMD, not Git Bash.

## Build

- Windows: `build.bat`
- Linux: `chmod +x build.sh run.sh` (first time only), then `./build.sh`
- Manual equivalent: `cmake --preset release`, then `cmake --build --preset release` (use `debug` instead of `release` for a debug build)

## Run

- Windows: `run.bat`
- Linux: `./run.sh`
- Directly: `build/release/pendulum` (Windows: `build\release\pendulum.exe`)

## Troubleshooting

- `cmake: not recognized` - install CMake, reopen the terminal.
- Strange build errors - delete `build/` and build again.
