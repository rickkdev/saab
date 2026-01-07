# SAAB - Game Design Specification

> **Surviving the Abyss: A Barbarian's Descent**
> Hardcore Isometric Tactical Dungeon Crawler

---

## Table of Contents

1. [Core Philosophy](#1-core-philosophy)
2. [Technical Architecture](#2-technical-architecture)
3. [Game Loop & Flow](#3-game-loop--flow)
4. [Combat System](#4-combat-system)
5. [Character System](#5-character-system)
6. [Enemy Design](#6-enemy-design)
7. [Dungeon Structure](#7-dungeon-structure)
8. [Items & Equipment](#8-items--equipment)
9. [Hub / City](#9-hub--city)
10. [Persistence & Permadeath](#10-persistence--permadeath)
11. [Audio & Visual Design](#11-audio--visual-design)
12. [Development Roadmap](#12-development-roadmap)

---

## 1. Core Philosophy

### 1.1 Design Pillars

| Pillar | Description |
|--------|-------------|
| **Mastery over Power** | Progression comes from player skill and knowledge, not stat inflation |
| **Commitment & Consequence** | Every action has weight; mistakes are punishing |
| **Authored Experience** | Handcrafted encounters designed for learning and mastery |
| **Fair but Brutal** | Death is always the player's fault; every attack is telegraphed |
| **One Life, Infinite Attempts** | Permadeath creates stakes; knowledge persists across runs |

### 1.2 What This Game Is NOT

- NOT a power fantasy
- NOT a loot-driven ARPG
- NOT procedurally generated
- NOT balanced for casual play
- NOT multiplayer

### 1.3 Inspirations

| Source | What We Take |
|--------|--------------|
| Dark Souls | Stamina combat, commitment, learning enemies |
| Sekiro | Posture/stagger system, perfect timing rewards |
| Diablo 2 | Isometric camera, atmosphere, dungeon feel |
| Manhwa "Surviving the Game as a Barbarian" | Tone, survival mentality, dungeon society |
| Spelunky | Knowledge as progression, permadeath fairness |

---

## 2. Technical Architecture

### 2.1 Technology Stack

```
Language:       C++20
Build System:   CMake 3.20+
Windowing:      SDL3
Graphics:       OpenGL 4.5 (forward-compatible, eventually Vulkan)
Math:           glm
ECS:            EnTT
Audio:          miniaudio
UI:             Dear ImGui (debug) + custom game UI
Physics:        Custom 2D (no physics engine needed)
Serialization:  nlohmann/json or custom binary
```

### 2.2 Core Engine Modules

```
┌─────────────────────────────────────────────────────────────┐
│                        Application                          │
├─────────────────────────────────────────────────────────────┤
│  Game State Manager  │  Scene Manager  │  Asset Manager     │
├─────────────────────────────────────────────────────────────┤
│  Combat System  │  AI System  │  Animation  │  Telegraph    │
├─────────────────────────────────────────────────────────────┤
│  Input System  │  Renderer  │  Audio  │  Physics/Collision  │
├─────────────────────────────────────────────────────────────┤
│  ECS (EnTT)  │  Event Bus  │  Timer/Scheduler               │
├─────────────────────────────────────────────────────────────┤
│                     Platform Layer (SDL3)                   │
└─────────────────────────────────────────────────────────────┘
```

### 2.3 Directory Structure

```
saab/
├── docs/
│   ├── GAME_DESIGN_SPEC.md
│   └── TECHNICAL_SPEC.md
├── src/
│   ├── main.cpp
│   ├── core/
│   │   ├── Application.hpp/cpp
│   │   ├── GameLoop.hpp/cpp
│   │   ├── Timer.hpp/cpp
│   │   └── Types.hpp
│   ├── ecs/
│   │   ├── Components.hpp
│   │   ├── Systems.hpp
│   │   └── Events.hpp
│   ├── input/
│   │   ├── InputManager.hpp/cpp
│   │   ├── InputMapping.hpp/cpp
│   │   └── InputBuffer.hpp/cpp
│   ├── render/
│   │   ├── Renderer.hpp/cpp
│   │   ├── SpriteRenderer.hpp/cpp
│   │   ├── Camera.hpp/cpp
│   │   └── IsometricUtils.hpp/cpp
│   ├── combat/
│   │   ├── CombatSystem.hpp/cpp
│   │   ├── StaminaSystem.hpp/cpp
│   │   ├── PostureSystem.hpp/cpp
│   │   ├── HitboxSystem.hpp/cpp
│   │   └── DamageCalculation.hpp/cpp
│   ├── animation/
│   │   ├── AnimationController.hpp/cpp
│   │   ├── AnimationState.hpp/cpp
│   │   └── Telegraph.hpp/cpp
│   ├── ai/
│   │   ├── AIController.hpp/cpp
│   │   ├── BehaviorTree.hpp/cpp
│   │   └── PatternExecutor.hpp/cpp
│   ├── world/
│   │   ├── Room.hpp/cpp
│   │   ├── Dungeon.hpp/cpp
│   │   └── Encounter.hpp/cpp
│   ├── entity/
│   │   ├── Player.hpp/cpp
│   │   ├── Enemy.hpp/cpp
│   │   └── NPC.hpp/cpp
│   ├── items/
│   │   ├── Item.hpp/cpp
│   │   ├── Weapon.hpp/cpp
│   │   ├── Armor.hpp/cpp
│   │   └── Consumable.hpp/cpp
│   ├── ui/
│   │   ├── HUD.hpp/cpp
│   │   ├── Menu.hpp/cpp
│   │   └── DebugOverlay.hpp/cpp
│   ├── audio/
│   │   ├── AudioManager.hpp/cpp
│   │   └── SoundCue.hpp/cpp
│   └── save/
│       ├── SaveManager.hpp/cpp
│       └── WorldState.hpp/cpp
├── assets/
│   ├── sprites/
│   ├── audio/
│   ├── data/
│   │   ├── enemies/
│   │   ├── items/
│   │   ├── rooms/
│   │   └── encounters/
│   └── shaders/
├── tests/
│   ├── combat_tests.cpp
│   └── replay_tests.cpp
├── tools/
│   └── encounter_editor/
├── CMakeLists.txt
└── README.md
```

### 2.4 Deterministic Game Loop

```cpp
// Fixed timestep with interpolation
constexpr double TICK_RATE = 60.0;
constexpr double TICK_DELTA = 1.0 / TICK_RATE;

while (running) {
    double currentTime = getTime();
    accumulator += currentTime - lastTime;
    lastTime = currentTime;

    // Process input once per frame
    inputManager.poll();

    // Fixed update (deterministic)
    while (accumulator >= TICK_DELTA) {
        uint64_t tick = gameState.currentTick;

        // Capture input state for this tick
        InputSnapshot input = inputManager.snapshot();

        // Run all systems deterministically
        update(tick, input, TICK_DELTA);

        gameState.currentTick++;
        accumulator -= TICK_DELTA;
    }

    // Render with interpolation
    double alpha = accumulator / TICK_DELTA;
    render(alpha);
}
```

### 2.5 Frame Data Units

All combat timing uses **frames** at 60 FPS as the base unit:

| Frames | Milliseconds | Common Use |
|--------|--------------|------------|
| 1 | 16.67 | Minimum reaction unit |
| 6 | 100 | Fast attack startup |
| 12 | 200 | Standard light attack |
| 18 | 300 | Heavy attack startup |
| 30 | 500 | Major telegraph |
| 60 | 1000 | Full second (slow attack) |

---

## 3. Game Loop & Flow

### 3.1 Meta Loop

```
┌─────────────────────────────────────────────────────────────┐
│                      MAIN MENU                              │
│  • New Game (creates new character)                         │
│  • Continue (loads existing character if alive)             │
│  • Legacy (view unlocked shortcuts, recipes)                │
│  • Settings                                                 │
│  • Quit                                                     │
└─────────────────────────┬───────────────────────────────────┘
                          │
                          ▼
┌─────────────────────────────────────────────────────────────┐
│                    CHARACTER CREATION                       │
│  • Choose starting class (affects starting gear only)       │
│  • Name character                                           │
│  • Confirm (THIS IS YOUR ONE LIFE)                         │
└─────────────────────────┬───────────────────────────────────┘
                          │
                          ▼
┌─────────────────────────────────────────────────────────────┐
│                         HUB CITY                            │
│  • Prepare equipment                                        │
│  • Repair gear                                              │
│  • Craft consumables                                        │
│  • Train (practice moves)                                   │
│  • Enter dungeon                                            │
└─────────────────────────┬───────────────────────────────────┘
                          │
                          ▼
┌─────────────────────────────────────────────────────────────┐
│                      DUNGEON DELVE                          │
│                                                             │
│   ┌─────────┐    ┌─────────┐    ┌─────────┐                │
│   │  Room   │───▶│ Combat  │───▶│ Victory │                │
│   │  Enter  │    │         │    │  /Loot  │                │
│   └─────────┘    └────┬────┘    └────┬────┘                │
│                       │              │                      │
│                       ▼              ▼                      │
│                  ┌─────────┐   ┌──────────┐                │
│                  │  DEATH  │   │  Deeper  │                │
│                  │(permadeath)│ │  Descent │                │
│                  └────┬────┘   └──────────┘                │
│                       │                                     │
└───────────────────────┼─────────────────────────────────────┘
                        │
                        ▼
              ┌─────────────────┐
              │   GAME OVER     │
              │ Legacy Updated  │
              │ Return to Menu  │
              └─────────────────┘
```

### 3.2 Session Flow

1. **Hub Phase** (2-5 minutes max)
   - Check equipment durability
   - Craft/buy consumables
   - Select loadout
   - Enter dungeon via gate/elevator

2. **Exploration Phase**
   - Navigate known/unknown rooms
   - Manage resources (torch, noise level)
   - Avoid/engage encounters by choice
   - Find shortcuts, secrets

3. **Combat Phase**
   - Triggered by room entry or enemy detection
   - Doors may lock until cleared
   - Enemies follow designed patterns
   - Victory grants progress, loot, or keys

4. **Retreat or Death**
   - Retreat costs resources (consumables to escape)
   - Death is permanent - character deleted
   - World state persists (shortcuts, bosses killed)

---

## 4. Combat System

### 4.1 Stamina System

```
┌─────────────────────────────────────────────────────────────┐
│ STAMINA BAR                                                 │
│ ████████████████████░░░░░░░░░░  (70/100)                   │
│                                                             │
│ Actions consume stamina:                                    │
│   • Light Attack:    15 stamina                            │
│   • Heavy Attack:    30 stamina                            │
│   • Dodge Roll:      25 stamina                            │
│   • Block (per hit): 10-30 stamina (based on attack)       │
│   • Sprint:          5 stamina/second                      │
│                                                             │
│ Recovery:                                                   │
│   • Idle:            20 stamina/second                     │
│   • Walking:         10 stamina/second                     │
│   • After exhaustion: 2 second delay before recovery       │
│                                                             │
│ At 0 stamina:                                               │
│   • Cannot attack, dodge, or block                         │
│   • Movement speed halved                                  │
│   • Vulnerable state for 2 seconds                         │
└─────────────────────────────────────────────────────────────┘
```

### 4.2 Posture/Stagger System

Every entity has a **Posture** meter alongside HP:

```
┌─────────────────────────────────────────────────────────────┐
│ POSTURE SYSTEM                                              │
│                                                             │
│ Enemy HP:      ████████████████████  (100%)                │
│ Enemy Posture: ████████████░░░░░░░░  (60% to break)        │
│                                                             │
│ Building Posture Damage:                                    │
│   • Blocked attacks build posture on blocker               │
│   • Hitting enemies during their attacks = 2x posture      │
│   • Perfect parry = massive posture damage                 │
│   • Posture recovers slowly when not taking hits           │
│                                                             │
│ Posture Break (100%):                                       │
│   • Entity enters STAGGERED state                          │
│   • Duration: 60-90 frames (1-1.5 seconds)                 │
│   • All attacks are criticals during stagger               │
│   • Posture resets after stagger ends                      │
│                                                             │
│ Strategic Implications:                                     │
│   • Aggressive play rewards posture breaks                 │
│   • Passive play = enemy posture recovers                  │
│   • High-posture enemies require sustained pressure        │
└─────────────────────────────────────────────────────────────┘
```

### 4.3 Attack Anatomy

Every attack has these phases:

```
|----STARTUP----|----ACTIVE----|----RECOVERY----|
     (wind-up)      (hitbox)       (cooldown)

Example: Overhead Swing
┌───────────────────────────────────────────────────────────┐
│ Frame    0----6----12---18---24---30---36---42---48---54  │
│          |         |         |         |         |        │
│ Phase    [STARTUP ][ACTIVE  ][RECOVERY               ]    │
│          [CANCEL  ][COMMIT  ][VULNERABLE             ]    │
│                                                           │
│ Startup (0-12):                                           │
│   • Animation telegraph (weapon raised)                   │
│   • Can be cancelled by dodge (costs stamina)            │
│   • Enemy can interrupt                                   │
│                                                           │
│ Active (12-24):                                           │
│   • Hitbox is live                                        │
│   • FULLY COMMITTED - no cancelling                      │
│   • Super armor on some attacks                          │
│                                                           │
│ Recovery (24-54):                                         │
│   • Hitbox gone                                           │
│   • Cannot act                                            │
│   • Vulnerable to counter-attack                         │
└───────────────────────────────────────────────────────────┘
```

### 4.4 Damage & Defense

```
Damage Calculation:

  Raw Damage = Weapon Base + (Strength * Scaling)

  Mitigation:
    • Armor reduces flat damage (up to cap)
    • Block reduces % damage but costs stamina
    • Dodge grants i-frames (8-12 frames typically)

  Final Damage = Raw - Armor Reduction

  Critical Hits:
    • Backstab: 2.0x damage
    • Stagger punish: 1.5x damage
    • Counter-hit (during enemy startup): 1.25x damage
```

### 4.5 Status Effects

| Effect | Application | Impact | Cure |
|--------|-------------|--------|------|
| **Bleed** | Cutting weapons, stacks to 3 | Damage over time, reduces max HP temporarily | Bandage consumable |
| **Poison** | Traps, specific enemies | Slow damage over time, blurred vision | Antidote consumable |
| **Broken Limb** | Heavy blunt damage | Arm: reduced attack speed. Leg: reduced move speed | Splint + rest at hub |
| **Curse** | Dark magic, cursed items | Max HP halved until cured | Special NPC or item |
| **Exhaustion** | Extended combat | Stamina regen halved | Rest at hub |
| **Fear** | Specific boss auras | Cannot approach source, stamina drain | Break line of sight |

### 4.6 Combat State Machine (Player)

```
                    ┌──────────────┐
                    │    IDLE      │
                    └──────┬───────┘
           ┌───────────────┼───────────────┐
           ▼               ▼               ▼
    ┌──────────┐    ┌──────────┐    ┌──────────┐
    │  MOVING  │    │ ATTACKING│    │ BLOCKING │
    └────┬─────┘    └────┬─────┘    └────┬─────┘
         │               │               │
         │          ┌────┴────┐          │
         │          ▼         ▼          │
         │    ┌─────────┐ ┌────────┐     │
         │    │ STARTUP │ │ ACTIVE │     │
         │    └────┬────┘ └───┬────┘     │
         │         │          │          │
         │         ▼          ▼          │
         │    ┌──────────────────┐       │
         │    │    RECOVERY      │       │
         │    └────────┬─────────┘       │
         │             │                 │
         ▼             ▼                 ▼
    ┌──────────────────────────────────────┐
    │             DODGING                   │
    │  (i-frames during specific window)    │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │             HIT_STUN                  │
    │  (when damaged, brief vulnerability)  │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │            STAGGERED                  │
    │  (posture broken, fully vulnerable)   │
    └──────────────────┬───────────────────┘
                       │
                       ▼
    ┌──────────────────────────────────────┐
    │              DEAD                     │
    └──────────────────────────────────────┘
```

---

## 5. Character System

### 5.1 Core Attributes

| Attribute | Effect |
|-----------|--------|
| **Vitality** | Max HP (+10 HP per point) |
| **Endurance** | Max Stamina (+5 stamina per point), Equip Load |
| **Strength** | Melee damage scaling, stagger damage |
| **Dexterity** | Attack speed, dodge i-frames (+1 frame per 5 dex) |
| **Fortitude** | Status resistance, posture recovery speed |

### 5.2 Starting Classes

Classes only determine starting equipment - no locked abilities.

| Class | Starting Gear | Playstyle |
|-------|---------------|-----------|
| **Barbarian** | Greataxe, Light Armor | High damage, slow, risky |
| **Soldier** | Sword + Shield, Medium Armor | Balanced, defensive options |
| **Scout** | Dual Daggers, Light Armor | Fast, positioning-focused |
| **Mercenary** | Spear, Medium Armor | Range advantage, poke |

### 5.3 No Leveling

- Characters do NOT gain experience or levels
- "Progression" comes from:
  - Better equipment (found, not dropped by level)
  - Player skill improvement
  - Knowledge of enemy patterns
  - Unlocked shortcuts (world state)

---

## 6. Enemy Design

### 6.1 Design Philosophy

Every enemy is a puzzle, not a stat check.

```
Enemy Design Checklist:
  ☐ Does this enemy have at least 3 distinct attacks?
  ☐ Is every attack clearly telegraphed?
  ☐ Is there a punish window after each attack?
  ☐ Does positioning matter against this enemy?
  ☐ Can skilled players kill it without taking damage?
  ☐ Is it threatening even to experienced players?
```

### 6.2 Enemy Template

```yaml
enemy:
  id: "skeleton_warrior"
  name: "Skeletal Warrior"

  stats:
    hp: 80
    posture: 100
    posture_recovery: 5/sec

  behavior:
    detection_range: 8 tiles
    aggro_type: "sight_and_sound"

  attacks:
    - name: "Horizontal Slash"
      startup: 12 frames
      active: 8 frames
      recovery: 18 frames
      damage: 25
      posture_damage: 15
      telegraph: "Pulls sword to right side"

    - name: "Overhead Chop"
      startup: 24 frames
      active: 6 frames
      recovery: 30 frames
      damage: 45
      posture_damage: 30
      telegraph: "Raises sword above head, 0.4s wind-up"

    - name: "Shield Bash"
      startup: 8 frames
      active: 4 frames
      recovery: 12 frames
      damage: 10
      posture_damage: 40
      effect: "Staggers player if hit during attack"
      telegraph: "Quick shoulder turn"

  patterns:
    - "If player is blocking, use Shield Bash"
    - "If player is recovering, use Overhead Chop"
    - "Default: Horizontal Slash"

  vulnerabilities:
    - "Long recovery on Overhead Chop"
    - "Can be backstabbed during patrol"
    - "Fire damage prevents bone regeneration"
```

### 6.3 Enemy Categories

| Category | Example | Design Notes |
|----------|---------|--------------|
| **Fodder** | Rats, Bats | 1-2 hit kills, teach basic timing |
| **Standard** | Skeleton, Goblin | 3-4 attack moveset, main enemy type |
| **Elite** | Knight, Ogre | Mini-boss feel, 5+ moves, mechanics |
| **Boss** | Named enemies | Phase changes, arena mechanics |
| **NPC Hunter** | Rival adventurers | Uses player rules, most dangerous |

### 6.4 Group Encounter Design

```
Encounter Design Rules:

  1. Max 3-4 enemies in combat at once
  2. Mixed roles create interesting fights:
     - Tank (high posture, slow)
     - Flanker (fast, low HP)
     - Support (buffs allies, ranged)

  3. Enemy AI considers:
     - Don't all attack at once
     - Flank when possible
     - Retreat when low HP
     - Call for reinforcements

  4. Encounter pacing:
     - Early rooms: 1v1 or 1v2
     - Mid rooms: 1v3 with mixed types
     - Pre-boss: 1v4 or elite + fodder
     - Boss: Usually solo with adds in phases
```

---

## 7. Dungeon Structure

### 7.1 Vertical Slice: Floor 1

```
FLOOR 1: THE CATACOMBS
Depth: 0-100m
Theme: Ancient burial grounds, undead, decay
Lighting: Dim torchlight, player torch essential

┌─────────────────────────────────────────────────────────────┐
│                                                             │
│    [ENTRANCE]                                               │
│        │                                                    │
│        ▼                                                    │
│    [ANTECHAMBER] ──── [GUARD POST] ──── [ARMORY]           │
│        │                    │              │                │
│        │                    ▼              │                │
│        │              [PATROL HALL]        │                │
│        │                    │              │                │
│        ▼                    ▼              ▼                │
│    [CRYPT EAST] ◄──── [MAIN CRYPT] ────► [CRYPT WEST]      │
│        │                    │              │                │
│        │                    ▼              │                │
│        │           [BONE WORKSHOP]         │                │
│        │                    │              │                │
│        └──────────┬─────────┴──────────────┘                │
│                   ▼                                         │
│            [BOSS: GRAVE WARDEN]                            │
│                   │                                         │
│                   ▼                                         │
│            [SHORTCUT ELEVATOR]                             │
│                   │                                         │
│                   ▼                                         │
│            [FLOOR 2 ACCESS]                                │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

### 7.2 Room Template

```yaml
room:
  id: "floor1_main_crypt"
  name: "Main Crypt"

  dimensions:
    width: 12 tiles
    height: 10 tiles

  layout: |
    ############
    #..........#
    #.╔══════╗.#
    #.║COFFIN║.#
    #.╚══════╝.#
    D..........D
    #..........#
    #.╔══════╗.#
    #.║COFFIN║.#
    #.╚══════╝.#
    ######D#####

  legend:
    "#": wall
    ".": floor
    "D": door
    "╔╗╚╝═║": coffin/obstacle

  connections:
    north: "floor1_patrol_hall"
    east: "floor1_crypt_east"
    west: "floor1_crypt_west"
    south: "floor1_bone_workshop"

  encounter:
    trigger: "on_enter_first_time"
    lock_doors: true
    enemies:
      - type: "skeleton_warrior"
        position: [6, 3]
      - type: "skeleton_warrior"
        position: [6, 8]
    on_victory:
      - unlock_doors
      - spawn_loot: "skeleton_key"

  lighting:
    ambient: 0.2
    sources:
      - type: "brazier"
        position: [1, 1]
        radius: 4
        flicker: true
```

### 7.3 Shortcut System

```
Shortcuts are one-way unlocks that persist across deaths.

Types:

  1. ELEVATORS
     - Unlocked by boss kills
     - Skip entire floors
     - Require power (boss key)

  2. GATES
     - Unlocked from one side
     - Provide alternate routes
     - Don't skip content, reduce backtracking

  3. HIDDEN PATHS
     - Found through exploration
     - Often contain valuable loot first time
     - May have higher-tier enemies

World State Tracking:
  {
    "shortcuts": {
      "floor1_elevator": true,
      "floor2_west_gate": false,
      "floor3_secret_tunnel": true
    },
    "bosses_killed": ["grave_warden"],
    "chests_opened": ["crypt_east_chest_01"]
  }
```

---

## 8. Items & Equipment

### 8.1 Equipment Slots

```
┌─────────────────────────────────────────┐
│           EQUIPMENT SLOTS               │
│                                         │
│    [HEAD]                               │
│       │                                 │
│   [TORSO]──[MAIN HAND]──[OFF HAND]     │
│       │                                 │
│    [LEGS]                               │
│       │                                 │
│    [FEET]                               │
│                                         │
│   [ACCESSORY 1]  [ACCESSORY 2]         │
│                                         │
│   [CONSUMABLE BELT: 4 slots]           │
└─────────────────────────────────────────┘
```

### 8.2 Weapon Template

```yaml
weapon:
  id: "iron_greataxe"
  name: "Iron Greataxe"
  type: "two_handed_axe"

  stats:
    base_damage: 55
    scaling:
      strength: 0.8  # damage += STR * 0.8
      dexterity: 0.1
    weight: 12
    durability: 100

  attacks:
    light:
      name: "Wide Sweep"
      startup: 15 frames
      active: 10 frames
      recovery: 24 frames
      stamina_cost: 18
      arc: 120 degrees

    heavy:
      name: "Overhead Slam"
      startup: 28 frames
      active: 8 frames
      recovery: 36 frames
      stamina_cost: 35
      effect: "Groundshake staggers nearby enemies"

  special:
    name: "Raging Spin"
    description: "360 spin attack, hits all around"
    startup: 20 frames
    active: 16 frames
    recovery: 45 frames
    stamina_cost: 50

  tradeoffs:
    - "High damage but very slow"
    - "Wide arc good for groups"
    - "Recovery leaves you vulnerable"
    - "Heavy weight reduces dodge distance"
```

### 8.3 Armor Philosophy

Armor provides:
- Flat damage reduction (not percentage)
- Poise (resistance to stagger)
- Weight (affects dodge speed and stamina)

```
Example Armor Tradeoffs:

Light Armor (Leather):
  • Damage Reduction: 5
  • Poise: 10
  • Weight: 4
  • Benefit: Full dodge distance, fast stamina regen

Heavy Armor (Plate):
  • Damage Reduction: 25
  • Poise: 50
  • Weight: 20
  • Penalty: 50% dodge distance, slower stamina regen
```

### 8.4 Consumables

| Item | Effect | Rarity |
|------|--------|--------|
| **Health Potion** | Restore 50 HP over 3 seconds | Common |
| **Stamina Tonic** | Instant 50 stamina | Uncommon |
| **Antidote** | Cure poison | Common |
| **Bandage** | Stop bleeding, heal 10 HP | Common |
| **Throwing Knife** | 20 damage, interrupt enemies | Uncommon |
| **Flash Bomb** | Blind enemies for 2 seconds | Rare |
| **Escape Smoke** | Guaranteed escape from combat | Very Rare |

### 8.5 Item Durability

```
Durability System:

All equipment has durability that degrades:
  • Weapons: -1 per hit landed
  • Armor: -1 per hit received
  • Shields: -2 per block

At 0 durability:
  • Weapons deal 50% damage
  • Armor provides 50% protection
  • Shields cannot block

Repair:
  • Only at hub (blacksmith)
  • Costs gold
  • Cannot be done in dungeon

Design Intent:
  • Creates resource pressure
  • Encourages retreating before total breakdown
  • Prevents infinite dungeon runs
```

---

## 9. Hub / City

### 9.1 Hub Layout

```
THE ADVENTURER'S REST
────────────────────

A small, functional settlement at the dungeon entrance.
NOT a full city simulation - exists only to support dungeon runs.

Locations:

  [TAVERN]
    • Save/Load (talk to innkeeper)
    • Hear rumors (hints about dungeon)
    • Recruit NPC companions (rare, dangerous)

  [BLACKSMITH]
    • Repair equipment
    • Limited weapon/armor purchase
    • Upgrade materials → better stats

  [APOTHECARY]
    • Buy consumables
    • Craft potions (if recipes known)
    • Cure status effects (broken limbs, curse)

  [TRAINING GROUNDS]
    • Practice combat vs dummies
    • Learn new moves (if skill scroll found)
    • Test weapons before buying

  [DUNGEON GATE]
    • Enter the dungeon
    • Select starting depth (if shortcuts unlocked)
    • Point of no return
```

### 9.2 Economy

```
Currency: Gold Coins

Income:
  • Selling loot from dungeon
  • Rare drops from enemies
  • Quest rewards (very rare)

Expenses:
  • Consumables (main gold sink)
  • Repairs (mandatory)
  • Equipment upgrades (optional)

Balance Philosophy:
  • Player should never feel rich
  • Every purchase is a decision
  • Consumables are affordable but add up
  • Repairs scale with equipment tier

NO:
  • Rent/dues/taxes
  • Time pressure mechanics
  • Missable purchases
```

---

## 10. Persistence & Permadeath

### 10.1 What Dies with the Character

```
LOST ON DEATH:
  • Character stats
  • All equipped items
  • All inventory items
  • Gold
  • Quest progress (personal quests)
  • NPC relationships

The character is DELETED. No corpse runs.
```

### 10.2 What Persists (Legacy System)

```
PRESERVED ACROSS DEATHS:

  World State:
    • Shortcuts unlocked (elevators, gates)
    • Bosses defeated (some may respawn, some don't)
    • Secret areas discovered
    • NPC deaths (dead NPCs stay dead)

  Knowledge:
    • Crafting recipes learned
    • Enemy bestiary entries
    • Map revealed areas

  Meta Unlocks:
    • New starting classes (optional)
    • Cosmetic options

  NOT Preserved:
    • Stats or levels (none exist anyway)
    • Items or gold
    • "Souls" or any currency
```

### 10.3 Save System Architecture

```cpp
// Save file structure
struct WorldState {
    std::set<std::string> shortcuts_unlocked;
    std::set<std::string> bosses_killed;
    std::set<std::string> chests_looted;
    std::map<std::string, bool> npc_states;
    std::set<std::string> recipes_learned;
    std::set<std::string> bestiary_entries;
};

struct CharacterSave {
    bool is_alive;
    std::string character_name;
    std::string class_id;
    Attributes attributes;
    Inventory inventory;
    Equipment equipment;
    int gold;
    std::string current_room;
    // ... rest of character state
};

// Save triggers:
// - On entering hub from dungeon
// - On resting at checkpoint
// - On quitting to menu
//
// NOT saved during combat (prevent save-scumming)

// Death handling:
void onPlayerDeath() {
    worldState.markCharacterDead();
    characterSave.is_alive = false;
    characterSave.clear();  // Delete character data
    saveWorldState();       // Keep legacy
    returnToMainMenu();
}
```

---

## 11. Audio & Visual Design

### 11.1 Isometric Camera

```
CAMERA SPECIFICATIONS

Projection: Isometric (true isometric, not dimetric)
  • X-axis: 30° from horizontal
  • Y-axis: 30° from horizontal (mirrored)
  • No perspective (orthographic)

Tile Size: 64x32 pixels (2:1 ratio)

Screen-to-World Conversion:
  worldX = (screenX / tileWidth) + (screenY / tileHeight)
  worldY = (screenY / tileHeight) - (screenX / tileWidth)

Camera follows player with slight lag (0.1s smoothing)
Camera locked during boss fights (shows full arena)
```

### 11.2 Visual Telegraph System

```
TELEGRAPH HIERARCHY

1. ANIMATION TELLS
   - Weapon raised = attack coming
   - Crouch = jump or sweep attack
   - Glow on weapon = heavy attack

2. AUDIO CUES
   - Grunt before attack
   - Weapon "whoosh" during active frames
   - Distinct sounds per attack type

3. VISUAL EFFECTS
   - Wind-up particles
   - Attack trail during active frames
   - Ground indicators for AoE

4. TIMING INDICATORS (accessibility option)
   - Optional colored rings showing timing
   - Off by default, toggle in settings

All enemies telegraph for minimum 12 frames (200ms)
Bosses telegraph major attacks for 30+ frames (500ms)
```

### 11.3 Art Style Direction

```
VISUAL STYLE: Detailed Pixel Art

Resolution: 320x180 base, scaled up
Sprite Size:
  - Characters: 32x48 pixels
  - Large enemies: 64x64 to 96x96
  - Bosses: 128x128+

Color Palette:
  - Limited palette per area (16-32 colors)
  - Dungeon: grays, browns, muted reds
  - Undead: bone white, ethereal blue/green
  - Blood/damage: bright red (stands out)

Animation:
  - 8-12 frames per attack animation
  - 4-6 frames for idle
  - Keyframe emphasis on telegraphs
```

---

## 12. Development Roadmap

### Phase 1: Core Loop (Vertical Slice)

```
MILESTONE 1: WINDOW AND INPUT
  ☐ SDL3 window creation
  ☐ OpenGL context
  ☐ Fixed timestep game loop
  ☐ Input polling and buffering
  ☐ Basic debug overlay (ImGui)

MILESTONE 2: RENDERING
  ☐ Sprite loading and rendering
  ☐ Isometric tile rendering
  ☐ Camera system
  ☐ Basic animation playback

MILESTONE 3: PLAYER
  ☐ Player entity with ECS
  ☐ 8-direction movement
  ☐ State machine (idle, move, attack)
  ☐ Stamina system
  ☐ One weapon with full moveset

MILESTONE 4: COMBAT
  ☐ Hitbox system
  ☐ Damage calculation
  ☐ Posture system
  ☐ Dodge with i-frames
  ☐ Block and parry

MILESTONE 5: ENEMY
  ☐ One enemy type (Skeleton Warrior)
  ☐ AI state machine
  ☐ 3 attacks with telegraphs
  ☐ Death and loot drop

MILESTONE 6: ROOM
  ☐ Room loading from data
  ☐ Collision with walls
  ☐ Door transitions
  ☐ Encounter triggers

MILESTONE 7: VERTICAL SLICE
  ☐ 3 connected rooms
  ☐ One complete encounter
  ☐ Player death → game over
  ☐ Victory → return to hub
  ☐ Minimal hub (just a door)
```

### Phase 2: Content & Polish

```
  ☐ Floor 1 complete (10 rooms, 1 boss)
  ☐ 5 enemy types
  ☐ 3 weapon types
  ☐ Full hub implementation
  ☐ Save system
  ☐ Audio implementation
  ☐ Status effects
  ☐ Consumables
```

### Phase 3: Expansion

```
  ☐ Floor 2-3
  ☐ More weapons and armor
  ☐ NPC adventurers
  ☐ Legacy system
  ☐ Polish and balance
```

---

## Appendix A: Frame Data Reference

```
PLAYER ACTIONS (Base, no modifiers)

| Action         | Startup | Active | Recovery | Stamina | Notes              |
|----------------|---------|--------|----------|---------|---------------------|
| Light Attack   | 10      | 6      | 14       | 15      | Can combo x3        |
| Heavy Attack   | 22      | 8      | 28       | 30      | Hyper armor frames  |
| Dodge Roll     | 4       | 10     | 8        | 25      | i-frames: 4-14      |
| Backstep       | 3       | 8      | 6        | 15      | i-frames: 3-8       |
| Block Start    | 2       | -      | -        | -       | Instant on hold     |
| Parry Window   | -       | 6      | 24       | 20      | Frames 0-6 of block |
| Item Use       | 20      | -      | 30       | 0       | Interruptible       |
| Sprint Start   | 0       | -      | -        | 5/sec   | Continuous drain    |
```

## Appendix B: Glossary

| Term | Definition |
|------|------------|
| **Active Frames** | Frames during which a hitbox is live |
| **Commit** | Point in an attack where you can no longer cancel |
| **Counter-hit** | Hitting an enemy during their startup frames |
| **i-frames** | Invincibility frames during dodge |
| **Poise** | Resistance to being staggered |
| **Posture** | Hidden HP bar that causes stagger when broken |
| **Recovery** | Frames after attack where you cannot act |
| **Startup** | Frames before hitbox becomes active (telegraph) |
| **Super Armor** | Frames where you cannot be staggered |
| **Telegraph** | Visual/audio indicator of incoming attack |

---

*Document Version: 0.1.0*
*Last Updated: 2026-01-07*
