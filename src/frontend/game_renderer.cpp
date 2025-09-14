#include "game_renderer.h"
#include <iostream>
#include <sstream>

namespace DarkFantasy {

// Color definitions
const Renderer::Color GameRenderer::PLAYER_COLOR(100, 150, 200, 255);  // Steel blue
const Renderer::Color GameRenderer::ALLY_COLOR(100, 200, 100, 255);    // Green
const Renderer::Color GameRenderer::ENEMY_COLOR(200, 50, 50, 255);     // Dark red
const Renderer::Color GameRenderer::NEUTRAL_COLOR(200, 200, 100, 255); // Yellow
const Renderer::Color GameRenderer::DEAD_COLOR(80, 80, 80, 255);       // Gray
const Renderer::Color GameRenderer::CHAT_BG_COLOR(0, 0, 0, 180);       // Semi-transparent black
const Renderer::Color GameRenderer::WARNING_COLOR(255, 100, 100, 255); // Bright red

GameRenderer::GameRenderer() : renderer(nullptr), default_font(nullptr), chat_font(nullptr) {
}

GameRenderer::~GameRenderer() {
    Shutdown();
}

bool GameRenderer::Initialize(Renderer* renderer_ptr) {
    renderer = renderer_ptr;
    
    // Load fonts
    default_font = TTF_OpenFont("/usr/share/fonts/TTF/DejaVuSans-Bold.ttf", 16);
    if (!default_font) {
        // Try alternative font paths
        default_font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 16);
        if (!default_font) {
            std::cerr << "Warning: Could not load default font: " << TTF_GetError() << std::endl;
        }
    }
    
    chat_font = TTF_OpenFont("/usr/share/fonts/TTF/DejaVuSans.ttf", 14);
    if (!chat_font) {
        // Try alternative font paths
        chat_font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 14);
        if (!chat_font && default_font) {
            // Use default font if chat font fails
            chat_font = default_font;
        }
    }
    
    return true;
}

void GameRenderer::Shutdown() {
    if (default_font && default_font != chat_font) {
        TTF_CloseFont(default_font);
        default_font = nullptr;
    }
    if (chat_font) {
        TTF_CloseFont(chat_font);
        chat_font = nullptr;
    }
}

void GameRenderer::RenderGame(const GameState& game_state) {
    RenderBackground(game_state);
    RenderNPCs(game_state);
    RenderPlayer(game_state);
    RenderUI(game_state);
    RenderChatMessages(game_state);
    
    if (!game_state.IsPlayerAlive()) {
        RenderGameOverScreen(game_state);
    }
}

void GameRenderer::RenderBackground(const GameState& game_state) {
    const Camera& camera = game_state.GetCamera();
    const int tile_size = 64;
    
    // Get visible world bounds
    float min_x, min_y, max_x, max_y;
    camera.GetVisibleBounds(min_x, min_y, max_x, max_y);
    
    // Expand bounds to ensure we draw tiles beyond screen edges
    int start_tile_x = (int)(min_x / tile_size) - 1;
    int start_tile_y = (int)(min_y / tile_size) - 1;
    int end_tile_x = (int)(max_x / tile_size) + 1;
    int end_tile_y = (int)(max_y / tile_size) + 1;
    
    for (int tile_y = start_tile_y; tile_y <= end_tile_y; ++tile_y) {
        for (int tile_x = start_tile_x; tile_x <= end_tile_x; ++tile_x) {
            // World coordinates of this tile
            float world_x = tile_x * tile_size;
            float world_y = tile_y * tile_size;
            
            // Convert to screen coordinates
            float screen_x, screen_y;
            camera.WorldToScreen(world_x, world_y, screen_x, screen_y);
            
            // Alternate between slightly different stone colors using world position
            Renderer::Color stone_color = ((tile_x + tile_y) % 2 == 0) ? 
                Renderer::Color(40, 35, 30, 255) : Renderer::Color(45, 38, 32, 255);
            
            renderer->FillRect(Renderer::Rect((int)screen_x, (int)screen_y, tile_size, tile_size), stone_color);
            
            // Add some cracks/details
            renderer->DrawLine((int)screen_x, (int)screen_y + tile_size/2, 
                             (int)screen_x + tile_size, (int)screen_y + tile_size/2, 
                             Renderer::Color(30, 25, 20, 255));
            renderer->DrawLine((int)screen_x + tile_size/2, (int)screen_y, 
                             (int)screen_x + tile_size/2, (int)screen_y + tile_size, 
                             Renderer::Color(30, 25, 20, 255));
        }
    }
}

