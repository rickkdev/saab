# SAAB - Technical Specification

> Implementation details, data structures, and architecture decisions

---

## 1. Build System & Dependencies

### 1.1 CMake Configuration

```cmake
cmake_minimum_required(VERSION 3.20)
project(saab VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies via FetchContent or vcpkg
include(FetchContent)

# SDL3
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG main
)

# GLM (header-only math library)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)

# EnTT (header-only ECS)
FetchContent_Declare(
    EnTT
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG v3.13.2
)

# Dear ImGui (debug UI)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.0
)

# nlohmann/json (data serialization)
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

# stb (image loading - header only)
FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
)

FetchContent_MakeAvailable(SDL3 glm EnTT imgui json stb)

# Main executable
add_executable(saab
    src/main.cpp
    # Core
    src/core/Application.cpp
    src/core/GameLoop.cpp
    src/core/Timer.cpp
    # ... additional source files
)

target_include_directories(saab PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${imgui_SOURCE_DIR}
    ${stb_SOURCE_DIR}
)

target_link_libraries(saab PRIVATE
    SDL3::SDL3
    glm::glm
    EnTT::EnTT
    nlohmann_json::nlohmann_json
)

# Copy assets to build directory
add_custom_command(TARGET saab POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:saab>/assets
)
```

### 1.2 Required Libraries Summary

| Library | Purpose | Integration |
|---------|---------|-------------|
| SDL3 | Windowing, input, audio | Linked |
| OpenGL 4.5 | Rendering | System |
| glad | OpenGL loader | Generated/included |
| glm | Math (vectors, matrices) | Header-only |
| EnTT | Entity Component System | Header-only |
| Dear ImGui | Debug UI | Source included |
| nlohmann/json | Data files | Header-only |
| stb_image | Texture loading | Header-only |

---

## 2. Core Types & Constants

### 2.1 Base Types (src/core/Types.hpp)

```cpp
#pragma once

#include <cstdint>
#include <glm/glm.hpp>

namespace saab {

// Fundamental types
using i8  = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using f32 = float;
using f64 = double;

// Game-specific types
using Tick = u64;           // Frame counter (deterministic time)
using EntityID = u32;       // ECS entity identifier
using FrameCount = i32;     // Animation/combat frame count

// Vector types (2D game, but keeping z for depth sorting)
using Vec2 = glm::vec2;
using Vec3 = glm::vec3;
using Vec2i = glm::ivec2;
using Vec3i = glm::ivec3;

// Fixed-point for deterministic physics (optional)
// using Fixed = fixed_point<i32, 16>;

// Game constants
namespace constants {
    constexpr f64 TICK_RATE = 60.0;
    constexpr f64 TICK_DELTA = 1.0 / TICK_RATE;
    constexpr f32 TICK_DELTA_F = static_cast<f32>(TICK_DELTA);

    // Isometric tile dimensions (in pixels)
    constexpr i32 TILE_WIDTH = 64;
    constexpr i32 TILE_HEIGHT = 32;

    // Sprite base sizes
    constexpr i32 CHARACTER_WIDTH = 32;
    constexpr i32 CHARACTER_HEIGHT = 48;

    // Render resolution (scaled up for display)
    constexpr i32 GAME_WIDTH = 320;
    constexpr i32 GAME_HEIGHT = 180;
    constexpr i32 SCALE_FACTOR = 4;

    // Combat constants
    constexpr f32 BASE_STAMINA = 100.0f;
    constexpr f32 STAMINA_REGEN_IDLE = 20.0f;     // per second
    constexpr f32 STAMINA_REGEN_MOVING = 10.0f;   // per second
    constexpr f32 EXHAUSTION_DELAY = 2.0f;        // seconds

    constexpr f32 BASE_POSTURE = 100.0f;
    constexpr f32 POSTURE_REGEN = 5.0f;           // per second

    constexpr FrameCount DODGE_IFRAMES_START = 4;
    constexpr FrameCount DODGE_IFRAMES_END = 14;
    constexpr FrameCount PARRY_WINDOW = 6;
}

// Direction enum for 8-way movement
enum class Direction : u8 {
    None = 0,
    North,
    NorthEast,
    East,
    SouthEast,
    South,
    SouthWest,
    West,
    NorthWest
};

// Convert direction to unit vector
constexpr Vec2 directionToVector(Direction dir) {
    constexpr f32 DIAG = 0.7071067811865476f; // 1/sqrt(2)
    switch (dir) {
        case Direction::North:     return {0.0f, -1.0f};
        case Direction::NorthEast: return {DIAG, -DIAG};
        case Direction::East:      return {1.0f, 0.0f};
        case Direction::SouthEast: return {DIAG, DIAG};
        case Direction::South:     return {0.0f, 1.0f};
        case Direction::SouthWest: return {-DIAG, DIAG};
        case Direction::West:      return {-1.0f, 0.0f};
        case Direction::NorthWest: return {-DIAG, -DIAG};
        default:                   return {0.0f, 0.0f};
    }
}

} // namespace saab
```

---

## 3. ECS Architecture

