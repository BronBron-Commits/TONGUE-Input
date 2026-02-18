#pragma once

namespace TONGUE {

enum class KeyState { Up, Down, Pressed, Released };

class Keyboard {
public:
    void update() {}
    KeyState getKeyState(int key) const { return KeyState::Up; }
};

} // namespace TONGUE
