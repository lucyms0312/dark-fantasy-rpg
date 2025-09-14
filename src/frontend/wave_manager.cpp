#include "wave_manager.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace DarkFantasy {

WaveManager::WaveManager() 
    : current_wave(1), current_state(WAITING_TO_START), enemies_spawned_this_wave(0), 
      enemies_remaining_this_wave(0), rng(std::chrono::steady_clock::now().time_since_epoch().count()),
      position_dist(0.0f, 1.0f) {
}

WaveManager::~WaveManager() {
}

void WaveManager::Initialize() {
    InitializeEnemyTemplates();
    InitializeWaveDefinitions();
    Reset();
}

void WaveManager::Reset() {
    current_wave = 1;
    current_state = WAITING_TO_START;
    enemies_spawned_this_wave = 0;
    enemies_remaining_this_wave = 0;
    
    wave_start_time = std::chrono::steady_clock::now();
    last_spawn_time = wave_start_time;
    wave_completed_time = wave_start_time;
}

void WaveManager::Update(float delta_time) {
    auto now = std::chrono::steady_clock::now();
    
    switch (current_state) {
        case WAITING_TO_START:
            // Auto-start first wave after a brief delay
            if (std::chrono::duration_cast<std::chrono::seconds>(now - wave_start_time).count() >= 2) {
                StartWave();
            }
            break;
            
        case SPAWNING_ENEMIES:
            // Continue spawning enemies at intervals - spawn signal will be picked up by GameState
            if (ShouldSpawnEnemy() && enemies_spawned_this_wave < GetCurrentWaveDefinition()->enemy_count) {
                // Don't increment counters here - let GameState do it when it actually spawns
            }
            
            // If all enemies are spawned, move to wave in progress
            if (enemies_spawned_this_wave >= GetCurrentWaveDefinition()->enemy_count) {
                current_state = WAVE_IN_PROGRESS;
            }
            break;
            
        case WAVE_IN_PROGRESS:
            // Wait for all enemies to be killed
            if (enemies_remaining_this_wave <= 0) {
                CompleteWave();
            }
            break;
            
        case WAVE_COMPLETED:
            // Wait a bit before starting next wave
            if (std::chrono::duration_cast<std::chrono::seconds>(now - wave_completed_time).count() >= 3) {
                if (current_wave < MAX_WAVES) {
                    current_wave++;
                    StartWave();
                } else {
                    current_state = ALL_WAVES_COMPLETED;
                }
            }
            break;
            
        case ALL_WAVES_COMPLETED:
            // Game completed!
            break;
    }
}

void WaveManager::StartWave() {
    current_state = SPAWNING_ENEMIES;
    enemies_spawned_this_wave = 0;
    enemies_remaining_this_wave = 0;
    
    wave_start_time = std::chrono::steady_clock::now();
    last_spawn_time = wave_start_time;
    
    std::cout << "Starting Wave " << current_wave << "!" << std::endl;
}

void WaveManager::CompleteWave() {
    current_state = WAVE_COMPLETED;
    wave_completed_time = std::chrono::steady_clock::now();
    
    std::cout << "Wave " << current_wave << " completed!" << std::endl;
}

bool WaveManager::ShouldSpawnEnemy() const {
    if (current_state != SPAWNING_ENEMIES) return false;
    
    const WaveDefinition* wave_def = GetCurrentWaveDefinition();
    if (!wave_def) return false;
    
    auto now = std::chrono::steady_clock::now();
    auto time_since_last_spawn = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_spawn_time).count() / 1000.0f;
    
    return time_since_last_spawn >= wave_def->spawn_delay;
}

EnemyTemplate WaveManager::GetNextEnemyToSpawn() {
    const WaveDefinition* wave_def = GetCurrentWaveDefinition();
    if (!wave_def || wave_def->available_enemies.empty()) {
        return EnemyTemplate("Basic Goblin", 50, 10, 30.0f);
    }
    
    // Weighted random selection
    float total_weight = 0.0f;
    for (const auto& enemy : wave_def->available_enemies) {
        total_weight += enemy.spawn_weight;
    }
    
    float random_value = position_dist(rng) * total_weight;
    float current_weight = 0.0f;
    
    for (const auto& enemy : wave_def->available_enemies) {
        current_weight += enemy.spawn_weight;
        if (random_value <= current_weight) {
            return enemy;
        }
    }
    
    return wave_def->available_enemies.back();
}

