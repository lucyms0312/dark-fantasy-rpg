#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include "game_engine.h"
#include "debug_console.h"

using namespace DarkFantasy;

void PrintWelcomeMessage() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                           DARK FANTASY RPG                                  ║\n";
    std::cout << "║                        Backend Debug Console                                 ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
    std::cout << "Welcome to the shadows... Your journey into darkness begins.\n";
    std::cout << "\n";
    std::cout << "Available Commands:\n";
    std::cout << "  start    - Start the game\n";
    std::cout << "  status   - Show game status\n";
    std::cout << "  player   - Show player stats\n";
    std::cout << "  world    - Show world information\n";
    std::cout << "  debug    - Toggle debug mode\n";
    std::cout << "  help     - Show this help message\n";
    std::cout << "  quit     - Exit the game\n";
    std::cout << "\n";
}

void ProcessCommand(GameEngine& engine, const std::string& command) {
    if (command == "start") {
        DebugConsole::LogInfo("Starting new game...");
        engine.StartGame();
        std::cout << "Game started! Type 'status' to see current state.\n";
    }
    else if (command == "status") {
        engine.PrintGameStatus();
    }
    else if (command == "player") {
        engine.PrintPlayerStats();
    }
    else if (command == "world") {
        engine.PrintWorldInfo();
    }
    else if (command == "debug") {
        engine.ToggleDebugMode();
        std::cout << "Debug mode: " << (engine.IsDebugMode() ? "ON" : "OFF") << "\n";
        DebugConsole::LogDebug("Debug mode toggled");
    }
    else if (command == "help") {
        PrintWelcomeMessage();
    }
    else if (command == "quit") {
        DebugConsole::LogInfo("Shutting down game...");
        engine.Stop();
        std::cout << "The darkness consumes all... Goodbye.\n";
    }
    else if (command == "log") {
        DebugConsole::PrintHistory();
    }
    else if (!command.empty()) {
        std::cout << "Unknown command: '" << command << "'. Type 'help' for available commands.\n";
        DebugConsole::LogWarning("Unknown command entered: " + command);
    }
}

int main() {
    // Initialize debug console
    DebugConsole::Initialize();
    DebugConsole::EnableFileLogging(true);
    DebugConsole::SetLogLevel(DebugConsole::LogLevel::DEBUG);
    
    DebugConsole::LogInfo("=== Dark Fantasy RPG Backend Started ===");
    
    // Create and initialize game engine
    GameEngine engine;
    
    if (!engine.Initialize()) {
        DebugConsole::LogError("Failed to initialize game engine");
        std::cerr << "Failed to initialize game engine. Check debug.txt for details.\n";
        return -1;
    }
    
    PrintWelcomeMessage();
    
    // Main game loop for backend debugging
    std::string command;
    auto last_time = std::chrono::high_resolution_clock::now();
    
    while (engine.IsRunning()) {
        // Calculate delta time
        auto current_time = std::chrono::high_resolution_clock::now();
        float delta_time = std::chrono::duration<float>(current_time - last_time).count();
        last_time = current_time;
        
        // Update game logic
        engine.Update(delta_time);
        
        // Handle user input (non-blocking for this demo)
        std::cout << "> ";
        std::getline(std::cin, command);
        
        ProcessCommand(engine, command);
        
        // Small delay to prevent excessive CPU usage
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
    }
    
    // Cleanup
    engine.Shutdown();
    DebugConsole::LogInfo("=== Dark Fantasy RPG Backend Shutdown ===");
    
    return 0;
}
