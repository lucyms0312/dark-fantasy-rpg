#pragma once
#include <string>
#include <vector>

namespace DarkFantasy {

class World {
public:
    World();
    ~World();
    
    // TODO: Implement world functionality
    bool Initialize();
    void Update(float delta_time);
    void Shutdown();
};

} // namespace DarkFantasy
