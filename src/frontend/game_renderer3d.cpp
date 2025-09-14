#include "game_renderer3d.h"
#include <iostream>
#include <sstream>
#include <GL/gl.h>

namespace DarkFantasy {

// Color definitions
const glm::vec3 GameRenderer3D::PLAYER_COLOR(0.4f, 0.6f, 0.8f);    // Steel blue
const glm::vec3 GameRenderer3D::ALLY_COLOR(0.4f, 0.8f, 0.4f);      // Green
const glm::vec3 GameRenderer3D::ENEMY_COLOR(0.8f, 0.2f, 0.2f);     // Dark red
const glm::vec3 GameRenderer3D::NEUTRAL_COLOR(0.8f, 0.8f, 0.4f);   // Yellow
const glm::vec3 GameRenderer3D::DEAD_COLOR(0.3f, 0.3f, 0.3f);      // Gray
const glm::vec3 GameRenderer3D::WARNING_COLOR(1.0f, 0.4f, 0.4f);   // Bright red

GameRenderer3D::GameRenderer3D() : default_font(nullptr), chat_font(nullptr) {
    renderer3d = std::make_unique<Renderer3D>();
}

GameRenderer3D::~GameRenderer3D() {
    Shutdown();
}

bool GameRenderer3D::Initialize(SDL_Window* window, int width, int height) {
    // Initialize 3D renderer
    if (!renderer3d->Initialize(window, width, height)) {
        std::cerr << "Failed to initialize 3D renderer" << std::endl;
        return false;
    }
    
    // Load fonts for UI overlay
    default_font = TTF_OpenFont("/usr/share/fonts/TTF/DejaVuSans-Bold.ttf", 16);
    if (!default_font) {
        default_font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 16);
        if (!default_font) {
            std::cerr << "Warning: Could not load default font: " << TTF_GetError() << std::endl;
        }
    }
    
    chat_font = TTF_OpenFont("/usr/share/fonts/TTF/DejaVuSans.ttf", 14);
    if (!chat_font) {
        chat_font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 14);
        if (!chat_font && default_font) {
            chat_font = default_font;
        }
    }
    
    std::cout << "3D Game Renderer initialized successfully!" << std::endl;
    return true;
}

void GameRenderer3D::Shutdown() {
    if (default_font && default_font != chat_font) {
        TTF_CloseFont(default_font);
        default_font = nullptr;
    }
    if (chat_font) {
        TTF_CloseFont(chat_font);
        chat_font = nullptr;
    }
    
    if (renderer3d) {
        renderer3d->Shutdown();
        renderer3d.reset();
    }
}

void GameRenderer3D::RenderGame(const GameState& game_state) {
    renderer3d->BeginFrame();
    
    // Render 3D world
    Render3DWorld(game_state);
    
    // Render 2D UI overlay on top
    Setup2DOverlayRendering();
    RenderUIOverlay(game_state);
    
    // Handle game over screen
    if (!game_state.IsPlayerAlive()) {
        RenderGameOverScreen(game_state);
    }
    
    Restore3DRendering();
    renderer3d->EndFrame();
}

void GameRenderer3D::Render3DWorld(const GameState& game_state) {
    // Update camera based on player position (first-person view)
    Camera3D* camera = renderer3d->GetCamera();
    float player_x, player_y;
    game_state.GetPlayerPosition(player_x, player_y);
    
    // Convert 2D game coordinates to 3D world coordinates
    glm::vec3 playerWorldPos(player_x * 0.1f, 1.7f, player_y * 0.1f); // Scale down and set eye level
    
    // Set camera position to player position
    camera->ProcessKeyboard(0, 0); // This will be overridden
    
    // Render terrain
    RenderTerrain3D(game_state);
    
    // Render NPCs
    RenderNPCs3D(game_state);
    
    // Render player arm in first-person view
    RenderPlayerArm3D(game_state);
}

void GameRenderer3D::RenderTerrain3D(const GameState& game_state) {
    // Get camera position to determine which tiles to render
    Camera3D* camera = renderer3d->GetCamera();
    glm::vec3 cameraPos = camera->GetPosition();
    
    // Render terrain tiles in a grid around the player
    int tileRange = 20; // Render 40x40 tiles around player
    for (int x = -tileRange; x <= tileRange; ++x) {
        for (int z = -tileRange; z <= tileRange; ++z) {
            glm::vec3 tilePos(cameraPos.x + x * 2.0f, 0.0f, cameraPos.z + z * 2.0f);
            renderer3d->DrawTerrain(tilePos, 1.0f);
        }
    }
}

