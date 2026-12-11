<p align="center">
  <img src="assets/banner.svg" alt="Solar System Simulator banner" width="100%"/>
</p>

<p align="center">
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white"/>
  <img alt="OpenGL" src="https://img.shields.io/badge/OpenGL-FreeGLUT-5586A4?logo=opengl&logoColor=white"/>
  <img alt="Course" src="https://img.shields.io/badge/Course-Computer%20Graphics-8A63D2"/>
  <img alt="Team" src="https://img.shields.io/badge/Team%20project-7%20members-4fd1c5"/>
  <img alt="My part" src="https://img.shields.io/badge/My%20part-Person%204%20·%20Animation-f6ad55"/>
</p>

<p align="center">
  <b>A 3D solar system simulator built from scratch with C++ and OpenGL.</b><br/>
  The Sun and the 8 planets move on their orbits, the camera can rotate / zoom / focus,<br/>
  and every feature is there to demonstrate a real Computer Graphics concept.
</p>

---

## 🔗 Team repository

> This is **my personal copy** of our team project, kept on my profile to show my contribution.
> The main repository (owned by our team leader) is here:
>
> **➡️ [`https://github.com/rodina669/Solar-System-Simulator`](https://github.com/rodina669/Solar-System-Simulator)**
>
> <!-- Replace both https://github.com/rodina669/Solar-System-Simulator above with the real URL, e.g. https://github.com/leader-username/solar-system-simulator -->

---

## 🧭 Quick navigation

| | | |
|---|---|---|
| [🪐 About](#-about-the-project) | [🙋‍♀️ My role](#️-my-role--person-4) | [👥 Team roles](#-team--who-did-what) |
| [🎞️ How a frame works](#️-how-one-frame-works) | [📐 Algorithms](#-algorithms-used) | [🎥 Camera & 3D](#-camera--3d) |
| [➕ Vectors](#-vector-math) | [🎮 Controls](#-controls) | [🛠️ Build & run](#️-build--run) |

> 💡 Every section below is a **collapsible block** — click the little arrow ▶ to open or close it.

---

## 🪐 About the project

<details open>
<summary><b>What is it?</b></summary>

<br/>

**Solar System Simulator** is a team project for the *Computer Graphics* course. Instead of using ready-made shapes, we implemented the graphics ideas ourselves:

- the planets are drawn with the **Midpoint Circle Algorithm**
- the orbits are drawn with the **Midpoint Ellipse Algorithm**
- the scene is viewed through a **perspective camera** (translate / rotate / zoom)
- positions, distances and directions are computed with **3D vectors**
- everything is animated in real time at about **60 FPS**

</details>

<details>
<summary><b>✨ Features</b></summary>

<br/>

| Feature | Description |
|---|---|
| ☀️ Solar system | The Sun and 8 planets, each with its own size, colour and surface pattern |
| 🛰️ Orbits | Elliptical orbit for every planet (ratio 0.8) |
| 🎬 Animation | Each planet moves with a different speed and spins around itself |
| ⏯️ Pause / speed | Pause, resume, speed up, slow down |
| 🎥 3D camera | Rotate, tilt, zoom, move, change the field of view, camera presets |
| 🖱️ Mouse | Drag to rotate, right-drag to move, wheel to zoom, click to select a planet |
| ℹ️ Planet info | Select a planet to see its data (distance, speed, vectors) |
| 🌙 Extras | Moons, an asteroid belt, and a tool to measure the distance between two bodies |

</details>

---

## 🙋‍♀️ My role — Person 4

<p align="center">
  <img src="assets/orbit-animation.svg" alt="Animated planets moving on elliptical orbits, each at its own speed and spinning" width="100%"/>
</p>

**I was responsible for _Planet Movement & Animation_** — making the solar system actually *move*. My code lives in [`animation.cpp`](animation.cpp) and [`animation.h`](animation.h).

<details open>
<summary><b>What I built</b></summary>

<br/>

- 🪐 **Orbit movement:** every frame, each planet's orbit angle grows by its own speed, so the inner planets are faster than the outer ones.
- 🔄 **Self rotation:** each planet also spins around itself (`rotation`).
- ⏯️ **Pause / Resume:** one flag stops all the movement without losing the planets' positions.
- 🎚️ **Speed control:** one global `speedMultiplier` scales every planet at once (min 0.05, max 5.0, default 0.40).
- ♻️ **Reset:** `resetAnimation()` brings the planets back to their start.
- 🧮 **Angle normalization:** angles are kept inside 0–360° with `fmodf`, so they never grow forever.
- 🔌 **Integration:** my update function is called from the 16 ms timer and the controls are connected to the keyboard in `main.cpp`.

</details>

<details>
<summary><b>The core of my code</b></summary>

<br/>

```cpp
void updateAnimation()
{
    if (paused)
        return;                                   // Pause: nothing moves

    for (int i = 0; i < PLANET_COUNT; i++)
    {
        // Orbit movement (translation along the orbit)
        planets[i].angle    += planets[i].speed * speedMultiplier;

        // Rotation around the planet itself
        planets[i].rotation += (i + 1) * 0.5f * speedMultiplier;

        // Keep both angles in [0, 360)
        planets[i].angle    = fmodf(planets[i].angle,    360.0f);
        planets[i].rotation = fmodf(planets[i].rotation, 360.0f);
        // (negative values are wrapped back as well)
    }
}
```

</details>

<details>
<summary><b>How the angle becomes a position</b></summary>

<br/>

My code only changes the **angle**. The drawing code turns it into a point on the elliptical orbit with the parametric equation:

```
x = R · cos(angle)
y = 0.8 · R · sin(angle)        // 0.8 = ORBIT_RATIO (the orbit is an ellipse)
```

Because the angle grows a little every frame, the planet slides along the orbit.

</details>

<details>
<summary><b>Concepts I applied</b></summary>

<br/>

`Animation loop` · `Translation along an orbit` · `Rotation` · `Trigonometric functions (sin / cos)` · `Incremental animation` · `Time-based control (pause / speed)`

</details>

---

## 👥 Team — who did what

| Person | Responsibility | Main concepts |
|---|---|---|
| 1- Mariem Wessam | Space background, stars, coordinate system | 2D drawing, points, colours |
| 2- Rodina Medhat | Sun and planets | Midpoint Circle Algorithm, shading |
| 3- Shahd Anas | Orbits | Midpoint Ellipse Algorithm |
| **4 — me** | **Planet movement & animation** | **Animation, translation, rotation, sin / cos** |
| 5- Farah Mahmoud | 3D transformations | Translation, rotation, scaling, 3D coordinates |
| 6- Hana Waleed | Perspective projection & camera | Perspective, 3D → 2D, zoom |
| 7- Haidy Mohamed | Vector operations & integration | Vectors, dot / cross product, UI |

<!-- Add the team members' names / GitHub profiles here if you want, e.g. | 2 | Name (@username) | ... | -->

---

## 🎞️ How one frame works

<p align="center">
  <img src="assets/frame-pipeline.svg" alt="Animated pipeline: timer, updateAnimation, display, swap buffers" width="100%"/>
</p>

<details>
<summary><b>Same flow as a diagram (Mermaid)</b></summary>

<br/>

```mermaid
flowchart LR
    A["timer() every 16 ms"] --> B["updateAnimation()<br/>(my part)"]
    B --> C["display()"]
    C --> D["background + stars"]
    C --> E["camera transform"]
    E --> F["orbits"]
    E --> G["Sun + planets"]
    E --> H["moons + asteroids"]
    C --> I["HUD + planet info"]
    I --> J["glutSwapBuffers()"]
    J --> A
    style B fill:#f6ad55,stroke:#c05621,color:#000
```

</details>

---

## 📐 Algorithms used

<p align="center">
  <img src="assets/midpoint-circle.svg" alt="Animation showing the pixels of a circle appearing one by one" width="100%"/>
</p>

<details>
<summary><b>Midpoint Circle Algorithm (planets & Sun)</b></summary>

<br/>

Draws a circle using **only integer arithmetic**. It computes one octant and mirrors it 8 times. A decision value `p` tells whether the next pixel stays on the same row or moves one row down. The pixels are then filled row by row to get a solid planet.

</details>

<details>
<summary><b>Midpoint Ellipse Algorithm (orbits)</b></summary>

<br/>

Same idea as the circle, but the curve slope changes, so the algorithm works in **two regions**. Region 1 steps in `x`, region 2 steps in `y`, and each point is mirrored 4 times. The orbit ratio is `0.80`, so every orbit is an ellipse.

</details>

<details>
<summary><b>Lighting (planet shading)</b></summary>

<br/>

Each point on a planet gets brighter when its surface normal points toward the Sun. This uses the **dot product** between the normal and the light direction (Lambert shading).

</details>

---

## 🎥 Camera & 3D

<p align="center">
  <img src="assets/perspective.svg" alt="Perspective projection: farther objects appear smaller" width="100%"/>
</p>

<details>
<summary><b>How the 3D view is built</b></summary>

<br/>

The planets move on a flat plane, and the camera makes it look 3D:

```cpp
glTranslatef(0, 0, -distance);          // zoom (camera moves closer / farther)
glTranslatef(panX, panY, 0);            // move the view
glRotatef(tilt,     1, 0, 0);           // look from above / below
glRotatef(rotation, 0, 0, 1);           // spin around the Sun
```

Then `gluPerspective(FOV, aspect, 0.1, 100)` projects the 3D scene to the 2D screen so far objects look smaller.

</details>

---

## ➕ Vector math

<p align="center">
  <img src="assets/vectors.svg" alt="Animated vectors a and b with dot and cross product formulas" width="100%"/>
</p>

<details>
<summary><b>Where vectors are used</b></summary>

<br/>

`vector3d.h` defines a `Vector3D` with addition, subtraction, scalar multiply, magnitude and normalization, plus `dot`, `cross`, `distanceBetween` and `angleBetween`.
They are used for the distance from a planet to the Sun, the direction of motion, the angle between two bodies, and the normal of an orbit plane.

</details>

---

## 🎮 Controls

<p align="center">
  <img src="assets/controls.svg" alt="Keyboard controls" width="100%"/>
</p>

<details>
<summary><b>Full list</b></summary>

<br/>

| Key | Action |
|---|---|
| `P` / `Space` | Pause / Resume |
| `+` / `-` | Faster / slower |
| Arrow keys | Rotate and tilt the camera |
| `Z` / `X` | Zoom in / out |
| `W` `A` `S` `D` | Move the view |
| `N` / `B` | Next / previous planet |
| `F` | Focus the camera on the selected planet |
| `[` / `]` | Smaller / larger field of view |
| `1` `2` `3` | Camera presets |
| `M` | Measure the distance between two bodies |
| `V` | Print vectors (dot / cross) of the selected planet |
| `H` | Show / hide the HUD |
| `R` | Reset speed and camera |
| `Esc` | Deselect |
| `Q` | Quit |

</details>

---

## 🛠️ Build & run

<details open>
<summary><b>Windows (MSYS2 + g++)</b></summary>

<br/>

1. Install [MSYS2](https://www.msys2.org/), open **MSYS2 UCRT64** and run:
   ```bash
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
   pacman -S mingw-w64-ucrt-x86_64-freeglut
   ```
2. Add `C:\msys64\ucrt64\bin` to your `PATH`.
3. From the project folder:
   ```bash
   g++ main.cpp planets.cpp orbits.cpp animation.cpp transformation.cpp extras.cpp -o SolarSystem.exe -lfreeglut -lopengl32 -lglu32
   ./SolarSystem.exe
   ```

</details>

<details>
<summary><b>Project structure</b></summary>

<br/>

```
.
├── main.cpp            # window, background, display loop, input, HUD
├── planets.cpp / .h    # Sun & planets (Midpoint Circle, shading)
├── orbits.cpp  / .h    # orbits (Midpoint Ellipse)
├── animation.cpp / .h  # planet movement & animation  <- my part
├── transformation.cpp / .h  # camera: translate, rotate, zoom, FOV
├── vector3d.h          # Vector3D, dot, cross, distance
└── extras.cpp / .h     # moons, asteroid belt, distance measuring
```

</details>

---

## 🙌 Credits

Built by our Computer Graphics team. My contribution is the **Planet Movement & Animation** module (Person 4).
See the [team repository](https://github.com/rodina669/Solar-System-Simulator) for the full project history.

<p align="center"><i>Made with C++, OpenGL and a lot of orbits 🪐</i></p>
