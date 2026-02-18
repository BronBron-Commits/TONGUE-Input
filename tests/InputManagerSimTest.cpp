// InputManagerSimTest.cpp
// Simulated input scenario tests for TONGUE-Input

#include <gtest/gtest.h>
#include "TONGUE/Input/InputManager.h"
#include "TONGUE/Input/Keyboard.h"
#include "TONGUE/Input/Mouse.h"
#include <memory>

using namespace TONGUE::Input;

namespace {

class InputManagerSimTest : public ::testing::Test {
protected:
    std::unique_ptr<InputManager> inputManager;
    void SetUp() override {
        inputManager = std::make_unique<InputManager>();
    }
};

TEST_F(InputManagerSimTest, SimulateKeyPressAndRelease) {
    // Simulate pressing and releasing a key
    inputManager->simulateKeyPress(Keyboard::Key::W);
    EXPECT_TRUE(inputManager->isKeyPressed(Keyboard::Key::W));
    inputManager->simulateKeyRelease(Keyboard::Key::W);
    EXPECT_FALSE(inputManager->isKeyPressed(Keyboard::Key::W));
}

TEST_F(InputManagerSimTest, SimulateMouseClick) {
    // Simulate mouse button press and release
    inputManager->simulateMousePress(Mouse::Button::Left);
    EXPECT_TRUE(inputManager->isMouseButtonPressed(Mouse::Button::Left));
    inputManager->simulateMouseRelease(Mouse::Button::Left);
    EXPECT_FALSE(inputManager->isMouseButtonPressed(Mouse::Button::Left));
}

// Add more scenario tests as needed

} // namespace