void WaveManager::NotifyEnemyKilled() {
    if (enemies_remaining_this_wave > 0) {
        enemies_remaining_this_wave--;
    }
}

void WaveManager::NotifyEnemySpawned() {
    enemies_spawned_this_wave++;
    enemies_remaining_this_wave++;
    last_spawn_time = std::chrono::steady_clock::now();
}

const WaveDefinition* WaveManager::GetCurrentWaveDefinition() const {
    if (current_wave <= 0 || current_wave > (int)wave_definitions.size()) {
        return nullptr;
    }
    return &wave_definitions[current_wave - 1];
}

std::string WaveManager::GetWaveStatusText() const {
    std::ostringstream ss;
    
    switch (current_state) {
        case WAITING_TO_START:
            ss << "Preparing for Wave " << current_wave;
            break;
        case SPAWNING_ENEMIES:
            ss << "Wave " << current_wave << " - Spawning Enemies (" 
               << enemies_spawned_this_wave << "/" << GetCurrentWaveDefinition()->enemy_count << ")";
            break;
        case WAVE_IN_PROGRESS:
            ss << "Wave " << current_wave << " - Enemies Remaining: " << enemies_remaining_this_wave;
            break;
        case WAVE_COMPLETED:
            ss << "Wave " << current_wave << " Complete! Next wave starting soon...";
            break;
        case ALL_WAVES_COMPLETED:
            ss << "All Waves Completed! Victory!";
            break;
    }
    
    return ss.str();
}

float WaveManager::GetWaveProgress() const {
    const WaveDefinition* wave_def = GetCurrentWaveDefinition();
    if (!wave_def) return 0.0f;
    
    if (current_state == SPAWNING_ENEMIES || current_state == WAVE_IN_PROGRESS) {
        int enemies_killed = enemies_spawned_this_wave - enemies_remaining_this_wave;
        return (float)enemies_killed / (float)wave_def->enemy_count;
    }
    
    return (current_state == WAVE_COMPLETED) ? 1.0f : 0.0f;
}

void WaveManager::GetSpawnPosition(float& x, float& y, float player_x, float player_y) const {
    // Spawn enemies in a circle around the player, but outside visible range
    float spawn_radius = 600.0f + (position_dist(rng) * 200.0f); // 600-800 pixels from player
    float angle = position_dist(rng) * 2.0f * M_PI;
    
    x = player_x + spawn_radius * cos(angle);
    y = player_y + spawn_radius * sin(angle);
}

void WaveManager::InitializeEnemyTemplates() {
    // Basic enemies (waves 1-3)
    basic_enemies = {
        EnemyTemplate("Goblin Scout", 40, 8, 25.0f, 3.0f),
        EnemyTemplate("Skeleton Warrior", 60, 12, 20.0f, 2.0f),
        EnemyTemplate("Dark Wolf", 50, 10, 35.0f, 2.0f),
        EnemyTemplate("Corrupted Rat", 30, 6, 40.0f, 1.5f)
    };
    
    // Intermediate enemies (waves 3-6)
    intermediate_enemies = {
        EnemyTemplate("Orc Marauder", 80, 15, 22.0f, 2.5f),
        EnemyTemplate("Shadow Wraith", 70, 18, 28.0f, 2.0f),
        EnemyTemplate("Undead Knight", 100, 20, 18.0f, 1.5f),
        EnemyTemplate("Blood Hound", 65, 14, 32.0f, 2.0f),
        EnemyTemplate("Cursed Archer", 55, 22, 15.0f, 1.0f)
    };
    
    // Advanced enemies (waves 6-8)
    advanced_enemies = {
        EnemyTemplate("Demon Brute", 120, 25, 20.0f, 2.0f),
        EnemyTemplate("Lich Apprentice", 90, 30, 25.0f, 1.5f),
        EnemyTemplate("Corrupted Troll", 150, 28, 15.0f, 1.0f),
        EnemyTemplate("Shadow Assassin", 80, 35, 35.0f, 1.5f),
        EnemyTemplate("Death Cultist", 75, 24, 22.0f, 2.0f)
    };
    
    // Elite enemies (waves 8-10)
    elite_enemies = {
        EnemyTemplate("Demon Lord", 200, 40, 18.0f, 1.0f),
        EnemyTemplate("Arch Lich", 160, 45, 20.0f, 0.8f),
        EnemyTemplate("Ancient Dragon", 250, 50, 12.0f, 0.5f),
        EnemyTemplate("Shadow King", 180, 42, 25.0f, 0.8f),
        EnemyTemplate("Void Walker", 140, 48, 30.0f, 1.2f)
    };
}

