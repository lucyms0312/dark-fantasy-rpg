#pragma once
#include "renderer.h"
#include "game_state.h"
#include <SDL2/SDL_ttf.h>
#include <memory>
#include <cmath>

namespace DarkFantasy {

struct Sprite {
    float distance;
    float angle_from_player;
    float x, y; // World coordinates
    Renderer::Color color;
    int sprite_type; // 0=npc, 1=terrain
    bool is_alive;
    std::string name;
    
    Sprite(float dist, float ang, float world_x, float world_y, const Renderer::Color& col, int type, bool alive = true, const std::string& n = "")
        : distance(dist), angle_from_player(ang), x(world_x), y(world_y), color(col), sprite_type(type), is_alive(alive), name(n) {}
};

class FirstPersonRenderer {
private:
    Renderer* renderer;
    TTF_Font* default_font;
    TTF_Font* chat_font;
    
    // First-person view parameters
    float player_angle; // Player's facing direction
    float fov; // Field of view in radians
    int screen_width, screen_height;
    
    // Colors
    static const Renderer::Color ALLY_COLOR;
    static const Renderer::Color ENEMY_COLOR;
    static const Renderer::Color NEUTRAL_COLOR;
    static const Renderer::Color DEAD_COLOR;
    static const Renderer::Color WARNING_COLOR;
    static const Renderer::Color FLOOR_COLOR;
    static const Renderer::Color WALL_COLOR;
    static const Renderer::Color SKY_COLOR;
    
public:
    FirstPersonRenderer();
    ~FirstPersonRenderer();
    
    bool Initialize(Renderer* renderer_ptr);
    void Shutdown();
    
    // Main rendering
    void RenderGame(const GameState& game_state);
    
    // Update player view direction
    void UpdatePlayerAngle(double mouse_angle) { player_angle = (float)mouse_angle; }
    
private:
    // First-person 3D-style rendering
    void RenderFirstPersonView(const GameState& game_state);
    void RenderBackground3D();
    void RenderPlayerArm(const GameState& game_state);
    void RenderWorld3D(const GameState& game_state);
    
    // Helper functions
    std::vector<Sprite> CreateSpriteList(const GameState& game_state);
    void DrawNPCSprite(const Sprite& sprite, int screen_x, int size);
    void DrawNPCFace(int center_x, int center_y, int size, const Renderer::Color& color, bool is_alive);
    
    // 2D UI overlay
    void RenderUI(const GameState& game_state);
    void RenderCrosshair();
    void RenderChatMessages(const GameState& game_state);
    void RenderWaveInfo(const GameState& game_state);
    void RenderGameOverScreen(const GameState& game_state);
    
    // Pseudo-3D calculations
    float AngleDifference(float angle1, float angle2);
    bool IsInFieldOfView(float angle_to_object);
    int WorldToScreenX(float angle_to_object);
    int DistanceToSize(float distance);
    Renderer::Color GetNPCColor(const NPC& npc) const;
};

} // namespace DarkFantasy
