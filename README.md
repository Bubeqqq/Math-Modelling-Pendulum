# Math-Modelling-Pendulum

Interactive editor and simulator of pendulums and other systems made of point masses joined by rigid rods. The physics uses velocity Verlet with SHAKE/RATTLE constraint projection solved to convergence and a fixed time step: rods stay rigid at any TPS and the solver does not drain energy from swinging motion, while collisions are inelastic and air resistance slows everything down. When the computer cannot keep up, the simulation runs slower than set and its result may depend on the available time.

## Usage

- Build a scene with the toolbar tools: **Select** (V), **Point** (P), **Rod** (L), **Delete** (X). Points and rods can be selected (points take precedence near them) and are listed in the left panel. The Delete tool highlights in red the point or rod under the cursor and everything removed with it.
- **Start / Pause / Stop** control the simulation. Stop restores the scene from before Start. The scene can be edited in every state: when stopped or paused, rods adapt to moved points; while running, rods stay rigid and dragging a point pulls it physically.
- The left panel holds global settings: simulation controls, presets, time (speed and Simulation TPS, 60-12000), physics parameters and the lists of points and rods. The right panel shows the selected element and, with the Point tool, the settings of new points.
- Time settings and physics parameters do not depend on presets; each section has its own reset button.
- The SIMULATION section shows the kinetic, potential and total energy and the momentum of the moving points.
- Every numeric setting has a slider and a text field for typing an exact value. The (?) marker next to a setting explains what it does.
- Units are SI (meters, kilograms, seconds) and the Y axis points up. The canvas shows the axes with coordinates in meters and the cursor position.
- The **Info** tab lists the controls and has a section for the description of the mathematical model.
- The program starts maximized; F11 switches to full screen and back.

| Keys | Action |
|------|--------|
| V / P / L / X | Select, Point, Rod, Delete tool |
| LMB | Use the active tool |
| RMB / Esc | Cancel rod or selection |
| Del | Delete selection |
| Space | Start / pause |
| MMB drag, WASD, arrows | Pan |
| Wheel | Zoom |
| R | Reset view |
| F11 | Toggle full screen |

How the simulation and the code are organised is described in [docs/simulation.md](docs/simulation.md).

## Building

C++ project built with CMake (Windows and Linux).

The executable links the GCC runtime statically, so it runs on any Windows without MinGW. On Linux it still needs glibc (not older than on the build machine), X11/Wayland and OpenGL; build on an older distro for wider compatibility.

### Structure

```
src/                   source code (C++26 modules + stray header files)
  model/               domain, standard library only: math/, scene/, view/, dynamics/, stepping/, constraints/, collision/
  service/             application logic: settings, simulation clock, session, scene editing, dragging
  viewmodel/           state and commands for each view (MVVM): state/, canvas/, panels/
  data/                default parameters and presets
  gui/                 views (Dear ImGui) using only the view models: canvas/, panels/, pages/, common/
  lib/                 window, GLFW/ImGui setup and other adapters of external libraries
  utils/               small helpers
CMakeLists.txt         build recipe; files in src/ are picked up automatically (glob)
CMakePresets.json      presets: release, debug
build.bat / build.sh   configure + build (release)
run.bat / run.sh       run the program (release), waits for a key at the end
build/                 build output: build/release, build/debug (not in git)
```

### Requirements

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

### Build

- Windows: `build.bat`
- Linux: `chmod +x build.sh run.sh` (first time only), then `./build.sh`
- Manual equivalent: `cmake --preset release`, then `cmake --build --preset release` (use `debug` instead of `release` for a debug build)

### Run

- Windows: `run.bat`
- Linux: `./run.sh`
- Directly: `build/release/pendulum` (Windows: `build\release\pendulum.exe`)

### Troubleshooting

- `cmake: not recognized` - install CMake, reopen the terminal.
- Strange build errors - delete `build/` and build again.
