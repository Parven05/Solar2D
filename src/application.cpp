#include "application.hpp"

// Start
Application::Application(const std::string title, int width, int height)
    : windowTitle(title), screenWidth(width), screenHeight(height) {
  initSDL();
  initWindow();
  initRenderer();
  initSurface();
}

void Application::initSDL() {
  if (SDL_Init(SDL_INIT_VIDEO) <= 0) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "[Error] SDL initialization failed: %s", SDL_GetError());
  } else {
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                "[Init] SDL initialized successfully");
  }
}

void Application::initWindow() {
  window = SDL_CreateWindow("SDL3 Window", screenWidth, screenHeight, 0);

  if (!window) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "[Error] Window creation failed: %s",
                 SDL_GetError());
  } else {
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                "[Init] Window created successfully (%dx%d)", screenWidth,
                screenHeight);
  }
}

void Application::initRenderer() {
  renderer = SDL_CreateRenderer(window, nullptr);

  if (!renderer) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "[Error] Renderer creation failed: %s",
                 SDL_GetError());
  } else {
    SDL_LogInfo(SDL_LOG_CATEGORY_RENDER,
                "[Init] Renderer created successfully");
  }
}

void Application::initSurface() {
  surface = SDL_GetWindowSurface(window);

  if (!surface) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "[Error] Surface creation failed: %s",
                 SDL_GetError());
  } else {
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                "[Init] Surface created successfully");
  }
}

// Update
bool Application::windowClose(SDL_Event &e) {
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_EVENT_QUIT) {
      SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "[Event] Quit event received");
      return true;
    }
    return false;
  }
  return false;
}

// End
void Application::destroyWindow() {
  if (window) {
    SDL_DestroyWindow(window);
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                "[Destroy] Window destroyed successfully");
    window = nullptr;
  }
}

void Application::destroySurface() {
  if (surface) {
    SDL_DestroySurface(surface);
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                "[Destroy] Surface destroyed successfully");
    surface = nullptr;
  }
}

void Application::destroyRenderer() {
  if (renderer) {
    SDL_DestroyRenderer(renderer);
    SDL_LogInfo(SDL_LOG_CATEGORY_RENDER,
                "[Destroy] Renderer destroyed successfully");
    renderer = nullptr;
  }
}

Application::~Application() {
  destroyRenderer();
  destroySurface();
  destroyWindow();
  SDL_Quit();
  SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
              "[Exit] SDL quit and resources cleaned up");
}
