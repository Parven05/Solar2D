#include "application.hpp"
#include "camera.hpp"
#include "celestialObjects.hpp"
#include "physics.hpp"
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>

constexpr int kScreenWidth = 1600;
constexpr int kScreenHeight = 800;
const std::string kWindowTitle = "Solar2D";
const SDL_FPoint centerScreenPos = {kScreenWidth / 2.0f, kScreenHeight / 2.0f};

void renderText(SDL_Renderer *renderer, TTF_Font *font, const std::string &text,
                int x, int y, SDL_Color color) {

  SDL_Surface *surface = TTF_RenderText_Blended(font, text.c_str(), 0, color);
  if (!surface) {
    SDL_Log("Failed to render text surface: %s", SDL_GetError());
    return;
  }

  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  if (!texture) {
    SDL_Log("Failed to create texture from surface: %s", SDL_GetError());
    SDL_DestroySurface(surface);
    return;
  }

  SDL_FRect rect = {(float)x, (float)y, (float)surface->w, (float)surface->h};
  SDL_RenderTexture(renderer, texture, nullptr, &rect);

  SDL_DestroySurface(surface);
  SDL_DestroyTexture(texture);
}

int main() {

  Application *app = new Application(kWindowTitle, kScreenWidth, kScreenHeight);
  Camera camera(kScreenWidth, kScreenHeight);

  TTF_Init();
  TTF_Font *font = TTF_OpenFont("../resources/fonts/DePixelSchmal.ttf", 15);

  std::vector<CelestialObject> planets;

  // Sun - positioned at origin
  CelestialObject sun;
  sun.type = PlanetType::Sun;
  sun.mass = 1000.0f;
  sun.position = {0.0f, 0.0f};
  sun.velocity = {0.0f, 0.0f};
  sun.size = {2000, 2000};
  sun.loadTexture(app->renderer);
  planets.emplace_back(sun);

  // Mercury
  CelestialObject mercury;
  mercury.type = PlanetType::Mercury;
  mercury.mass = 2.5f;
  mercury.position = {sun.size.x + 500.0f, 0.0f};
  mercury.velocity = {0.0f, -17.8f};
  mercury.size = {60, 60};
  mercury.loadTexture(app->renderer);
  planets.emplace_back(mercury);

  // Venus
  CelestialObject venus;
  venus.type = PlanetType::Venus;
  venus.mass = 4.8f;
  venus.position = {sun.size.x + 1000.0f, 0.0f};
  venus.velocity = {0.0f, -16.3f};
  venus.size = {95, 95}; // Similar to Earth size
  venus.loadTexture(app->renderer);
  planets.emplace_back(venus);

  // Earth
  CelestialObject earth;
  earth.type = PlanetType::Earth;
  earth.mass = 5.0f;
  earth.position = {sun.size.x + 1500.0f, 0.0f};
  earth.velocity = {0.0f, -15.1f};
  earth.size = {100, 100};
  earth.loadTexture(app->renderer);
  planets.emplace_back(earth);

  // Mars
  CelestialObject mars;
  mars.type = PlanetType::Mars;
  mars.mass = 2.7f;
  mars.position = {sun.size.x + 2000.0f, 0.0f};
  mars.velocity = {0.0f, -14.1f};
  mars.size = {75, 75};
  mars.loadTexture(app->renderer);

  // Jupiter
  CelestialObject jupiter;
  jupiter.type = PlanetType::Jupiter;
  jupiter.mass = 317.8f;
  jupiter.position = {sun.size.x + 4000.0f, 0.0f};
  jupiter.velocity = {0.0f, -11.5f};
  jupiter.size = {400, 400};
  jupiter.loadTexture(app->renderer);

  // Saturn
  CelestialObject saturn;
  saturn.type = PlanetType::Saturn;
  saturn.mass = 95.2f;
  saturn.position = {sun.size.x + 6000.0f, 0.0f};
  saturn.velocity = {0.0f, -10.0f};
  saturn.size = {350, 350};
  saturn.loadTexture(app->renderer);

  // Uranus
  CelestialObject uranus;
  uranus.type = PlanetType::Uranus;
  uranus.mass = 14.5f;
  uranus.position = {sun.size.x + 8000.0f, 0.0f};
  uranus.velocity = {0.0f, -9.0f};
  uranus.size = {200, 200};
  uranus.loadTexture(app->renderer);

  // Neptune - outermost planet
  CelestialObject neptune;
  neptune.type = PlanetType::Neptune;
  neptune.mass = 17.1f;
  neptune.position = {sun.size.x + 14000.0f, 0.0f};
  neptune.velocity = {0.0f, -7.0f};
  neptune.size = {195, 195};
  neptune.loadTexture(app->renderer);

  Physics physics;
  const float G = 800.f;

  std::vector<SDL_FPoint> orbitPoints;

  Uint64 prevTicks = SDL_GetTicks();
  SDL_Event e;
  float dt;
  while (!app->windowClose(e)) {
    camera.update(e);

    // Calculate delta
    Uint64 currentTicks = SDL_GetTicks();
    float dt = (currentTicks - prevTicks) / 10.0f;
    prevTicks = currentTicks;

    // logic here
    physics.applyGravity(sun, venus, G, dt);
    physics.applyGravity(sun, mercury, G, dt);
    physics.applyGravity(sun, earth, G, dt);
    physics.applyGravity(sun, mars, G, dt);
    physics.applyGravity(sun, jupiter, G, dt);
    physics.applyGravity(sun, saturn, G, dt);
    physics.applyGravity(sun, uranus, G, dt);
    physics.applyGravity(sun, neptune, G, dt);

    // Clear and render
    SDL_SetRenderDrawColor(app->renderer, 0, 0, 0, 255);
    SDL_RenderClear(app->renderer);

    // draw objects
    sun.draw(app->renderer, camera);
    mercury.draw(app->renderer, camera);
    venus.draw(app->renderer, camera);
    earth.draw(app->renderer, camera);
    mars.draw(app->renderer, camera);
    jupiter.draw(app->renderer, camera);
    saturn.draw(app->renderer, camera);
    uranus.draw(app->renderer, camera);
    neptune.draw(app->renderer, camera);

    // draw orbits
    // mercury.showOrbitWithCamera(app->renderer, camera);
    // venus.showOrbitWithCamera(app->renderer, camera);
    // earth.showOrbitWithCamera(app->renderer, camera);
    // mars.showOrbitWithCamera(app->renderer, camera);
    // jupiter.showOrbitWithCamera(app->renderer, camera);
    // saturn.showOrbitWithCamera(app->renderer, camera);
    // uranus.showOrbitWithCamera(app->renderer, camera);
    // neptune.showOrbitWithCamera(app->renderer, camera);

    SDL_FPoint screenSunPos = camera.worldToScreen(sun.position);
    SDL_FPoint screenMercuryPos = camera.worldToScreen(mercury.position);
    SDL_FPoint screenVenusPos = camera.worldToScreen(venus.position);
    SDL_FPoint screenEarthPos = camera.worldToScreen(earth.position);
    SDL_FPoint screenMarsPos = camera.worldToScreen(mars.position);
    SDL_FPoint screenJupiterPos = camera.worldToScreen(jupiter.position);
    SDL_FPoint screenSaturnPos = camera.worldToScreen(saturn.position);
    SDL_FPoint screenUranusPos = camera.worldToScreen(uranus.position);
    SDL_FPoint screenNeptunePos = camera.worldToScreen(neptune.position);

    renderText(app->renderer, font, "Sun", (int)screenSunPos.x,
               (int)screenSunPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Mercury", (int)screenMercuryPos.x,
               (int)screenMercuryPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Venus", (int)screenVenusPos.x,
               (int)screenVenusPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Earth", (int)screenEarthPos.x,
               (int)screenEarthPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Mars", (int)screenMarsPos.x,
               (int)screenMarsPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Jupiter", (int)screenJupiterPos.x,
               (int)screenJupiterPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Saturn", (int)screenSaturnPos.x,
               (int)screenSaturnPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Uranus", (int)screenUranusPos.x,
               (int)screenUranusPos.y, {255, 255, 255, 255});
    renderText(app->renderer, font, "Neptune", (int)screenNeptunePos.x,
               (int)screenNeptunePos.y, {255, 255, 255, 255});

    SDL_RenderPresent(app->renderer);
  }

  if (font)
    TTF_CloseFont(font);
  TTF_Quit();

  delete app;
}
