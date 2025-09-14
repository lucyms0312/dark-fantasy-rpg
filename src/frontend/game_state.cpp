#include "game_state.h"
#include <cmath>
#include <iostream>
#include <algorithm>
#include <sstream>

namespace DarkFantasy {

GameState::GameState() : player_x(400), player_y(300), player_arm_angle(0), player_alive(true),
                        friendly_fire_count(0), game_start_time(std::chrono::steady_clock::now()) {
}

GameState::~GameState() {
}

void GameState::Initialize() {
    // Reset everything
    Reset();
    
    // Initialize wave manager
    wave_manager.Initialize();
    
    // Initialize camera
    camera.Initialize(1280, 720);
    camera.SetPosition(player_x, player_y);
    camera.SetSmoothFactor(5.0f); // Smooth following
    
    // Add some allies (they persist across waves)
    AddNPC(150, 150, NPC::ALLY, "Sir Gareth");
    AddNPC(650, 150, NPC::ALLY, "Lady Evelynn");
    AddNPC(150, 550, NPC::ALLY, "Brother Marcus");
    
    // Welcome message
    AddChatMessage("Welcome to the Dark Fantasy RPG! Survive 10 waves!", 5.0f);
    AddChatMessage("Protect your allies (GREEN) - attacking them will get you executed!", 6.0f);
}

void GameState::Reset() {
    player_x = 400;
    player_y = 300;
    player_arm_angle = 0;
    player_alive = true;
    friendly_fire_count = 0;
    
    npcs.clear();
    chat_messages.clear();
    
    attack_animation = AttackAnimation();
    wave_manager.Reset();
    camera.Reset();
    camera.SetPosition(player_x, player_y);
    game_start_time = std::chrono::steady_clock::now();
}

void GameState::Update(float delta_time) {
    if (!player_alive) return;
    
    // Update attack animation
    attack_animation.Update(delta_time);
    
    // Update camera to follow player
    camera.SetTarget(player_x, player_y);
    camera.Update(delta_time);
    
    // Update wave manager
    wave_manager.Update(delta_time);
    
    // Handle enemy spawning
    if (wave_manager.ShouldSpawnEnemy()) {
        EnemyTemplate enemy_template = wave_manager.GetNextEnemyToSpawn();
        SpawnEnemyFromTemplate(enemy_template);
        wave_manager.NotifyEnemySpawned();
    }
    
    // Clear expired chat messages
    ClearExpiredMessages();
    
    // Update NPCs (AI and movement)
    for (auto& npc : npcs) {
        if (!npc.is_alive) continue;
        
        // Simple AI: enemies slowly move toward player
        if (npc.type == NPC::ENEMY) {
            float dx = player_x - npc.x;
            float dy = player_y - npc.y;
            float distance = sqrt(dx * dx + dy * dy);
            
            if (distance > 30.0f) { // Don't get too close
                npc.x += (dx / distance) * npc.speed * delta_time;
                npc.y += (dy / distance) * npc.speed * delta_time;
            }
        }
    }
    
    // Check for wave completion notifications
    static WaveManager::WaveState last_wave_state = WaveManager::WAITING_TO_START;
    WaveManager::WaveState current_wave_state = wave_manager.GetWaveState();
    
    if (last_wave_state != current_wave_state) {
        if (current_wave_state == WaveManager::SPAWNING_ENEMIES) {
            std::ostringstream ss;
            ss << "Wave " << wave_manager.GetCurrentWave() << " starting! " 
               << (2 + wave_manager.GetCurrentWave() * 2) << " enemies incoming!";
            AddChatMessage(ss.str(), 4.0f, true);
        } else if (current_wave_state == WaveManager::WAVE_COMPLETED) {
            AddChatMessage("Wave completed! Great job!", 3.0f);
        } else if (current_wave_state == WaveManager::ALL_WAVES_COMPLETED) {
            AddChatMessage("VICTORY! You've survived all 10 waves!", 10.0f);
        }
        last_wave_state = current_wave_state;
    }
}

void GameState::KillPlayer() {
    player_alive = false;
    AddChatMessage("YOU HAVE BEEN EXECUTED for attacking your allies!", 10.0f, true);
    AddChatMessage("Game Over - Press R to restart", 10.0f, true);
}

void GameState::PerformAttack() {
    if (attack_animation.is_active || !player_alive) return;
    
    // Calculate attack arc based on current arm angle
    double start_angle = player_arm_angle - M_PI/4; // 45 degrees back
    double end_angle = player_arm_angle + M_PI/4;   // 45 degrees forward
    
    attack_animation.Start(start_angle, end_angle);
    
    // Check for NPCs in attack range
    const float attack_range = 80.0f;
    
    for (auto& npc : npcs) {
        if (!npc.is_alive) continue;
        
        float distance = Distance(player_x, player_y, npc.x, npc.y);
        if (distance <= attack_range) {
            // Check if NPC is within the attack arc
            float angle_to_npc = atan2(npc.y - player_y, npc.x - player_x);
            
            // Normalize angles to compare
            double normalized_start = start_angle;
            double normalized_end = end_angle;
            double normalized_angle = angle_to_npc;
            
            // Simple angle range check (could be improved)
            if (normalized_angle >= normalized_start && normalized_angle <= normalized_end) {
                AttackNPC(&npc);
            }
        }
    }
}

void GameState::AddNPC(float x, float y, NPC::NPCType type, const std::string& name, int health, int damage, float speed) {
    npcs.emplace_back(x, y, type, name, health, damage, speed);
}

void GameState::SpawnEnemyFromTemplate(const EnemyTemplate& enemy_template) {
    float spawn_x, spawn_y;
    wave_manager.GetSpawnPosition(spawn_x, spawn_y, player_x, player_y);
    
    AddNPC(spawn_x, spawn_y, NPC::ENEMY, enemy_template.name, 
           enemy_template.health, enemy_template.damage, enemy_template.speed);
    
    std::ostringstream ss;
    ss << enemy_template.name << " has appeared!";
    AddChatMessage(ss.str(), 2.0f);
}

NPC* GameState::FindNPCAt(float x, float y, float radius) {
    for (auto& npc : npcs) {
        if (!npc.is_alive) continue;
        
        if (Distance(x, y, npc.x, npc.y) <= radius) {
            return &npc;
        }
    }
    return nullptr;
}

void GameState::AttackNPC(NPC* npc) {
    if (!npc || !npc->is_alive) return;
    
    const int damage = 25 + rand() % 26; // 25-50 damage
    npc->health -= damage;
    
    std::ostringstream ss;
    
    if (npc->type == NPC::ALLY) {
        // Friendly fire!
        friendly_fire_count++;
        
        ss << "WARNING: You attacked " << npc->name << "! (" 
           << (MAX_FRIENDLY_FIRE - friendly_fire_count + 1) << " strikes remaining)";
        AddChatMessage(ss.str(), 4.0f, true);
        
        if (friendly_fire_count >= MAX_FRIENDLY_FIRE) {
            KillPlayer();
            return;
        }
        
        HandleFriendlyFire();
    } else if (npc->type == NPC::ENEMY) {
        ss << "You struck " << npc->name << " for " << damage << " damage!";
        AddChatMessage(ss.str(), 2.0f);
    } else {
        ss << "You attacked " << npc->name << " for " << damage << " damage.";
        AddChatMessage(ss.str(), 2.0f);
    }
    
    if (npc->health <= 0) {
        npc->is_alive = false;
        npc->health = 0;
        
        ss.str("");
        ss << npc->name << " has been defeated!";
        AddChatMessage(ss.str(), 3.0f);
        
        // Notify wave manager if this was an enemy
        if (npc->type == NPC::ENEMY) {
            wave_manager.NotifyEnemyKilled();
        }
    }
}

void GameState::HandleFriendlyFire() {
    std::ostringstream ss;
    
    switch (friendly_fire_count) {
        case 1:
            ss << "Your allies look concerned. Stop attacking them!";
            break;
        case 2:
            ss << "Your allies are getting angry. This is your warning!";
            break;
        case 3:
            ss << "Your allies draw their weapons. You're in serious trouble!";
            break;
        case 4:
            ss << "Final Warning! One more strike and you'll be executed!";
            break;
    }
    
    if (!ss.str().empty()) {
        AddChatMessage(ss.str(), 4.0f, true);
    }
}

void GameState::AddChatMessage(const std::string& message, float duration, bool is_warning) {
    chat_messages.emplace_back(message, duration, is_warning);
    
    // Keep only the last 10 messages to prevent memory issues
    if (chat_messages.size() > 10) {
        chat_messages.erase(chat_messages.begin());
    }
}

void GameState::ClearExpiredMessages() {
    auto now = std::chrono::steady_clock::now();
    
    chat_messages.erase(
        std::remove_if(chat_messages.begin(), chat_messages.end(),
            [now](const ChatMessage& msg) {
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - msg.timestamp).count();
                return elapsed > (msg.duration * 1000);
            }),
        chat_messages.end()
    );
}

float GameState::GetGameTime() const {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - game_start_time).count();
    return elapsed / 1000.0f;
}

float GameState::Distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

} // namespace DarkFantasy
