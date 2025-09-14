#include "world.h"

namespace DarkFantasy {

World::World() {
}

World::~World() {
}

bool World::Initialize() {
    return true;
}

void World::Update(float delta_time) {
    (void)delta_time; // TODO: Update world logic
}

void World::Shutdown() {
    // TODO: Cleanup world resources
}

} // namespace DarkFantasy
