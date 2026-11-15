# Computer graphics coursework

A collection of C++ graphics assignments using OpenGL. The repository includes small interactive and geometric projects, with shared utility code.

## Projects

- `Lab3/Asteroids` — an Asteroids-style project with ship, asteroid, bullet, and particle entities, rendering, and audio components.
- `Lab4/RhombicTriacontahedron` — renders a rhombic triacontahedron.
- `Lab5/Arcanoid` — an Arkanoid-style project.
- `lab7/canabola` and `lab7/chinaFlag` — additional graphics exercises.

## Technologies

- C++20
- CMake
- GLFW, OpenGL, and GLM
- `miniaudio` is included in the Asteroids target

## Build

Install CMake 3.30 or newer, a C++20 compiler, GLFW-compatible system dependencies, OpenGL, and GLM. Then run:

```bash
cmake -S . -B build
cmake --build build
```

The root CMake configuration declares the individual executable targets. Run a target from the build directory after building; available target names are defined in the lab-specific CMake files.

## Repository layout

`Lab3/`, `Lab4/`, `Lab5/`, and `lab7/` contain assignment projects. `Utils/` contains shared graphics and audio helpers.
