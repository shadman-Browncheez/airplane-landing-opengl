<div align="center">

<img src="assets/banner.svg" alt="Airplane Landing Scene – OpenGL" width="100%"/>

<br/>

![C++](https://img.shields.io/badge/C%2B%2B-11-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/OpenGL-GLUT-5586A4?style=for-the-badge&logo=opengl&logoColor=white)
![Code::Blocks](https://img.shields.io/badge/IDE-Code%3A%3ABlocks-41AD48?style=for-the-badge)
![Course](https://img.shields.io/badge/Course-Computer_Graphics-orange?style=for-the-badge)

**An interactive 2D airport scene drawn entirely with OpenGL primitives. Fly the plane in, start the traffic, and switch between day, night, rain and wind.**

</div>

---

<div align="center">
<img src="screenshots/demo.gif" alt="Animated demo" width="640"/>
</div>

## 📖 About

A **Computer Graphics** course project. Everything on screen, from the airplanes, cars, terminals and control tower to the street lamps, mountains, clouds and trees, is built by hand from `GL_POLYGON`, `GL_QUADS`, `GL_TRIANGLES` and `GL_LINES` in about **1,250 lines of C++**. No textures or images are used.

## ✨ Features

- ✈️ **Animated airplanes**: a large airliner flies across the runway and a small plane crosses the sky, while two more aircraft sit parked at the hangar
- 🚗 **Moving traffic** on the airport roads
- ☁️ **Drifting clouds** (on by default)
- 🌙 **Day ⇄ night mode**: the sky, sun and moon change, and the street lamps glow using alpha blending
- 🌧️ **Rain system** with up to 5,000 particles
- 🌳 **Wind**: trees sway back and forth
- 🏢 Terminal-1, Central Terminal, Terminal-2, a control tower, fences, fields and a "No Entry" barrier

## 🎮 Controls

| Input | Action |
|:---:|---|
| <kbd>P</kbd> | Start / stop the main airplane |
| <kbd>L</kbd> | Start / stop the small plane in the sky |
| <kbd>C</kbd> | Start / stop the cars |
| <kbd>M</kbd> | Start / stop the clouds |
| <kbd>W</kbd> | Wind on / off (trees sway) |
| 🖱️ **Left click** | Toggle **day / night** |
| 🖱️ **Right click** | Toggle **rain** |

## 📸 Screenshots

| Day | Night |
|:---:|:---:|
| <img src="screenshots/day.png" width="400"/> | <img src="screenshots/night.png" width="400"/> |
| **Rainy day** | **Rainy night** |
| <img src="screenshots/day_rain.png" width="400"/> | <img src="screenshots/night_rain.png" width="400"/> |

## 🧩 Code structure

`main.cpp` is organised into small drawing functions, which are combined into one scene:

```text
utils        → line(), quad(), triangle(), pentagon(), circle()
scene parts  → c_sky(), c_sun(), c_clouds(), c_mountains(), c_fields(), c_roads(),
               c_planes(), c_terminals(), c_controls(), c_fences(), c_trees(),
               c_lamps(), c_cars(), c_no_entry(), c_drawRain()
animation    → glutTimerFunc() callbacks: c_plane1_anim, c_plane4_anim, c_car_anim,
               c_cloud_anim, c_wind_anim, c_rainUpdate
events       → c_key_events() (keyboard), c_mouse_event() (mouse)
```

Movement uses `glPushMatrix` / `glTranslatef` / `glPopMatrix` with positions updated by the timers, which wrap around the screen edges.

## 🚀 Getting started

### Windows (Code::Blocks): the original setup

1. Install **Code::Blocks** with MinGW and set up **freeglut** / GLUT.
2. Open `Final Def.cbp`.
3. Press **Build and run** (F9).

### Linux

```bash
sudo apt install freeglut3-dev
# main.cpp includes <windows.h>; create an empty stand-in header so it compiles on Linux
mkdir -p shim && touch shim/windows.h
g++ main.cpp -I shim -o airport -lglut -lGLU -lGL
./airport
```

## 👥 Team

Built for the **Computer Graphics** course at **AIUB**.
Maintained by **[Sadab Shadman](https://github.com/shadman-Browncheez)**.

<div align="center">

⭐ Star the repo if the little planes made you smile!

</div>
