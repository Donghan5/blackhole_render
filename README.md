# blackhole_render

A ray tracer in C that draws a black hole with its accretion disk. Light paths are bent by gravity: each ray is integrated step by step through curved space around a non-rotating (Schwarzschild) black hole.

## How it works

1. The camera casts one ray per pixel of an 800x600 image.
2. Each ray is advanced with a fourth-order Runge-Kutta (RK4) integrator, using the acceleration `-3 * rs * L² / (2 * r⁵)` along the position vector, where `rs` is the Schwarzschild radius and `L` the angular momentum.
3. The ray ends in one of three ways:
   - it comes closer than `rs` and falls into the black hole, and the pixel is black;
   - it crosses the accretion disk, and the pixel takes the colour of the disk, which is hotter near the centre;
   - it escapes, and the pixel takes the colour of the background image in that direction.

Distances are expressed in units of `rs`. The disk extends from 1.5 to 4.

## Build and run

Requires GCC, SDL2 and libavif 1.x (`libsdl2-dev` and `libavif-dev` on Debian and Ubuntu).

```bash
make
./blackhole
```

Run it from the repository root, because the background is loaded from `assets/skybox.avif`. The window shows the image once it is fully computed. Press any key to close it.

## Tests

```bash
make test
```

This runs unit tests for the integrator, the light paths (including the known deflection and capture limits) and the accretion disk. The tests need neither SDL2 nor libavif.

## Limitations

- The camera position and image size are set in `src/main.c`; there are no command-line options or camera controls.
- Rendering uses a single thread.
- Disk colours are an approximation. Doppler shift and gravitational redshift are not simulated.

## Structure

| Path | Content |
|---|---|
| `src/rk4/` | Runge-Kutta integrator |
| `src/geodesic/` | Light path equations |
| `src/accretion/` | Accretion disk intersection and colour |
| `src/background/`, `src/color/` | Background image and colour type |
| `src/camera/`, `src/ray/`, `src/math/` | Camera, rays and vectors |
| `src/render/` | Main rendering loop |
| `src/*/test.c`, `src/test/` | Unit tests |
