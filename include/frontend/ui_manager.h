#pragma once

namespace DarkFantasy {

class Renderer;

class UIManager {
public:
    UIManager();
    ~UIManager();
    
    bool Initialize(Renderer* renderer);
    void Update(float delta_time);
    void Render(Renderer* renderer);
    void Shutdown();
    // TODO: Add UI management functions
};

} // namespace DarkFantasy