### 3.1 Component Definitions (src/ecs/Components.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <string>
#include <vector>
#include <optional>

namespace saab::component {

// =============================================================================
// TRANSFORM & PHYSICS
// =============================================================================

struct Position {
    Vec2 value{0.0f, 0.0f};
    Vec2 previousValue{0.0f, 0.0f};  // For interpolation
};

struct Velocity {
    Vec2 value{0.0f, 0.0f};
};

struct Facing {
    Direction direction = Direction::South;
};

// =============================================================================
// RENDERING
// =============================================================================

struct Sprite {
    std::string textureId;
    Vec2i frameSize{32, 48};
    Vec2i currentFrame{0, 0};
    i32 layer = 0;  // For depth sorting
    bool flipX = false;
};

struct Animation {
    std::string currentAnimation;
    FrameCount currentFrame = 0;
    FrameCount frameTimer = 0;
    FrameCount framesPerSprite = 6;  // 60fps / 6 = 10 sprite fps
    bool looping = true;
    bool finished = false;
};

// =============================================================================
// COMBAT - STATS
// =============================================================================

struct Health {
    f32 current = 100.0f;
    f32 max = 100.0f;
    f32 tempMax = 100.0f;  // Can be reduced by effects
};

struct Stamina {
    f32 current = 100.0f;
    f32 max = 100.0f;
    f32 regenRate = 20.0f;
    f32 exhaustionTimer = 0.0f;  // Delay before regen after hitting 0
    bool exhausted = false;
};

struct Posture {
    f32 current = 0.0f;      // 0 = full posture, 100 = broken
    f32 max = 100.0f;
    f32 regenRate = 5.0f;
    f32 regenDelay = 0.0f;   // Timer before regen starts
};

struct Attributes {
    i32 vitality = 10;
    i32 endurance = 10;
    i32 strength = 10;
    i32 dexterity = 10;
    i32 fortitude = 10;
};

// =============================================================================
// COMBAT - STATE
// =============================================================================

enum class CombatState : u8 {
    Idle,
    Moving,
    Attacking,
    Blocking,
    Dodging,
    HitStun,
    Staggered,
    Dead
};

struct CombatStatus {
    CombatState state = CombatState::Idle;
    FrameCount stateTimer = 0;
    FrameCount stateDuration = 0;

    // Attack phase tracking
    bool inStartup = false;
    bool inActive = false;
    bool inRecovery = false;

    // Flags
    bool hasHyperArmor = false;
    bool hasIFrames = false;
    bool canParry = false;
};

struct ActiveAttack {
    std::string attackId;
    FrameCount startupFrames = 0;
    FrameCount activeFrames = 0;
    FrameCount recoveryFrames = 0;
    f32 damage = 0.0f;
    f32 postureDamage = 0.0f;
    f32 staminaCost = 0.0f;
    bool hasHit = false;  // Prevent multi-hit on same target
    std::vector<EntityID> hitEntities;
};

// =============================================================================
// COMBAT - HITBOXES
// =============================================================================

enum class HitboxType : u8 {
    Hurtbox,    // Can receive damage
    Hitbox,     // Deals damage (attack)
    Blockbox,   // Active when blocking
    Trigger     // Non-damage collision (traps, etc.)
};

struct Hitbox {
    HitboxType type = HitboxType::Hurtbox;
    Vec2 offset{0.0f, 0.0f};  // Relative to entity position
    Vec2 size{16.0f, 32.0f};
    bool active = true;
};

struct HitboxCollection {
    std::vector<Hitbox> hitboxes;
};

// =============================================================================
// STATUS EFFECTS
// =============================================================================

enum class StatusType : u8 {
    Bleed,
    Poison,
    BrokenArm,
    BrokenLeg,
    Curse,
    Exhaustion,
    Fear
};

struct StatusEffect {
    StatusType type;
    f32 duration = 0.0f;      // Remaining time (seconds)
    f32 intensity = 1.0f;     // Stacks or severity
    f32 tickTimer = 0.0f;     // For DoT effects
};

struct StatusEffects {
    std::vector<StatusEffect> active;
};

// =============================================================================
// AI
// =============================================================================

enum class AIState : u8 {
    Idle,
    Patrol,
    Alert,
    Combat,
    Retreating,
    Dead
};

struct AIController {
    AIState state = AIState::Idle;
    EntityID targetEntity = 0;
    f32 detectionRange = 8.0f;
    f32 attackRange = 1.5f;
    f32 thinkTimer = 0.0f;
    f32 thinkInterval = 0.2f;  // AI decision rate
};

struct PatrolPath {
    std::vector<Vec2> waypoints;
    i32 currentWaypoint = 0;
    bool looping = true;
};

// =============================================================================
// TAGS (empty structs for filtering)
// =============================================================================

struct PlayerTag {};
struct EnemyTag {};
struct NPCTag {};
struct DeadTag {};
struct InvulnerableTag {};

// =============================================================================
// EQUIPMENT & INVENTORY
// =============================================================================

struct EquippedWeapon {
    std::string weaponId;
    i32 durability = 100;
    i32 maxDurability = 100;
};

struct EquippedArmor {
    std::string headId;
    std::string torsoId;
    std::string legsId;
    std::string feetId;
};

struct Inventory {
    std::vector<std::string> items;  // Item IDs
    i32 gold = 0;
    i32 maxSlots = 20;
};

struct ConsumableBelt {
    std::array<std::optional<std::string>, 4> slots;
    i32 selectedSlot = 0;
};

} // namespace saab::component
```

### 3.2 System Interface Pattern

```cpp
// src/ecs/Systems.hpp
#pragma once

