#pragma once

namespace TONGUE {

enum class MouseButton { Left, Right, Middle };
enum class ButtonState { Up, Down, Pressed, Released };

class Mouse {
public:
    void update() {}
    ButtonState getButtonState(MouseButton button) const { return ButtonState::Up; }
};

} // namespace TONGUE
