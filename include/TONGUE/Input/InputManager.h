#pragma once
#include "Keyboard.h"
#include "Mouse.h"
#include "InputActions.h"
#include <unordered_map>

namespace TONGUE {

class InputManager {
public:
    InputManager();
    ~InputManager() = default;

    void update(); // Call every frame

    Keyboard& keyboard() { return m_keyboard; }
    Mouse& mouse() { return m_mouse; }

    Action getAction() const; // Maps key/mouse state to a game action

private:
    Keyboard m_keyboard;
    Mouse m_mouse;

    // Optional: support ctrl modifier for dances
    bool ctrlPressed() const;
};

} // namespace TONGUE
