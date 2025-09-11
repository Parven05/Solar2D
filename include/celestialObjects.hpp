#pragma once
#include "camera.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <vector>

enum class PlanetType {
  Sun,
  Mercury,
  Venus,
  Earth,
  Mars,
  Jupiter,
  Saturn,
  Uranus,
  Neptune,
  Pluto,
  COUNT
};

class CelestialObject {

public:
  float mass;
  PlanetType type;
  SDL_FPoint position;
  SDL_FPoint velocity;
  SDL_FPoint size;
  SDL_FRect srcPos;
  SDL_FRect dstPos;

  CelestialObject();
  ~CelestialObject();

  std::vector<SDL_FPoint> orbitPoints;

  void loadTexture(SDL_Renderer *renderer);
  void draw(SDL_Renderer *renderer, Camera &camera);
  void showOrbit(SDL_Renderer *renderer, Camera &camera);

private:
  float texSize;
  SDL_Texture *texture = nullptr;

  static constexpr size_t MAX_ORBIT_POINTS = 1000;

  const SDL_FPoint getCenter();
  SDL_FRect setSrcPos();
  SDL_FRect setDstPos();
  void destroy();
};