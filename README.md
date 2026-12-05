# 🐠 AquaLife: An Interactive 3D Aquarium Animation Using OpenGL

**AquaLife** is an interactive 3D aquarium application developed using **C++, OpenGL, and FreeGLUT**. Nine colorful 3D fish swim inside a transparent glass aquarium placed in a room. The aquarium features animated water waves, rising bubbles, floating particles, underwater light rays, aquatic plants, rocks, and various marine decorations. Day and night modes provide different lighting environments.

The scene is generated programmatically using OpenGL. Fish scale patterns and aquarium objects are created through code without requiring external 3D models or image textures.

This project is developed as part of the **Computer Graphics Lab (CSE-4742)** at the International Islamic University Chittagong (IIUC), Spring 2026.

---

## 📸 Screenshots

<table>
  <tr>
    <td width="50%">
      <img src="Screenshots/aquarium-room-view.webp" width="100%" alt="AquaLife Room View">
      <p align="center"><b>Room and Aquarium View</b></p>
    </td>
    <td width="50%">
      <img src="Screenshots/front-aquarium-view.webp" width="100%" alt="AquaLife Front View">
      <p align="center"><b>Front Aquarium View</b></p>
    </td>
  </tr>
  <tr>
    <td width="50%">
      <img src="Screenshots/night-aquarium-closeup.webp" width="100%" alt="AquaLife Night View">
      <p align="center"><b>Night Mode and Fish Close-up</b></p>
    </td>
    <td width="50%">
      <img src="Screenshots/aquarium-interior-view.webp" width="100%" alt="AquaLife Interior View">
      <p align="center"><b>Aquarium Interior View</b></p>
    </td>
  </tr>
</table>

---

## ✨ Implemented Features

### 🐟 3D Fish Modeling and Animation
- Nine fish representing seven different species, including blue tang, moorish idol, yellow tang, clownfish, purple fairy, blue damsel, and a black-white striped fish.
- Parametric fish body geometry.
- Per-vertex colouring with gradients, stripes, and lateral lines.
- Eyes, mouth, gill details, and multiple fins.
- Forked tails with fin rays.
- Body bending, tail swinging, and fin animation.
- Random swimming and direction changes near aquarium boundaries.
- Stingray obstacle avoidance.

### 🌊 Animated Water Surface
- Three overlapping sine waves.
- Per-vertex normals for lighting and highlights.
- Day/night water colour variation.

### 🫧 Bubble Animation
- 60 animated bubbles.
- Four bubble emitter clusters.
- Rising motion with side-to-side wobble.
- Bubbles restart after reaching the water surface.

### ✨ Floating Particles
- Semi-transparent underwater particles.
- Slow upward movement and sideways drifting.
- Animation responds to pause mode.

### 🌅 Underwater Light Rays
- Three soft underwater light shafts.
- Transparent crossed ribbons.
- Animated swaying and brightness variation.
- Reduced intensity at night.

### 🌿 Aquatic Plants, Rocks, and Decorations
- 16 swaying leaf-based aquatic plants.
- 14 rocks made from multiple geometric forms.
- Hilly sandy aquarium floor.
- Starfish, shells, coral, and shipwreck decorations.
- 3D castle, waterfall, clam with pearl, and treasure chest.
- Animated jellyfish and sea turtle.

### 🏠 Room and Day/Night Environment
- Aquarium placed on a table inside a 3D room.
- Day and night lighting modes.
- Smooth environmental lighting transitions.
- Changes to background, fog, and lighting.

### 🎮 Camera and Interaction
- Mouse-drag camera orbit.
- Mouse-wheel and keyboard zoom.
- Seven camera presets.
- Pause and resume animation.
- Camera reset.
- 2D on-screen HUD.

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Application logic and object modeling |
| OpenGL | 3D rendering, lighting, fog, blending, and texturing |
| FreeGLUT | Window management, input, and animation timer |
| MinGW-w64 (UCRT64) | C++ compiler on Windows |
| CMake + Ninja | Build system |
| VS Code | Development environment |
| Git and GitHub | Version control |

---

## 💻 Requirements

- Windows or Linux
- C++ compiler supporting C++17
- CMake 3.10 or later
- OpenGL and FreeGLUT development libraries
- Graphics driver with OpenGL support
- Ninja build system (recommended)

