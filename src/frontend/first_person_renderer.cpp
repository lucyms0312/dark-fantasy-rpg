#include "first_person_renderer.h"
#include <algorithm>
#include <iostream>
#include <sstream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace DarkFantasy {

// Color definitions for first-person view
const Renderer::Color FirstPersonRenderer::ALLY_COLOR(120, 220, 120, 255);    // Bright green
const Renderer::Color FirstPersonRenderer::ENEMY_COLOR(220, 60, 60, 255);     // Bright red
const Renderer::Color FirstPersonRenderer::NEUTRAL_COLOR(220, 220, 120, 255); // Bright yellow
const Renderer::Color FirstPersonRenderer::DEAD_COLOR(80, 80, 80, 255);       // Dark gray
const Renderer::Color FirstPersonRenderer::WARNING_COLOR(255, 100, 100, 255); // Warning red
const Renderer::Color FirstPersonRenderer::FLOOR_COLOR(40, 35, 30, 255);      // Dark stone
const Renderer::Color FirstPersonRenderer::WALL_COLOR(60, 50, 45, 255);       // Lighter stone
const Renderer::Color FirstPersonRenderer::SKY_COLOR(15, 10, 25, 255);        // Dark fantasy sky

FirstPersonRenderer::FirstPersonRenderer() : renderer(nullptr), default_font(nullptr), chat_font(nullptr),
                                            player_angle(0.0f), fov(M_PI/3.0f), screen_width(1280), screen_height(720),
                                            last_mouse_x(0), last_mouse_y(0), mouse_look_initialized(false) {
}

FirstPersonRenderer::~FirstPersonRenderer() {
    Shutdown();
}

bool FirstPersonRenderer::Initialize(Renderer* renderer_ptr) {
    renderer = renderer_ptr;
    screen_width = renderer->GetScreenWidth();
    screen_height = renderer->GetScreenHeight();
    
    // Load fonts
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
    
    std::cout << "First-Person Renderer initialized successfully!" << std::endl;
    return true;
}

void FirstPersonRenderer::Shutdown() {
    if (default_font && default_font != chat_font) {
        TTF_CloseFont(default_font);
        default_font = nullptr;
    }
    if (chat_font) {
        TTF_CloseFont(chat_font);
        chat_font = nullptr;
    }
}

void FirstPersonRenderer::RenderGame(const GameState& game_state) {
    // Render the first-person 3D view
    RenderFirstPersonView(game_state);
    
    // Render UI overlay
    RenderUI(game_state);
    
    if (!game_state.IsPlayerAlive()) {
        RenderGameOverScreen(game_state);
    }
}

void FirstPersonRenderer::RenderFirstPersonView(const GameState& game_state) {
    // Render 3D-style background
    RenderBackground3D();
    
    // Render the world (NPCs as sprites)
    RenderWorld3D(game_state);
    
    // Render player's arm/hand in first person
    RenderPlayerArm(game_state);
}

void FirstPersonRenderer::RenderBackground3D() {
    // Draw sky (upper half)
    renderer->FillRect(Renderer::Rect(0, 0, screen_width, screen_height/2), SKY_COLOR);
    
    // Draw floor (lower half) with perspective lines
    renderer->FillRect(Renderer::Rect(0, screen_height/2, screen_width, screen_height/2), FLOOR_COLOR);
    
    // Add perspective grid lines on floor to simulate 3D depth
    for (int i = 1; i <= 8; ++i) {
        int y = screen_height/2 + (screen_height/2) * i / 8;
        int line_width = screen_width * (9 - i) / 9; // Lines get thinner with distance
        int x_offset = (screen_width - line_width) / 2;
        
        renderer->DrawLine(x_offset, y, x_offset + line_width, y, 
                         Renderer::Color(50, 40, 35, 100)); // Subtle floor lines
    }
    
    // Add vertical perspective lines
    for (int i = 1; i <= 4; ++i) {
        int x = screen_width * i / 5;
        renderer->DrawLine(x, screen_height/2, screen_width/2, screen_height, 
                         Renderer::Color(50, 40, 35, 80));
    }
}

