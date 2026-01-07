#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

namespace saab {

// =============================================================================
// Fundamental Types
// =============================================================================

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

// =============================================================================
// Game-Specific Types
// =============================================================================

using Tick = u64;           // Frame counter for deterministic time
using EntityID = u32;       // ECS entity identifier
using FrameCount = i32;     // Animation/combat frame count

// =============================================================================
// Vector Types
// =============================================================================

using Vec2 = glm::vec2;
using Vec3 = glm::vec3;
using Vec4 = glm::vec4;
using Vec2i = glm::ivec2;
using Vec3i = glm::ivec3;
using Vec4i = glm::ivec4;
using Mat4 = glm::mat4;

// =============================================================================
// Game Constants
// =============================================================================

namespace constants {
    // Timing
    constexpr f64 TICK_RATE = 60.0;
    constexpr f64 TICK_DELTA = 1.0 / TICK_RATE;
    constexpr f32 TICK_DELTA_F = static_cast<f32>(TICK_DELTA);
    constexpr i32 TICKS_PER_SECOND = 60;

    // Render resolution (internal)
    constexpr i32 GAME_WIDTH = 384;   // 24 tiles * 16
    constexpr i32 GAME_HEIGHT = 216;  // 13.5 tiles * 16
    constexpr i32 DEFAULT_SCALE = 4;

    // Window defaults
    constexpr i32 WINDOW_WIDTH = GAME_WIDTH * DEFAULT_SCALE;
    constexpr i32 WINDOW_HEIGHT = GAME_HEIGHT * DEFAULT_SCALE;

    // Isometric tile dimensions (in pixels)
    constexpr i32 TILE_WIDTH = 64;
    constexpr i32 TILE_HEIGHT = 32;
    constexpr f32 TILE_WIDTH_F = 64.0f;
    constexpr f32 TILE_HEIGHT_F = 32.0f;

    // Sprite base sizes
    constexpr i32 CHARACTER_WIDTH = 32;
    constexpr i32 CHARACTER_HEIGHT = 48;

    // Physics
    constexpr f32 PIXELS_PER_UNIT = 16.0f;

    // Combat
    constexpr f32 BASE_HP = 100.0f;
    constexpr f32 BASE_STAMINA = 100.0f;
    constexpr f32 STAMINA_REGEN_IDLE = 20.0f;
    constexpr f32 STAMINA_REGEN_MOVING = 10.0f;
    constexpr f32 EXHAUSTION_DELAY = 2.0f;
    constexpr f32 BASE_POSTURE = 100.0f;
    constexpr f32 POSTURE_REGEN = 5.0f;

    // Combat frames
    constexpr FrameCount DODGE_IFRAMES_START = 4;
    constexpr FrameCount DODGE_IFRAMES_END = 14;
    constexpr FrameCount PARRY_WINDOW = 6;
    constexpr FrameCount HIT_STOP_FRAMES = 4;
}

// =============================================================================
// Direction
// =============================================================================

enum class Direction : u8 {
    None = 0,
    North,
    NorthEast,
    East,
    SouthEast,
    South,
    SouthWest,
    West,
    NorthWest,
    COUNT
};

constexpr Vec2 directionToVector(Direction dir) {
    constexpr f32 DIAG = 0.7071067811865476f; // 1/sqrt(2)
    switch (dir) {
        case Direction::North:     return { 0.0f, -1.0f};
        case Direction::NorthEast: return { DIAG, -DIAG};
        case Direction::East:      return { 1.0f,  0.0f};
        case Direction::SouthEast: return { DIAG,  DIAG};
        case Direction::South:     return { 0.0f,  1.0f};
        case Direction::SouthWest: return {-DIAG,  DIAG};
        case Direction::West:      return {-1.0f,  0.0f};
        case Direction::NorthWest: return {-DIAG, -DIAG};
        default:                   return { 0.0f,  0.0f};
    }
}

constexpr Direction vectorToDirection(Vec2 v) {
    if (v.x == 0.0f && v.y == 0.0f) return Direction::None;

    // Angle in radians, shifted to 0-2PI
    f32 angle = glm::atan(v.y, v.x) + glm::pi<f32>();

    // Divide into 8 sectors
    constexpr f32 SECTOR = glm::pi<f32>() / 4.0f;
    i32 sector = static_cast<i32>((angle + SECTOR / 2.0f) / SECTOR) % 8;

    constexpr Direction dirs[] = {
        Direction::West, Direction::NorthWest, Direction::North,
        Direction::NorthEast, Direction::East, Direction::SouthEast,
        Direction::South, Direction::SouthWest
    };
    return dirs[sector];
}

// =============================================================================
// Utility
// =============================================================================

template<typename T>
constexpr T lerp(T a, T b, f32 t) {
    return a + (b - a) * t;
}

template<typename T>
constexpr T clamp(T value, T min, T max) {
    return value < min ? min : (value > max ? max : value);
}

constexpr f32 moveTowards(f32 current, f32 target, f32 maxDelta) {
    if (glm::abs(target - current) <= maxDelta) return target;
    return current + glm::sign(target - current) * maxDelta;
}

} // namespace saab
