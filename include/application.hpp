#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>

class Application {
public:
  SDL_Window *window = nullptr;
  SDL_Surface *surface = nullptr;
  SDL_Renderer *renderer = nullptr;

  float deltaTime;

  Application(const std::string, int width, int height);
  ~Application();

  // Update
  bool windowClose(SDL_Event &e);

private:
  const int screenWidth;
  const int screenHeight;
  const std::string windowTitle;

  // Start
  void initSDL();
  void initWindow();
  void initRenderer();
  void initSurface();

  // End
  void destroyWindow();
  void destroyRenderer();
  void destroySurface();
};