#include <entt/entt.hpp>
#include "core/Types.hpp"

namespace saab {

// Forward declarations
struct InputSnapshot;
struct GameContext;

// Base interface for all systems (optional, for organization)
class ISystem {
public:
    virtual ~ISystem() = default;
    virtual void update(entt::registry& registry, const GameContext& ctx) = 0;
};

// Game context passed to all systems
struct GameContext {
    Tick currentTick;
    f32 deltaTime;
    const InputSnapshot* input;
    // Add more shared state as needed
};

// System declarations (implementations in separate .cpp files)
namespace systems {

void movementSystem(entt::registry& registry, const GameContext& ctx);
void combatStateSystem(entt::registry& registry, const GameContext& ctx);
void hitboxSystem(entt::registry& registry, const GameContext& ctx);
void damageSystem(entt::registry& registry, const GameContext& ctx);
void staminaSystem(entt::registry& registry, const GameContext& ctx);
void postureSystem(entt::registry& registry, const GameContext& ctx);
void statusEffectSystem(entt::registry& registry, const GameContext& ctx);
void aiSystem(entt::registry& registry, const GameContext& ctx);
void animationSystem(entt::registry& registry, const GameContext& ctx);
void deathSystem(entt::registry& registry, const GameContext& ctx);

} // namespace systems

} // namespace saab
```

---

## 4. Input System

### 4.1 Input Mapping (src/input/InputMapping.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <SDL3/SDL.h>
#include <unordered_map>

namespace saab {

// Game actions (abstract from physical keys)
enum class GameAction : u8 {
    // Movement
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,

    // Combat
    LightAttack,
    HeavyAttack,
    Dodge,
    Block,
    UseItem,

    // UI
    Pause,
    Inventory,
    Map,

    // Debug (dev only)
    DebugToggle,
    DebugReload,

    COUNT
};

// Input state for a single action
struct ActionState {
    bool pressed = false;    // Just pressed this frame
    bool held = false;       // Currently held
    bool released = false;   // Just released this frame
};

// Complete input snapshot for one tick
struct InputSnapshot {
    std::array<ActionState, static_cast<size_t>(GameAction::COUNT)> actions;
    Vec2 moveDirection{0.0f, 0.0f};  // Normalized from WASD/analog
    Vec2 mousePosition{0.0f, 0.0f};  // Screen space
    Vec2 mouseWorldPosition{0.0f, 0.0f};  // World space

    bool isActionPressed(GameAction action) const {
        return actions[static_cast<size_t>(action)].pressed;
    }

    bool isActionHeld(GameAction action) const {
        return actions[static_cast<size_t>(action)].held;
    }

    bool isActionReleased(GameAction action) const {
        return actions[static_cast<size_t>(action)].released;
    }
};

// Default key bindings
inline std::unordered_map<SDL_Scancode, GameAction> getDefaultKeyBindings() {
    return {
        {SDL_SCANCODE_W, GameAction::MoveUp},
        {SDL_SCANCODE_S, GameAction::MoveDown},
        {SDL_SCANCODE_A, GameAction::MoveLeft},
        {SDL_SCANCODE_D, GameAction::MoveRight},
        {SDL_SCANCODE_SPACE, GameAction::Dodge},
        {SDL_SCANCODE_LSHIFT, GameAction::Block},
        {SDL_SCANCODE_E, GameAction::UseItem},
        {SDL_SCANCODE_ESCAPE, GameAction::Pause},
        {SDL_SCANCODE_TAB, GameAction::Inventory},
        {SDL_SCANCODE_M, GameAction::Map},
        {SDL_SCANCODE_F1, GameAction::DebugToggle},
        {SDL_SCANCODE_F5, GameAction::DebugReload},
    };
}

// Mouse button mappings
inline std::unordered_map<u8, GameAction> getDefaultMouseBindings() {
    return {
        {SDL_BUTTON_LEFT, GameAction::LightAttack},
        {SDL_BUTTON_RIGHT, GameAction::HeavyAttack},
    };
}

} // namespace saab
```

### 4.2 Input Buffer (src/input/InputBuffer.hpp)

