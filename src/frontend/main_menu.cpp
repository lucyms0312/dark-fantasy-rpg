#include "main_menu.h"
#include <iostream>
#include <sstream>
#include <iomanip>

namespace DarkFantasy {

// Color definitions
const Renderer::Color MainMenu::BACKGROUND_COLOR(20, 15, 30, 255);      // Dark purple
const Renderer::Color MainMenu::TEXT_COLOR(220, 220, 220, 255);         // Light gray
const Renderer::Color MainMenu::SELECTED_COLOR(255, 200, 100, 255);     // Golden
const Renderer::Color MainMenu::HIGHLIGHT_COLOR(80, 60, 120, 180);      // Purple highlight
const Renderer::Color MainMenu::TITLE_COLOR(200, 150, 255, 255);        // Light purple

MainMenu::MainMenu() 
    : renderer(nullptr), title_font(nullptr), menu_font(nullptr), small_font(nullptr),
      current_state(MenuState::MAIN_MENU), selected_index(0),
      mouse_sensitivity(0.3f), movement_speed(150.0f) {
}

MainMenu::~MainMenu() {
    Shutdown();
}

bool MainMenu::Initialize(Renderer* renderer_ptr) {
    renderer = renderer_ptr;
    
    // Load fonts with different sizes
    title_font = TTF_OpenFont("/usr/share/fonts/TTF/DejaVuSans-Bold.ttf", 48);
    if (!title_font) {
        title_font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 48);
        if (!title_font) {
            std::cerr << "Warning: Could not load title font: " << TTF_GetError() << std::endl;
        }
    }
    
    menu_font = TTF_OpenFont("/usr/share/fonts/TTF/DejaVuSans-Bold.ttf", 24);
    if (!menu_font) {
        menu_font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 24);
        if (!menu_font && title_font) {
            menu_font = title_font;
        }
    }
    
    small_font = TTF_OpenFont("/usr/share/fonts/TTF/DejaVuSans.ttf", 16);
    if (!small_font) {
        small_font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 16);
        if (!small_font && menu_font) {
            small_font = menu_font;
        }
    }
    
    InitializeMenuItems();
    
    std::cout << "Main Menu initialized successfully!" << std::endl;
    return true;
}

void MainMenu::Shutdown() {
    if (title_font && title_font != menu_font && title_font != small_font) {
        TTF_CloseFont(title_font);
        title_font = nullptr;
    }
    if (menu_font && menu_font != small_font) {
        TTF_CloseFont(menu_font);
        menu_font = nullptr;
    }
    if (small_font) {
        TTF_CloseFont(small_font);
        small_font = nullptr;
    }
}

void MainMenu::InitializeMenuItems() {
    int screen_width = renderer->GetScreenWidth();
    int screen_height = renderer->GetScreenHeight();
    int center_x = screen_width / 2;
    
    // Main menu items
    main_menu_items.clear();
    main_menu_items.emplace_back("Start Game", center_x - 100, screen_height / 2 - 60);
    main_menu_items.emplace_back("Settings", center_x - 100, screen_height / 2 - 10);
    main_menu_items.emplace_back("Exit", center_x - 100, screen_height / 2 + 40);
    
    // Settings menu items
    settings_items.clear();
    settings_items.emplace_back("Mouse Sensitivity: " + std::to_string(mouse_sensitivity).substr(0, 4), 
                               center_x - 150, screen_height / 2 - 60, 300);
    settings_items.emplace_back("Movement Speed: " + std::to_string((int)movement_speed), 
                               center_x - 150, screen_height / 2 - 10, 300);
    settings_items.emplace_back("Back", center_x - 100, screen_height / 2 + 40);
}

void MainMenu::HandleEvent(const SDL_Event& event) {
    switch (current_state) {
        case MenuState::MAIN_MENU:
            HandleMainMenuInput(event);
            break;
        case MenuState::SETTINGS:
            HandleSettingsInput(event);
            break;
        default:
            break;
    }
    
    // Handle mouse movement for selection
    if (event.type == SDL_MOUSEMOTION) {
        UpdateSelection(event.motion.x, event.motion.y);
    }
}

