#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <unordered_map>
#include <memory>

namespace DarkFantasy {

class Renderer {
public:
    struct Color {
        Uint8 r, g, b, a;
        Color(Uint8 r = 255, Uint8 g = 255, Uint8 b = 255, Uint8 a = 255) : r(r), g(g), b(b), a(a) {}
    };

    struct Rect {
        int x, y, w, h;
        Rect(int x = 0, int y = 0, int w = 0, int h = 0) : x(x), y(y), w(w), h(h) {}
    };

private:
    SDL_Renderer* sdl_renderer;
    int screen_width;
    int screen_height;
    int pixel_scale;
    std::unordered_map<std::string, SDL_Texture*> texture_cache;
    
    // Dark fantasy color palette
    static const Color BLOOD_RED;
    static const Color SHADOW_BLACK;
    static const Color BONE_WHITE;
    static const Color CORRUPTION_PURPLE;
    static const Color SOUL_BLUE;

public:
    Renderer();
    ~Renderer();

    // Core rendering functions
    bool Initialize(SDL_Renderer* renderer, int width, int height);
    void Shutdown();
    
    // Frame management
    void BeginFrame();
    void EndFrame();
    void Clear(const Color& color = SHADOW_BLACK);
    
    // Basic drawing functions
    void DrawRect(const Rect& rect, const Color& color);
    void FillRect(const Rect& rect, const Color& color);
    void DrawLine(int x1, int y1, int x2, int y2, const Color& color);
    void DrawPoint(int x, int y, const Color& color);
    
    // Texture management
    SDL_Texture* LoadTexture(const std::string& filepath);
    void DrawTexture(SDL_Texture* texture, const Rect& src, const Rect& dest);
    void DrawTexture(SDL_Texture* texture, const Rect& dest);
    void DrawTextureRotated(SDL_Texture* texture, const Rect& dest, double angle, SDL_Point* center = nullptr);
    void UnloadTexture(SDL_Texture* texture);
    
    // Retro pixel art rendering (scales up with pixel-perfect rendering)
    void SetPixelScale(int scale) { pixel_scale = scale; }
    int GetPixelScale() const { return pixel_scale; }
    void DrawPixelRect(int x, int y, int w, int h, const Color& color);
    
    // Text rendering
    SDL_Texture* RenderText(const std::string& text, TTF_Font* font, const Color& color);
    void DrawText(const std::string& text, int x, int y, TTF_Font* font, const Color& color);
    
    // Dark fantasy rendering effects
    void DrawBloodSplatter(int x, int y, int size);
    void DrawShadowEffect(const Rect& area, int intensity);
    void DrawMagicAura(int x, int y, int radius, const Color& color, float pulse);
    void DrawCurseEffect(const Rect& area, float time);
    
    // Player arm/hand rendering
    void DrawPlayerArm(int center_x, int center_y, double arm_angle, bool has_weapon = true);
    void DrawSwingTrail(int center_x, int center_y, double start_angle, double end_angle, const Color& trail_color);
    
    // TODO: Implement particle system for effects
    // void DrawParticles(const std::vector<Particle>& particles);
    // void DrawMagicSparkles(int x, int y, int count, const Color& color);
    // void DrawBloodDrops(int x, int y, int count);
    
    // TODO: Implement lighting system
    // void SetAmbientLight(const Color& color, float intensity);
    // void DrawSpotLight(int x, int y, int radius, const Color& color, float intensity);
    // void DrawTorchLight(int x, int y, float flicker_intensity);
    
    // Getters
    int GetScreenWidth() const { return screen_width; }
    int GetScreenHeight() const { return screen_height; }
    SDL_Renderer* GetSDLRenderer() const { return sdl_renderer; }
    
    // Dark fantasy themed helper functions
    Color GetBloodColor(int intensity = 255) const;
    Color GetShadowColor(int opacity = 128) const;
    Color GetCorruptionColor(int intensity = 255) const;
};

} // namespace DarkFantasy
