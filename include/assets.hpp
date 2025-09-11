#pragma once
#include "celestialObjects.hpp"
#include <array>
#include <string>

static const std::array<std::string, (size_t)PlanetType::COUNT> planetTextures =
    {"../resources/planets/sun.png",     "../resources/planets/mercury.png",
     "../resources/planets/venus.png",   "../resources/planets/earth.png",
     "../resources/planets/mars.png",    "../resources/planets/jupiter.png",
     "../resources/planets/saturn.png",  "../resources/planets/uranus.png",
     "../resources/planets/neptune.png", "../resources/planets/pluto.png"};
