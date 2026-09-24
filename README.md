*This project has been created as part of the 42 curriculum by `mhamedin`,`pbindl`.*

# miniRT

A ray tracer written in C, built on the MiniLibX graphics library. It reads a scene description in a custom `.rt` format and renders it — spheres, planes, and cylinders lit with ambient and diffuse lighting and hard shadows, seen through a configurable 3D camera — following 42's Norm coding standard.

## Description

miniRT is a from-scratch ray tracing engine developed as part of the 42 curriculum. The goal isn't to build a production-grade renderer, but to translate the mathematics of ray tracing — vector geometry, ray-object intersection, and basic lighting models — into working C code.

Given a scene file, the program computes, for every pixel of the output window, the color seen by a virtual camera by casting a ray into the scene and testing it against every object for the closest intersection. Surface color is then shaded using ambient and diffuse lighting, with hard shadows cast by any object standing between a hit point and the light source.

The project is built by a two-person team, split into two tracks:

- **Infrastructure & Scene** — the `.rt` parser, MiniLibX integration, camera ray generation and Makefile the vector math library,
- **Math & Rendering** —  main render loop, ray-object intersection routines and the lighting engine

## Features

- Scene parsing from a `.rt` file passed as the program's first argument
- Camera with configurable position, orientation, and horizontal field of view
- Three base primitives: **plane**, **sphere**, **cylinder** (correct intersection handling, including object insides)
- Translation and rotation for objects, lights, and the camera (spheres and lights cannot be rotated, per the subject) (the above feature was implemented through changes in .rt file since we didn't want to spend time implementing features that weren't so much coding exercises.)
- Ambient and diffuse lighting, with hard shadows
- Fluid window management — minimizing or switching windows doesn't freeze rendering
- Clean exit on `ESC` or on closing the window
- An explicit `Error\n` message and clean exit on any malformed scene file

## Instructions

### Requirements

- A C compiler (cc)
- [MiniLibX](https://github.com/42Paris/minilibx-linux) (vendored from source)
- The standard math library (-lm)
- this program was designed for Linux systems and will poetentially not work in macOS and Windows.

### Compilation

```bash
git clone <repo-url>
cd miniRT
make
```

This builds the `miniRT` executable. Other Makefile targets:

| Target   | Description                         |
|----------|-------------------------------------|
| `all`    | Builds the project (default)        |
| `clean`  | Removes object files                |
| `fclean` | Removes object files and the binary |
| `re`     | `fclean` + `all`                    |
| `bonus`  | Builds with bonus features enabled  |

### Usage

```bash
./miniRT scenes/example.rt
```

The program takes a single argument: a scene description file with the `.rt` extension.

## Scene File Format (.rt)

Each line of a `.rt` file describes one element, identified by a one- or two-character code. Elements can appear in any order and be separated by any number of blank lines; fields within a line are separated by spaces, and coordinate/color triples are comma-separated with no spaces.

| Code | Element | Fields |
| ---- | ------- | ------ |
| `A` | Ambient lighting | ratio `[0,1]`, color |
| `C` | Camera | position, normalized orientation vector, FOV `[0,180]` |
| `L` | Light | position, brightness ratio `[0,1]`, color |
| `sp` | Sphere | center, diameter, color |
| `pl` | Plane | point on the plane, normal vector, color |
| `cy` | Cylinder | center, axis vector, diameter, height, color |

`A`, `C`, and `L` may each only be declared once per scene. Example:

```text
A 0.2 255,255,255
C -50,0,20 0,0,1 70
L -40,0,30 0.7 255,255,255

pl 0,0,0 0,1,0 0,0,225
sp 0,0,20 20 255,0,0
cy 50,0,20.6 0,0,1 14.2 21.42 10,0,255
```

## Controls

| Key / Action                      | Effect                             |
|-----------------------------------|----------------------------------- |
| `ESC`                             | Close the window and quit cleanly  |
| Click the window's close button   | Close the window and quit cleanly  |

## Project Structure

Headers are split by domain rather than kept in a single file:

- `minirt.h` — central header, houses all prototypes
- `types.h` — core struct/enum definitions
- `object.h` — object primitives (plane, sphere, cylinder)
- `light.h` — lighting structures
- `parser.h` — `.rt` file parsing
- `macros.h` — shared `#define` constants

## Resources

--[Computer Graphics from scratch, Part 1 ] <https://www.gabrielgambetta.com/computer-graphics-from-scratch/02-basic-raytracing.html>. 
--[Pixel drawing with the minilibx] <https://aurelienbrabant.fr/blog/pixel-drawing-with-the-minilibx#finding-the-pixels-first-bytes-address>. 
--[WIKI of Lambertian reflectance] <https://en.wikipedia.org/wiki/Lambertian_reflectance>. 
--[Pixel drawing with the minilibx]<https://aurelienbrabant.fr/blog/pixel-drawing-with-the-minilibx#finding-the-pixels-first-bytes-address>. 
--[Building a miniRT — 42 Project Part 1]<https://medium.com/@iremoztimur/building-a-minirt-42-project-part-1-ae7a00aebdb9>. 
--[Building a miniRT — 42 Project Part 2]<https://medium.com/@iremoztimur/minirt-shading-algorithms-part-2-6c46e6d81fbd>. 
--[A Ray Tracer - Part 1]<https://www.purplealienplanet.com/node/20>. 

## AI Usage

-- AI was used to grasp some concepts and ideas to save time and to create this README.md file.
-- No code was generated by AI.
