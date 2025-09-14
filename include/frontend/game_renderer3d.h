#pragma once
#include "renderer3d.h"
#include "game_state.h"
#include <SDL2/SDL_ttf.h>
#include <memory>

namespace DarkFantasy {

class GameRenderer3D {
private:
    std::unique_ptr<Renderer3D> renderer3d;
    TTF_Font* default_font;
    TTF_Font* chat_font;
    
    // HUD colors (overlay on 3D scene)
    static const glm::vec3 PLAYER_COLOR;
    static const glm::vec3 ALLY_COLOR;
    static const glm::vec3 ENEMY_COLOR;
    static const glm::vec3 NEUTRAL_COLOR;
    static const glm::vec3 DEAD_COLOR;
    static const glm::vec3 WARNING_COLOR;
    
public:
    GameRenderer3D();
    ~GameRenderer3D();
    
    bool Initialize(SDL_Window* window, int width, int height);
    void Shutdown();
    
    // Main rendering function
    void RenderGame(const GameState& game_state);
    
private:
    // 3D world rendering
    void Render3DWorld(const GameState& game_state);
    void RenderTerrain3D(const GameState& game_state);
    void RenderPlayerArm3D(const GameState& game_state);
    void RenderNPCs3D(const GameState& game_state);
    
    // 2D UI overlay on top of 3D scene
    void RenderUIOverlay(const GameState& game_state);
    void RenderChatMessages(const GameState& game_state);
    void RenderWaveInfo(const GameState& game_state);
    void RenderCrosshair();
    void RenderGameOverScreen(const GameState& game_state);
    
    // Helper functions
    void Setup2DOverlayRendering();
    void Restore3DRendering();
    glm::vec3 GetNPCColor(const NPC& npc) const;
    glm::vec3 WorldToScreen3D(const glm::vec3& worldPos, const Camera3D* camera);
    
    // Font rendering helpers
    void DrawText2D(const std::string& text, int x, int y, TTF_Font* font, glm::vec3 color);
    void DrawRect2D(int x, int y, int w, int h, glm::vec3 color, float alpha = 1.0f);
};

} // namespace DarkFantasy
