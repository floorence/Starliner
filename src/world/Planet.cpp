#include "Planet.h"
#include "util/Log.h"
#include "world/PlanetTextures.h"

Planet::Planet(LocalGen& gen, glm::vec3 position)
    : Sphere(position, gen.randomFloat(MIN_RADIUS, MIN_RADIUS * 2), 32, 64)
{
    generateTexture();
    generateColorTint(gen);
}

void Planet::calculateOrbitalSpeed(float starDist, float starMass) {
    float mappedDist = starDist / (RegionSize::SIZE / 2.0f); // input is < REGION_SIZE / 2; map to be < 1
    float mappedMass = starMass / 100.0f; // input is < 100; map to be < 1
    orbitalSpeed = glm::radians(mappedMass / mappedDist);
}

void Planet::generateTexture() {
    int size = ((radius - MIN_RADIUS) / MIN_RADIUS) * 5; // map radius to value [0, 4]
    Log::log("Planet", fmt::format("radius: {}, size: {}", radius, size));
    setTextures(PlanetTextures::diffuses[size].get(), PlanetTextures::speculars[size].get());
}

void Planet::generateColorTint(LocalGen& gen) {
    tintColor = glm::vec4(
        gen.randomFloat(0.0f, 1.0f),
        gen.randomFloat(0.0f, 1.0f),
        gen.randomFloat(0.0f, 1.0f),
        0.3f
    );
}