#include "player.h"
#include <iostream>

namespace DarkFantasy {

Player::Player(const std::string& name, PlayerClass player_class) 
    : name(name), player_class(player_class), level(1), experience(0), experience_to_next_level(100) {
    
    // Initialize stats based on class
    stats.max_health = 100;
    stats.health = stats.max_health;
    stats.max_mana = 50;
    stats.mana = stats.max_mana;
    stats.strength = 10;
    stats.agility = 10;
    stats.intelligence = 10;
    stats.vitality = 10;
    stats.corruption = 0;
    stats.soul_energy = 0;
}

Player::~Player() {
}

void Player::PrintStats() const {
    std::cout << "\n=== PLAYER STATS ===\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Class: " << PlayerClassToString(player_class) << "\n";
    std::cout << "Level: " << level << "\n";
    std::cout << "Health: " << stats.health << "/" << stats.max_health << "\n";
    std::cout << "Mana: " << stats.mana << "/" << stats.max_mana << "\n";
    std::cout << "Corruption: " << stats.corruption << "\n";
    std::cout << "Soul Energy: " << stats.soul_energy << "\n";
    std::cout << "===================\n\n";
}

void Player::PrintInventory() const {
    std::cout << "Inventory: TODO - implement inventory system\n";
}

void Player::PrintAbilities() const {
    std::cout << "Abilities: TODO - implement ability system\n";
}

void Player::PrintCurses() const {
    std::cout << "Curses: TODO - implement curse system\n";
}

// Stub implementations
void Player::TakeDamage(int damage) { (void)damage; }
void Player::Heal(int amount) { (void)amount; }
void Player::RestoreMana(int amount) { (void)amount; }
void Player::GainExperience(int exp) { (void)exp; }
void Player::LevelUp() {}
void Player::GainCorruption(int amount) { (void)amount; }
void Player::LoseCorruption(int amount) { (void)amount; }
void Player::GainSoulEnergy(int amount) { (void)amount; }
bool Player::SpendSoulEnergy(int amount) { (void)amount; return false; }
void Player::LearnDarkAbility(const std::string& ability_name) { (void)ability_name; }
void Player::ApplyCurse(const std::string& curse_name) { (void)curse_name; }
void Player::RemoveCurse(const std::string& curse_name) { (void)curse_name; }
void Player::ApplyBlessing(const std::string& blessing_name) { (void)blessing_name; }
void Player::SetPosition(float x, float y, float z) { (void)x; (void)y; (void)z; }
void Player::Move(float dx, float dy, float dz) { (void)dx; (void)dy; (void)dz; }
void Player::AddItem(std::shared_ptr<Item> item) { (void)item; }
bool Player::RemoveItem(const std::string& item_name) { (void)item_name; return false; }
std::shared_ptr<Item> Player::GetItem(const std::string& item_name) { (void)item_name; return nullptr; }
bool Player::HasAbility(const std::string& ability_name) const { (void)ability_name; return false; }
void Player::UseClassAbility(const std::string& ability_name) { (void)ability_name; }

std::string PlayerClassToString(Player::PlayerClass player_class) {
    switch (player_class) {
        case Player::DEATH_KNIGHT: return "Death Knight";
        case Player::SHADOW_MAGE: return "Shadow Mage";
        case Player::BLOOD_ASSASSIN: return "Blood Assassin";
        case Player::CURSED_WARRIOR: return "Cursed Warrior";
        case Player::NECROMANCER: return "Necromancer";
        default: return "Unknown";
    }
}

} // namespace DarkFantasy
