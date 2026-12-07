# RayTracing-Photorealistic-Rendering

**A multithreaded CPU path tracer written from scratch in modern C++. It renders photorealistic images of glass, metal and matte objects by simulating how light bounces through a scene.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)
![CMake](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake)
![Multithreaded](https://img.shields.io/badge/multithreaded-thread%20pool-success)
![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen)

![Final render: 1200×600, 300 samples per pixel](images/render_1200x600.png)

*Rendered by this project: 1200×600 pixels, 300 samples per pixel. Shows glass refraction, mirror and fuzzy metal reflections, soft shadows and depth of field.*


## Features

- **Path tracing:** many random rays per pixel, each bouncing up to 8 times. This produces realistic soft shadows, color bleeding and reflections.
- **Materials:**
  - **Lambertian (diffuse):** matte surfaces that scatter light in random directions.
  - **Metal:** reflections with an adjustable `fuzz`, from a perfect mirror (`0`) to brushed metal (`1`).
  - **Dielectric (glass):** refraction with Snell's law, total internal reflection, and Schlick's approximation for reflectance at an angle.
- **Camera:** adjustable position, target and field of view, plus **depth of field** (defocus blur) controlled by `aperture` and `focus_dist`.
- **Anti-aliasing** (100 random samples per pixel by default) and **gamma correction**.
- **Extensible design:** every object implements an abstract `hittable` interface and every material an abstract `material` interface. New shapes and materials plug in without changing the renderer.
- **No external libraries:** only the C++17 standard library.


## Performance & Engineering

| | Render time (400×200, 100 samples/pixel, 8-thread CPU) |
|---|---|
| First version (one task per pixel) | 18.4 s |
| **Current version (thread pool)** | **≈ 4–7 s (about 3× faster)** |

What made the difference:

- **Thread pool with dynamic load balancing.** The first version started a separate `std::async` task for each of the 80,000 pixels. Now one worker thread per CPU core takes the next image row from a shared atomic counter. Rows near the objects take longer than sky rows, so handing out rows on demand keeps every core busy until the end.
- **Thread-safe random numbers.** Every thread has its own `thread_local` Mersenne Twister generator with a distinct seed. This removed a data race on a shared generator and avoids lock contention, while still giving each thread an independent random sequence.
- **Bug fixes found through review and testing:**
  - a heap buffer overflow in scene construction (104 objects written into an array of 101)
  - metal "fuzz" being silently truncated to zero by an `int` member
  - a portability error with `M_PI` under strict C++17
- **Clean build:** no warnings with `-Wall -Wextra`, and a CMake build that defaults to an optimized Release version.


## How It Works

1. **Camera:** for each pixel, the camera fires a ray through a slightly random point inside that pixel (anti-aliasing), starting from a random point on the lens (depth of field).
2. **Intersection:** the ray is tested against every object, and the closest hit is kept. A sphere hit means solving a quadratic equation.
3. **Scattering:** the material at the hit point decides where the ray goes next. Diffuse surfaces scatter it randomly, metal reflects it, and glass refracts or reflects it.
4. **Recursion:** the color is the material's color multiplied by the color the scattered ray sees, up to 8 bounces. Rays that miss everything return the sky gradient.
5. **Output:** the samples for each pixel are averaged, gamma-corrected and written to the image.

**Concepts used:** vector algebra, ray–sphere intersection, Monte Carlo sampling, Snell's law, Fresnel / Schlick reflectance, object-oriented design with polymorphism, and multithreading with atomics.


## Project Structure

| File | Purpose |
|---|---|
| `try_ray.cpp` | Entry point: scene setup, camera, thread pool render loop, PPM output |
| `vector_custom_library.h` | `vector3` math, thread-safe random numbers, reflect / refract / Schlick |
| `ray_custom_library.h` | `ray` class: origin, direction, `at(t)` |
| `hittable_custom_library.h` | Abstract `hittable` interface and the `hit_detail` record |
| `hittable_list_custom_library.h` | A collection of objects that returns the closest hit |
| `sphere_custom_library.h` | Ray–sphere intersection |
| `material_custom_library.h` | `lambertian`, `metal` and `dielectric` materials |
| `camera_custom_library.h` | Camera with depth of field and the recursive `ray_color` function |
| `color_custom_library.h` | `color` type alias and a pixel writer |
| `CMakeLists.txt` | Cross-platform build (C++17, Release by default) |
| `images/` | Renders saved at each stage of development, and the README image |


## Getting Started

### Requirements
- A C++17 compiler: GCC, Clang, MinGW-w64 or MSVC
- *(Recommended)* [CMake](https://cmake.org/) 3.16 or newer

### Build

**With CMake (Windows, Linux, macOS):**
```
cmake -S . -B build
cmake --build build --config Release
```
This creates `build/try_ray` (`build/try_ray.exe` on Windows; with Visual Studio, `build/Release/try_ray.exe`).

**Or compile directly:**
```
g++ -O2 -std=c++17 -pthread try_ray.cpp -o try_ray     # GCC / Clang / MinGW
cl /O2 /std:c++17 /EHsc try_ray.cpp                      # MSVC
```

### Run
```
./try_ray
```
The program writes the image to **`output_final_12.ppm`** in the current folder. Example output:
```
Scanlines remaining: 37
Done.
Image generated successfully in output_final_12.ppm using 8 threads
Time taken to render the image: 4.33 seconds
```
To view the `.ppm` file, use GIMP, IrfanView, or a PPM viewer extension for VS Code.

### Customize the render
The settings are global variables near the top of `try_ray.cpp`:

| Setting | Default | Effect |
|---|---|---|
| `image_width`, `image_height` | 400 × 200 | Output resolution |
| `sample_pixel` | 100 | Samples per pixel: more means less noise and a slower render |
| `lookfrom`, `lookat` | (13,3,2) → (0,0,0) | Camera position and target |
| `aperture`, `dist_to_focus` | 0.1, 10.0 | Depth of field: a larger aperture gives more blur |

The scene is built in `scene()`. To add spheres, append them to the list and increase `num` (the list size) by the same amount.


## Troubleshooting

- **The render is very slow:** compile with optimizations (`-O2` or `/O2`; CMake does this by default). For quick previews, lower `sample_pixel` or the resolution.
- **Header not found:** keep all `.h` files in the same folder as `try_ray.cpp`.


## Author

**Jay Katre**


## Acknowledgments

- *Ray Tracing in One Weekend* by Peter Shirley. The core rendering techniques are based on this book.