```cpp
#pragma once

#include "InputMapping.hpp"
#include <array>
#include <deque>

namespace saab {

// Buffer entry for input buffering (fighting game style)
struct BufferedInput {
    GameAction action;
    Tick timestamp;
    bool consumed = false;
};

class InputBuffer {
public:
    static constexpr size_t BUFFER_SIZE = 10;
    static constexpr Tick BUFFER_WINDOW = 12; // ~200ms at 60fps

    void recordInput(GameAction action, Tick currentTick) {
        // Remove old entries
        while (!m_buffer.empty() &&
               currentTick - m_buffer.front().timestamp > BUFFER_WINDOW) {
            m_buffer.pop_front();
        }

        // Add new input
        if (m_buffer.size() >= BUFFER_SIZE) {
            m_buffer.pop_front();
        }
        m_buffer.push_back({action, currentTick, false});
    }

    // Check if action is buffered and not yet consumed
    bool hasBufferedAction(GameAction action, Tick currentTick) const {
        for (const auto& entry : m_buffer) {
            if (entry.action == action &&
                !entry.consumed &&
                currentTick - entry.timestamp <= BUFFER_WINDOW) {
                return true;
            }
        }
        return false;
    }

    // Consume a buffered action (call when action is executed)
    void consumeAction(GameAction action) {
        for (auto& entry : m_buffer) {
            if (entry.action == action && !entry.consumed) {
                entry.consumed = true;
                return;
            }
        }
    }

    void clear() {
        m_buffer.clear();
    }

private:
    std::deque<BufferedInput> m_buffer;
};

} // namespace saab
```

---

## 5. Combat System Details

### 5.1 Attack Data Structure (src/combat/AttackData.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <string>
#include <vector>

namespace saab {

// Hitbox definition within an attack
struct AttackHitbox {
    Vec2 offset;
    Vec2 size;
    FrameCount activeStart;  // Frame when this hitbox activates
    FrameCount activeEnd;    // Frame when this hitbox deactivates
};

// Complete attack definition
struct AttackData {
    std::string id;
    std::string name;

    // Timing (in frames)
    FrameCount startupFrames;
    FrameCount activeFrames;
    FrameCount recoveryFrames;

    // Costs
    f32 staminaCost;

    // Damage
    f32 baseDamage;
    f32 postureDamage;
    f32 strengthScaling;  // damage += strength * scaling

    // Properties
    bool canCombo = false;           // Can chain into another attack
    FrameCount comboWindowStart = 0; // Frame when combo input is valid
    FrameCount comboWindowEnd = 0;
    std::string comboNextAttack;     // ID of follow-up attack

    bool hasHyperArmor = false;
    FrameCount hyperArmorStart = 0;
    FrameCount hyperArmorEnd = 0;

    // Movement during attack
    f32 forwardMovement = 0.0f;      // Distance moved during attack

    // Hitboxes (can have multiple, e.g., for multi-hit)
    std::vector<AttackHitbox> hitboxes;

    // Effects on hit
    f32 hitStunFrames = 12.0f;       // Stun applied to target
    f32 knockbackForce = 0.0f;

    // Animation reference
    std::string animationId;

    // Audio cues
    std::string startupSound;
    std::string activeSound;
    std::string hitSound;

    // Total duration helper
    FrameCount totalDuration() const {
        return startupFrames + activeFrames + recoveryFrames;
    }
};

// Weapon contains multiple attacks
struct WeaponData {
    std::string id;
    std::string name;

    f32 baseDamage;
    f32 strengthScaling;
    f32 dexterityScaling;
    f32 weight;
    i32 maxDurability;

    std::vector<AttackData> attacks;

    // Find attack by ID
    const AttackData* findAttack(const std::string& attackId) const {
        for (const auto& attack : attacks) {
            if (attack.id == attackId) {
                return &attack;
            }
        }
        return nullptr;
    }
};

} // namespace saab
```

### 5.2 Damage Calculation (src/combat/DamageCalculation.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include "ecs/Components.hpp"

namespace saab {

struct DamageContext {
    f32 rawDamage;
    f32 postureDamage;
    EntityID attackerId;
    EntityID defenderId;
    bool isBackstab = false;
    bool isCounterHit = false;
    bool isStaggerPunish = false;
    bool wasBlocked = false;
    bool wasParried = false;
};

struct DamageResult {
    f32 healthDamage;
    f32 postureDamage;
    f32 staminaDrain;  // For blocker
    FrameCount hitStunFrames;
    bool triggeredStagger;
    bool triggeredDeath;
};

inline DamageResult calculateDamage(
    const DamageContext& ctx,
    const component::Health& defenderHealth,
    const component::Posture& defenderPosture,
    const component::Stamina* defenderStamina,  // nullptr if not blocking
    f32 armorReduction,
    f32 blockEfficiency  // 0.0 to 1.0
) {
    DamageResult result{};

    f32 damage = ctx.rawDamage;
    f32 posture = ctx.postureDamage;

    // Critical hit multipliers
    if (ctx.isBackstab) {
        damage *= 2.0f;
        posture *= 1.5f;
    } else if (ctx.isStaggerPunish) {
        damage *= 1.5f;
    } else if (ctx.isCounterHit) {
        damage *= 1.25f;
        posture *= 1.5f;
    }

    // Parry: no damage, massive posture to attacker (handled elsewhere)
    if (ctx.wasParried) {
        result.healthDamage = 0.0f;
        result.postureDamage = 0.0f;
        return result;
    }

    // Block: reduced damage, stamina cost, posture to blocker
    if (ctx.wasBlocked) {
        f32 damageReduction = blockEfficiency * 0.8f;  // Max 80% reduction
        result.healthDamage = damage * (1.0f - damageReduction);
        result.postureDamage = posture * 1.2f;  // Extra posture on block
        result.staminaDrain = damage * 0.3f;    // Stamina cost based on damage

        // Armor still applies to chip damage
        result.healthDamage = std::max(0.0f, result.healthDamage - armorReduction);
    } else {
        // Direct hit
        result.healthDamage = std::max(0.0f, damage - armorReduction);
        result.postureDamage = posture;
    }

    // Calculate stagger
    f32 newPosture = defenderPosture.current + result.postureDamage;
    result.triggeredStagger = (newPosture >= defenderPosture.max);

    // Calculate death
    f32 newHealth = defenderHealth.current - result.healthDamage;
    result.triggeredDeath = (newHealth <= 0.0f);

    // Hit stun (reduced if blocked)
    result.hitStunFrames = ctx.wasBlocked ? 6 : 12;

    return result;
}

} // namespace saab
```

