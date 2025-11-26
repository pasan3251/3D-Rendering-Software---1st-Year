
# libtiny3d — 3D Software Rendering Library 
---



### CO1020 – Computer Systems Programming  
University of Peradeniya, Department of Computer Engineering  

---

## Project Summary

`libtiny3d` is a lightweight 3D rendering engine built entirely in **pure C**, without using OpenGL, Vulkan, or any graphics libraries. It implements key features of 3D rendering manually, including projection, lighting, animation, and mesh loading.

This is a course project for **CO1020**, focused on understanding the foundations of 3D graphics and system-level programming.

---

## Features

✔️ Render 3D wireframes with perspective projection  
✔️ Lambertian lighting using edge direction  
✔️ Circular viewport clipping  
✔️ Variable line brightness and thickness  
✔️ OBJ mesh loader from scratch  
✔️ Cubic Bézier animation for moving objects  
✔️ Camera with orbital look direction  
✔️ Sort-by-depth edge drawing (painter's algorithm)  
✔️ Output to `.ppm` image format  
✔️ Smooth animation over frames

---

## Directory Structure

```
libtiny3d/
├── include/            # Header files
│   ├── canvas.h
│   ├── math3d.h
│   ├── renderer.h
│   ├── lighting.h
│   ├── animation.h
│   └── objloader.h
│
├── src/                # Library source files
│   ├── canvas.c
│   ├── math3d.c
│   ├── renderer.c
│   ├── lighting.c
│   ├── animation.c
│   └── objloader.c
│
├── demo/               # Demo program
│   └── main.c
│
├── build/              # Output .ppm files + static lib + executable
│   └── test.obj        # Example OBJ mesh (soccer ball)
│
├── documentation/      # Report and video
│   ├── Group73_report.pdf
│   └── Group73_demo.mp4
│
├── Makefile
└── README.md
```

---

## How to Build & Run

## Requirements

To build and run this project, you need the following:

### Software

- **GCC (GNU Compiler Collection)**  
  - Recommended: GCC 9.0 or newer ( Used for compiling all C source code )

- **Make**
  - Used to automate builds via the provided `Makefile`

- **FFmpeg** *(Recommended)*  
  - For converting `.ppm` frames to `.gif` or `.mp4` animations  
  - Install with:
    ```bash
    sudo apt install ffmpeg
    ```

- **ImageMagick** *(Alternative to FFmpeg)*  
  - Useful for quick `.gif` generation  
  - Install with:
    ```bash
    sudo apt install imagemagick
    ```

- **Blender** *(Optional)*  
  - Use to create and export `.obj` mesh models to use in this renderer

### Libraries

This project is entirely **self-contained** and uses only standard C libraries:
- `<math.h>`
- `<stdlib.h>`
- `<stdio.h>`
- `<string.h>`

All 3D math, rendering, OBJ loading, lighting, and animation code is implemented from scratch.

---

## How to Build

In your project root or else `libtiny3d/`:

```bash
make clean && make
```

This will:
- Compile all files from `src/`
- Create a static library: `build/libtiny3d.a`
- Build the demo animation executable: `build/demo`

To run the demo:

```bash
./build/demo
```


This will generate 120 `.ppm` frames named `frame_000.ppm` to `frame_199.ppm`.

---

## Create Animation

### ▪️ Using FFmpeg (Recommended)

To generate a GIF:

```bash
ffmpeg -framerate 30 -i frame_%03d.ppm -vf palettegen palette.png
ffmpeg -framerate 30 -i frame_%03d.ppm -i palette.png -lavfi paletteuse soccerball.gif
```

To generate an MP4 video:

```bash
ffmpeg -framerate 30 -i frame_%03d.ppm -c:v libx264 -pix_fmt yuv420p soccerball.mp4
```
---
### ▪️ Using ImageMagick (Alternative)

```bash
convert -delay 4 -loop 0 frame_*.ppm soccerball.gif
```

---

## Static Library

The build process creates:

- `build/libtiny3d.a` — your compiled rendering library
- `build/demo` — the example executable

You can reuse the library in other C projects by linking `-Lbuild -ltiny3d`. 

For an example:

```bash
gcc myprogram.c -Iinclude -Lbuild -ltiny3d -lm -o myprogram
```
Make sure to include headers from the `include/` directory and link with `-lm` for math functions.

---

## Module Descriptions

### `canvas.c` / `canvas.h`
- 2D canvas system for grayscale rendering
- Uses floating-point brightness
- Anti-aliased pixel blending with bilinear weights
- Supports drawing lines with custom brightness & subpixel precision

---

### `math3d.c` / `math3d.h`
- Vector and matrix operations
- SLERP interpolation
- Cartesian ↔ Spherical conversion
- 4×4 matrix multiplication and frustum projection

---

### `renderer.c` / `renderer.h`
- Projects 3D geometry to 2D space
- Sorts edges by depth for painter’s algorithm
- Clipping to circular viewport
- Applies Lambertian lighting based on edge direction
- Uses adjustable brightness per edge
- Sends line data to `canvas.c`

---

### `lighting.c` / `lighting.h`
- Computes lighting using Lambert’s cosine law:
  ```
  intensity = max(0, dot(edge_dir, light_dir))
  ```

---

### `animation.c` / `animation.h`
- Supports **cubic Bézier curves**
- Smooth movement of objects along paths
- Allows multiple objects moving in opposite directions

---

### `objloader.c` / `objloader.h`
- Loads `.obj` mesh files (vertices + faces)
- Converts faces to edges for wireframe rendering
- Normalizes and centers the model

---

## Demo Highlights

- Loads and renders a **soccer ball mesh**
- Animates two objects orbiting in opposite directions
- Applies rotation to simulate spinning
- Lighting follows camera direction
- Loops smoothly using Bézier and circular motion
- Output frames are ready to be compiled into a GIF

---

## Project Objectives

From **CO1020 Project Brief**:

-  Implement wireframe rendering using lines
-  Add edge lighting using Lambert’s cosine law
-  Animate object(s) over time using Bézier curves
-  Export each frame as an image
-  Structure the code as a reusable library
-  Submit demo + report + video

---

## 📽️ Submission Checklist

- [x] `README.md`
- [x] `libtiny3d/` source directory
- [x] `documentation/GroupXX_report.pdf`
- [x] `documentation/GroupXX_demo.mp4`
- [x] `.zip` with full project
- [x] Mention of AI tools (e.g., ChatGPT) in report

---

## 👨‍💻 Authors

| Name             | Student ID     |
|------------------|----------------|
| P.C.B.Wijerathne | E/23/442       |
| D.J.Thotagamuwa  | E/23/403       |


---

## 📘 Notes

- The project avoids all hardware acceleration and graphics libraries.
- Written entirely in portable ANSI C.
- Floating-point precision is used for smooth rendering and animation.
- The `.ppm` format allows simple inspection of frames.

---

## 🧠 AI Tool Usage

We used AI tools like **ChatGPT** for:
- Code explanation and debugging
- Modular design suggestions
- README drafting

All critical implementation, logic, and debugging was done independently.

---

## Feedback

If you have any feedback, please reach out to us at e23403@eng.pdn.ac.lk or e23442@eng.pdn.ac.lk