void MainMenu::HandleMainMenuInput(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
            case SDLK_UP:
                selected_index = (selected_index - 1 + main_menu_items.size()) % main_menu_items.size();
                break;
            case SDLK_DOWN:
                selected_index = (selected_index + 1) % main_menu_items.size();
                break;
            case SDLK_RETURN:
            case SDLK_SPACE:
                switch (selected_index) {
                    case 0: // Start Game
                        current_state = MenuState::IN_GAME;
                        break;
                    case 1: // Settings
                        current_state = MenuState::SETTINGS;
                        selected_index = 0;
                        break;
                    case 2: // Exit
                        current_state = MenuState::EXITING;
                        break;
                }
                break;
            case SDLK_ESCAPE:
                current_state = MenuState::EXITING;
                break;
        }
    } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        for (size_t i = 0; i < main_menu_items.size(); ++i) {
            if (IsPointInMenuItem(event.button.x, event.button.y, main_menu_items[i])) {
                selected_index = i;
                switch (i) {
                    case 0: // Start Game
                        current_state = MenuState::IN_GAME;
                        break;
                    case 1: // Settings
                        current_state = MenuState::SETTINGS;
                        selected_index = 0;
                        break;
                    case 2: // Exit
                        current_state = MenuState::EXITING;
                        break;
                }
                break;
            }
        }
    }
}

void MainMenu::HandleSettingsInput(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
            case SDLK_UP:
                selected_index = (selected_index - 1 + settings_items.size()) % settings_items.size();
                break;
            case SDLK_DOWN:
                selected_index = (selected_index + 1) % settings_items.size();
                break;
            case SDLK_LEFT:
                if (selected_index == 0) { // Mouse sensitivity
                    mouse_sensitivity = std::max(0.1f, mouse_sensitivity - 0.1f);
                    InitializeMenuItems(); // Update display
                } else if (selected_index == 1) { // Movement speed
                    movement_speed = std::max(50.0f, movement_speed - 25.0f);
                    InitializeMenuItems(); // Update display
                }
                break;
            case SDLK_RIGHT:
                if (selected_index == 0) { // Mouse sensitivity
                    mouse_sensitivity = std::min(2.0f, mouse_sensitivity + 0.1f);
                    InitializeMenuItems(); // Update display
                } else if (selected_index == 1) { // Movement speed
                    movement_speed = std::min(400.0f, movement_speed + 25.0f);
                    InitializeMenuItems(); // Update display
                }
                break;
            case SDLK_RETURN:
            case SDLK_SPACE:
                if (selected_index == 2) { // Back
                    current_state = MenuState::MAIN_MENU;
                    selected_index = 0;
                }
                break;
            case SDLK_ESCAPE:
                current_state = MenuState::MAIN_MENU;
                selected_index = 0;
                break;
        }
    } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        for (size_t i = 0; i < settings_items.size(); ++i) {
            if (IsPointInMenuItem(event.button.x, event.button.y, settings_items[i])) {
                selected_index = i;
                if (i == 2) { // Back button
                    current_state = MenuState::MAIN_MENU;
                    selected_index = 0;
                }
                break;
            }
        }
    }
}

void MainMenu::Update(float delta_time) {
    // Update any animations or time-based effects here
    (void)delta_time; // Suppress unused parameter warning
}

void MainMenu::Render() {
    RenderBackground();
    
    switch (current_state) {
        case MenuState::MAIN_MENU:
            RenderMainMenu();
            break;
        case MenuState::SETTINGS:
            RenderSettings();
            break;
        default:
            break;
    }
}

