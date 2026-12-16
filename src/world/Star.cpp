#include "Star.h"
#include "util/Log.h"
#include "util/Utils.h"
#include "world/StarColors.h"

Star::Star(LocalGen& gen, Region region):
    Sphere(
        generatePosition(gen, region), 
        gen.randomFloat(MIN_RADIUS, MIN_RADIUS * 2), 
        32, 64, true
    ) 
{
    northLine.setColor(glm::vec3(100.0f, 0.0f, 69.0f));

    generateNorth(gen);
    deriveMassAndColor();
}

glm::vec3 Star::getNorth() {
    return north;
}

glm::vec3 Star::generatePosition(LocalGen& gen, Region region) {
    int startX = region.x * RegionSize::SIZE;
    int startY = region.y * RegionSize::SIZE;
    int startZ = region.z * RegionSize::SIZE;
    
    int offsetX = gen.randomInt(0, RegionSize::SIZE - 1);
    int offsetY = gen.randomInt(0, RegionSize::SIZE - 1);
    int offsetZ = gen.randomInt(0, RegionSize::SIZE - 1);

    return {startX + offsetX, startY + offsetY, startZ + offsetZ};
}

void Star::generateNorth(LocalGen& gen) {
    float x = gen.randomFloat(0, 100);
    float y = gen.randomFloat(0, 100);
    float z = gen.randomFloat(0, 100);

    north = glm::normalize(glm::vec3(x, y, z));
    northLine.setCoordinates(
        this->Object3D::position,
        this->Object3D::position + Utils::setVectorLength(north, radius + 4)
    );
}

void Star::deriveMassAndColor() {
    mass = 1 + ((radius - MIN_RADIUS) / MIN_RADIUS) * 99; // map to [1, 100] solar masses
    float temp = 2 + ((mass - 1.0f) / 99.0f) * 16; // map to [2, 18] kilo kelvin

    setColor(glm::vec3(
        StarColors::r(temp),
        StarColors::g(temp),
        StarColors::b(temp)
    ));
    Log::log("Star", fmt::format("radius: {}, mass: {}, color: {}, {}, {}", radius, mass, getColor().r, getColor().g, getColor().b));
}

void Star::draw(Camera& camera) {
    Shape3D::draw(camera);
    if (Globals::drawDebugVectors) northLine.draw(camera);
}