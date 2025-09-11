#include "physics.hpp"
#include <cmath>

void Physics::applyGravity(CelestialObject &a, CelestialObject &b,
                           const float G, float dt) {
  // Vector from b to a
  SDL_FPoint dirVec = {a.position.x - b.position.x,
                       a.position.y - b.position.y};
  float r = std::sqrt(dirVec.x * dirVec.x + dirVec.y * dirVec.y);

  if (r > 1.0f) {
    // Normalize direction
    SDL_FPoint normalizedDirVec = {dirVec.x / r, dirVec.y / r};

    // Compute acceleration on b at current position
    float force = (G * a.mass * b.mass) / (r * r);
    SDL_FPoint acceleration = {normalizedDirVec.x * force / b.mass,
                               normalizedDirVec.y * force / b.mass};

    // 1. Update position using current velocity and half acceleration
    b.position.x += b.velocity.x * dt + 0.5f * acceleration.x * dt * dt;
    b.position.y += b.velocity.y * dt + 0.5f * acceleration.y * dt * dt;

    // Recalculate dirVec and r at new position
    SDL_FPoint newDirVec = {a.position.x - b.position.x,
                            a.position.y - b.position.y};
    float newR =
        std::sqrt(newDirVec.x * newDirVec.x + newDirVec.y * newDirVec.y);

    SDL_FPoint newNormalizedDirVec = {newDirVec.x / newR, newDirVec.y / newR};
    float newForce = (G * a.mass * b.mass) / (newR * newR);
    SDL_FPoint newAcceleration = {newNormalizedDirVec.x * newForce / b.mass,
                                  newNormalizedDirVec.y * newForce / b.mass};

    // 2. Update velocity using average of old and new acceleration
    b.velocity.x += 0.5f * (acceleration.x + newAcceleration.x) * dt;
    b.velocity.y += 0.5f * (acceleration.y + newAcceleration.y) * dt;
  } else {
    // In case of very small distance, only update position normally to avoid
    // singularities
    b.position.x += b.velocity.x * dt;
    b.position.y += b.velocity.y * dt;
  }

  // Update rendering positions
  b.dstPos.x = b.position.x - b.size.x / 2.0f;
  b.dstPos.y = b.position.y - b.size.y / 2.0f;

  a.dstPos.x = a.position.x - a.size.x / 2.0f;
  a.dstPos.y = a.position.y - a.size.y / 2.0f;
}