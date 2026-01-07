#pragma once

#include "core/Types.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <unordered_map>

namespace saab {

// Abstract game actions (decoupled from physical keys)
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

    // Debug
    DebugToggle,
    DebugReload,
    DebugStep,

    COUNT
};

// State of a single action
struct ActionState {
    bool pressed = false;    // Just pressed this frame
    bool held = false;       // Currently held down
    bool released = false;   // Just released this frame
};

class InputManager {
public:
    InputManager();
    ~InputManager() = default;

    // Called at start of frame (clears pressed/released)
    void beginFrame();

    // Process SDL events
    void processEvent(const SDL_Event& event);

    // Called at end of frame (after all events processed)
    void endFrame();

    // Action queries
    bool isActionPressed(GameAction action) const;
    bool isActionHeld(GameAction action) const;
    bool isActionReleased(GameAction action) const;
    const ActionState& getActionState(GameAction action) const;

    // Raw key queries (for rebinding UI, etc.)
    bool isKeyPressed(SDL_Scancode key) const;
    bool isKeyHeld(SDL_Scancode key) const;
    bool isKeyReleased(SDL_Scancode key) const;

    // Mouse
    Vec2 getMousePosition() const { return m_mousePosition; }
    Vec2 getMouseDelta() const { return m_mouseDelta; }
    bool isMouseButtonPressed(u8 button) const;
    bool isMouseButtonHeld(u8 button) const;
    bool isMouseButtonReleased(u8 button) const;

    // Computed movement direction (normalized WASD)
    Vec2 getMoveDirection() const;

    // Rebinding
    void bindKey(SDL_Scancode key, GameAction action);
    void bindMouseButton(u8 button, GameAction action);
    void resetToDefaultBindings();

private:
    void updateActionFromKey(SDL_Scancode key, bool down);
    void updateActionFromMouse(u8 button, bool down);

private:
    // Key states
    std::array<bool, SDL_SCANCODE_COUNT> m_keysHeld{};
    std::array<bool, SDL_SCANCODE_COUNT> m_keysPressed{};
    std::array<bool, SDL_SCANCODE_COUNT> m_keysReleased{};

    // Mouse states
    std::array<bool, 8> m_mouseHeld{};
    std::array<bool, 8> m_mousePressed{};
    std::array<bool, 8> m_mouseReleased{};
    Vec2 m_mousePosition{0.0f, 0.0f};
    Vec2 m_mouseDelta{0.0f, 0.0f};
    Vec2 m_lastMousePosition{0.0f, 0.0f};

    // Action states (computed from bindings)
    std::array<ActionState, static_cast<size_t>(GameAction::COUNT)> m_actions{};

    // Bindings
    std::unordered_map<SDL_Scancode, GameAction> m_keyBindings;
    std::unordered_map<u8, GameAction> m_mouseBindings;
};

} // namespace saab
