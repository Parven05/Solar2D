#pragma once
#include "celestialObjects.hpp"

struct Physics {
  void applyGravity(CelestialObject &a, CelestialObject &b, const float G,
                    float dt);
};