void GameRenderer::RenderPlayer(const GameState& game_state) {
    if (!game_state.IsPlayerAlive()) return;
    
    const Camera& camera = game_state.GetCamera();
    float player_x, player_y;
    game_state.GetPlayerPosition(player_x, player_y);
    
    // Convert to screen coordinates
    float screen_x, screen_y;
    camera.WorldToScreen(player_x, player_y, screen_x, screen_y);
    
    // Draw player character
    DrawRetroPixelCharacter(player_x, player_y, PLAYER_COLOR, camera, true);
    
    // Draw player arm and weapon
    double arm_angle = game_state.GetPlayerArmAngle();
    if (game_state.IsAttacking()) {
        arm_angle = game_state.GetAttackAnimation().current_angle;
        
        // Draw swing trail during attack
        const auto& attack_anim = game_state.GetAttackAnimation();
        renderer->DrawSwingTrail((int)screen_x, (int)screen_y, 
                               attack_anim.start_angle, attack_anim.current_angle,
                               Renderer::Color(255, 255, 255, 100));
    }
    
    renderer->DrawPlayerArm((int)screen_x, (int)screen_y, arm_angle, true);
}

void GameRenderer::RenderNPCs(const GameState& game_state) {
    const auto& npcs = game_state.GetNPCs();
    const Camera& camera = game_state.GetCamera();
    
    for (const auto& npc : npcs) {
        // Only draw NPCs that are visible
        if (camera.IsVisible(npc.x, npc.y, 100.0f)) {
            DrawNPC(npc, camera);
        }
    }
}

void GameRenderer::DrawNPC(const NPC& npc, const Camera& camera) {
    Renderer::Color npc_color = GetNPCColor(npc);
    
    // Convert world coordinates to screen coordinates
    float screen_x, screen_y;
    camera.WorldToScreen(npc.x, npc.y, screen_x, screen_y);
    
    // Draw NPC character
    DrawRetroPixelCharacter(npc.x, npc.y, npc_color, camera, false);
    
    // Draw health bar if alive and damaged
    if (npc.is_alive && npc.health < npc.max_health) {
        DrawHealthBar(npc.x, npc.y - 30, npc.health, npc.max_health, camera);
    }
    
    // Draw name label
    if (default_font) {
        Renderer::Color text_color = npc.is_alive ? Renderer::Color(255, 255, 255, 255) : DEAD_COLOR;
        renderer->DrawText(npc.name, (int)(screen_x - 20), (int)(screen_y + 25), default_font, text_color);
    }
}

void GameRenderer::DrawHealthBar(float world_x, float world_y, int current_health, int max_health, const Camera& camera, float width) {
    if (max_health <= 0) return;
    
    // Convert to screen coordinates
    float screen_x, screen_y;
    camera.WorldToScreen(world_x, world_y, screen_x, screen_y);
    
    float health_ratio = (float)current_health / (float)max_health;
    
    // Background
    renderer->FillRect(Renderer::Rect((int)(screen_x - width/2), (int)screen_y, (int)width, 6), 
                      Renderer::Color(60, 60, 60, 255));
    
    // Health bar
    Renderer::Color health_color = (health_ratio > 0.5f) ? 
        Renderer::Color(100, 200, 100, 255) : 
        (health_ratio > 0.25f) ? Renderer::Color(200, 200, 100, 255) : 
                                Renderer::Color(200, 100, 100, 255);
    
    renderer->FillRect(Renderer::Rect((int)(screen_x - width/2), (int)screen_y, (int)(width * health_ratio), 6), 
                      health_color);
}

