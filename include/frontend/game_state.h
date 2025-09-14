#pragma once
#include <vector>
#include <string>
#include <chrono>
#include "../backend/player.h"
#include "wave_manager.h"
#include "camera.h"

namespace DarkFantasy {

struct NPC {
    enum NPCType {
        ALLY,
        ENEMY,
        NEUTRAL
    };
    
    float x, y;
    NPCType type;
    std::string name;
    int health;
    int max_health;
    int damage;
    float speed;
    bool is_alive;
    
    // Enhanced constructor for wave-based enemies
    NPC(float x, float y, NPCType type, const std::string& name, int health = 100, int damage = 10, float speed = 30.0f) 
        : x(x), y(y), type(type), name(name), health(health), max_health(health), 
          damage(damage), speed(speed), is_alive(true) {}
};

struct ChatMessage {
    std::string text;
    std::chrono::steady_clock::time_point timestamp;
    float duration;
    bool is_warning;
    
    ChatMessage(const std::string& text, float duration = 3.0f, bool is_warning = false)
        : text(text), timestamp(std::chrono::steady_clock::now()), duration(duration), is_warning(is_warning) {}
};

struct AttackAnimation {
    bool is_active;
    double start_angle;
    double end_angle;
    double current_angle;
    float duration;
    float elapsed_time;
    std::chrono::steady_clock::time_point start_time;
    
    AttackAnimation() : is_active(false), start_angle(0), end_angle(0), current_angle(0), 
                       duration(0.3f), elapsed_time(0) {}
    
    void Start(double start_ang, double end_ang) {
        is_active = true;
        start_angle = start_ang;
        end_angle = end_ang;
        current_angle = start_ang;
        elapsed_time = 0;
        start_time = std::chrono::steady_clock::now();
    }
    
    bool Update(float delta_time) {
        if (!is_active) return false;
        
        elapsed_time += delta_time;
        
        if (elapsed_time >= duration) {
            is_active = false;
            return false;
        }
        
        // Ease-out animation
        float progress = elapsed_time / duration;
        float eased_progress = 1.0f - (1.0f - progress) * (1.0f - progress);
        current_angle = start_angle + (end_angle - start_angle) * eased_progress;
        
        return true;
    }
};

class GameState {
private:
    // Player state
    float player_x, player_y;
    double player_arm_angle;
    AttackAnimation attack_animation;
    bool player_alive;
    
    // NPCs
    std::vector<NPC> npcs;
    
    // Wave management
    WaveManager wave_manager;
    
    // Camera system
    Camera camera;
    
    // Friendly fire system
    int friendly_fire_count;
    static const int MAX_FRIENDLY_FIRE = 5;
    
    // Chat system
    std::vector<ChatMessage> chat_messages;
    
    // Game timing
    std::chrono::steady_clock::time_point game_start_time;
    
public:
    GameState();
    ~GameState();
    
    // Initialization
    void Initialize();
    void Reset();
    
    // Update
    void Update(float delta_time);
    
    // Player management
    void SetPlayerPosition(float x, float y) { player_x = x; player_y = y; }
    void GetPlayerPosition(float& x, float& y) const { x = player_x; y = player_y; }
    void SetPlayerArmAngle(double angle) { player_arm_angle = angle; }
    double GetPlayerArmAngle() const { return player_arm_angle; }
    bool IsPlayerAlive() const { return player_alive; }
    void KillPlayer();
    
    // Attack system
    void PerformAttack();
    bool IsAttacking() const { return attack_animation.is_active; }
    const AttackAnimation& GetAttackAnimation() const { return attack_animation; }
    
    // NPC management
    void AddNPC(float x, float y, NPC::NPCType type, const std::string& name, int health = 100, int damage = 10, float speed = 30.0f);
    void SpawnEnemyFromTemplate(const EnemyTemplate& enemy_template);
    const std::vector<NPC>& GetNPCs() const { return npcs; }
    std::vector<NPC>& GetNPCs() { return npcs; }
    NPC* FindNPCAt(float x, float y, float radius = 50.0f);
    
    // Combat system
    void AttackNPC(NPC* npc);
    void HandleFriendlyFire();
    
    // Chat system
    void AddChatMessage(const std::string& message, float duration = 3.0f, bool is_warning = false);
    void ClearExpiredMessages();
    const std::vector<ChatMessage>& GetChatMessages() const { return chat_messages; }
    
    // Wave system
    const WaveManager& GetWaveManager() const { return wave_manager; }
    WaveManager& GetWaveManager() { return wave_manager; }
    
    // Camera system
    const Camera& GetCamera() const { return camera; }
    Camera& GetCamera() { return camera; }
    
    // Friendly fire system
    int GetFriendlyFireCount() const { return friendly_fire_count; }
    void ResetFriendlyFireCount() { friendly_fire_count = 0; }
    
    // Utility
    float GetGameTime() const;
    static float Distance(float x1, float y1, float x2, float y2);
};

} // namespace DarkFantasy
