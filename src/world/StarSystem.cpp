#include "StarSystem.h"
#include "util/Constants.h"
#include "util/Log.h"
#include "util/Utils.h"
#include "world/RegionSize.h"

// Two constructors: cringe workaround for the public constructor not being able to create a localgen in the 
// initializer list and access it in the body at the same time
StarSystem::StarSystem(uint localSeed, Region region): StarSystem(LocalGen(localSeed), region) {};

StarSystem::StarSystem(LocalGen&& gen, Region region): star(gen, region) {
    starLightData = Light(RegionSize::SIZE / 2.0, star.getPosition(), star.getColor());
    generatePlanets(gen);
}

void StarSystem::update(float deltaTime) {
    for (auto& planet: planets) {
        glm::vec3 starToPlanet = planet.getPosition() - star.getPosition();
        float angle = planet.orbitalSpeed * deltaTime;
        starToPlanet = glm::rotate(starToPlanet, angle, star.getNorth());
        planet.setPosition(star.getPosition() + starToPlanet);
    }
}

void StarSystem::draw(Camera& camera) {
    star.draw(camera);
    for (auto& planet: planets) {
        planet.draw(camera);
    }
}

void StarSystem::drawToDepthMap(PointLightCamera& camera, Shader& depthShader) {
    // star is the light source
    for (auto& planet: planets) {
        planet.drawToDepthMap(camera, depthShader);
    }
}

void StarSystem::generatePlanets(LocalGen& gen) {
    glm::vec3 basePlanetVec = glm::cross(star.getNorth(), Constants::FORWARD);

    int numPlanets = gen.randomInt(0, 5);
    float maxDist = (RegionSize::SIZE / 2.0f - star.radius) / numPlanets;
    float minDist = maxDist * (2.0f / 3.0f);
    float currDist = star.radius;

    Log::log("StarSystem", fmt::format("numPlanets: {}", numPlanets));
    for (int i = 0; i < numPlanets; i++) {
        // float distLeft = World::REGION_SIZE / 2.0f - currDist;
        // float allowableDist = distLeft - minDist * (numPlanets - i - 1);
        // Log::log("StarSystem", fmt::format("currDist: {}, distLeft: {}, allowableDist: {}", currDist, distLeft, allowableDist));
        float distance = gen.randomFloat(minDist, maxDist);
        currDist += distance;

        // planets usually orbit star in the same plane and in the same direction; rotate each planet by a random amount around star north
        float rotation = gen.randomFloat(1.0f, 360.0f);
        glm::vec3 starToPlanet = glm::rotate(basePlanetVec, glm::radians(static_cast<float>(rotation)), star.getNorth());
        starToPlanet = Utils::setVectorLength(starToPlanet, currDist);

        Planet planet(gen, star.getPosition() + starToPlanet);
        planet.calculateOrbitalSpeed(currDist, star.mass);
        planets.push_back(std::move(planet));
    }
}