void MainMenu::RenderBackground() {
    // Fill background with dark color
    renderer->FillRect(Renderer::Rect(0, 0, renderer->GetScreenWidth(), renderer->GetScreenHeight()), 
                      BACKGROUND_COLOR);
    
    // Add some atmospheric lines
    for (int i = 0; i < 20; ++i) {
        int x = (renderer->GetScreenWidth() * i) / 20;
        renderer->DrawLine(x, 0, x + 50, renderer->GetScreenHeight(), 
                         Renderer::Color(40, 30, 60, 50));
    }
}

void MainMenu::RenderMainMenu() {
    int screen_width = renderer->GetScreenWidth();
    int screen_height = renderer->GetScreenHeight();
    
    // Render title
    if (title_font) {
        renderer->DrawText("DARK FANTASY RPG", screen_width / 2 - 200, screen_height / 4, 
                          title_font, TITLE_COLOR);
    }
    
    // Render subtitle
    if (small_font) {
        renderer->DrawText("First-Person Retro Adventure", screen_width / 2 - 120, screen_height / 4 + 60,
                          small_font, TEXT_COLOR);
    }
    
    // Render menu items
    for (size_t i = 0; i < main_menu_items.size(); ++i) {
        const auto& item = main_menu_items[i];
        
        // Highlight selected item
        if ((int)i == selected_index) {
            renderer->FillRect(Renderer::Rect(item.x - 10, item.y - 5, item.width + 20, item.height + 10),
                              HIGHLIGHT_COLOR);
        }
        
        // Render text
        Renderer::Color text_color = ((int)i == selected_index) ? SELECTED_COLOR : TEXT_COLOR;
        if (menu_font) {
            renderer->DrawText(item.text, item.x, item.y, menu_font, text_color);
        }
    }
    
    // Render instructions
    if (small_font) {
        renderer->DrawText("Use arrow keys or mouse to navigate, Enter/Click to select", 
                          screen_width / 2 - 250, screen_height - 60, small_font, TEXT_COLOR);
    }
}

void MainMenu::RenderSettings() {
    int screen_width = renderer->GetScreenWidth();
    int screen_height = renderer->GetScreenHeight();
    
    // Render title
    if (title_font) {
        renderer->DrawText("SETTINGS", screen_width / 2 - 120, screen_height / 4, 
                          title_font, TITLE_COLOR);
    }
    
    // Render settings items
    for (size_t i = 0; i < settings_items.size(); ++i) {
        const auto& item = settings_items[i];
        
        // Highlight selected item
        if ((int)i == selected_index) {
            renderer->FillRect(Renderer::Rect(item.x - 10, item.y - 5, item.width + 20, item.height + 10),
                              HIGHLIGHT_COLOR);
        }
        
        // Render text
        Renderer::Color text_color = ((int)i == selected_index) ? SELECTED_COLOR : TEXT_COLOR;
        if (menu_font) {
            renderer->DrawText(item.text, item.x, item.y, menu_font, text_color);
        }
    }
    
    // Render instructions
    if (small_font) {
        renderer->DrawText("Use Left/Right arrows to adjust values, Enter/Click to select", 
                          screen_width / 2 - 280, screen_height - 80, small_font, TEXT_COLOR);
        renderer->DrawText("Press Escape or click Back to return to main menu", 
                          screen_width / 2 - 220, screen_height - 40, small_font, TEXT_COLOR);
    }
}

bool MainMenu::IsPointInMenuItem(int x, int y, const MenuItem& item) {
    return x >= item.x && x <= item.x + item.width &&
           y >= item.y && y <= item.y + item.height;
}

void MainMenu::UpdateSelection(int mouse_x, int mouse_y) {
    std::vector<MenuItem>* current_items = nullptr;
    
    switch (current_state) {
        case MenuState::MAIN_MENU:
            current_items = &main_menu_items;
            break;
        case MenuState::SETTINGS:
            current_items = &settings_items;
            break;
        default:
            return;
    }
    
    for (size_t i = 0; i < current_items->size(); ++i) {
        if (IsPointInMenuItem(mouse_x, mouse_y, (*current_items)[i])) {
            selected_index = i;
            break;
        }
    }
}

} // namespace DarkFantasy
