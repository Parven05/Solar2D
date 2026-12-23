# Getting started

[Back to README](../README.md)

## Requirements

- CMake 3.16 or newer and a C++17 compiler.
- Git and network access for CMake FetchContent.
- SDL platform dependencies for development on your operating system.

[CMakeLists.txt](../CMakeLists.txt) fetches SDL3 3.2.20, SDL3_image 3.2.4, SDL3_ttf 3.2.2 and GLM 1.0.1.

## Build and run

On Linux, from the repository root:

```bash
cmake -S . -B build
bash run.sh
```

The first configuration downloads the dependencies into `libraries/`. Then, the script builds the project, enters `bin/`, and launches the executable.

The font and planet texture paths begin with `../resources/`, so the application expects `bin/` as its working directory. If launching manually, use `cd bin` before starting the built executable.

## Controls

| Action | Result |
| --- | --- |
| Scroll down | Zoom out to see more of the solar system. |
| Scroll up | Zoom in toward the mouse position. |
| Hold and drag the middle mouse button | Pan the view. |
| Close the window | Exit the application. |

The default camera view is centered on the Sun. Zoom out to see the more distant planets.

If a texture or font fails to load, check the working directory and confirm the `resources/` folder is present. Continue with the [architecture guide](architecture.md).