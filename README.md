# Caustic

A small multithreaded path tracer written from scratch in C++17, with no libraries beyond the standard library and OpenMP.

It started from Peter Shirley's [Ray Tracing in One Weekend](https://raytracing.github.io/) and grew from there. It is named after the bright patches that glass focuses onto nearby surfaces, which nobody programmed in: they come out of the refraction maths on their own.

![Glowing spheres in the dark](images/glowing_spheres.png)

![Glass, metal and matte spheres under a lamp](images/three_spheres.png)

## Features

**From the book**
- Matte, metal and glass materials
- Positionable camera with adjustable field of view
- Antialiasing and gamma correction

**Added on top**
- Infinite planes, rectangles and triangles
- Light-emitting materials, so any shape can be a lamp
- Glossy plastic: a matte color under a clear coat
- Multithreaded rendering with OpenMP
- Defocus blur, like a real camera lens
- Bloom, a soft glow around bright areas
- A Cornell box scene

![Cornell box](images/cornell_box.png)

## Build and run

You need `make` and a C++17 compiler with OpenMP support, such as GCC.

```bash
make
./caustic cornell > cornell.ppm
```

| Scene | What it shows |
|---|---|
| `cornell` (default) | A Cornell box with a mirror and a glass sphere |
| `spheres` | Three materials side by side under a lamp |
| `random` | The cover scene of the book at night: hundreds of random spheres, many of them glowing |
| `caustics` | Glass spheres focusing a small lamp onto a white floor |
| `mirrors` | Glowing spheres repeated between two facing mirrors |
| `neon` | A dark room with glowing strips and a shiny floor |
| `bubbles` | Hollow glass bubbles in daylight |
| `sunset` | A huge low sun behind dark spheres |
| `gallery` | A bright room with colored panels and spheres on pedestals |
| `pyramid` | A gold pyramid built from triangles |

Images are written in PPM format. To convert one to PNG with ImageMagick:

```bash
magick cornell.ppm cornell.png
```

Each scene has its own size and quality, set in `src/scenes.h`. Options replace them without rebuilding, for example for a quick preview:

```bash
./caustic neon --width 400 --samples 50 > preview.ppm
```

| Option | What it sets |
|---|---|
| `--width N` | Image width in pixels; the height follows |
| `--samples N` | Rays per pixel: more means less grain, but slower |
| `--depth N` | Maximum number of bounces per ray |

## How it works

For every pixel, the camera shoots many rays with slightly different directions. Each ray bounces around the scene: matte surfaces scatter it randomly, metal reflects it and glass refracts it. It stops when it reaches a lamp, leaves the scene or hits the bounce limit. The pixel is the average of all its rays, so more samples means less grain.

Rows are shared between threads. Each thread has its own random number generator, and pixels go into a shared buffer that is written out at the end.

## Code layout

| File | Purpose |
|---|---|
| `main.cpp` | Picks the scene to render |
| `scenes.h` | Scenes |
| `camera.h` | View setup, render loop and light transport |
| `material.h` | Matte, metal, glass, plastic and lamp materials |
| `sphere.h`, `plane.h`, `quad.h`, `triangle.h` | Shapes |
| `hittable.h`, `hittable_list.h` | Common shape interface and object list |
| `bloom.h` | Glow effect applied to the finished image |
| `vec3.h`, `ray.h`, `interval.h`, `color.h`, `rtweekend.h` | Maths and utilities |

## Credits

Based on [*Ray Tracing in One Weekend*](https://raytracing.github.io/books/RayTracingInOneWeekend.html) by Peter Shirley, Trevor David Black and Steve Hollasch.
