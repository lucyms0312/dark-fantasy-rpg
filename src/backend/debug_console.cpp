#include "debug_console.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

namespace DarkFantasy {

// Static member definitions
std::vector<std::string> DebugConsole::log_history;
bool DebugConsole::log_to_file = false;
std::string DebugConsole::log_filename = "debug.txt";
DebugConsole::LogLevel DebugConsole::current_log_level = DebugConsole::LogLevel::INFO;

void DebugConsole::Initialize(const std::string& filename) {
    log_filename = filename;
    log_history.clear();
    LogInfo("Debug console initialized");
}

void DebugConsole::Log(LogLevel level, const std::string& message) {
    if (level > current_log_level) return;
    
    // Get timestamp
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    
    std::ostringstream timestamp;
    timestamp << std::put_time(&tm, "[%H:%M:%S]");
    
    // Create log entry
    std::string level_str;
    switch (level) {
        case INFO: level_str = "INFO"; break;
        case WARNING: level_str = "WARN"; break;
        case ERROR: level_str = "ERROR"; break;
        case DEBUG: level_str = "DEBUG"; break;
    }
    
    std::string log_entry = timestamp.str() + " [" + level_str + "] " + message;
    log_history.push_back(log_entry);
    
    // Print to console
    std::cout << log_entry << std::endl;
    
    // Write to file if enabled
    if (log_to_file) {
        std::ofstream file(log_filename, std::ios::app);
        if (file.is_open()) {
            file << log_entry << std::endl;
            file.close();
        }
    }
}

void DebugConsole::LogInfo(const std::string& message) {
    Log(INFO, message);
}

void DebugConsole::LogWarning(const std::string& message) {
    Log(WARNING, message);
}

void DebugConsole::LogError(const std::string& message) {
    Log(ERROR, message);
}

void DebugConsole::LogDebug(const std::string& message) {
    Log(DEBUG, message);
}

void DebugConsole::SetLogLevel(LogLevel level) {
    current_log_level = level;
}

void DebugConsole::EnableFileLogging(bool enable) {
    log_to_file = enable;
}

void DebugConsole::PrintHistory() {
    std::cout << "\n=== Debug Log History ===\n";
    for (const auto& entry : log_history) {
        std::cout << entry << std::endl;
    }
    std::cout << "========================\n";
}

void DebugConsole::ClearHistory() {
    log_history.clear();
    LogInfo("Log history cleared");
}

void DebugConsole::LogCombat(const std::string& message) {
    Log(INFO, "[COMBAT] " + message);
}

void DebugConsole::LogQuest(const std::string& message) {
    Log(INFO, "[QUEST] " + message);
}

void DebugConsole::LogMagic(const std::string& message) {
    Log(INFO, "[MAGIC] " + message);
}

} // namespace DarkFantasy
