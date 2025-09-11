#include "camera.hpp"
#include <algorithm>

Camera::Camera(int screenWidth, int screenHeight)
    : position{0.0f, 0.0f}, zoom(1.0f), screenWidth(screenWidth),
      screenHeight(screenHeight), isPanning(false), lastMousePos{0.0f, 0.0f} {}

void Camera::update(const SDL_Event &event) {

  switch (event.type) {
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
    if (event.button.button == SDL_BUTTON_MIDDLE) {
      isPanning = true;
      lastMousePos = {static_cast<float>(event.button.x),
                      static_cast<float>(event.button.y)};
    }
    break;

  case SDL_EVENT_MOUSE_BUTTON_UP:
    if (event.button.button == SDL_BUTTON_MIDDLE) {
      isPanning = false;
    }
    break;

  case SDL_EVENT_MOUSE_MOTION:
    if (isPanning) {
      float currentMouseX = static_cast<float>(event.motion.x);
      float currentMouseY = static_cast<float>(event.motion.y);

      // Calculate delta movement
      float deltaX = currentMouseX - lastMousePos.x;
      float deltaY = currentMouseY - lastMousePos.y;

      // Apply movement (inverse because moving mouse right should pan left)
      position.x -= deltaX / zoom;
      position.y -= deltaY / zoom;

      // Update last mouse position
      lastMousePos = {currentMouseX, currentMouseY};
    }
    break;

  case SDL_EVENT_MOUSE_WHEEL: {
    // Get mouse position for zoom center
    float mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    // Convert mouse position to world coordinates before zoom
    SDL_FPoint worldMousePos = screenToWorld({mouseX, mouseY});

    // Apply zoom
    float zoomFactor = 1.0f + (event.wheel.y * ZOOM_SPEED);
    float newZoom = zoom * zoomFactor;
    newZoom = std::clamp(newZoom, MIN_ZOOM, MAX_ZOOM);

    if (newZoom != zoom) {
      zoom = newZoom;

      // Adjust camera position to zoom towards mouse cursor
      SDL_FPoint newWorldMousePos = screenToWorld({mouseX, mouseY});
      position.x += (worldMousePos.x - newWorldMousePos.x);
      position.y += (worldMousePos.y - newWorldMousePos.y);
    }
  } break;
  }
}

SDL_FPoint Camera::worldToScreen(const SDL_FPoint &worldPos) {
  SDL_FPoint screenPos;
  screenPos.x = (worldPos.x - position.x) * zoom + screenWidth / 2.0f;
  screenPos.y = (worldPos.y - position.y) * zoom + screenHeight / 2.0f;
  return screenPos;
}

SDL_FPoint Camera::screenToWorld(const SDL_FPoint &screenPos) {
  SDL_FPoint worldPos;
  worldPos.x = (screenPos.x - screenWidth / 2.0f) / zoom + position.x;
  worldPos.y = (screenPos.y - screenHeight / 2.0f) / zoom + position.y;
  return worldPos;
}

SDL_FRect Camera::worldToScreenRect(const SDL_FRect &worldRect) {
  SDL_FRect screenRect;
  SDL_FPoint topLeft = worldToScreen({worldRect.x, worldRect.y});

  screenRect.x = topLeft.x;
  screenRect.y = topLeft.y;
  screenRect.w = worldRect.w * zoom;
  screenRect.h = worldRect.h * zoom;

  return screenRect;
}
