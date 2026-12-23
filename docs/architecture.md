# Architecture

[Back to README](../README.md)

Solar2D uses SDL3 to manage the window and renderer. The simulation keeps track of the positions and velocities of celestial objects in world space. A separate camera then converts world positions to screen coordinates.

## Source files

| Component | Responsibility |
| --- | --- |
| [main.cpp](../src/main.cpp) | Initializes the scene, updates physics and renders planets and labels. |
| [application.cpp](../src/application.cpp) | SDL initialization, window, renderer and event handling. |
| [camera.cpp](../src/camera.cpp) | Panning, zooming and coordinate conversion. |
| [celestialObjects.cpp](../src/celestialObjects.cpp) | Object textures, drawing and orbit-history helper. |
| [physics.cpp](../src/physics.cpp) | Gravitational acceleration and velocity Verlet integration. |
| [assets.hpp](../include/assets.hpp) | Maps planet types to resource paths. |

## Frame lifecycle

1. Poll window events and update the camera.
2. Calculate the simulation time step using SDL ticks.
3. Apply the Sun's gravity to each planet individually.
4. Clear the renderer and draw all celestial objects.
5. Convert planet positions to screen coordinates and render text labels.
6. Present the completed frame.

Each celestial object contains its position, velocity, mass, size, texture and type. The physics module receives references to these objects and updates their state. Rendering reads the updated world positions through the camera.

The Sun and planets are initialized in `main.cpp`. The simulation currently uses local celestial objects directly in the frame loop. The orbit-history helper exists, but orbit drawing calls are commented out.

See [orbital physics](orbital-physics.md) and [camera and rendering](camera-and-rendering.md).