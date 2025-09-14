#pragma once
#include <vector>
#include <string>
#include <random>
#include <chrono>

namespace DarkFantasy {

struct EnemyTemplate {
    std::string name;
    int health;
    int damage;
    float speed;
    float spawn_weight; // Higher weight = more likely to spawn
    
    EnemyTemplate(const std::string& name, int health, int damage, float speed, float spawn_weight = 1.0f)
        : name(name), health(health), damage(damage), speed(speed), spawn_weight(spawn_weight) {}
};

struct WaveDefinition {
    int wave_number;
    int enemy_count;
    std::vector<EnemyTemplate> available_enemies;
    float spawn_delay; // Seconds between enemy spawns
    std::string wave_description;
    
    WaveDefinition(int wave_num, int enemies, float delay, const std::string& desc = "")
        : wave_number(wave_num), enemy_count(enemies), spawn_delay(delay), wave_description(desc) {}
};

class WaveManager {
public:
    enum WaveState {
        WAITING_TO_START,
        SPAWNING_ENEMIES,
        WAVE_IN_PROGRESS,
        WAVE_COMPLETED,
        ALL_WAVES_COMPLETED
    };

private:
    static const int MAX_WAVES = 10;
    std::vector<WaveDefinition> wave_definitions;
    
    int current_wave;
    WaveState current_state;
    int enemies_spawned_this_wave;
    int enemies_remaining_this_wave;
    
    std::chrono::steady_clock::time_point last_spawn_time;
    std::chrono::steady_clock::time_point wave_start_time;
    std::chrono::steady_clock::time_point wave_completed_time;
    
    mutable std::mt19937 rng;
    mutable std::uniform_real_distribution<float> position_dist;
    
    // Enemy templates for different difficulty levels
    std::vector<EnemyTemplate> basic_enemies;
    std::vector<EnemyTemplate> intermediate_enemies;
    std::vector<EnemyTemplate> advanced_enemies;
    std::vector<EnemyTemplate> elite_enemies;
    
public:
    WaveManager();
    ~WaveManager();
    
    void Initialize();
    void Reset();
    void Update(float delta_time);
    
    // Wave management
    void StartWave();
    void CompleteWave();
    bool ShouldSpawnEnemy() const;
    EnemyTemplate GetNextEnemyToSpawn();
    void NotifyEnemyKilled();
    void NotifyEnemySpawned();
    
    // State queries
    int GetCurrentWave() const { return current_wave; }
    WaveState GetWaveState() const { return current_state; }
    int GetEnemiesRemaining() const { return enemies_remaining_this_wave; }
    int GetEnemiesSpawned() const { return enemies_spawned_this_wave; }
    int getTotalWaves() const { return MAX_WAVES; }
    
    // Wave information
    const WaveDefinition* GetCurrentWaveDefinition() const;
    std::string GetWaveStatusText() const;
    float GetWaveProgress() const; // 0.0 to 1.0
    
    // Spawn position generation
    void GetSpawnPosition(float& x, float& y, float player_x, float player_y) const;
    
private:
    void InitializeEnemyTemplates();
    void InitializeWaveDefinitions();
    void SetupWave(int wave_number, WaveDefinition& wave_def);
    float GetDifficultyMultiplier(int wave) const;
    std::vector<EnemyTemplate> SelectEnemiesForWave(int wave_number) const;
};

} // namespace DarkFantasy
