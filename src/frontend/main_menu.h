#pragma once

#include "renderer.h"
#include <SDL2/SDL_ttf.h>
#include <vector>
#include <string>

namespace DarkFantasy {

enum class MenuState {
    MAIN_MENU,
    SETTINGS,
    IN_GAME,
    EXITING
};

struct MenuItem {
    std::string text;
    int x, y;
    int width, height;
    bool is_selected;
    
    MenuItem(const std::string& txt, int pos_x, int pos_y, int w = 200, int h = 40)
        : text(txt), x(pos_x), y(pos_y), width(w), height(h), is_selected(false) {}
};

class MainMenu {
public:
    MainMenu();
    ~MainMenu();
    
    bool Initialize(Renderer* renderer_ptr);
    void Shutdown();
    
    void HandleEvent(const SDL_Event& event);
    void Update(float delta_time);
    void Render();
    
    MenuState GetCurrentState() const { return current_state; }
    void SetState(MenuState state) { current_state = state; }
    
    // Settings
    float GetMouseSensitivity() const { return mouse_sensitivity; }
    float GetMovementSpeed() const { return movement_speed; }
    
private:
    void InitializeMenuItems();
    void RenderMainMenu();
    void RenderSettings();
    void RenderBackground();
    
    void HandleMainMenuInput(const SDL_Event& event);
    void HandleSettingsInput(const SDL_Event& event);
    
    bool IsPointInMenuItem(int x, int y, const MenuItem& item);
    void UpdateSelection(int mouse_x, int mouse_y);
    
    Renderer* renderer;
    TTF_Font* title_font;
    TTF_Font* menu_font;
    TTF_Font* small_font;
    
    MenuState current_state;
    std::vector<MenuItem> main_menu_items;
    std::vector<MenuItem> settings_items;
    
    int selected_index;
    
    // Game settings
    float mouse_sensitivity;
    float movement_speed;
    
    // Colors
    static const Renderer::Color BACKGROUND_COLOR;
    static const Renderer::Color TEXT_COLOR;
    static const Renderer::Color SELECTED_COLOR;
    static const Renderer::Color HIGHLIGHT_COLOR;
    static const Renderer::Color TITLE_COLOR;
};

} // namespace DarkFantasy
