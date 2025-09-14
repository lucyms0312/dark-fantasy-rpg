#include "renderer.h"
#include <cmath>
#include <cstdlib>

namespace DarkFantasy {

// Static color definitions
const Renderer::Color Renderer::BLOOD_RED(139, 0, 0, 255);
const Renderer::Color Renderer::SHADOW_BLACK(20, 20, 20, 255);
const Renderer::Color Renderer::BONE_WHITE(248, 248, 255, 255);
const Renderer::Color Renderer::CORRUPTION_PURPLE(75, 0, 130, 255);
const Renderer::Color Renderer::SOUL_BLUE(70, 130, 180, 255);

Renderer::Renderer() : sdl_renderer(nullptr), screen_width(0), screen_height(0), pixel_scale(4) {
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize(SDL_Renderer* renderer, int width, int height) {
    sdl_renderer = renderer;
    screen_width = width;
    screen_height = height;
    return true;
}

void Renderer::Shutdown() {
    // Cleanup texture cache
    for (auto& pair : texture_cache) {
        if (pair.second) {
            SDL_DestroyTexture(pair.second);
        }
    }
    texture_cache.clear();
}

void Renderer::BeginFrame() {
    Clear();
}

void Renderer::EndFrame() {
    SDL_RenderPresent(sdl_renderer);
}

void Renderer::Clear(const Color& color) {
    SDL_SetRenderDrawColor(sdl_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(sdl_renderer);
}

void Renderer::DrawRect(const Rect& rect, const Color& color) {
    SDL_Rect sdl_rect = {rect.x, rect.y, rect.w, rect.h};
    SDL_SetRenderDrawColor(sdl_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDrawRect(sdl_renderer, &sdl_rect);
}

void Renderer::FillRect(const Rect& rect, const Color& color) {
    SDL_Rect sdl_rect = {rect.x, rect.y, rect.w, rect.h};
    SDL_SetRenderDrawColor(sdl_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(sdl_renderer, &sdl_rect);
}

void Renderer::DrawLine(int x1, int y1, int x2, int y2, const Color& color) {
    SDL_SetRenderDrawColor(sdl_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDrawLine(sdl_renderer, x1, y1, x2, y2);
}

void Renderer::DrawPoint(int x, int y, const Color& color) {
    SDL_SetRenderDrawColor(sdl_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDrawPoint(sdl_renderer, x, y);
}

Renderer::Color Renderer::GetBloodColor(int intensity) const {
    return Color(intensity, 0, 0, 255);
}

Renderer::Color Renderer::GetShadowColor(int opacity) const {
    return Color(0, 0, 0, opacity);
}

Renderer::Color Renderer::GetCorruptionColor(int intensity) const {
    return Color(intensity/2, 0, intensity, 255);
}

// Texture management
SDL_Texture* Renderer::LoadTexture(const std::string& filepath) {
    // Check if texture is already cached
    auto it = texture_cache.find(filepath);
    if (it != texture_cache.end()) {
        return it->second;
    }
    
    SDL_Surface* surface = IMG_Load(filepath.c_str());
    if (!surface) {
        // Create a placeholder texture if file not found
        surface = SDL_CreateRGBSurface(0, 32, 32, 32, 0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF);
        SDL_FillRect(surface, nullptr, SDL_MapRGB(surface->format, 255, 0, 255)); // Magenta placeholder
    }
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(sdl_renderer, surface);
    SDL_FreeSurface(surface);
    
    if (texture) {
        texture_cache[filepath] = texture;
    }
    
    return texture;
}

void Renderer::DrawTexture(SDL_Texture* texture, const Rect& src, const Rect& dest) {
    if (!texture) return;
    
    SDL_Rect src_rect = {src.x, src.y, src.w, src.h};
    SDL_Rect dest_rect = {dest.x, dest.y, dest.w, dest.h};
    
    SDL_RenderCopy(sdl_renderer, texture, &src_rect, &dest_rect);
}

void Renderer::DrawTexture(SDL_Texture* texture, const Rect& dest) {
    if (!texture) return;
    
    SDL_Rect dest_rect = {dest.x, dest.y, dest.w, dest.h};
    SDL_RenderCopy(sdl_renderer, texture, nullptr, &dest_rect);
}

void Renderer::DrawTextureRotated(SDL_Texture* texture, const Rect& dest, double angle, SDL_Point* center) {
    if (!texture) return;
    
    SDL_Rect dest_rect = {dest.x, dest.y, dest.w, dest.h};
    SDL_RenderCopyEx(sdl_renderer, texture, nullptr, &dest_rect, angle, center, SDL_FLIP_NONE);
}

void Renderer::UnloadTexture(SDL_Texture* texture) {
    if (!texture) return;
    
    // Find and remove from cache
    for (auto it = texture_cache.begin(); it != texture_cache.end(); ++it) {
        if (it->second == texture) {
            SDL_DestroyTexture(texture);
            texture_cache.erase(it);
            break;
        }
    }
}

// Retro pixel art rendering
void Renderer::DrawPixelRect(int x, int y, int w, int h, const Color& color) {
    Rect scaled_rect(x * pixel_scale, y * pixel_scale, w * pixel_scale, h * pixel_scale);
    FillRect(scaled_rect, color);
}

// Text rendering
SDL_Texture* Renderer::RenderText(const std::string& text, TTF_Font* font, const Color& color) {
    if (!font) return nullptr;
    
    SDL_Color sdl_color = {color.r, color.g, color.b, color.a};
    SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), sdl_color);
    if (!surface) return nullptr;
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(sdl_renderer, surface);
    SDL_FreeSurface(surface);
    
    return texture;
}

void Renderer::DrawText(const std::string& text, int x, int y, TTF_Font* font, const Color& color) {
    SDL_Texture* text_texture = RenderText(text, font, color);
    if (!text_texture) return;
    
    int w, h;
    SDL_QueryTexture(text_texture, nullptr, nullptr, &w, &h);
    
    Rect dest_rect(x, y, w, h);
    DrawTexture(text_texture, dest_rect);
    
    SDL_DestroyTexture(text_texture);
}

// Dark fantasy effects
void Renderer::DrawBloodSplatter(int x, int y, int size) {
    // Draw multiple blood drops in a splatter pattern
    for (int i = 0; i < size; ++i) {
        int offset_x = (rand() % (size * 2)) - size;
        int offset_y = (rand() % (size * 2)) - size;
        int drop_size = 1 + rand() % 3;
        
        Color blood_color = GetBloodColor(150 + rand() % 105);
        FillRect(Rect(x + offset_x, y + offset_y, drop_size, drop_size), blood_color);
    }
}

void Renderer::DrawShadowEffect(const Rect& area, int intensity) {
    Color shadow = GetShadowColor(intensity);
    FillRect(area, shadow);
}

void Renderer::DrawMagicAura(int x, int y, int radius, const Color& color, float pulse) {
    // Draw concentric circles for magic aura effect
    int pulse_radius = radius + (int)(pulse * 10);
    
    for (int r = radius; r <= pulse_radius; r += 2) {
        // Draw circle approximation using lines
        for (int angle = 0; angle < 360; angle += 10) {
            float rad = angle * M_PI / 180.0f;
            int px = x + (int)(r * cos(rad));
            int py = y + (int)(r * sin(rad));
            
            Color aura_color = color;
            aura_color.a = (Uint8)(255 * (1.0f - (float)(r - radius) / 10.0f));
            DrawPoint(px, py, aura_color);
        }
    }
}

void Renderer::DrawCurseEffect(const Rect& area, float time) {
    // Pulsing dark purple effect
    float intensity = 0.5f + 0.3f * sin(time * 5.0f);
    Color curse_color = GetCorruptionColor((int)(intensity * 255));
    curse_color.a = (Uint8)(intensity * 128);
    FillRect(area, curse_color);
}

// Player arm rendering
void Renderer::DrawPlayerArm(int center_x, int center_y, double arm_angle, bool has_weapon) {
    // Arm parameters
    const int arm_length = 40;
    const int arm_width = 8;
    const int hand_size = 12;
    
    // Calculate arm end position
    int arm_end_x = center_x + (int)(arm_length * cos(arm_angle));
    int arm_end_y = center_y + (int)(arm_length * sin(arm_angle));
    
    // Draw arm (thick line)
    for (int i = -arm_width/2; i <= arm_width/2; ++i) {
        int offset_x = (int)(i * sin(arm_angle));
        int offset_y = (int)(-i * cos(arm_angle));
        DrawLine(center_x + offset_x, center_y + offset_y, 
                arm_end_x + offset_x, arm_end_y + offset_y, 
                Color(160, 120, 80, 255)); // Skin tone
    }
    
    // Draw hand
    FillRect(Rect(arm_end_x - hand_size/2, arm_end_y - hand_size/2, hand_size, hand_size), 
             Color(150, 110, 70, 255)); // Slightly darker skin tone
    
    // Draw weapon if equipped
    if (has_weapon) {
        const int weapon_length = 60;
        int weapon_end_x = arm_end_x + (int)(weapon_length * cos(arm_angle));
        int weapon_end_y = arm_end_y + (int)(weapon_length * sin(arm_angle));
        
        // Draw sword blade
        for (int i = -2; i <= 2; ++i) {
            int offset_x = (int)(i * sin(arm_angle));
            int offset_y = (int)(-i * cos(arm_angle));
            DrawLine(arm_end_x + offset_x, arm_end_y + offset_y,
                    weapon_end_x + offset_x, weapon_end_y + offset_y,
                    Color(200, 200, 220, 255)); // Steel color
        }
        
        // Draw sword hilt
        FillRect(Rect(arm_end_x - 4, arm_end_y - 8, 8, 16), Color(80, 50, 20, 255)); // Brown handle
    }
}

void Renderer::DrawSwingTrail(int center_x, int center_y, double start_angle, double end_angle, const Color& trail_color) {
    // Draw arc trail for weapon swing
    const int trail_radius = 80;
    const int trail_thickness = 3;
    
    double angle_step = (end_angle - start_angle) / 20.0;
    
    for (double angle = start_angle; angle <= end_angle; angle += angle_step) {
        for (int r = trail_radius - trail_thickness; r <= trail_radius + trail_thickness; ++r) {
            int x = center_x + (int)(r * cos(angle));
            int y = center_y + (int)(r * sin(angle));
            
            Color fading_color = trail_color;
            fading_color.a = (Uint8)(trail_color.a * (1.0f - (angle - start_angle) / (end_angle - start_angle)));
            DrawPoint(x, y, fading_color);
        }
    }
}

} // namespace DarkFantasy