void FirstPersonRenderer::RenderWorld3D(const GameState& game_state) {
    // Create and sort sprites by distance
    std::vector<Sprite> sprites = CreateSpriteList(game_state);
    
    // Sort by distance (far to near)
    std::sort(sprites.begin(), sprites.end(), 
              [](const Sprite& a, const Sprite& b) { return a.distance > b.distance; });
    
    // Render sprites
    for (const auto& sprite : sprites) {
        if (IsInFieldOfView(sprite.angle_from_player) && sprite.distance < 800.0f) {
            int screen_x = WorldToScreenX(sprite.angle_from_player);
            int size = DistanceToSize(sprite.distance);
            
            DrawNPCSprite(sprite, screen_x, size);
        }
    }
}

void FirstPersonRenderer::RenderPlayerArm(const GameState& game_state) {
    if (!game_state.IsPlayerAlive()) return;
    
    // Draw player's arm in bottom-right corner
    int arm_base_x = screen_width - 200;
    int arm_base_y = screen_height - 100;
    
    // Arm swing animation during attack
    float swing_offset = 0.0f;
    if (game_state.IsAttacking()) {
        const auto& attack_anim = game_state.GetAttackAnimation();
        swing_offset = sin(attack_anim.elapsed_time / attack_anim.duration * M_PI) * 50.0f;
    }
    
    // Draw forearm (thick line)
    Renderer::Color arm_color(160, 120, 80, 255); // Skin tone
    int arm_length = 80;
    int arm_end_x = arm_base_x + arm_length + (int)swing_offset;
    int arm_end_y = arm_base_y - 20;
    
    for (int thickness = -6; thickness <= 6; thickness += 2) {
        renderer->DrawLine(arm_base_x, arm_base_y + thickness, 
                         arm_end_x, arm_end_y + thickness, arm_color);
    }
    
    // Draw hand
    renderer->FillRect(Renderer::Rect(arm_end_x - 8, arm_end_y - 8, 16, 16), 
                      Renderer::Color(150, 110, 70, 255)); // Slightly darker skin
    
    // Draw sword if equipped
    int sword_length = 120;
    int sword_tip_x = arm_end_x + sword_length + (int)swing_offset;
    int sword_tip_y = arm_end_y - 40;
    
    // Sword blade (silver)
    for (int thickness = -3; thickness <= 3; thickness += 1) {
        renderer->DrawLine(arm_end_x, arm_end_y + thickness,
                         sword_tip_x, sword_tip_y + thickness,
                         Renderer::Color(200, 200, 220, 255));
    }
    
    // Sword hilt
    renderer->FillRect(Renderer::Rect(arm_end_x - 6, arm_end_y - 12, 12, 24),
                      Renderer::Color(80, 50, 20, 255)); // Brown leather
    
    // Attack swing trail
    if (game_state.IsAttacking()) {
        const auto& attack_anim = game_state.GetAttackAnimation();
        // Draw fading trail arc
        for (int i = 0; i < 10; ++i) {
            float trail_alpha = (10 - i) * 0.1f;
            int trail_x = sword_tip_x - i * 8;
            int trail_y = sword_tip_y + i * 2;
            
            renderer->DrawPoint(trail_x, trail_y, 
                              Renderer::Color(255, 255, 255, (int)(trail_alpha * 255)));
        }
    }
}

std::vector<Sprite> FirstPersonRenderer::CreateSpriteList(const GameState& game_state) {
    std::vector<Sprite> sprites;
    
    float player_x, player_y;
    game_state.GetPlayerPosition(player_x, player_y);
    
    // Add NPCs as sprites
    for (const auto& npc : game_state.GetNPCs()) {
        float dx = npc.x - player_x;
        float dy = npc.y - player_y;
        float distance = sqrt(dx * dx + dy * dy);
        
        if (distance < 0.1f) continue; // Skip if too close
        
        float angle_to_npc = atan2(dy, dx);
        float angle_diff = AngleDifference(angle_to_npc, player_angle);
        
        Renderer::Color sprite_color = GetNPCColor(npc);
        
        sprites.emplace_back(distance, angle_diff, npc.x, npc.y, sprite_color, 
                           0, npc.is_alive, npc.name);
    }
    
    return sprites;
}

