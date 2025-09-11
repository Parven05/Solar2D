#include "celestialObjects.hpp"
#include "SDL3_image/SDL_image.h"
#include "assets.hpp"

CelestialObject::CelestialObject() {
  texSize = 128.0f;
  setSrcPos();
  setDstPos();
  SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
              "[Init] CelestialObject constructed");
}

void CelestialObject::loadTexture(SDL_Renderer *renderer) {
  texture = IMG_LoadTexture(renderer, planetTextures[(size_t)type].c_str());

  if (!texture) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "[CelestialObject] Failed to load texture (%s): %s",
                 planetTextures[(size_t)type].c_str(), SDL_GetError());
    return;
  }

  if (SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST) <= 0) {
    SDL_LogWarn(
        SDL_LOG_CATEGORY_RENDER,
        "[CelestialObject] Failed to set scale mode for texture (%s): %s",
        planetTextures[(size_t)type].c_str(), SDL_GetError());
  } else {
    SDL_LogInfo(SDL_LOG_CATEGORY_RENDER,
                "[CelestialObject] Loaded texture successfully: %s",
                planetTextures[(size_t)type].c_str());
  }
}

void CelestialObject::draw(SDL_Renderer *renderer, Camera &camera) {
  if (!texture) {
    SDL_LogWarn(
        SDL_LOG_CATEGORY_RENDER,
        "[CelestialObject] Tried to draw object without a texture (type=%zu)",
        (size_t)type);
    return;
  }

  SDL_FPoint screenPos = camera.worldToScreen(position);

  SDL_FRect dstRect;
  dstRect.x = screenPos.x - (size.x * camera.getZoom()) / 2.0f;
  dstRect.y = screenPos.y - (size.y * camera.getZoom()) / 2.0f;
  dstRect.w = size.x * camera.getZoom();
  dstRect.h = size.y * camera.getZoom();

  if (SDL_RenderTexture(renderer, texture, &srcPos, &dstRect) <= 0) {
    SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                 "[CelestialObject] Failed to render texture: %s",
                 SDL_GetError());
  }
}

void CelestialObject::showOrbit(SDL_Renderer *renderer, Camera &camera) {
  orbitPoints.push_back(position);

  if (orbitPoints.size() > MAX_ORBIT_POINTS) {
    orbitPoints.erase(orbitPoints.begin());
  }

  if (orbitPoints.size() < 2) {
    return;
  }

  if (SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255) <= 0) {
    SDL_LogWarn(SDL_LOG_CATEGORY_RENDER,
                "[CelestialObject] Failed to set draw color for orbit: %s",
                SDL_GetError());
  }

  for (size_t i = 1; i < orbitPoints.size(); ++i) {
    SDL_FPoint screenPoint1 = camera.worldToScreen(orbitPoints[i - 1]);
    SDL_FPoint screenPoint2 = camera.worldToScreen(orbitPoints[i]);

    if (SDL_RenderLine(renderer, screenPoint1.x, screenPoint1.y, screenPoint2.x,
                       screenPoint2.y) <= 0) {
      SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                   "[CelestialObject] Failed to draw orbit line: %s",
                   SDL_GetError());
    }
  }
}

SDL_FRect CelestialObject::setSrcPos() {
  srcPos = {0, 0, texSize, texSize};
  return srcPos;
}

SDL_FRect CelestialObject::setDstPos() {
  dstPos = {getCenter().x, getCenter().y, size.x, size.y};
  return dstPos;
}

const SDL_FPoint CelestialObject::getCenter() {
  SDL_FPoint centerPos = {position.x - size.x / 2.0f,
                          position.y - size.y / 2.0f};
  return centerPos;
}

void CelestialObject::destroy() {
  if (texture) {
    SDL_DestroyTexture(texture);
    SDL_LogInfo(SDL_LOG_CATEGORY_RENDER,
                "[CelestialObject] Texture destroyed (type=%zu)", (size_t)type);
    texture = nullptr;
  }
}

CelestialObject::~CelestialObject() { destroy(); }