---

## 6. Animation System

### 6.1 Animation Data (src/animation/AnimationData.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <string>
#include <vector>
#include <unordered_map>

namespace saab {

struct AnimationFrame {
    Vec2i spriteCoord;         // Position in spritesheet
    FrameCount duration;       // How many game frames to show
    Vec2 hitboxOffset;         // Optional hitbox adjustment
    bool triggerEvent = false; // Fire event on this frame
    std::string eventId;       // Event identifier
};

struct AnimationClip {
    std::string id;
    std::vector<AnimationFrame> frames;
    bool looping = false;
    std::string nextAnimation;  // If not looping, play this next

    FrameCount totalDuration() const {
        FrameCount total = 0;
        for (const auto& frame : frames) {
            total += frame.duration;
        }
        return total;
    }
};

struct AnimationSet {
    std::string entityType;  // "player", "skeleton_warrior", etc.
    std::string textureId;
    Vec2i frameSize;

    std::unordered_map<std::string, AnimationClip> clips;

    // Standard animation IDs:
    // idle_north, idle_south, idle_east, idle_west
    // walk_north, walk_south, walk_east, walk_west
    // attack_light_1, attack_light_2, attack_light_3
    // attack_heavy
    // dodge
    // block_start, block_hold, block_end
    // hit_stun
    // stagger
    // death
};

// Helper to get directional animation
inline std::string getDirectionalAnimationId(
    const std::string& baseId,
    Direction dir
) {
    std::string suffix;
    switch (dir) {
        case Direction::North:
        case Direction::NorthEast:
        case Direction::NorthWest:
            suffix = "_north";
            break;
        case Direction::South:
        case Direction::SouthEast:
        case Direction::SouthWest:
            suffix = "_south";
            break;
        case Direction::East:
            suffix = "_east";
            break;
        case Direction::West:
            suffix = "_west";
            break;
        default:
            suffix = "_south";
    }
    return baseId + suffix;
}

} // namespace saab
```

### 6.2 Telegraph System (src/animation/Telegraph.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <functional>

namespace saab {

enum class TelegraphType {
    Animation,       // Animation is the telegraph
    Particle,        // Particle effect
    GroundIndicator, // AoE warning on ground
    Audio,           // Sound cue
    ScreenShake      // Camera shake (for big attacks)
};

struct TelegraphEvent {
    TelegraphType type;
    std::string assetId;    // Particle ID, sound ID, etc.
    Vec2 offset;            // Relative to entity
    f32 duration;           // How long to show
    f32 scale = 1.0f;       // Size multiplier
};

// Schedule of telegraph events for an attack
struct TelegraphSequence {
    std::string attackId;
    std::vector<std::pair<FrameCount, TelegraphEvent>> events;
    // pair.first = frame offset from attack start
};

// Example telegraph sequence for a heavy overhead attack:
/*
TelegraphSequence overheadSlam = {
    .attackId = "overhead_slam",
    .events = {
        {0, {TelegraphType::Audio, "grunt_heavy", {0,0}, 0.3f}},
        {6, {TelegraphType::Particle, "weapon_glow", {0,-20}, 0.5f}},
        {18, {TelegraphType::ScreenShake, "", {0,0}, 0.2f, 0.5f}},
    }
};
*/

} // namespace saab
```

---

## 7. World & Room System

### 7.1 Room Data (src/world/RoomData.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <string>
#include <vector>
#include <unordered_map>

namespace saab {

enum class TileType : u8 {
    Floor,
    Wall,
    Pit,
    Water,
    Door,
    LockedDoor,
    Trap,
    Spawn,
    Exit
};

struct TileData {
    TileType type = TileType::Floor;
    std::string textureId;
    bool walkable = true;
    bool blocksVision = false;
    i32 variant = 0;  // Visual variant
};

struct DoorConnection {
    std::string targetRoomId;
    Vec2i targetPosition;
    bool locked = false;
    std::string keyId;  // Required key to unlock
};

struct SpawnPoint {
    std::string entityType;
    Vec2i position;
    std::string behaviorOverride;  // Optional custom behavior
};

struct EncounterTrigger {
    std::string encounterId;
    Vec2i triggerPosition;
    Vec2i triggerSize;
    bool oneShot = true;
    bool lockDoors = true;
};

struct LootSpawn {
    std::string lootTableId;
    Vec2i position;
    bool collected = false;  // Persisted in world state
};

struct RoomData {
    std::string id;
    std::string name;
    std::string floorId;  // Which dungeon floor