void FirstPersonRenderer::DrawNPCSprite(const Sprite& sprite, int screen_x, int size) {
    if (size < 5) return; // Too small to render
    
    int sprite_bottom = screen_height / 2 + size; // NPCs "stand" on the horizon
    int sprite_top = sprite_bottom - size * 2;    // NPCs are twice as tall as wide
    
    // Draw NPC body
    renderer->FillRect(Renderer::Rect(screen_x - size/2, sprite_top + size/2, 
                                     size, size), sprite.color);
    
    // Draw NPC face/head at the top
    DrawNPCFace(screen_x, sprite_top + size/4, size/2, sprite.color, sprite.is_alive);
    
    // Draw health bar if damaged
    // (This would need to check NPC health from game state)
    
    // Draw name label if close enough
    if (sprite.distance < 200.0f && default_font && !sprite.name.empty()) {
        renderer->DrawText(sprite.name, screen_x - 20, sprite_top - 20, 
                         default_font, Renderer::Color(255, 255, 255, 255));
    }
}

void FirstPersonRenderer::DrawNPCFace(int center_x, int center_y, int size, const Renderer::Color& color, bool is_alive) {
    // Draw head
    renderer->FillRect(Renderer::Rect(center_x - size/2, center_y - size/2, size, size), color);
    
    if (is_alive && size > 8) {
        // Draw eyes
        renderer->DrawPoint(center_x - size/4, center_y - size/6, 
                          Renderer::Color(0, 0, 0, 255)); // Left eye
        renderer->DrawPoint(center_x + size/4, center_y - size/6, 
                          Renderer::Color(0, 0, 0, 255)); // Right eye
        
        // Draw mouth (simple line)
        if (size > 12) {
            renderer->DrawLine(center_x - size/6, center_y + size/6,
                             center_x + size/6, center_y + size/6,
                             Renderer::Color(0, 0, 0, 255));
        }
    } else if (!is_alive) {
        // Draw X eyes for dead
        renderer->DrawLine(center_x - size/4, center_y - size/4,
                         center_x - size/8, center_y - size/8,
                         Renderer::Color(0, 0, 0, 255));
        renderer->DrawLine(center_x - size/8, center_y - size/4,
                         center_x - size/4, center_y - size/8,
                         Renderer::Color(0, 0, 0, 255));
        // Right eye
        renderer->DrawLine(center_x + size/8, center_y - size/4,
                         center_x + size/4, center_y - size/8,
                         Renderer::Color(0, 0, 0, 255));
        renderer->DrawLine(center_x + size/4, center_y - size/4,
                         center_x + size/8, center_y - size/8,
                         Renderer::Color(0, 0, 0, 255));
    }
}

void FirstPersonRenderer::RenderUI(const GameState& game_state) {
    RenderCrosshair();
    RenderWaveInfo(game_state);
    RenderChatMessages(game_state);
}

void FirstPersonRenderer::RenderCrosshair() {
    int center_x = screen_width / 2;
    int center_y = screen_height / 2;
    
    // Draw crosshair
    renderer->DrawLine(center_x - 10, center_y, center_x + 10, center_y,
                     Renderer::Color(255, 255, 255, 200));
    renderer->DrawLine(center_x, center_y - 10, center_x, center_y + 10,
                     Renderer::Color(255, 255, 255, 200));
    
    // Draw center dot
    renderer->DrawPoint(center_x, center_y, Renderer::Color(255, 0, 0, 255));
}

void FirstPersonRenderer::RenderWaveInfo(const GameState& game_state) {
    if (!default_font) return;
    
    const WaveManager& wave_manager = game_state.GetWaveManager();
    
    // Wave information at top-left
    std::ostringstream wave_info;
    wave_info << "Wave: " << wave_manager.GetCurrentWave() << "/" << wave_manager.getTotalWaves();
    renderer->DrawText(wave_info.str(), 10, 10, default_font, Renderer::Color(255, 255, 255, 255));
    
    std::string wave_status = wave_manager.GetWaveStatusText();
    renderer->DrawText(wave_status, 10, 35, default_font, Renderer::Color(200, 200, 255, 255));
    
    // Friendly fire warnings at top-right
    int ff_count = game_state.GetFriendlyFireCount();
    if (ff_count > 0) {
        std::ostringstream ss;
        ss << "Friendly Fire: " << ff_count << "/5";
        renderer->DrawText(ss.str(), screen_width - 150, 10, default_font, WARNING_COLOR);
    }
    
    // Controls at bottom
    renderer->DrawText("WASD: Move | Mouse: Look | Click: Attack", 10, screen_height - 40,
                     default_font, Renderer::Color(200, 200, 200, 255));
}

