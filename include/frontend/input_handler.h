#pragma once
#include <SDL2/SDL.h>
#include <unordered_map>

namespace DarkFantasy {

class GameState; // Forward declaration

class InputHandler {
private:
    std::unordered_map<SDL_Keycode, bool> key_states;
    GameState* game_state;
    
    // Mouse state
    int mouse_x, mouse_y;
    bool mouse_pressed;
    
    // Settings
    float mouse_sensitivity;
    float movement_speed;
    
public:
    InputHandler();
    ~InputHandler();
    
    void Initialize();
    void SetGameState(GameState* state) { game_state = state; }
    void HandleEvent(const SDL_Event& event);
    void Update(float delta_time);
    
    // Input state queries
    bool IsKeyPressed(SDL_Keycode key) const;
    void GetMousePosition(int& x, int& y) const { x = mouse_x; y = mouse_y; }
    bool IsMousePressed() const { return mouse_pressed; }
    
    // Settings
    void SetMouseSensitivity(float sensitivity) { mouse_sensitivity = sensitivity; }
    void SetMovementSpeed(float speed) { movement_speed = speed; }
    float GetMouseSensitivity() const { return mouse_sensitivity; }
    float GetMovementSpeed() const { return movement_speed; }
    
    // Game-specific input handling
    void HandlePlayerMovement(float delta_time);
    void HandlePlayerAttack();
    void UpdatePlayerArmAngle();
};

} // namespace DarkFantasy