---

## ⚙️ Build and Run

### Windows (CMake + Ninja)

Run these commands from the project root directory:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

Run the executable generated inside the `build` directory according to the target name configured in `CMakeLists.txt`.

### Windows (g++)

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o AquaLife.exe -lfreeglut -lopengl32 -lglu32
AquaLife.exe
```

If Windows reports that `freeglut.dll` is missing, copy it from the FreeGLUT `bin` folder next to the executable or add that folder to your PATH.

### Linux (Ubuntu or Debian)

```bash
sudo apt update
sudo apt install build-essential cmake freeglut3-dev ninja-build

cmake -S . -B build -G Ninja
cmake --build build
```

---

## 🎮 Controls

| Key / Input | Action |
|---|---|
| Left mouse drag | Orbit camera |
| Mouse wheel | Zoom in and out |
| Arrow keys | Tilt and rotate camera |
| `+` or `=` | Zoom in |
| `-` or `_` | Zoom out |
| `1` | Front view |
| `2` | Left view |
| `3` | Right view |
| `4` | Three-quarter view |
| `5` | Top view |
| `6` | Full room view |
| `7` | Close-up view |
| `N` | Toggle day/night |
| `Space` | Pause or resume animation |
| `R` | Reset camera |
| `Esc` | Exit |

---

## 📁 Project Structure

```text
AquaLife-OpenGL/
│
├── include/
│   ├── common.h
│   ├── decor.h
│   ├── environment.h
│   ├── fish.h
│   ├── particles.h
│   ├── room.h
│   └── water.h
│
├── src/
│   ├── main.cpp
│   ├── common.cpp
│   ├── decor.cpp
│   ├── environment.cpp
│   ├── fish.cpp
│   ├── particles.cpp
│   ├── room.cpp
│   └── water.cpp
│
├── Screenshots/
│   ├── aquarium-room-view.webp
│   ├── front-aquarium-view.webp
│   ├── night-aquarium-closeup.webp
│   └── aquarium-interior-view.webp
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

### Module Description

| Module | Responsibility |
|---|---|
| `common` | Shared constants, structures, and math helpers |
| `fish` | Fish species, body geometry, movement, and animation |
| `environment` | Sand, rocks, plants, bubbles, and light rays |
| `decor` | Aquarium decorations and marine objects |
| `room` | Room environment around the aquarium |
| `water` | Water surface and wave animation |
| `particles` | Floating underwater particles |
| `main` | Application entry point, camera, glass tank, HUD, day/night, and input |

---

## 📚 Computer Graphics Concepts Demonstrated

- 3D modeling with geometric primitives and parametric surfaces.
- Geometric transformations: translation, rotation, and scaling.
- Hierarchical modeling.
- Perspective projection and camera control using `gluLookAt`.
- Lighting, materials, shading, and surface normals.
- Transparency, alpha blending, and additive blending.
- Fog and depth testing.
- Procedural texture generation.
- Time-based animation using sine functions.
- Particle rendering.
- Keyboard and mouse interaction.
- 2D text and HUD rendering.

> **Note:** Lines, circles, and similar shapes use OpenGL's built-in drawing functions. Classic algorithms such as DDA, Bresenham, and Midpoint Circle are not separately implemented in this aquarium project.

---

## 🚧 Possible Future Work

- Sound effects with on/off controls.
- Interactive fish selection and information display.
- More advanced aquarium interaction.
- Further rendering and performance optimization.

---

## 👩‍🎓 Student Information

| Field | Details |
|---|---|
| Name | Rehab Binte Alamgir |
| Student ID | C233455 |
| Course | CSE-4742 – Computer Graphics Lab |
| Semester | 7th, Spring 2026 |
| Instructor | Sultana Tasnim Jahan |
| Institution | International Islamic University Chittagong (IIUC) |

---

## 📌 Project Status

**Core features implemented – final testing, optimization, and documentation.**

---

## 👏 Acknowledgement

Developed as an academic project for the Computer Graphics Lab (CSE-4742) at the International Islamic University Chittagong.

**Repository:** [AquaLife-OpenGL](https://github.com/Rehu33/AquaLife-OpenGL/)
