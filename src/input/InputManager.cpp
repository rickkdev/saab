#include "InputManager.hpp"

namespace saab {

InputManager::InputManager() {
    resetToDefaultBindings();
}

void InputManager::resetToDefaultBindings() {
    m_keyBindings.clear();
    m_mouseBindings.clear();

    // Movement
    m_keyBindings[SDL_SCANCODE_W] = GameAction::MoveUp;
    m_keyBindings[SDL_SCANCODE_S] = GameAction::MoveDown;
    m_keyBindings[SDL_SCANCODE_A] = GameAction::MoveLeft;
    m_keyBindings[SDL_SCANCODE_D] = GameAction::MoveRight;

    // Alternative movement (arrow keys)
    m_keyBindings[SDL_SCANCODE_UP] = GameAction::MoveUp;
    m_keyBindings[SDL_SCANCODE_DOWN] = GameAction::MoveDown;
    m_keyBindings[SDL_SCANCODE_LEFT] = GameAction::MoveLeft;
    m_keyBindings[SDL_SCANCODE_RIGHT] = GameAction::MoveRight;

    // Combat
    m_keyBindings[SDL_SCANCODE_SPACE] = GameAction::Dodge;
    m_keyBindings[SDL_SCANCODE_LSHIFT] = GameAction::Block;
    m_keyBindings[SDL_SCANCODE_E] = GameAction::UseItem;

    // UI
    m_keyBindings[SDL_SCANCODE_ESCAPE] = GameAction::Pause;
    m_keyBindings[SDL_SCANCODE_TAB] = GameAction::Inventory;
    m_keyBindings[SDL_SCANCODE_M] = GameAction::Map;

    // Debug
    m_keyBindings[SDL_SCANCODE_F1] = GameAction::DebugToggle;
    m_keyBindings[SDL_SCANCODE_F5] = GameAction::DebugReload;
    m_keyBindings[SDL_SCANCODE_F10] = GameAction::DebugStep;

    // Mouse
    m_mouseBindings[SDL_BUTTON_LEFT] = GameAction::LightAttack;
    m_mouseBindings[SDL_BUTTON_RIGHT] = GameAction::HeavyAttack;
}

void InputManager::beginFrame() {
    // Clear per-frame states
    m_keysPressed.fill(false);
    m_keysReleased.fill(false);
    m_mousePressed.fill(false);
    m_mouseReleased.fill(false);

    // Clear action pressed/released
    for (auto& action : m_actions) {
        action.pressed = false;
        action.released = false;
    }

    // Store last mouse position for delta calculation
    m_lastMousePosition = m_mousePosition;
}

void InputManager::processEvent(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_KEY_DOWN:
            if (!event.key.repeat) {
                SDL_Scancode key = event.key.scancode;
                if (key < SDL_SCANCODE_COUNT) {
                    m_keysPressed[key] = true;
                    m_keysHeld[key] = true;
                    updateActionFromKey(key, true);
                }
            }
            break;

        case SDL_EVENT_KEY_UP: {
            SDL_Scancode key = event.key.scancode;
            if (key < SDL_SCANCODE_COUNT) {
                m_keysReleased[key] = true;
                m_keysHeld[key] = false;
                updateActionFromKey(key, false);
            }
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            u8 button = event.button.button;
            if (button < 8) {
                m_mousePressed[button] = true;
                m_mouseHeld[button] = true;
                updateActionFromMouse(button, true);
            }
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP: {
            u8 button = event.button.button;
            if (button < 8) {
                m_mouseReleased[button] = true;
                m_mouseHeld[button] = false;
                updateActionFromMouse(button, false);
            }
            break;
        }

        case SDL_EVENT_MOUSE_MOTION:
            m_mousePosition.x = event.motion.x;
            m_mousePosition.y = event.motion.y;
            break;
    }
}

void InputManager::endFrame() {
    // Calculate mouse delta
    m_mouseDelta = m_mousePosition - m_lastMousePosition;
}

void InputManager::updateActionFromKey(SDL_Scancode key, bool down) {
    auto it = m_keyBindings.find(key);
    if (it != m_keyBindings.end()) {
        auto& action = m_actions[static_cast<size_t>(it->second)];
        if (down) {
            action.pressed = true;
            action.held = true;
        } else {
            action.released = true;
            action.held = false;
        }
    }
}

void InputManager::updateActionFromMouse(u8 button, bool down) {
    auto it = m_mouseBindings.find(button);
    if (it != m_mouseBindings.end()) {
        auto& action = m_actions[static_cast<size_t>(it->second)];
        if (down) {
            action.pressed = true;
            action.held = true;
        } else {
            action.released = true;
            action.held = false;
        }
    }
}

bool InputManager::isActionPressed(GameAction action) const {
    return m_actions[static_cast<size_t>(action)].pressed;
}

bool InputManager::isActionHeld(GameAction action) const {
    return m_actions[static_cast<size_t>(action)].held;
}

bool InputManager::isActionReleased(GameAction action) const {
    return m_actions[static_cast<size_t>(action)].released;
}

const ActionState& InputManager::getActionState(GameAction action) const {
    return m_actions[static_cast<size_t>(action)];
}

bool InputManager::isKeyPressed(SDL_Scancode key) const {
    return key < SDL_SCANCODE_COUNT && m_keysPressed[key];
}

bool InputManager::isKeyHeld(SDL_Scancode key) const {
    return key < SDL_SCANCODE_COUNT && m_keysHeld[key];
}

bool InputManager::isKeyReleased(SDL_Scancode key) const {
    return key < SDL_SCANCODE_COUNT && m_keysReleased[key];
}

bool InputManager::isMouseButtonPressed(u8 button) const {
    return button < 8 && m_mousePressed[button];
}

bool InputManager::isMouseButtonHeld(u8 button) const {
    return button < 8 && m_mouseHeld[button];
}

bool InputManager::isMouseButtonReleased(u8 button) const {
    return button < 8 && m_mouseReleased[button];
}

Vec2 InputManager::getMoveDirection() const {
    Vec2 dir{0.0f, 0.0f};

    if (isActionHeld(GameAction::MoveUp))    dir.y -= 1.0f;
    if (isActionHeld(GameAction::MoveDown))  dir.y += 1.0f;
    if (isActionHeld(GameAction::MoveLeft))  dir.x -= 1.0f;
    if (isActionHeld(GameAction::MoveRight)) dir.x += 1.0f;

    // Normalize diagonal movement
    if (glm::length(dir) > 0.0f) {
        dir = glm::normalize(dir);
    }

    return dir;
}

void InputManager::bindKey(SDL_Scancode key, GameAction action) {
    m_keyBindings[key] = action;
}

void InputManager::bindMouseButton(u8 button, GameAction action) {
    m_mouseBindings[button] = action;
}

} // namespace saab
