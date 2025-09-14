#pragma once
#include <string>
#include <vector>
#include <map>
#include <memory>

namespace DarkFantasy {

class Item; // Forward declaration

class Player {
public:
    enum PlayerClass {
        DEATH_KNIGHT,
        SHADOW_MAGE,
        BLOOD_ASSASSIN,
        CURSED_WARRIOR,
        NECROMANCER
    };

    struct Stats {
        int health;
        int max_health;
        int mana;
        int max_mana;
        int strength;
        int agility;
        int intelligence;
        int vitality;
        int corruption; // Dark fantasy element - affects certain abilities
        int soul_energy; // Currency for dark magic
    };

    struct Position {
        float x, y, z;
        Position(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
    };

private:
    std::string name;
    PlayerClass player_class;
    int level;
    int experience;
    int experience_to_next_level;
    Stats stats;
    Position position;
    
    // Dark fantasy inventory system
    std::vector<std::shared_ptr<Item>> inventory;
    std::map<std::string, int> dark_abilities; // Ability name -> level
    std::vector<std::string> curses; // Active curses affecting the player
    std::vector<std::string> blessings; // Active blessings (rare in dark fantasy)

public:
    Player(const std::string& name, PlayerClass player_class);
    ~Player();

    // Basic getters
    const std::string& GetName() const { return name; }
    PlayerClass GetClass() const { return player_class; }
    int GetLevel() const { return level; }
    int GetExperience() const { return experience; }
    const Stats& GetStats() const { return stats; }
    const Position& GetPosition() const { return position; }

    // Stat management
    void TakeDamage(int damage);
    void Heal(int amount);
    void RestoreMana(int amount);
    void GainExperience(int exp);
    void LevelUp();

    // Dark fantasy specific functions
    void GainCorruption(int amount);
    void LoseCorruption(int amount);
    void GainSoulEnergy(int amount);
    bool SpendSoulEnergy(int amount);
    
    // Abilities and curses
    void LearnDarkAbility(const std::string& ability_name);
    void ApplyCurse(const std::string& curse_name);
    void RemoveCurse(const std::string& curse_name);
    void ApplyBlessing(const std::string& blessing_name);
    
    // Movement
    void SetPosition(float x, float y, float z);
    void Move(float dx, float dy, float dz);
    
    // Inventory
    void AddItem(std::shared_ptr<Item> item);
    bool RemoveItem(const std::string& item_name);
    std::shared_ptr<Item> GetItem(const std::string& item_name);
    
    // Status checks
    bool IsAlive() const { return stats.health > 0; }
    bool IsCursed() const { return !curses.empty(); }
    bool HasAbility(const std::string& ability_name) const;
    
    // Debug/Display functions for terminal output
    void PrintStats() const;
    void PrintInventory() const;
    void PrintAbilities() const;
    void PrintCurses() const;
    
    // Class-specific abilities - TODO: Implement specific abilities for each class
    void UseClassAbility(const std::string& ability_name);
    
    // Save/Load - TODO: Implement save system
    // void SaveToFile(const std::string& filename) const;
    // void LoadFromFile(const std::string& filename);
};

std::string PlayerClassToString(Player::PlayerClass player_class);

} // namespace DarkFantasy
