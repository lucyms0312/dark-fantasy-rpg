#include "input_handler.h"
#include "game_state.h"
#include <cmath>

namespace DarkFantasy {

InputHandler::InputHandler() : game_state(nullptr), mouse_x(0), mouse_y(0), mouse_pressed(false),
                               mouse_sensitivity(0.3f), movement_speed(150.0f) {
}

InputHandler::~InputHandler() {
}

void InputHandler::Initialize() {
    // Clear all key states
    key_states.clear();
}

void InputHandler::HandleEvent(const SDL_Event& event) {
    switch (event.type) {
        case SDL_KEYDOWN:
            key_states[event.key.keysym.sym] = true;
            
            // Handle special key presses
            if (event.key.keysym.sym == SDLK_r && game_state && !game_state->IsPlayerAlive()) {
                // Restart game
                game_state->Initialize();
            }
            break;
            
        case SDL_KEYUP:
            key_states[event.key.keysym.sym] = false;
            break;
            
        case SDL_MOUSEBUTTONDOWN:
            if (event.button.button == SDL_BUTTON_LEFT) {
                mouse_pressed = true;
                HandlePlayerAttack();
            }
            break;
            
        case SDL_MOUSEBUTTONUP:
            if (event.button.button == SDL_BUTTON_LEFT) {
                mouse_pressed = false;
            }
            break;
            
        case SDL_MOUSEMOTION:
            mouse_x = event.motion.x;
            mouse_y = event.motion.y;
            UpdatePlayerArmAngle();
            break;
    }
}

void InputHandler::Update(float delta_time) {
    if (!game_state) return;
    
    HandlePlayerMovement(delta_time);
}

bool InputHandler::IsKeyPressed(SDL_Keycode key) const {
    auto it = key_states.find(key);
    return it != key_states.end() && it->second;
}

void InputHandler::HandlePlayerMovement(float delta_time) {
    if (!game_state || !game_state->IsPlayerAlive()) return;
    
    const float movement_speed = this->movement_speed; // configurable pixels per second
    float player_x, player_y;
    game_state->GetPlayerPosition(player_x, player_y);
    
    float dx = 0, dy = 0;
    
    // Handle WASD movement
    if (IsKeyPressed(SDLK_w) || IsKeyPressed(SDLK_UP)) {
        dy -= movement_speed * delta_time;
    }
    if (IsKeyPressed(SDLK_s) || IsKeyPressed(SDLK_DOWN)) {
        dy += movement_speed * delta_time;
    }
    if (IsKeyPressed(SDLK_a) || IsKeyPressed(SDLK_LEFT)) {
        dx -= movement_speed * delta_time;
    }
    if (IsKeyPressed(SDLK_d) || IsKeyPressed(SDLK_RIGHT)) {
        dx += movement_speed * delta_time;
    }
    
    // Normalize diagonal movement
    if (dx != 0 && dy != 0) {
        float magnitude = sqrt(dx * dx + dy * dy);
        dx = (dx / magnitude) * movement_speed * delta_time;
        dy = (dy / magnitude) * movement_speed * delta_time;
    }
    
    // Update player position (infinite world - no bounds)
    float new_x = player_x + dx;
    float new_y = player_y + dy;
    
    game_state->SetPlayerPosition(new_x, new_y);
}

void InputHandler::HandlePlayerAttack() {
    if (!game_state || !game_state->IsPlayerAlive()) return;
    
    game_state->PerformAttack();
}

void InputHandler::UpdatePlayerArmAngle() {
    if (!game_state || !game_state->IsPlayerAlive()) return;
    
    const Camera& camera = game_state->GetCamera();
    float player_x, player_y;
    game_state->GetPlayerPosition(player_x, player_y);
    
    // Convert mouse screen coordinates to world coordinates
    float world_mouse_x, world_mouse_y;
    camera.ScreenToWorld(mouse_x, mouse_y, world_mouse_x, world_mouse_y);
    
    // Calculate angle from player to mouse in world coordinates
    float dx = world_mouse_x - player_x;
    float dy = world_mouse_y - player_y;
    
    double angle = atan2(dy, dx);
    game_state->SetPlayerArmAngle(angle);
}

} // namespace DarkFantasy
