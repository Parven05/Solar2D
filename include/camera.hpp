#pragma once
#include <SDL3/SDL.h>

class Camera {
public:
  Camera(int screenWidth, int screenHeight);

  // Camera update
  void update(const SDL_Event &event);

  // Convert world coordinates to screen coordinates
  SDL_FPoint worldToScreen(const SDL_FPoint &worldPos);
  SDL_FPoint screenToWorld(const SDL_FPoint &screenPos);

  // Transform a rectangle from world to screen space
  SDL_FRect worldToScreenRect(const SDL_FRect &worldRect);

  // Getters
  SDL_FPoint getPosition() const { return position; }
  float getZoom() const { return zoom; }

private:
  SDL_FPoint position; // Camera position in world space
  float zoom; // Zoom level (1.0 = normal, 2.0 = 2x zoom, 0.5 = half zoom)
  int screenWidth;
  int screenHeight;

  // Mouse state for panning
  bool isPanning;
  SDL_FPoint lastMousePos;

  // Zoom constraints
  static constexpr float MIN_ZOOM = 0.01f;
  static constexpr float MAX_ZOOM = 10.0f;
  static constexpr float ZOOM_SPEED = 0.1f;
};