# Camera and rendering

[Back to README](../README.md)

The camera defines how the solar system appears on screen while keeping the simulation's positions in world coordinates.

## Coordinate conversion

[Camera](../src/camera.cpp) stores its world position, zoom level and viewport dimensions.

```text
screen = (world - cameraPosition) * zoom + screenSize / 2
world = (screen - screenSize / 2) / zoom + cameraPosition
```

The first transform places the camera's world position at the screen center. The second reverses that transformation.

Middle-button dragging shifts the camera by mouse movement divided by zoom. Scrolling adjusts the zoom between 0.01 and 10.0. It samples the mouse's world position before and after changing zoom and shifts the camera to keep that point under the cursor.

## Drawing planets

[CelestialObject::draw()](../src/celestialObjects.cpp) converts the planet's center to screen coordinates and scales its width and height by camera zoom. It then constructs a destination rectangle centered on that point and uses SDL_RenderTexture to draw the texture.

The sprite paths come from [assets.hpp](../include/assets.hpp). Texture files and the font are in [resources/](../resources/). Text labels are rendered in screen space using SDL_ttf with the same transformed planet centers.

## Orbit history

`CelestialObject::showOrbit()` appends the current world position to a bounded list, converts neighboring points to screen coordinates and draws line segments between them. This helper can visualize the path traveled by a planet if enabled from the frame loop.