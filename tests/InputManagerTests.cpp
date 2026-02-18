
#include "gtest/gtest.h"
#include "TONGUE/Input/InputManager.h"
#include "TONGUE/Input/Keyboard.h"
#include "TONGUE/Input/Mouse.h"
#include "TONGUE/Input/InputActions.h"

// Mock keyboard and mouse states for testing

class MockKeyboard {
public:
    void pressKey(int key) { m_keys[key] = TONGUE::KeyState::Pressed; }
    void releaseKey(int key) { m_keys[key] = TONGUE::KeyState::Up; }
    TONGUE::KeyState getKeyState(int key) const {
        auto it = m_keys.find(key);
        return it != m_keys.end() ? it->second : TONGUE::KeyState::Up;
    }
private:
    std::unordered_map<int, TONGUE::KeyState> m_keys;
};


class MockMouse {
public:
    void pressButton(TONGUE::MouseButton button) { m_buttons[button] = TONGUE::ButtonState::Pressed; }
    void releaseButton(TONGUE::MouseButton button) { m_buttons[button] = TONGUE::ButtonState::Up; }
    TONGUE::ButtonState getButtonState(TONGUE::MouseButton button) const {
        auto it = m_buttons.find(button);
        return it != m_buttons.end() ? it->second : TONGUE::ButtonState::Up;
    }
private:
    std::unordered_map<TONGUE::MouseButton, TONGUE::ButtonState> m_buttons;
};

// Inject mock keyboard/mouse into InputManager

class TestInputManager : public TONGUE::InputManager {
public:
    void setKeyboard(MockKeyboard* kb) { m_keyboardPtr = kb; }
    void setMouse(MockMouse* ms) { m_mousePtr = ms; }

    TONGUE::Action getAction() const /*override*/ {
        // Override original to use mock objects
        if (m_mousePtr->getButtonState(TONGUE::MouseButton::Right) == TONGUE::ButtonState::Pressed) return TONGUE::Action::RightClick;

        if (m_keyboardPtr->getKeyState('Q') == TONGUE::KeyState::Pressed) return TONGUE::Action::Attack1;
        if (m_keyboardPtr->getKeyState('W') == TONGUE::KeyState::Pressed) return TONGUE::Action::Attack2;
        if (m_keyboardPtr->getKeyState('E') == TONGUE::KeyState::Pressed) return TONGUE::Action::Attack3;
        if (m_keyboardPtr->getKeyState('R') == TONGUE::KeyState::Pressed) return TONGUE::Action::Ultimate;
        if (m_keyboardPtr->getKeyState('Y') == TONGUE::KeyState::Pressed) return TONGUE::Action::CameraLock;

        // Dance moves (Ctrl + 1-4)
        if (m_keyboardPtr->getKeyState(17) == TONGUE::KeyState::Pressed) { // Ctrl
            if (m_keyboardPtr->getKeyState('1') == TONGUE::KeyState::Pressed) return TONGUE::Action::Dance1;
            if (m_keyboardPtr->getKeyState('2') == TONGUE::KeyState::Pressed) return TONGUE::Action::Dance2;
            if (m_keyboardPtr->getKeyState('3') == TONGUE::KeyState::Pressed) return TONGUE::Action::Dance3;
            if (m_keyboardPtr->getKeyState('4') == TONGUE::KeyState::Pressed) return TONGUE::Action::Dance4;
        }

        return TONGUE::Action::None;
    }

private:
    MockKeyboard* m_keyboardPtr = nullptr;
    MockMouse* m_mousePtr = nullptr;
};


TEST(InputManagerTest, KeyboardAttacks) {
    MockKeyboard kb;
    MockMouse ms;
    TestInputManager input;
    input.setKeyboard(&kb);
    input.setMouse(&ms);

    kb.pressKey('Q');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Attack1);
    kb.releaseKey('Q');

    kb.pressKey('W');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Attack2);
    kb.releaseKey('W');

    kb.pressKey('E');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Attack3);
    kb.releaseKey('E');

    kb.pressKey('R');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Ultimate);
    kb.releaseKey('R');

    kb.pressKey('Y');
    EXPECT_EQ(input.getAction(), TONGUE::Action::CameraLock);
    kb.releaseKey('Y');
}


TEST(InputManagerTest, MouseRightClick) {
    MockKeyboard kb;
    MockMouse ms;
    TestInputManager input;
    input.setKeyboard(&kb);
    input.setMouse(&ms);

    ms.pressButton(TONGUE::MouseButton::Right);
    EXPECT_EQ(input.getAction(), TONGUE::Action::RightClick);
    ms.releaseButton(TONGUE::MouseButton::Right);
}


TEST(InputManagerTest, DanceKeysWithCtrl) {
    MockKeyboard kb;
    MockMouse ms;
    TestInputManager input;
    input.setKeyboard(&kb);
    input.setMouse(&ms);

    kb.pressKey(17); // Ctrl
    kb.pressKey('1');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Dance1);
    kb.releaseKey('1');

    kb.pressKey('2');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Dance2);
    kb.releaseKey('2');

    kb.pressKey('3');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Dance3);
    kb.releaseKey('3');

    kb.pressKey('4');
    EXPECT_EQ(input.getAction(), TONGUE::Action::Dance4);
    kb.releaseKey('4');
    kb.releaseKey(17); // release Ctrl
}
