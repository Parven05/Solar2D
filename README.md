# Solar2D

[![AI-DECLARATION: assist](https://img.shields.io/badge/䷼%20AI--DECLARATION-assist-fef9c3?labelColor=fef9c3)](https://ai-declaration.md)

A 2D solar system simulation written in C++17 using SDL3. It explores gravitational motion, velocity Verlet integration and camera-based rendering.

![Solar2D preview](https://github.com/user-attachments/assets/e38c2fc5-0c1e-4c7f-b986-a634aa71c3c1)

## Features

- Sun and eight planets with textured rendering
- Gravitational motion using velocity Verlet integration
- Mouse-based camera panning and zooming
- Planet labels and world-to-screen coordinates

## Getting started

Requires CMake 3.16 or newer, Git and a C++17 compiler. CMake fetches the project dependencies.

On Linux, from the repository root:

```bash
cmake -S . -B build
bash run.sh
```

Run from the `bin/` directory so the relative resource paths resolve.

Follow the [setup guide](docs/getting-started.md) for detailed instructions.

## Documentation

| Guide | Description |
| --- | --- |
| [Getting started](docs/getting-started.md) | Dependencies, build and camera controls |
| [Architecture](docs/architecture.md) | Application components and frame loop |
| [Orbital physics](docs/orbital-physics.md) | Gravity, integration and simulation parameters |
| [Camera and rendering](docs/camera-and-rendering.md) | Coordinate conversion, textures and labels |

## Limitations

- **Physics accuracy.** Only the Sun's gravity is applied to each planet. Solar mass, planet sizes and time scaling are illustrative. See [Orbital physics](docs/orbital-physics.md).
- **Numerical stability.** The variable time step and missing post-integration zero-distance guard can lead to unstable motion.
- **Resource ownership.** Celestial objects own raw texture pointers and are copied into a vector, which can lead to duplicate destruction. Some position and size fields are used before assignment during construction.
- **Rendering and input.** Orbit drawing is disabled and the event loop handles at most one event per iteration. See [Camera and rendering](docs/camera-and-rendering.md).

## AI declaration

The project was developed without AI assistance. AI was used only for documentation. See the [AI declaration](AI-DECLARATION.md) for details.

## License

Licensed under the [GNU General Public License v3.0](LICENSE).