Renderer::Color GameRenderer::GetNPCColor(const NPC& npc) const {
    if (!npc.is_alive) return DEAD_COLOR;
    
    switch (npc.type) {
        case NPC::ALLY: return ALLY_COLOR;
        case NPC::ENEMY: return ENEMY_COLOR;
        case NPC::NEUTRAL: return NEUTRAL_COLOR;
        default: return NEUTRAL_COLOR;
    }
}

void GameRenderer::DrawRetroPixelCharacter(float world_x, float world_y, const Renderer::Color& color, const Camera& camera, bool is_player) {
    // Convert to screen coordinates
    float screen_x, screen_y;
    camera.WorldToScreen(world_x, world_y, screen_x, screen_y);
    
    const int size = is_player ? 24 : 20;
    const int half_size = size / 2;
    
    // Draw body (rectangle)
    renderer->FillRect(Renderer::Rect((int)(screen_x - half_size/2), (int)(screen_y - half_size), 
                                     half_size, size), color);
    
    // Draw head (smaller rectangle on top)
    const int head_size = size / 3;
    renderer->FillRect(Renderer::Rect((int)(screen_x - head_size/2), (int)(screen_y - half_size - head_size), 
                                     head_size, head_size), color);
    
    // Add eyes (small white dots)
    if (is_player || size > 16) {
        renderer->DrawPoint((int)(screen_x - 3), (int)(screen_y - half_size - head_size/2), 
                          Renderer::Color(255, 255, 255, 255));
        renderer->DrawPoint((int)(screen_x + 3), (int)(screen_y - half_size - head_size/2), 
                          Renderer::Color(255, 255, 255, 255));
    }
    
    // Add a darker outline for better visibility
    Renderer::Color outline_color(color.r/2, color.g/2, color.b/2, 255);
    renderer->DrawRect(Renderer::Rect((int)(screen_x - half_size/2), (int)(screen_y - half_size), 
                                     half_size, size), outline_color);
    renderer->DrawRect(Renderer::Rect((int)(screen_x - head_size/2), (int)(screen_y - half_size - head_size), 
                                     head_size, head_size), outline_color);
}

