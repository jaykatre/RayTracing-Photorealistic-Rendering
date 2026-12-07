# RayTracing-Photorealistic-Rendering


## Description

A CPU ray tracer written in C++, built by following *Ray Tracing in One Weekend* by Peter Shirley. It renders realistic 3D scenes by tracing many rays per pixel and following how light bounces, reflects, and refracts through the scene. The output is a PPM image.

![Sample render](images/O27_final.png)

*A sample render made while developing the project. The current code generates a similar scene with a 10×10 grid of small spheres.*

### Features

- **Shapes:** spheres. All scene objects implement a common `hittable` interface, so you can add new shapes.
- **Materials:**
  - **Lambertian (diffuse):** matte surfaces that scatter light in random directions.
  - **Metal:** reflective surfaces with a `fuzz` setting, from a perfect mirror (`0`) to a blurry reflection (`1`).
  - **Dielectric (glass):** refraction using Snell's law and Schlick's approximation for reflectance.
- **Camera:** adjustable position, look-at point, field of view, and depth of field (`aperture` and `focus_dist`).
- **Anti-aliasing:** several random samples per pixel (100 by default).
- **Gamma correction:** gamma 2.
- **Multithreading:** a thread pool with one worker per CPU core. Workers take image rows from a shared counter until the image is finished. Each thread has its own random number generator.

### Project structure

| File | Purpose |
|---|---|
| `try_ray.cpp` | Entry point: scene setup, camera, multithreaded render loop, and PPM output |
| `CMakeLists.txt` | CMake build setup (C++17, optimized Release build by default) |
| `vector_custom_library.h` | `vector3` math (dot, cross, unit vectors), random numbers, reflect, refract, Schlick |
| `ray_custom_library.h` | `ray` class: origin, direction, `at(t)` |
| `color_custom_library.h` | `color` alias for `vector3` and a PPM pixel writer |
| `hittable_custom_library.h` | `hit_detail` record and the abstract `hittable` base class |
| `hittable_list_custom_library.h` | A list of objects, returning the closest hit |
| `sphere_custom_library.h` | Ray–sphere intersection and random points in a unit sphere |
| `material_custom_library.h` | `lambertian`, `metal`, and `dielectric` materials |
| `camera_custom_library.h` | Camera with depth of field and the recursive `ray_color` function |
| `images/` | All project images: the renders saved at each stage of development (`O1.ppm` … `O27_final.ppm`, `Normal_surface_sphere_render.ppm`) and the pictures used in this README |


## Getting Started

### Prerequisites

**Theory**
- *Vector operations:* dot product, cross product, normalization.
- *Ray optics:* reflection, refraction, Snell's law.
- *Linear algebra and geometry* for intersection calculations.

**Programming**
- C++ basics and the STL.
- Object-oriented programming: classes, inheritance, virtual functions.

**Software**
- A C++17 compiler:
  - Windows: MinGW-w64 (g++) or MSVC
  - Linux / macOS: GCC or Clang
- *(Recommended)* [CMake](https://cmake.org/) 3.16 or newer
- *(Optional)* [VS Code](https://code.visualstudio.com/) with a PPM viewer extension, to view the output inside the editor:

  ![PPM extension](images/PPM_ext.png)

### Building

**With CMake (recommended, works on every OS):**
```
cmake -S . -B build
cmake --build build --config Release
```
This creates `build/try_ray` (or `build/try_ray.exe` on Windows; with Visual Studio, `build/Release/try_ray.exe`). CMake builds an optimized Release version by default.

**Without CMake: compile the single source file directly.**

g++ / Clang (Windows MinGW, Linux, macOS):
```
g++ -O2 -std=c++17 -pthread try_ray.cpp -o try_ray
```

MSVC (Developer Command Prompt):
```
cl /O2 /std:c++17 /EHsc try_ray.cpp
```

Build with optimizations (`-O2` or `/O2`). Without them, rendering is many times slower. On an 8-thread CPU, the default scene renders in about 5–7 seconds.

### Running

```
./try_ray          # Linux / macOS / MinGW shell
try_ray.exe        # Windows Command Prompt
```

The program writes the image straight to **`output_final_12.ppm`** in the current folder. You don't need to redirect output. While it renders, it shows the number of rows left. At the end it prints the thread count and how long the render took:

![Terminal output](images/terminal.jpg)

Open the `.ppm` file with a PPM viewer extension, GIMP, IrfanView, or any image viewer that supports PPM.

### Changing the render

The settings are global variables near the top of `try_ray.cpp`:

| Setting | Default | Effect |
|---|---|---|
| `image_width`, `image_height` | 400 × 200 | Output resolution |
| `sample_pixel` | 100 | Samples per pixel: more means less noise and a slower render |
| `lookfrom`, `lookat` | (13,3,2) → (0,0,0) | Camera position and target |
| `aperture`, `dist_to_focus` | 0.1, 10.0 | Depth of field: a larger aperture gives more blur |

The scene itself is built in the `scene()` function. To add spheres, append them to the list there and increase `num` (the list size) by the same amount.


## Help

- **Header not found:** keep all `.h` files in the same folder as `try_ray.cpp`.
- **The render is very slow:** check that you compiled with `-O2` or `/O2`, and reduce `sample_pixel` or the resolution for quick previews.
- **The image is all noise or black:** check that the program finished. The file is written only after all rows are rendered.


## Authors

This project was developed by:

- *Jay Katre*
- *Rohit Bahuguna*
- *Kanha Tayal*
- *Saksham Tiwari*
- *Smarak Patnaik*

### Book Reference
- *Ray Tracing in One Weekend* by *Peter Shirley*

Contributions are welcome. Feel free to open an issue or submit a pull request.


## Acknowledgments

- *Peter Shirley*, author of *Ray Tracing in One Weekend*. Most of the techniques and algorithms in this project come from his book.
- Our *mentors* and *peers* for their feedback throughout development.
