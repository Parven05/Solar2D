# Limitations

[Back to README](../README.md)

Solar2D is an early C++ and SDL3 learning project. Several parts of its architecture and resource management would benefit from stronger coding practices before extending the simulation.

## Code structure and practices

- **Application organization.** [main.cpp](../src/main.cpp) initializes each planet separately, repeats gravity calls and drawing calls, and manually renders every label. Planet definitions could be stored as data and processed through a common collection.
- **Resource ownership.** [CelestialObject](../include/celestialObjects.hpp) owns a raw SDL texture pointer while remaining copyable. Copying objects into the planet vector duplicates ownership and can lead to invalid or double destruction. Some textures also outlive the renderer that created them.
- **Initialization and encapsulation.** Object fields are public and some position and size fields are read before initialization in the constructor. Error logging in [Application](../src/application.cpp) does not prevent later initialization steps from running after a failure.
- **Graphics resource lifetime.** Window, renderer, font and texture cleanup is spread across multiple classes and the main function. Clear ownership and RAII-based resource wrappers would simplify lifetime management.

## Simulation correctness

The Sun remains fixed and only its gravity acts on each planet. Planet sizes, masses and distances are illustrative. Variable time steps and an unguarded zero-distance calculation after integration can cause instability.

See [orbital physics](orbital-physics.md) for the gravity and integration calculations.

## Rendering and input

- The event loop processes at most one SDL event per frame and can reuse a previous event when none arrives.
- Labels allocate a new surface and texture each frame, creating avoidable work.
- Orbit-history rendering exists but is disabled in the main loop.

See [camera and rendering](camera-and-rendering.md) for associated implementation details.