void GameRenderer3D::RenderPlayerArm3D(const GameState& game_state) {
    if (!game_state.IsPlayerAlive()) return;
    
    Camera3D* camera = renderer3d->GetCamera();
    
    // Position arm in front of camera (first-person view)
    glm::vec3 cameraPos = camera->GetPosition();
    glm::vec3 cameraFront = camera->GetFront();
    glm::vec3 cameraRight = glm::normalize(glm::cross(cameraFront, glm::vec3(0, 1, 0)));
    
    // Arm position slightly to the right and down from camera
    glm::vec3 armPos = cameraPos + cameraFront * 0.3f + cameraRight * 0.2f + glm::vec3(0, -0.3f, 0);
    
    // Get arm angle from mouse direction
    double arm_angle = game_state.GetPlayerArmAngle();
    
    // Draw the player's arm and sword
    renderer3d->DrawPlayerArm(armPos, (float)arm_angle, true);
}

void GameRenderer3D::RenderNPCs3D(const GameState& game_state) {
    const auto& npcs = game_state.GetNPCs();
    Camera3D* camera = renderer3d->GetCamera();
    
    for (const auto& npc : npcs) {
        // Convert 2D game coordinates to 3D world coordinates
        glm::vec3 npcWorldPos(npc.x * 0.1f, 0.0f, npc.y * 0.1f);
        
        // Check if NPC is in view distance
        float distance = glm::distance(camera->GetPosition(), npcWorldPos);
        if (distance > 50.0f) continue; // Don't render NPCs too far away
        
        glm::vec3 npcColor = GetNPCColor(npc);
        renderer3d->DrawNPC(npcWorldPos, npcColor, npc.is_alive);
    }
}

