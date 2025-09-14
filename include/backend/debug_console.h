#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <fstream>

namespace DarkFantasy {

class DebugConsole {
public:
    enum LogLevel {
        INFO = 0,
        WARNING = 1,
        ERROR = 2,
        DEBUG = 3
    };

private:
    static std::vector<std::string> log_history;
    static bool log_to_file;
    static std::string log_filename;
    static LogLevel current_log_level;

public:
    static void Initialize(const std::string& filename = "debug.txt");
    static void Log(LogLevel level, const std::string& message);
    static void LogInfo(const std::string& message);
    static void LogWarning(const std::string& message);
    static void LogError(const std::string& message);
    static void LogDebug(const std::string& message);
    
    static void SetLogLevel(LogLevel level);
    static void EnableFileLogging(bool enable);
    static void PrintHistory();
    static void ClearHistory();
    
    // Dark fantasy themed logging functions
    static void LogCombat(const std::string& message);
    static void LogQuest(const std::string& message);
    static void LogMagic(const std::string& message);
};

} // namespace DarkFantasy
