#pragma once
#include <memory>
#include <vector>
#include "player.h"
#include "world.h"
#include "debug_console.h"

namespace DarkFantasy {

class GameEngine {
public:
    enum GameState {
        MENU,
        PLAYING,
        COMBAT,
        INVENTORY,
        DIALOGUE,
        PAUSED,
        GAME_OVER
    };

private:
    GameState current_state;
    std::unique_ptr<Player> player;
    std::unique_ptr<World> world;
    bool is_running;
    bool debug_mode;

public:
    GameEngine();
    ~GameEngine();

    // Core game loop functions
    bool Initialize();
    void Update(float delta_time);
    void Render(); // For backend, this will be text output
    void Shutdown();
    
    // Game state management
    void SetGameState(GameState state);
    GameState GetGameState() const { return current_state; }
    
    // Game control
    void StartGame();
    void PauseGame();
    void ResumeGame();
    void EndGame();
    
    // Accessors
    Player* GetPlayer() const { return player.get(); }
    World* GetWorld() const { return world.get(); }
    
    // Debug functions
    void EnableDebugMode(bool enable) { debug_mode = enable; }
    bool IsDebugMode() const { return debug_mode; }
    void ToggleDebugMode() { debug_mode = !debug_mode; }
    
    // Terminal-specific functions for backend debugging
    void PrintGameStatus();
    void PrintPlayerStats();
    void PrintWorldInfo();
    
    bool IsRunning() const { return is_running; }
    void Stop() { is_running = false; }
};

} // namespace DarkFantasy