void GameRenderer3D::Setup2DOverlayRendering() {
    // Switch to orthographic projection for 2D UI
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, renderer3d->GetScreenWidth(), renderer3d->GetScreenHeight(), 0, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void GameRenderer3D::Restore3DRendering() {
    glDisable(GL_BLEND);
    
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    
    glEnable(GL_DEPTH_TEST);
}

void GameRenderer3D::RenderUIOverlay(const GameState& game_state) {
    RenderCrosshair();
    RenderWaveInfo(game_state);
    RenderChatMessages(game_state);
}

void GameRenderer3D::RenderCrosshair() {
    // Draw a simple crosshair in the center of the screen
    int centerX = renderer3d->GetScreenWidth() / 2;
    int centerY = renderer3d->GetScreenHeight() / 2;
    
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    // Horizontal line
    glVertex2f(centerX - 10, centerY);
    glVertex2f(centerX + 10, centerY);
    // Vertical line
    glVertex2f(centerX, centerY - 10);
    glVertex2f(centerX, centerY + 10);
    glEnd();
}

void GameRenderer3D::RenderWaveInfo(const GameState& game_state) {
    if (!default_font) return;
    
    const WaveManager& wave_manager = game_state.GetWaveManager();
    
    // Wave information
    std::ostringstream wave_info;
    wave_info << "Wave: " << wave_manager.GetCurrentWave() << "/" << wave_manager.getTotalWaves();
    DrawText2D(wave_info.str(), 10, 10, default_font, glm::vec3(1.0f, 1.0f, 1.0f));
    
    // Wave status
    std::string wave_status = wave_manager.GetWaveStatusText();
    DrawText2D(wave_status, 10, 35, default_font, glm::vec3(0.8f, 0.8f, 1.0f));
    
    // Wave progress bar
    if (wave_manager.GetWaveState() == WaveManager::SPAWNING_ENEMIES || 
        wave_manager.GetWaveState() == WaveManager::WAVE_IN_PROGRESS) {
        
        float progress = wave_manager.GetWaveProgress();
        int bar_width = 200;
        int bar_height = 10;
        int bar_x = 10;
        int bar_y = 60;
        
        // Progress bar background
        DrawRect2D(bar_x, bar_y, bar_width, bar_height, glm::vec3(0.3f, 0.3f, 0.3f));
        
        // Progress bar fill
        int fill_width = (int)(bar_width * progress);
        glm::vec3 progress_color = (progress < 0.3f) ? 
            glm::vec3(0.8f, 0.4f, 0.4f) : // Red for early progress
            (progress < 0.7f) ? glm::vec3(0.8f, 0.8f, 0.4f) : // Yellow for mid progress
                               glm::vec3(0.4f, 0.8f, 0.4f);   // Green for near completion
        
        DrawRect2D(bar_x, bar_y, fill_width, bar_height, progress_color);
    }
    
    // Friendly fire warnings
    int ff_count = game_state.GetFriendlyFireCount();
    if (ff_count > 0) {
        std::ostringstream ss;
        ss << "Friendly Fire Warnings: " << ff_count << "/5";
        DrawText2D(ss.str(), renderer3d->GetScreenWidth() - 250, 10, default_font, WARNING_COLOR);
    }
    
    // Controls info
    DrawText2D("WASD: Move | Mouse: Look | Click: Attack", 10, renderer3d->GetScreenHeight() - 40, 
               default_font, glm::vec3(0.7f, 0.7f, 0.7f));
    DrawText2D("GREEN: Allies (Don't attack!) | RED: Enemies", 10, renderer3d->GetScreenHeight() - 20, 
               default_font, glm::vec3(0.7f, 0.7f, 0.7f));
}

void GameRenderer3D::RenderChatMessages(const GameState& game_state) {
    const auto& messages = game_state.GetChatMessages();
    if (messages.empty() || !chat_font) return;
    
    const int start_y = 80;
    const int line_height = 20;
    const int padding = 5;
    
    for (size_t i = 0; i < messages.size(); ++i) {
        const auto& msg = messages[i];
        
        int y = start_y + (int)(i * line_height);
        
        // Background
        int text_width = msg.text.length() * 8; // Rough estimate
        DrawRect2D(padding, y - 2, text_width + padding * 2, line_height, 
                   glm::vec3(0.0f, 0.0f, 0.0f), 0.7f);
        
        // Text
        glm::vec3 text_color = msg.is_warning ? WARNING_COLOR : glm::vec3(1.0f, 1.0f, 1.0f);
        DrawText2D(msg.text, padding * 2, y, chat_font, text_color);
    }
}

void GameRenderer3D::RenderGameOverScreen(const GameState& game_state) {
    // Semi-transparent overlay
    DrawRect2D(0, 0, renderer3d->GetScreenWidth(), renderer3d->GetScreenHeight(), 
               glm::vec3(0.0f, 0.0f, 0.0f), 0.7f);
    
    if (!default_font) return;
    
    // Game Over text
    int center_x = renderer3d->GetScreenWidth() / 2;
    int center_y = renderer3d->GetScreenHeight() / 2;
    
    DrawText2D("GAME OVER", center_x - 60, center_y - 40, default_font, 
               glm::vec3(1.0f, 0.2f, 0.2f));
    
    DrawText2D("You were executed for attacking your allies!", 
               center_x - 180, center_y - 10, default_font, 
               glm::vec3(1.0f, 1.0f, 1.0f));
    
    DrawText2D("Press R to restart", center_x - 80, center_y + 20, default_font, 
               glm::vec3(0.8f, 0.8f, 0.8f));
}

glm::vec3 GameRenderer3D::GetNPCColor(const NPC& npc) const {
    if (!npc.is_alive) return DEAD_COLOR;
    
    switch (npc.type) {
        case NPC::ALLY: return ALLY_COLOR;
        case NPC::ENEMY: return ENEMY_COLOR;
        case NPC::NEUTRAL: return NEUTRAL_COLOR;
        default: return NEUTRAL_COLOR;
    }
}

void GameRenderer3D::DrawText2D(const std::string& text, int x, int y, TTF_Font* font, glm::vec3 color) {
    if (!font) return;
    
    // This is a simplified text rendering - in a full implementation, 
    // you'd create textures from TTF and render them as quads
    glColor3f(color.r, color.g, color.b);
    glRasterPos2f(x, y + 16); // Approximate font height offset
    
    // Note: This is a placeholder - proper text rendering would require
    // converting TTF to OpenGL textures
}

void GameRenderer3D::DrawRect2D(int x, int y, int w, int h, glm::vec3 color, float alpha) {
    glColor4f(color.r, color.g, color.b, alpha);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

} // namespace DarkFantasy