void FirstPersonRenderer::RenderChatMessages(const GameState& game_state) {
    const auto& messages = game_state.GetChatMessages();
    if (messages.empty() || !chat_font) return;
    
    const int start_y = 80;
    const int line_height = 20;
    const int padding = 5;
    
    for (size_t i = 0; i < messages.size(); ++i) {
        const auto& msg = messages[i];
        
        int y = start_y + (int)(i * line_height);
        
        // Background
        int text_width = msg.text.length() * 8;
        renderer->FillRect(Renderer::Rect(padding, y - 2, text_width + padding * 2, line_height),
                         Renderer::Color(0, 0, 0, 180));
        
        // Text
        Renderer::Color text_color = msg.is_warning ? WARNING_COLOR : Renderer::Color(255, 255, 255, 255);
        renderer->DrawText(msg.text, padding * 2, y, chat_font, text_color);
    }
}

void FirstPersonRenderer::RenderGameOverScreen(const GameState& game_state) {
    // Dark overlay
    renderer->FillRect(Renderer::Rect(0, 0, screen_width, screen_height),
                     Renderer::Color(0, 0, 0, 180));
    
    if (!default_font) return;
    
    int center_x = screen_width / 2;
    int center_y = screen_height / 2;
    
    renderer->DrawText("GAME OVER", center_x - 60, center_y - 40,
                     default_font, Renderer::Color(255, 50, 50, 255));
    
    renderer->DrawText("You were executed for attacking your allies!",
                     center_x - 180, center_y - 10,
                     default_font, Renderer::Color(255, 255, 255, 255));
    
    renderer->DrawText("Press R to restart", center_x - 80, center_y + 20,
                     default_font, Renderer::Color(200, 200, 200, 255));
}

// Helper functions
float FirstPersonRenderer::AngleDifference(float angle1, float angle2) {
    float diff = angle1 - angle2;
    while (diff > M_PI) diff -= 2 * M_PI;
    while (diff < -M_PI) diff += 2 * M_PI;
    return diff;
}

bool FirstPersonRenderer::IsInFieldOfView(float angle_to_object) {
    return abs(angle_to_object) <= fov / 2.0f;
}

int FirstPersonRenderer::WorldToScreenX(float angle_to_object) {
    // Convert angle within FOV to screen X coordinate
    float normalized = angle_to_object / (fov / 2.0f); // -1 to 1
    return screen_width / 2 + (int)(normalized * screen_width / 2);
}

int FirstPersonRenderer::DistanceToSize(float distance) {
    // Objects get smaller with distance (pseudo-3D perspective)
    return std::max(4, (int)(400.0f / (distance + 1.0f)));
}

Renderer::Color FirstPersonRenderer::GetNPCColor(const NPC& npc) const {
    if (!npc.is_alive) return DEAD_COLOR;
    
    switch (npc.type) {
        case NPC::ALLY: return ALLY_COLOR;
        case NPC::ENEMY: return ENEMY_COLOR;
        case NPC::NEUTRAL: return NEUTRAL_COLOR;
        default: return NEUTRAL_COLOR;
    }
}

void FirstPersonRenderer::HandleMouseLook(int mouse_x, int mouse_y, float sensitivity) {
    if (!mouse_look_initialized) {
        last_mouse_x = mouse_x;
        last_mouse_y = mouse_y;
        mouse_look_initialized = true;
        return;
    }
    
    // Calculate mouse movement delta
    int delta_x = mouse_x - last_mouse_x;
    
    // Update player angle based on horizontal mouse movement
    player_angle += delta_x * sensitivity * 0.01f; // Scale down the sensitivity
    
    // Wrap angle to keep it in range [-PI, PI]
    while (player_angle > M_PI) player_angle -= 2 * M_PI;
    while (player_angle < -M_PI) player_angle += 2 * M_PI;
    
    // Update last mouse position
    last_mouse_x = mouse_x;
    last_mouse_y = mouse_y;
}

} // namespace DarkFantasy
