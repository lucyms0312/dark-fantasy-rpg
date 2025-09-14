#include "game_engine.h"
#include "debug_console.h"
#include <iostream>

namespace DarkFantasy {

GameEngine::GameEngine() 
    : current_state(MENU), is_running(false), debug_mode(false) {
}

GameEngine::~GameEngine() {
    Shutdown();
}

bool GameEngine::Initialize() {
    DebugConsole::LogInfo("Initializing game engine...");
    
    // TODO: Initialize all game systems
    // - Audio system
    // - Resource manager
    // - Physics system
    // - AI system
    
    // Create player
    player = std::make_unique<Player>("Dark Wanderer", Player::DEATH_KNIGHT);
    if (!player) {
        DebugConsole::LogError("Failed to create player");
        return false;
    }
    
    // Create world
    world = std::make_unique<World>();
    if (!world) {
        DebugConsole::LogError("Failed to create world");
        return false;
    }
    
    is_running = true;
    DebugConsole::LogInfo("Game engine initialized successfully");
    return true;
}

void GameEngine::Update(float delta_time) {
    if (!is_running) return;
    
    // TODO: Update all game systems based on current state
    switch (current_state) {
        case MENU:
            // TODO: Update menu logic
            break;
        case PLAYING:
            // TODO: Update world and player
            if (player) {
                // Update player logic
            }
            if (world) {
                // Update world logic
            }
            break;
        case COMBAT:
            // TODO: Update combat system
            break;
        case INVENTORY:
            // TODO: Update inventory UI
            break;
        case DIALOGUE:
            // TODO: Update dialogue system
            break;
        case PAUSED:
            // Game is paused, minimal updates
            break;
        case GAME_OVER:
            // TODO: Handle game over state
            break;
    }
}

void GameEngine::Render() {
    // For backend, this is text-based output
    if (debug_mode) {
        // Print debug info periodically
        static float debug_timer = 0.0f;
        debug_timer += 0.016f; // Assuming ~60fps
        if (debug_timer >= 5.0f) { // Every 5 seconds
            PrintGameStatus();
            debug_timer = 0.0f;
        }
    }
}

void GameEngine::Shutdown() {
    DebugConsole::LogInfo("Shutting down game engine...");
    
    // TODO: Cleanup all systems
    player.reset();
    world.reset();
    
    is_running = false;
    DebugConsole::LogInfo("Game engine shutdown complete");
}

void GameEngine::SetGameState(GameState state) {
    GameState old_state = current_state;
    current_state = state;
    
    DebugConsole::LogInfo("Game state changed from " + std::to_string(old_state) + " to " + std::to_string(state));
    
    // TODO: Handle state transitions
    switch (state) {
        case MENU:
            // TODO: Initialize menu
            break;
        case PLAYING:
            // TODO: Start gameplay
            break;
        case COMBAT:
            // TODO: Initialize combat
            break;
        case INVENTORY:
            // TODO: Open inventory
            break;
        case DIALOGUE:
            // TODO: Start dialogue
            break;
        case PAUSED:
            // TODO: Pause game
            break;
        case GAME_OVER:
            // TODO: Handle game over
            break;
    }
}

void GameEngine::StartGame() {
    DebugConsole::LogInfo("Starting new game...");
    SetGameState(PLAYING);
    
    // TODO: Initialize new game state
    // - Reset player stats
    // - Load starting area
    // - Set initial quest
}

void GameEngine::PauseGame() {
    if (current_state == PLAYING) {
        SetGameState(PAUSED);
        DebugConsole::LogInfo("Game paused");
    }
}

void GameEngine::ResumeGame() {
    if (current_state == PAUSED) {
        SetGameState(PLAYING);
        DebugConsole::LogInfo("Game resumed");
    }
}

void GameEngine::EndGame() {
    SetGameState(GAME_OVER);
    DebugConsole::LogInfo("Game ended");
}

void GameEngine::PrintGameStatus() {
    std::cout << "\n=== GAME STATUS ===\n";
    std::cout << "State: " << current_state << "\n";
    std::cout << "Running: " << (is_running ? "Yes" : "No") << "\n";
    std::cout << "Debug Mode: " << (debug_mode ? "On" : "Off") << "\n";
    std::cout << "==================\n\n";
}

void GameEngine::PrintPlayerStats() {
    if (player) {
        player->PrintStats();
    } else {
        std::cout << "No player created yet.\n";
    }
}

void GameEngine::PrintWorldInfo() {
    if (world) {
        // TODO: Implement world info printing
        std::cout << "World: Dark fantasy realm loaded\n";
        std::cout << "TODO: Add detailed world information\n";
    } else {
        std::cout << "No world loaded.\n";
    }
}

} // namespace DarkFantasy