void WaveManager::InitializeWaveDefinitions() {
    wave_definitions.clear();
    
    for (int wave = 1; wave <= MAX_WAVES; ++wave) {
        int enemy_count = 2 + (wave * 2); // Wave 1: 4, Wave 2: 6, Wave 3: 8, etc.
        float spawn_delay = std::max(0.5f, 2.0f - (wave * 0.1f)); // Faster spawning in later waves
        
        std::ostringstream desc;
        desc << "Wave " << wave << " of " << MAX_WAVES;
        if (wave <= 3) desc << " - Basic enemies";
        else if (wave <= 6) desc << " - Intermediate foes";
        else if (wave <= 8) desc << " - Advanced threats";
        else desc << " - Elite enemies";
        
        WaveDefinition wave_def(wave, enemy_count, spawn_delay, desc.str());
        SetupWave(wave, wave_def);
        
        wave_definitions.push_back(wave_def);
    }
}

void WaveManager::SetupWave(int wave_number, WaveDefinition& wave_def) {
    std::vector<EnemyTemplate> selected_enemies;
    float difficulty_multiplier = GetDifficultyMultiplier(wave_number);
    
    // Select appropriate enemies based on wave number
    if (wave_number <= 3) {
        // Basic waves - mostly basic enemies
        selected_enemies = basic_enemies;
        if (wave_number == 3) {
            // Add some intermediate enemies
            selected_enemies.insert(selected_enemies.end(), 
                                  intermediate_enemies.begin(), intermediate_enemies.begin() + 2);
        }
    } else if (wave_number <= 6) {
        // Intermediate waves
        selected_enemies = intermediate_enemies;
        if (wave_number >= 4) {
            // Keep some basic enemies but reduce their weight
            for (auto& enemy : basic_enemies) {
                enemy.spawn_weight *= 0.5f;
                selected_enemies.push_back(enemy);
            }
        }
        if (wave_number == 6) {
            // Add some advanced enemies
            selected_enemies.insert(selected_enemies.end(),
                                  advanced_enemies.begin(), advanced_enemies.begin() + 2);
        }
    } else if (wave_number <= 8) {
        // Advanced waves
        selected_enemies = advanced_enemies;
        // Keep some intermediate enemies
        for (auto& enemy : intermediate_enemies) {
            enemy.spawn_weight *= 0.6f;
            selected_enemies.push_back(enemy);
        }
        if (wave_number == 8) {
            // Add some elite enemies
            selected_enemies.insert(selected_enemies.end(),
                                  elite_enemies.begin(), elite_enemies.begin() + 2);
        }
    } else {
        // Elite waves (9-10)
        selected_enemies = elite_enemies;
        // Keep some advanced enemies
        for (auto& enemy : advanced_enemies) {
            enemy.spawn_weight *= 0.4f;
            selected_enemies.push_back(enemy);
        }
    }
    
    // Apply difficulty scaling
    for (auto& enemy : selected_enemies) {
        enemy.health = (int)(enemy.health * difficulty_multiplier);
        enemy.damage = (int)(enemy.damage * difficulty_multiplier);
        enemy.speed *= (1.0f + (wave_number - 1) * 0.05f); // Slight speed increase per wave
    }
    
    wave_def.available_enemies = selected_enemies;
}

float WaveManager::GetDifficultyMultiplier(int wave) const {
    // Gradual difficulty increase: 1.0 for wave 1, up to 2.0 for wave 10
    return 1.0f + (wave - 1) * 0.11f;
}

} // namespace DarkFantasy
