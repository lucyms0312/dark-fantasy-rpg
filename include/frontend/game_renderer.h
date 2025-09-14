#pragma once
#include "renderer.h"
#include "game_state.h"
#include <SDL2/SDL_ttf.h>

namespace DarkFantasy {

class GameRenderer {
private:
    Renderer* renderer;
    TTF_Font* default_font;
    TTF_Font* chat_font;
    
    // Retro dark fantasy color scheme
    static const Renderer::Color PLAYER_COLOR;
    static const Renderer::Color ALLY_COLOR;
    static const Renderer::Color ENEMY_COLOR;
    static const Renderer::Color NEUTRAL_COLOR;
    static const Renderer::Color DEAD_COLOR;
    static const Renderer::Color CHAT_BG_COLOR;
    static const Renderer::Color WARNING_COLOR;
    
public:
    GameRenderer();
    ~GameRenderer();
    
    bool Initialize(Renderer* renderer);
    void Shutdown();
    
    // Main rendering function
    void RenderGame(const GameState& game_state);
    
private:
    // Individual rendering components
    void RenderBackground(const GameState& game_state);
    void RenderPlayer(const GameState& game_state);
    void RenderNPCs(const GameState& game_state);
    void RenderUI(const GameState& game_state);
    void RenderChatMessages(const GameState& game_state);
    void RenderGameOverScreen(const GameState& game_state);
    
    // Helper functions
    void DrawNPC(const NPC& npc, const Camera& camera);
    void DrawHealthBar(float x, float y, int current_health, int max_health, const Camera& camera, float width = 40.0f);
    Renderer::Color GetNPCColor(const NPC& npc) const;
    void DrawRetroPixelCharacter(float x, float y, const Renderer::Color& color, const Camera& camera, bool is_player = false);
};

} // namespace DarkFantasy
