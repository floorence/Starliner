#pragma once

#include "3d/shape/Sphere.h"
#include "world/random/LocalGen.h"
#include "world/RegionSize.h"

class Planet: public Sphere {
public:
    float orbitalSpeed; // radians/s
    Planet(LocalGen& gen, glm::vec3 position);

    void calculateOrbitalSpeed(float starDist, float starMass);
private:
    static constexpr float MIN_RADIUS = RegionSize::SIZE / 128.0f;

    void generateTexture();
    void generateColorTint(LocalGen& gen);
};