    Vec2i dimensions;  // Width x Height in tiles
    std::vector<TileData> tiles;  // Row-major: tiles[y * width + x]

    // Connections
    std::unordered_map<std::string, DoorConnection> doors;

    // Entities
    std::vector<SpawnPoint> spawns;
    std::vector<EncounterTrigger> encounters;
    std::vector<LootSpawn> loot;

    // Environment
    f32 ambientLight = 0.3f;
    std::string ambientSound;
    std::string musicTrack;

    // Helper to get tile
    const TileData& getTile(i32 x, i32 y) const {
        return tiles[y * dimensions.x + x];
    }

    TileData& getTile(i32 x, i32 y) {
        return tiles[y * dimensions.x + x];
    }

    bool isInBounds(i32 x, i32 y) const {
        return x >= 0 && x < dimensions.x && y >= 0 && y < dimensions.y;
    }

    bool isWalkable(i32 x, i32 y) const {
        if (!isInBounds(x, y)) return false;
        return getTile(x, y).walkable;
    }
};

} // namespace saab
```

### 7.2 Encounter System (src/world/Encounter.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <string>
#include <vector>
#include <functional>

namespace saab {

enum class EncounterPhase {
    Inactive,
    Triggered,
    InProgress,
    Victory,
    Failed
};

struct EnemyWave {
    std::vector<SpawnPoint> enemies;
    f32 delayBeforeWave = 0.0f;  // Seconds after previous wave
    std::string triggerCondition;  // "immediate", "hp_threshold:50", etc.
};

struct EncounterData {
    std::string id;
    std::string name;

    std::vector<EnemyWave> waves;

    // Behavior
    bool lockDoorsOnStart = true;
    bool unlockDoorsOnVictory = true;

    // Victory conditions
    std::string victoryCondition = "all_enemies_dead";  // Or "boss_dead:boss_id"

    // Rewards
    std::string lootTableId;
    std::string shortcutUnlockId;  // Unlock shortcut on victory

    // Events
    std::string onStartScript;
    std::string onVictoryScript;
    std::string onFailScript;
};

struct EncounterState {
    std::string encounterId;
    EncounterPhase phase = EncounterPhase::Inactive;
    i32 currentWave = 0;
    std::vector<EntityID> activeEnemies;
    f32 waveTimer = 0.0f;
};

} // namespace saab
```

---

## 8. Save System

### 8.1 World State (src/save/WorldState.hpp)

```cpp
#pragma once

#include "core/Types.hpp"
#include <string>
#include <set>
#include <unordered_map>
#include <nlohmann/json.hpp>

namespace saab {

struct WorldState {
    // Shortcuts/progression
    std::set<std::string> shortcutsUnlocked;
    std::set<std::string> bossesKilled;
    std::set<std::string> chestsOpened;

    // NPCs
    std::unordered_map<std::string, bool> npcAlive;
    std::unordered_map<std::string, std::string> npcState;

    // Knowledge
    std::set<std::string> recipesLearned;
    std::set<std::string> bestiaryEntries;
    std::set<std::string> roomsDiscovered;

    // Serialize
    nlohmann::json toJson() const {
        return {
            {"shortcuts_unlocked", shortcutsUnlocked},
            {"bosses_killed", bossesKilled},
            {"chests_opened", chestsOpened},
            {"npc_alive", npcAlive},
            {"npc_state", npcState},
            {"recipes_learned", recipesLearned},
            {"bestiary_entries", bestiaryEntries},
            {"rooms_discovered", roomsDiscovered}
        };
    }

    static WorldState fromJson(const nlohmann::json& j) {
        WorldState state;
        j.at("shortcuts_unlocked").get_to(state.shortcutsUnlocked);
        j.at("bosses_killed").get_to(state.bossesKilled);
        j.at("chests_opened").get_to(state.chestsOpened);
        j.at("npc_alive").get_to(state.npcAlive);
        j.at("npc_state").get_to(state.npcState);
        j.at("recipes_learned").get_to(state.recipesLearned);
        j.at("bestiary_entries").get_to(state.bestiaryEntries);
        j.at("rooms_discovered").get_to(state.roomsDiscovered);
        return state;
    }
};

struct CharacterData {
    bool alive = true;
    std::string name;
    std::string classId;

    // Stats
    i32 vitality;
    i32 endurance;
    i32 strength;
    i32 dexterity;
    i32 fortitude;

    f32 currentHp;
    f32 currentStamina;

    // Equipment
    std::string mainHandId;
    std::string offHandId;
    std::string headId;
    std::string torsoId;
    std::string legsId;
    std::string feetId;
    std::array<std::string, 2> accessoryIds;

    // Inventory
    std::vector<std::string> inventoryItems;
    std::array<std::string, 4> consumableBelt;
    i32 gold;

    // Position
    std::string currentRoomId;
    Vec2 position;
    Direction facing;

    // Status
    std::vector<std::pair<std::string, f32>> activeEffects;

    nlohmann::json toJson() const;
    static CharacterData fromJson(const nlohmann::json& j);
};

struct SaveData {
    u32 version = 1;
    WorldState worldState;
    std::optional<CharacterData> character;

    nlohmann::json toJson() const {
        nlohmann::json j = {
            {"version", version},
            {"world_state", worldState.toJson()}
        };
        if (character.has_value()) {
            j["character"] = character->toJson();
        }
        return j;
    }

    static SaveData fromJson(const nlohmann::json& j);
};

} // namespace saab
```

