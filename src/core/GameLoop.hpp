#pragma once

#include "Types.hpp"
#include "Timer.hpp"
#include <entt/entt.hpp>

namespace saab {

class InputManager;
class Renderer;

// Snapshot of input state for a single tick (for determinism/replays)
struct TickInput {
    Vec2 moveDirection{0.0f, 0.0f};
    bool attackLight = false;
    bool attackHeavy = false;
    bool dodge = false;
    bool block = false;
    bool useItem = false;
    Vec2 aimDirection{0.0f, 1.0f};  // Direction player is aiming/facing
};

class GameLoop {
public:
    GameLoop(InputManager& input, Renderer& renderer);
    ~GameLoop();

    // Run fixed timestep updates, returns number of ticks processed
    i32 update();

    // Render with interpolation
    void render(f64 frameTime);

    // Reset game state
    void reset();

    // Accessors
    Tick getCurrentTick() const { return m_currentTick; }
    f64 getAccumulator() const { return m_accumulator; }
    f32 getInterpolationAlpha() const { return m_interpolationAlpha; }

    entt::registry& getRegistry() { return m_registry; }
    const entt::registry& getRegistry() const { return m_registry; }

private:
    // Single deterministic tick
    void tick(const TickInput& input);

    // Gather input for this tick
    TickInput gatherInput();

    // ECS Systems
    void runSystems(const TickInput& input);

    // Spawn test entities
    void spawnTestEntities();

private:
    InputManager& m_input;
    Renderer& m_renderer;

    entt::registry m_registry;

    Tick m_currentTick = 0;
    f64 m_accumulator = 0.0;
    f32 m_interpolationAlpha = 0.0f;
    Timer m_timer;

    // Player entity (for quick access)
    entt::entity m_playerEntity = entt::null;

    // Game state
    bool m_paused = false;
};

} // namespace saab
