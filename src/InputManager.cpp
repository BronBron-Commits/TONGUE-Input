#include "TONGUE/Input/InputManager.h"

namespace TONGUE {

InputManager::InputManager() = default;

void InputManager::update() {
    m_keyboard.update();
    m_mouse.update();
}

bool InputManager::ctrlPressed() const {
    return m_keyboard.getKeyState(17) == KeyState::Down; // 17 = VK_CONTROL on Windows
}

Action InputManager::getAction() const {
    // Mouse
    if (m_mouse.getButtonState(MouseButton::Right) == ButtonState::Pressed) return Action::RightClick;

    // Keyboard
    if (m_keyboard.getKeyState('Q') == KeyState::Pressed) return Action::Attack1;
    if (m_keyboard.getKeyState('W') == KeyState::Pressed) return Action::Attack2;
    if (m_keyboard.getKeyState('E') == KeyState::Pressed) return Action::Attack3;
    if (m_keyboard.getKeyState('R') == KeyState::Pressed) return Action::Ultimate;
    if (m_keyboard.getKeyState('Y') == KeyState::Pressed) return Action::CameraLock;

    // Dance moves (Ctrl + 1-4)
    if(ctrlPressed()) {
        if(m_keyboard.getKeyState('1') == KeyState::Pressed) return Action::Dance1;
        if(m_keyboard.getKeyState('2') == KeyState::Pressed) return Action::Dance2;
        if(m_keyboard.getKeyState('3') == KeyState::Pressed) return Action::Dance3;
        if(m_keyboard.getKeyState('4') == KeyState::Pressed) return Action::Dance4;
    }

    return Action::None;
}

} // namespace TONGUE