---

## 9. Isometric Rendering

### 9.1 Coordinate Conversion (src/render/IsometricUtils.hpp)

```cpp
#pragma once

#include "core/Types.hpp"

namespace saab::iso {

// World coordinates: standard 2D grid (x right, y down)
// Screen coordinates: isometric projection

// Convert world position to screen position
inline Vec2 worldToScreen(Vec2 worldPos) {
    return {
        (worldPos.x - worldPos.y) * (constants::TILE_WIDTH / 2.0f),
        (worldPos.x + worldPos.y) * (constants::TILE_HEIGHT / 2.0f)
    };
}

// Convert screen position to world position
inline Vec2 screenToWorld(Vec2 screenPos) {
    f32 x = screenPos.x / constants::TILE_WIDTH;
    f32 y = screenPos.y / constants::TILE_HEIGHT;
    return {
        x + y,
        y - x
    };
}

// Get tile coordinates from world position
inline Vec2i worldToTile(Vec2 worldPos) {
    return {
        static_cast<i32>(std::floor(worldPos.x)),
        static_cast<i32>(std::floor(worldPos.y))
    };
}

// Get world position of tile center
inline Vec2 tileToWorld(Vec2i tilePos) {
    return {
        static_cast<f32>(tilePos.x) + 0.5f,
        static_cast<f32>(tilePos.y) + 0.5f
    };
}

// Depth sorting: entities further from camera render first
// In isometric, this is based on x + y (higher = further back)
inline f32 calculateDepth(Vec2 worldPos) {
    return worldPos.x + worldPos.y;
}

// Sort entities for rendering (back to front)
inline bool compareDepth(Vec2 a, Vec2 b) {
    return calculateDepth(a) < calculateDepth(b);
}

} // namespace saab::iso
```

---

## 10. Debug Tools

### 10.1 Debug Overlay (src/ui/DebugOverlay.hpp)

```cpp
#pragma once

#include <imgui.h>
#include <entt/entt.hpp>
#include "core/Types.hpp"

namespace saab {

class DebugOverlay {
public:
    bool enabled = false;

    // Panels
    bool showPerformance = true;
    bool showEntityInspector = false;
    bool showCombatDebug = true;
    bool showHitboxes = true;
    bool showAIState = false;
    bool showRoomGrid = false;

    // Performance metrics
    f64 frameTime = 0.0;
    f64 updateTime = 0.0;
    f64 renderTime = 0.0;
    i32 entityCount = 0;

    void render(entt::registry& registry) {
        if (!enabled) return;

        if (showPerformance) renderPerformancePanel();
        if (showEntityInspector) renderEntityInspector(registry);
        if (showCombatDebug) renderCombatDebug(registry);
    }

private:
    void renderPerformancePanel() {
        ImGui::SetNextWindowPos({10, 10}, ImGuiCond_FirstUseEver);
        ImGui::Begin("Performance", &showPerformance,
                     ImGuiWindowFlags_AlwaysAutoResize);

        ImGui::Text("Frame Time: %.2f ms", frameTime * 1000.0);
        ImGui::Text("Update: %.2f ms", updateTime * 1000.0);
        ImGui::Text("Render: %.2f ms", renderTime * 1000.0);
        ImGui::Text("Entities: %d", entityCount);
        ImGui::Text("FPS: %.1f", 1.0 / frameTime);

        ImGui::End();
    }

    void renderEntityInspector(entt::registry& registry);
    void renderCombatDebug(entt::registry& registry);
};

// Hitbox visualization (rendered in game, not ImGui)
struct HitboxVisualization {
    bool showHurtboxes = true;   // Green
    bool showHitboxes = true;    // Red
    bool showBlockboxes = true;  // Blue
    bool showTriggers = true;    // Yellow

    void renderHitbox(const Hitbox& hb, Vec2 entityPos);
};

} // namespace saab
```

---

## 11. Data File Formats

### 11.1 Enemy Definition (JSON)

