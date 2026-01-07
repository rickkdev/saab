#include "GameLoop.hpp"
#include "input/InputManager.hpp"
#include "render/Renderer.hpp"

#include <iostream>

namespace saab {

// =============================================================================
// Temporary Components (will move to ecs/Components.hpp later)
// =============================================================================

struct Position {
    Vec2 current{0.0f, 0.0f};
    Vec2 previous{0.0f, 0.0f};  // For interpolation
};

struct Velocity {
    Vec2 value{0.0f, 0.0f};
};

struct Sprite {
    Vec4 color{1.0f, 1.0f, 1.0f, 1.0f};
    Vec2 size{32.0f, 48.0f};
};

struct PlayerTag {};

// =============================================================================
// GameLoop Implementation
// =============================================================================

GameLoop::GameLoop(InputManager& input, Renderer& renderer)
    : m_input(input)
    , m_renderer(renderer)
{
    spawnTestEntities();
    std::cout << "GameLoop initialized\n";
}

GameLoop::~GameLoop() = default;

void GameLoop::spawnTestEntities() {
    // Create player entity
    m_playerEntity = m_registry.create();
    m_registry.emplace<Position>(m_playerEntity, Vec2{200.0f, 200.0f}, Vec2{200.0f, 200.0f});
    m_registry.emplace<Velocity>(m_playerEntity);
    m_registry.emplace<Sprite>(m_playerEntity, Vec4{0.2f, 0.6f, 1.0f, 1.0f}, Vec2{32.0f, 48.0f});
    m_registry.emplace<PlayerTag>(m_playerEntity);

    // Create some test entities (enemies)
    for (i32 i = 0; i < 3; ++i) {
        auto enemy = m_registry.create();
        Vec2 pos{400.0f + i * 80.0f, 300.0f};
        m_registry.emplace<Position>(enemy, pos, pos);
        m_registry.emplace<Velocity>(enemy);
        m_registry.emplace<Sprite>(enemy, Vec4{1.0f, 0.3f, 0.3f, 1.0f}, Vec2{32.0f, 48.0f});
    }

    std::cout << "Spawned " << m_registry.storage<entt::entity>().size() << " entities\n";
}

i32 GameLoop::update() {
    f64 deltaTime = m_timer.delta();

    // Cap delta time to prevent spiral of death
    if (deltaTime > 0.25) {
        deltaTime = 0.25;
    }

    m_accumulator += deltaTime;

    i32 ticksProcessed = 0;

    // Fixed timestep loop
    while (m_accumulator >= constants::TICK_DELTA) {
        TickInput input = gatherInput();
        tick(input);
        m_accumulator -= constants::TICK_DELTA;
        ticksProcessed++;

        // Safety: don't run more than 10 ticks per frame
        if (ticksProcessed >= 10) {
            m_accumulator = 0.0;
            break;
        }
    }

    // Calculate interpolation alpha for rendering
    m_interpolationAlpha = static_cast<f32>(m_accumulator / constants::TICK_DELTA);

    return ticksProcessed;
}

TickInput GameLoop::gatherInput() {
    TickInput input;

    // Movement from WASD
    input.moveDirection = m_input.getMoveDirection();

    // Combat inputs
    input.attackLight = m_input.isActionPressed(GameAction::LightAttack);
    input.attackHeavy = m_input.isActionPressed(GameAction::HeavyAttack);
    input.dodge = m_input.isActionPressed(GameAction::Dodge);
    input.block = m_input.isActionHeld(GameAction::Block);
    input.useItem = m_input.isActionPressed(GameAction::UseItem);

    // Aim direction (towards mouse or last move direction)
    // For now, use move direction
    if (glm::length(input.moveDirection) > 0.1f) {
        input.aimDirection = glm::normalize(input.moveDirection);
    }

    return input;
}

void GameLoop::tick(const TickInput& input) {
    if (m_paused) return;

    runSystems(input);
    m_currentTick++;
}

void GameLoop::runSystems(const TickInput& input) {
    constexpr f32 dt = constants::TICK_DELTA_F;
    constexpr f32 PLAYER_SPEED = 150.0f;

    // Store previous positions for interpolation
    auto posView = m_registry.view<Position>();
    for (auto entity : posView) {
        auto& pos = posView.get<Position>(entity);
        pos.previous = pos.current;
    }

    // Player movement
    if (m_playerEntity != entt::null && m_registry.valid(m_playerEntity)) {
        auto& pos = m_registry.get<Position>(m_playerEntity);
        auto& vel = m_registry.get<Velocity>(m_playerEntity);

        // Set velocity from input
        vel.value = input.moveDirection * PLAYER_SPEED;

        // Apply velocity
        pos.current += vel.value * dt;

        // Simple bounds clamping (temporary)
        pos.current.x = clamp(pos.current.x, 16.0f, 1500.0f);
        pos.current.y = clamp(pos.current.y, 24.0f, 850.0f);
    }

    // Debug: Print inputs when pressed
    if (input.attackLight) {
        std::cout << "[Tick " << m_currentTick << "] Light Attack!\n";
    }
    if (input.attackHeavy) {
        std::cout << "[Tick " << m_currentTick << "] Heavy Attack!\n";
    }
    if (input.dodge) {
        std::cout << "[Tick " << m_currentTick << "] Dodge!\n";
    }
}

void GameLoop::render(f64 frameTime) {
    (void)frameTime;

    // Render all sprites with interpolation
    auto view = m_registry.view<Position, Sprite>();

    for (auto entity : view) {
        const auto& pos = view.get<Position>(entity);
        const auto& sprite = view.get<Sprite>(entity);

        // Interpolate position for smooth rendering
        Vec2 renderPos = lerp(pos.previous, pos.current, m_interpolationAlpha);

        // Draw sprite (simple colored quad for now)
        m_renderer.drawQuad(renderPos, sprite.size, sprite.color);
    }
}

void GameLoop::reset() {
    m_registry.clear();
    m_currentTick = 0;
    m_accumulator = 0.0;
    m_playerEntity = entt::null;

    spawnTestEntities();

    std::cout << "Game reset\n";
}

} // namespace saab
