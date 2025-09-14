# 🗡️ Dark Fantasy RPG

A retro-styled dark fantasy action RPG with wave-based combat, infinite world exploration, and a brutal friendly fire system!

## 🎮 Features

### ✨ **Core Gameplay**
- **Retro Pixel Art Style**: Classic 16-bit inspired graphics with dark fantasy theme
- **Infinite World**: Smooth scrolling camera system with procedural terrain generation  
- **Player Arm/Weapon System**: Your character's arm and sword are always visible and follow your mouse
- **Fluid Combat**: Attack with smooth swing animations and visual weapon trails

### ⚔️ **Wave-Based Combat System**
- **10 Progressive Waves**: Each wave gets harder with more enemies
- **Enemy Scaling**: Wave 1 has 4 enemies, Wave 2 has 6, Wave 3 has 8, etc. (+2 per wave)
- **4 Enemy Tiers**:
  - **Basic (Waves 1-3)**: Goblin Scout, Skeleton Warrior, Dark Wolf, Corrupted Rat
  - **Intermediate (Waves 3-6)**: Orc Marauder, Shadow Wraith, Undead Knight, Blood Hound, Cursed Archer  
  - **Advanced (Waves 6-8)**: Demon Brute, Lich Apprentice, Corrupted Troll, Shadow Assassin, Death Cultist
  - **Elite (Waves 8-10)**: Demon Lord, Arch Lich, Ancient Dragon, Shadow King, Void Walker

### 💀 **Friendly Fire System** 
- **Allied NPCs**: Green characters (Sir Gareth, Lady Evelynn, Brother Marcus) fight alongside you
- **Brutal Consequences**: Attack an ally 5 times and you'll be **EXECUTED**
- **Warning System**: Chat notifications count down your remaining strikes
- **Permadeath**: No second chances - one execution ends your run

### 🌍 **Infinite World Exploration**
- **Seamless Scrolling**: Camera follows the player smoothly across infinite terrain
- **Procedural Stone Tiles**: Endless dark fantasy dungeon floor generation
- **Off-Screen Enemy Spawning**: Enemies spawn around the player in a 360° radius

### 📊 **Advanced UI System**
- **Wave Progress Tracking**: Visual progress bar and enemy counters
- **Real-Time Chat**: Contextual messages for combat, warnings, and story
- **Dynamic HUD**: Wave info, enemy remaining count, friendly fire warnings
- **Victory Screen**: Special celebration for completing all 10 waves

## 🎯 **Controls**

| Input | Action |
|-------|--------|
| **WASD** or **Arrow Keys** | Move your character |
| **Mouse** | Aim your weapon |
| **Left Click** | Attack enemies |
| **R** | Restart game (when dead) |

## 🎨 **Visual Elements**

### **Color Coding**
- 🔵 **Blue**: Your character
- 🟢 **Green**: Allied NPCs (**DO NOT ATTACK!**)
- 🔴 **Red**: Enemy creatures
- 🟡 **Yellow**: Neutral NPCs
- ⚫ **Gray**: Dead characters

### **Effects**
- **Swing Trails**: White arcs show your weapon's path during attacks
- **Health Bars**: Appear above damaged characters
- **Blood Spatters**: Visual feedback for successful hits
- **Magic Auras**: Mystical effects around powerful enemies

## 🚀 **Building & Running**

### Prerequisites
```bash
# Install SDL2 development libraries
sudo pacman -S sdl2 sdl2_image sdl2_ttf cmake
```

### Build Instructions
```bash
cd dark-fantasy-rpg
mkdir build && cd build
cmake ..
make
```

### Run the Game
```bash
./dark-fantasy-rpg-frontend
```

## 🏆 **Victory Condition**
Survive all **10 waves** without getting executed for friendly fire!

## ⚠️ **Game Over Conditions**
1. **Execution**: Attack allied NPCs 5 times
2. **All Waves Complete**: Victory! (Very rare achievement)

## 🛡️ **Survival Tips**
- Keep moving to avoid enemy swarms
- Watch your friendly fire counter carefully  
- Use the infinite world to your advantage - enemies spawn from all directions
- Later waves have much stronger enemies - prepare for intense battles!
- The camera follows you smoothly, so feel free to explore

## 🔧 **Technical Features**
- **SDL2-based Graphics Engine**
- **Smooth Camera System** with world-to-screen coordinate conversion
- **Efficient Culling**: Only visible entities are rendered
- **Dynamic Memory Management**: Enemies and effects are cleaned up automatically
- **Modular Architecture**: Clean separation between frontend/backend systems

---

**Good luck, warrior! The dark realm awaits your blade... but remember - your allies are watching.** ⚔️

*May you survive the 10 waves and achieve ultimate victory!*