```json
{
  "id": "skeleton_warrior",
  "name": "Skeletal Warrior",
  "spritesheet": "enemies/skeleton_warrior.png",
  "frameSize": [32, 48],

  "stats": {
    "hp": 80,
    "posture": 100,
    "postureRegen": 5.0,
    "moveSpeed": 2.5
  },

  "detection": {
    "range": 8.0,
    "type": "sight_and_sound"
  },

  "attacks": [
    {
      "id": "horizontal_slash",
      "name": "Horizontal Slash",
      "startup": 12,
      "active": 8,
      "recovery": 18,
      "damage": 25,
      "postureDamage": 15,
      "staminaCost": 0,
      "hitbox": {
        "offset": [16, 0],
        "size": [24, 20]
      },
      "animation": "attack_slash",
      "sounds": {
        "startup": "skeleton_grunt",
        "active": "sword_whoosh",
        "hit": "sword_hit_flesh"
      }
    }
  ],

  "behavior": {
    "tree": "skeleton_warrior_bt",
    "params": {
      "aggressiveness": 0.7,
      "preferredRange": 1.5
    }
  },

  "animations": {
    "idle": { "frames": [[0,0], [1,0], [2,0], [3,0]], "fps": 4, "loop": true },
    "walk": { "frames": [[0,1], [1,1], [2,1], [3,1]], "fps": 8, "loop": true },
    "attack_slash": { "frames": [[0,2], [1,2], [2,2], [3,2], [4,2]], "fps": 12, "loop": false }
  },

  "drops": {
    "guaranteed": [],
    "table": "skeleton_basic"
  }
}
```

### 11.2 Room Definition (JSON)

```json
{
  "id": "floor1_main_crypt",
  "name": "Main Crypt",
  "floor": "floor1_catacombs",
  "dimensions": [12, 10],

  "tileset": "catacombs",

  "layout": [
    "############",
    "#..........#",
    "#.CC....CC.#",
    "#.CC....CC.#",
    "#..........#",
    "D..........D",
    "#..........#",
    "#.CC....CC.#",
    "#.CC....CC.#",
    "######D#####"
  ],

  "legend": {
    "#": "wall",
    ".": "floor",
    "D": "door",
    "C": "coffin"
  },

  "doors": {
    "north": { "target": "floor1_patrol_hall", "position": [6, 0] },
    "east": { "target": "floor1_crypt_east", "position": [11, 5] },
    "west": { "target": "floor1_crypt_west", "position": [0, 5] },
    "south": { "target": "floor1_bone_workshop", "position": [6, 9] }
  },

  "encounters": [
    {
      "id": "main_crypt_ambush",
      "trigger": { "type": "on_enter", "oneShot": true },
      "lockDoors": true,
      "waves": [
        {
          "enemies": [
            { "type": "skeleton_warrior", "position": [6, 3] },
            { "type": "skeleton_warrior", "position": [6, 7] }
          ]
        }
      ],
      "rewards": {
        "loot": "crypt_basic",
        "items": ["skeleton_key"]
      }
    }
  ],

  "lighting": {
    "ambient": 0.2,
    "sources": [
      { "type": "brazier", "position": [1, 1], "radius": 4, "flicker": true },
      { "type": "brazier", "position": [10, 1], "radius": 4, "flicker": true }
    ]
  },

  "audio": {
    "ambient": "crypt_drip",
    "music": "tension_low"
  }
}
```

---

## 12. Testing Infrastructure

### 12.1 Deterministic Replay (src/tests/ReplaySystem.hpp)

```cpp
#pragma once

#include "input/InputMapping.hpp"
#include <vector>
#include <fstream>

namespace saab {

struct ReplayFrame {
    Tick tick;
    InputSnapshot input;
};

class ReplayRecorder {
public:
    void startRecording() {
        m_frames.clear();
        m_recording = true;
    }

    void recordFrame(Tick tick, const InputSnapshot& input) {
        if (m_recording) {
            m_frames.push_back({tick, input});
        }
    }

    void stopRecording() {
        m_recording = false;
    }

    void saveToFile(const std::string& path) const;
    void loadFromFile(const std::string& path);

    const std::vector<ReplayFrame>& getFrames() const { return m_frames; }

private:
    std::vector<ReplayFrame> m_frames;
    bool m_recording = false;
};

class ReplayPlayer {
public:
    void loadReplay(const std::vector<ReplayFrame>& frames) {
        m_frames = frames;
        m_currentFrame = 0;
    }

    InputSnapshot getInputForTick(Tick tick) {
        while (m_currentFrame < m_frames.size() &&
               m_frames[m_currentFrame].tick < tick) {
            m_currentFrame++;
        }

        if (m_currentFrame < m_frames.size() &&
            m_frames[m_currentFrame].tick == tick) {
            return m_frames[m_currentFrame].input;
        }

        return {};  // Empty input
    }

    bool isFinished() const {
        return m_currentFrame >= m_frames.size();
    }

private:
    std::vector<ReplayFrame> m_frames;
    size_t m_currentFrame = 0;
};

// Usage for automated testing:
// 1. Record a successful combat sequence
// 2. Save replay
// 3. Replay deterministically to verify same outcome
// 4. Use for regression testing after combat changes

} // namespace saab
```

---

*Document Version: 0.1.0*
*Last Updated: 2026-01-07*
