#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "renderer.h"
#include "input_handler.h"
#include "ui_manager.h"
#include "game_state.h"
#include "first_person_renderer.h"
#include "main_menu.h"
#include "../backend/game_engine.h"

using namespace DarkFantasy;

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Dark Fantasy RPG";

int main(int argc, char* argv[]) {
    // Initialize SDL2 systems
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        std::cerr << "Failed to initialize SDL: " << SDL_GetError() << std::endl;
        return -1;
    }
    
    // Initialize SDL_image for texture loading
    int img_flags = IMG_INIT_PNG | IMG_INIT_JPG;
    if ((IMG_Init(img_flags) & img_flags) != img_flags) {
        std::cerr << "Failed to initialize SDL_image: " << IMG_GetError() << std::endl;
        SDL_Quit();
        return -1;
    }
    
    // Initialize SDL_ttf for text rendering
    if (TTF_Init() == -1) {
        std::cerr << "Failed to initialize SDL_ttf: " << TTF_GetError() << std::endl;
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Create window
    SDL_Window* window = SDL_CreateWindow(
        WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    
    if (!window) {
        std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Create renderer
    SDL_Renderer* sdl_renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    
    if (!sdl_renderer) {
        std::cerr << "Failed to create renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Initialize custom renderer
    Renderer renderer;
    if (!renderer.Initialize(sdl_renderer, WINDOW_WIDTH, WINDOW_HEIGHT)) {
        std::cerr << "Failed to initialize custom renderer" << std::endl;
        SDL_DestroyRenderer(sdl_renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Initialize input handler
    InputHandler input_handler;
    input_handler.Initialize();
    
    // Initialize game state
    GameState game_state;
    game_state.Initialize();
    input_handler.SetGameState(&game_state);
    
    // Initialize main menu
    MainMenu main_menu;
    if (!main_menu.Initialize(&renderer)) {
        std::cerr << "Failed to initialize main menu" << std::endl;
        renderer.Shutdown();
        SDL_DestroyRenderer(sdl_renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Initialize first-person renderer
    FirstPersonRenderer first_person_renderer;
    if (!first_person_renderer.Initialize(&renderer)) {
        std::cerr << "Failed to initialize first-person renderer" << std::endl;
        main_menu.Shutdown();
        renderer.Shutdown();
        SDL_DestroyRenderer(sdl_renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Initialize UI manager
    UIManager ui_manager;
    if (!ui_manager.Initialize(&renderer)) {
        std::cerr << "Failed to initialize UI manager" << std::endl;
        renderer.Shutdown();
        SDL_DestroyRenderer(sdl_renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    // Initialize game engine
    GameEngine game_engine;
    if (!game_engine.Initialize()) {
        std::cerr << "Failed to initialize game engine" << std::endl;
        ui_manager.Shutdown();
        renderer.Shutdown();
        SDL_DestroyRenderer(sdl_renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }
    
    std::cout << "Dark Fantasy RPG Frontend initialized successfully!" << std::endl;
    
    // Main game loop
    bool running = true;
    Uint32 last_time = SDL_GetTicks();
    bool game_initialized = false;
    
    while (running) {
        Uint32 current_time = SDL_GetTicks();
        float delta_time = (current_time - last_time) / 1000.0f;
        last_time = current_time;
        
        MenuState current_menu_state = main_menu.GetCurrentState();
        
        // Handle events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
                break;
            }
            
            // Handle menu events
            if (current_menu_state != MenuState::IN_GAME) {
                main_menu.HandleEvent(event);
            } else {
                // In-game input handling
                input_handler.HandleEvent(event);
                
                // Handle mouse look
                if (event.type == SDL_MOUSEMOTION) {
                    first_person_renderer.HandleMouseLook(event.motion.x, event.motion.y, 
                                                          input_handler.GetMouseSensitivity());
                }
                
                // Escape to menu
                if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                    main_menu.SetState(MenuState::MAIN_MENU);
                }
            }
        }
        
        // Check for state changes
        if (current_menu_state == MenuState::EXITING) {
            running = false;
            break;
        }
        
        if (current_menu_state == MenuState::IN_GAME) {
            // Initialize game if needed
            if (!game_initialized) {
                game_state.Initialize();
                // Apply settings from menu
                input_handler.SetMouseSensitivity(main_menu.GetMouseSensitivity());
                input_handler.SetMovementSpeed(main_menu.GetMovementSpeed());
                game_initialized = true;
            }
            
            // Update game
            input_handler.Update(delta_time);
            game_state.Update(delta_time);
            game_engine.Update(delta_time);
            
            // Check if game engine is still running
            if (!game_engine.IsRunning()) {
                main_menu.SetState(MenuState::MAIN_MENU);
                game_initialized = false;
            }
        } else {
            // Update menu
            main_menu.Update(delta_time);
        }
        
        // Render frame
        renderer.BeginFrame();
        
        if (current_menu_state == MenuState::IN_GAME && game_initialized) {
            // Render the game in first-person
            first_person_renderer.RenderGame(game_state);
        } else {
            // Render menu
            main_menu.Render();
        }
        
        renderer.EndFrame();
    }
    
    // Cleanup
    first_person_renderer.Shutdown();
    main_menu.Shutdown();
    game_engine.Shutdown();
    ui_manager.Shutdown();
    renderer.Shutdown();
    
    SDL_DestroyRenderer(sdl_renderer);
    SDL_DestroyWindow(window);
    
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    
    std::cout << "Dark Fantasy RPG Frontend shutdown complete." << std::endl;
    
    return 0;
}