void GameRenderer::RenderUI(const GameState& game_state) {
    if (!default_font) return;
    
    const WaveManager& wave_manager = game_state.GetWaveManager();
    
    // Draw wave information at the top
    std::ostringstream wave_info;
    wave_info << "Wave: " << wave_manager.GetCurrentWave() << "/" << wave_manager.getTotalWaves();
    renderer->DrawText(wave_info.str(), 10, 10, default_font, Renderer::Color(255, 255, 255, 255));
    
    // Draw wave status
    std::string wave_status = wave_manager.GetWaveStatusText();
    renderer->DrawText(wave_status, 10, 35, default_font, Renderer::Color(200, 200, 255, 255));
    
    // Draw wave progress bar
    if (wave_manager.GetWaveState() == WaveManager::SPAWNING_ENEMIES || 
        wave_manager.GetWaveState() == WaveManager::WAVE_IN_PROGRESS) {
        
        float progress = wave_manager.GetWaveProgress();
        int bar_width = 200;
        int bar_height = 10;
        int bar_x = 10;
        int bar_y = 60;
        
        // Progress bar background
        renderer->FillRect(Renderer::Rect(bar_x, bar_y, bar_width, bar_height), 
                          Renderer::Color(60, 60, 60, 255));
        
        // Progress bar fill
        int fill_width = (int)(bar_width * progress);
        Renderer::Color progress_color = (progress < 0.3f) ? 
            Renderer::Color(200, 100, 100, 255) : // Red for early progress
            (progress < 0.7f) ? Renderer::Color(200, 200, 100, 255) : // Yellow for mid progress
                               Renderer::Color(100, 200, 100, 255);   // Green for near completion
        
        renderer->FillRect(Renderer::Rect(bar_x, bar_y, fill_width, bar_height), progress_color);
        
        // Progress text
        std::ostringstream progress_text;
        progress_text << "Progress: " << (int)(progress * 100) << "%";
        renderer->DrawText(progress_text.str(), bar_x + bar_width + 10, bar_y - 3, 
                          default_font, Renderer::Color(255, 255, 255, 255));
    }
    
    // Victory message for completed game
    if (wave_manager.GetWaveState() == WaveManager::ALL_WAVES_COMPLETED) {
        int center_x = renderer->GetScreenWidth() / 2;
        renderer->DrawText("🎉 VICTORY! ALL WAVES COMPLETED! 🎉", center_x - 150, 100, 
                          default_font, Renderer::Color(255, 215, 0, 255)); // Gold color
    }
    
    // Draw friendly fire counter if any warnings issued
    int ff_count = game_state.GetFriendlyFireCount();
    if (ff_count > 0) {
        std::ostringstream ss;
        ss << "Friendly Fire Warnings: " << ff_count << "/5";
        renderer->DrawText(ss.str(), renderer->GetScreenWidth() - 250, 10, default_font, WARNING_COLOR);
    }
    
    // Draw instructions at the bottom
    renderer->DrawText("WASD/Arrow Keys: Move", 10, renderer->GetScreenHeight() - 60, 
                     default_font, Renderer::Color(200, 200, 200, 255));
    renderer->DrawText("Mouse: Aim | Left Click: Attack", 10, renderer->GetScreenHeight() - 40, 
                     default_font, Renderer::Color(200, 200, 200, 255));
    renderer->DrawText("GREEN: Allies (Don't attack!) | RED: Enemies", 10, renderer->GetScreenHeight() - 20, 
                     default_font, Renderer::Color(200, 200, 200, 255));
    
    // Draw enemy count in top right
    if (wave_manager.GetWaveState() == WaveManager::SPAWNING_ENEMIES || 
        wave_manager.GetWaveState() == WaveManager::WAVE_IN_PROGRESS) {
        std::ostringstream enemy_count;
        enemy_count << "Enemies Remaining: " << wave_manager.GetEnemiesRemaining();
        renderer->DrawText(enemy_count.str(), renderer->GetScreenWidth() - 220, 35, 
                          default_font, Renderer::Color(255, 150, 150, 255));
    }
}

void GameRenderer::RenderChatMessages(const GameState& game_state) {
    const auto& messages = game_state.GetChatMessages();
    if (messages.empty() || !chat_font) return;
    
    const int start_y = 80;
    const int line_height = 20;
    const int padding = 5;
    
    for (size_t i = 0; i < messages.size(); ++i) {
        const auto& msg = messages[i];
        
        int y = start_y + (int)(i * line_height);
        
        // Calculate text width for background
        int text_width = msg.text.length() * 8; // Rough estimate
        
        // Draw background
        renderer->FillRect(Renderer::Rect(padding, y - 2, text_width + padding * 2, line_height), 
                          CHAT_BG_COLOR);
        
        // Draw text
        Renderer::Color text_color = msg.is_warning ? WARNING_COLOR : Renderer::Color(255, 255, 255, 255);
        renderer->DrawText(msg.text, padding * 2, y, chat_font, text_color);
    }
}

void GameRenderer::RenderGameOverScreen(const GameState& game_state) {
    // Semi-transparent dark overlay
    renderer->FillRect(Renderer::Rect(0, 0, renderer->GetScreenWidth(), renderer->GetScreenHeight()), 
                      Renderer::Color(0, 0, 0, 180));
    
    if (!default_font) return;
    
    // Game Over text
    int center_x = renderer->GetScreenWidth() / 2;
    int center_y = renderer->GetScreenHeight() / 2;
    
    renderer->DrawText("GAME OVER", center_x - 60, center_y - 40, 
                      default_font, Renderer::Color(255, 50, 50, 255));
    
    renderer->DrawText("You were executed for attacking your allies!", 
                      center_x - 180, center_y - 10, 
                      default_font, Renderer::Color(255, 255, 255, 255));
    
    renderer->DrawText("Press R to restart", center_x - 80, center_y + 20, 
                      default_font, Renderer::Color(200, 200, 200, 255));
}

} // namespace DarkFantasy
