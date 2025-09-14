#pragma once

#include "renderer.h"
#include "game_state.h"
#include <vector>
#include <cmath>
#include <SDL2/SDL_ttf.h>

namespace DarkFantasy {

// Represents a sprite object in the pseudo-3D world
struct Sprite {
    float distance;
    float angle_from_player;
    float world_x, world_y;
    Renderer::Color color;
    int texture_id;
    bool is_alive;
    std::string name;
    
    Sprite(float dist, float angle, float x, float y, const Renderer::Color& col, 
           int tex_id = 0, bool alive = true, const std::string& sprite_name = "")
        : distance(dist), angle_from_player(angle), world_x(x), world_y(y), 
          color(col), texture_id(tex_id), is_alive(alive), name(sprite_name) {}
};

/**
 * FirstPersonRenderer provides pseudo-3D first-person view rendering using 2D graphics
 * Creates depth perception and shows player's visible arm with sword
 * Renders NPCs with visible faces at proper distances and angles
 */
class FirstPersonRenderer {
public:
    FirstPersonRenderer();
    ~FirstPersonRenderer();
    
    bool Initialize(Renderer* renderer_ptr);
    void Shutdown();
    
    void RenderGame(const GameState& game_state);
    void HandleMouseLook(int mouse_x, int mouse_y, float sensitivity);

private:
    // Main rendering methods
    void RenderFirstPersonView(const GameState& game_state);
    void RenderBackground3D();
    void RenderWorld3D(const GameState& game_state);
    void RenderPlayerArm(const GameState& game_state);
    void RenderUI(const GameState& game_state);
    void RenderGameOverScreen(const GameState& game_state);
    
    // Sprite system for NPCs in 3D view
    std::vector<Sprite> CreateSpriteList(const GameState& game_state);
    void DrawNPCSprite(const Sprite& sprite, int screen_x, int size);
    void DrawNPCFace(int center_x, int center_y, int size, const Renderer::Color& color, bool is_alive);
    
    // UI rendering methods
    void RenderCrosshair();
    void RenderWaveInfo(const GameState& game_state);
    void RenderChatMessages(const GameState& game_state);
    
    // Helper functions for pseudo-3D calculations
    float AngleDifference(float angle1, float angle2);
    bool IsInFieldOfView(float angle_to_object);
    int WorldToScreenX(float angle_to_object);
    int DistanceToSize(float distance);
    Renderer::Color GetNPCColor(const NPC& npc) const;
    
    // Rendering system
    Renderer* renderer;
    TTF_Font* default_font;
    TTF_Font* chat_font;
    
    // First-person view parameters
    float player_angle;     // Player's looking angle
    float fov;              // Field of view in radians
    int screen_width;
    int screen_height;
    
    // Mouse look state
    int last_mouse_x, last_mouse_y;
    bool mouse_look_initialized;
    
    // Color constants for first-person view
    static const Renderer::Color ALLY_COLOR;
    static const Renderer::Color ENEMY_COLOR;
    static const Renderer::Color NEUTRAL_COLOR;
    static const Renderer::Color DEAD_COLOR;
    static const Renderer::Color WARNING_COLOR;
    static const Renderer::Color FLOOR_COLOR;
    static const Renderer::Color WALL_COLOR;
    static const Renderer::Color SKY_COLOR;
};

} // namespace DarkFantasy
